#pragma once

#include <SFML/Audio/SoundStream.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Vector2.hpp>

#include <cstdint>
#include <deque>
#include <mutex>
#include <string>
#include <vector>

struct AVFormatContext;
struct AVCodecContext;
struct AVFrame;
struct AVPacket;
struct SwsContext;
struct SwrContext;

class VideoPlayer : public sf::SoundStream {
  public:
    explicit VideoPlayer(const std::string& path);
    ~VideoPlayer() override;
    VideoPlayer(const VideoPlayer&) = delete;
    VideoPlayer& operator=(const VideoPlayer&) = delete;
    VideoPlayer(VideoPlayer&&) = delete;
    VideoPlayer& operator=(VideoPlayer&&) = delete;
    void start();
    void update();
    [[nodiscard]] bool finished() const {
        return !m_hasPending;
    }
    [[nodiscard]] const sf::Texture& texture() const {
        return m_texture;
    }
    [[nodiscard]] sf::Vector2u size() const {
        return m_texture.getSize();
    }

  private:
    AVCodecContext* openCodec(int streamIndex);
    bool decodeNextVideoFrame();
    void pushAudio();
    void cleanup() noexcept;
    bool onGetData(Chunk& chunk) override;
    void onSeek(sf::Time timeOffset) override;

    AVFormatContext* m_fmt = nullptr;
    AVCodecContext* m_vctx = nullptr;
    AVCodecContext* m_actx = nullptr;
    SwsContext* m_sws = nullptr;
    SwrContext* m_swr = nullptr;
    AVFrame* m_frame = nullptr;
    AVPacket* m_pkt = nullptr;
    int m_vIdx = -1;
    int m_aIdx = -1;
    sf::Texture m_texture;
    std::vector<std::uint8_t> m_rgba;
    sf::Clock m_clock;
    double m_pendingPts = 0.0;
    bool m_hasPending = false;
    std::mutex m_mutex;
    std::deque<std::int16_t> m_queue;
    std::vector<std::int16_t> m_buffer;
};
