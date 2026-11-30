#include "Credits.hpp"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/channel_layout.h>
#include <libswresample/swresample.h>
#include <libswscale/swscale.h>
}

#include <algorithm>
#include <stdexcept>

VideoPlayer::VideoPlayer(const std::string& path) {
    try {
        if (avformat_open_input(&m_fmt, path.c_str(), nullptr, nullptr) < 0)
            throw std::runtime_error("Impossible d'ouvrir le fichier : " + path);
        if (avformat_find_stream_info(m_fmt, nullptr) < 0)
            throw std::runtime_error("Flux introuvables");

        m_vIdx = av_find_best_stream(m_fmt, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);
        m_aIdx = av_find_best_stream(m_fmt, AVMEDIA_TYPE_AUDIO, -1, -1, nullptr, 0);
        if (m_vIdx < 0)
            throw std::runtime_error("Pas de flux vidéo");
        m_vctx = openCodec(m_vIdx);
        const unsigned w = static_cast<unsigned>(m_vctx->width);
        const unsigned h = static_cast<unsigned>(m_vctx->height);

        m_sws = sws_getContext(static_cast<int>(w), static_cast<int>(h), m_vctx->pix_fmt,
                               static_cast<int>(w), static_cast<int>(h), AV_PIX_FMT_RGBA,
                               SWS_BILINEAR, nullptr, nullptr, nullptr);
        if (!m_sws)
            throw std::runtime_error("Impossible de créer le convertisseur d'image");

        m_rgba.resize(static_cast<std::size_t>(w) * h * 4);
        if (!m_texture.resize({w, h}))
            throw std::runtime_error("Texture invalide");
        if (m_aIdx >= 0) {
            m_actx = openCodec(m_aIdx);

            AVChannelLayout out;
            av_channel_layout_default(&out, 2);
            const int ret = swr_alloc_set_opts2(
                &m_swr, &out, AV_SAMPLE_FMT_S16, m_actx->sample_rate, &m_actx->ch_layout,
                m_actx->sample_fmt, m_actx->sample_rate, 0, nullptr);
            av_channel_layout_uninit(&out);
            if (ret < 0 || swr_init(m_swr) < 0)
                throw std::runtime_error("Impossible d'initialiser le resampler audio");

            initialize(2, static_cast<unsigned>(m_actx->sample_rate),
                       {sf::SoundChannel::FrontLeft, sf::SoundChannel::FrontRight});
        }

        m_frame = av_frame_alloc();
        m_pkt = av_packet_alloc();
        if (!m_frame || !m_pkt)
            throw std::runtime_error("Allocation FFmpeg impossible");
    } catch (...) {
        cleanup();
        throw;
    }
}

VideoPlayer::~VideoPlayer() {
    stop();
    cleanup();
}

void VideoPlayer::cleanup() noexcept {
    av_packet_free(&m_pkt);
    av_frame_free(&m_frame);
    sws_freeContext(m_sws);
    m_sws = nullptr;
    swr_free(&m_swr);
    avcodec_free_context(&m_vctx);
    avcodec_free_context(&m_actx);
    avformat_close_input(&m_fmt);
}

void VideoPlayer::start() {
    m_hasPending = decodeNextVideoFrame();
    m_clock.restart();
    if (m_actx)
        play();
}

void VideoPlayer::update() {
    const double t = m_clock.getElapsedTime().asSeconds();
    while (m_hasPending && m_pendingPts <= t) {
        m_texture.update(m_rgba.data());
        m_hasPending = decodeNextVideoFrame();
    }
}

AVCodecContext* VideoPlayer::openCodec(int streamIndex) {
    const AVStream* st = m_fmt->streams[streamIndex];
    const AVCodec* codec = avcodec_find_decoder(st->codecpar->codec_id);
    if (!codec)
        throw std::runtime_error("Codec non supporté");

    AVCodecContext* ctx = avcodec_alloc_context3(codec);
    if (!ctx)
        throw std::runtime_error("Allocation du contexte codec impossible");

    if (avcodec_parameters_to_context(ctx, st->codecpar) < 0 ||
        avcodec_open2(ctx, codec, nullptr) < 0) {
        avcodec_free_context(&ctx);
        throw std::runtime_error("Impossible d'ouvrir le codec");
    }
    return ctx;
}

bool VideoPlayer::decodeNextVideoFrame() {
    while (av_read_frame(m_fmt, m_pkt) >= 0) {
        if (m_pkt->stream_index == m_vIdx) {
            avcodec_send_packet(m_vctx, m_pkt);
            av_packet_unref(m_pkt);

            if (avcodec_receive_frame(m_vctx, m_frame) == 0) {
                uint8_t* dst[1] = {m_rgba.data()};
                int lines[1] = {m_frame->width * 4};
                sws_scale(m_sws, m_frame->data, m_frame->linesize, 0, m_frame->height, dst, lines);

                m_pendingPts = static_cast<double>(m_frame->best_effort_timestamp) *
                               av_q2d(m_fmt->streams[m_vIdx]->time_base);
                return true;
            }
        } else if (m_actx && m_pkt->stream_index == m_aIdx) {
            avcodec_send_packet(m_actx, m_pkt);
            av_packet_unref(m_pkt);

            while (avcodec_receive_frame(m_actx, m_frame) == 0)
                pushAudio();
        } else {
            av_packet_unref(m_pkt);
        }
    }
    return false;
}

void VideoPlayer::pushAudio() {
    const int maxOut = swr_get_out_samples(m_swr, m_frame->nb_samples);
    if (maxOut <= 0)
        return;

    std::vector<std::int16_t> tmp(static_cast<std::size_t>(maxOut) * 2);
    uint8_t* out[1] = {reinterpret_cast<uint8_t*>(tmp.data())};

    const int n =
        swr_convert(m_swr, out, maxOut, const_cast<const uint8_t**>(m_frame->extended_data),
                    m_frame->nb_samples);
    if (n <= 0)
        return;

    std::lock_guard lock(m_mutex);
    m_queue.insert(m_queue.end(), tmp.begin(), tmp.begin() + static_cast<std::ptrdiff_t>(n) * 2);
}

bool VideoPlayer::onGetData(Chunk& chunk) {
    constexpr std::size_t chunkSize = 4096;
    m_buffer.assign(chunkSize, 0);

    {
        std::lock_guard lock(m_mutex);
        const std::size_t n = std::min(chunkSize, m_queue.size());
        std::copy_n(m_queue.begin(), n, m_buffer.begin());
        m_queue.erase(m_queue.begin(), m_queue.begin() + static_cast<std::ptrdiff_t>(n));
    }

    chunk.samples = m_buffer.data();
    chunk.sampleCount = m_buffer.size();
    return true;
}

void VideoPlayer::onSeek(sf::Time) {
}
