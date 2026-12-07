#include "Wall.hpp"
#include <cctype>
#include <iostream>
#include <set>
#include <sstream>

namespace {

std::string lower(std::string s) {
    for (auto& c : s)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool toBool(const std::string& s) {
    const std::string v = lower(s);
    return v == "1" || v == "true" || v == "yes";
}

std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> out;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, sep))
        if (!item.empty())
            out.push_back(item);
    return out;
}
struct IntList {
    char mode = 'a';
    std::vector<int> v;
};

IntList parseInts(std::string str) {
    IntList l;
    if (!str.empty() && (str[0] == 'b' || str[0] == 'p')) {
        l.mode = str[0];
        str.erase(0, 1);
    }
    for (const auto& t : split(str, ','))
        l.v.push_back(std::stoi(t));
    return l;
}

std::vector<std::pair<int, int>> toSpans(const IntList& l, int limit) {
    const auto& v = l.v;
    const bool pairs = l.mode == 'p' || (l.mode == 'a' && v.size() >= 2 && v.size() % 2 == 0);
    std::vector<std::pair<int, int>> spans;
    if (pairs) {
        for (size_t i = 0; i + 1 < v.size(); i += 2)
            spans.emplace_back(v[i], v[i + 1]);
    } else {
        for (size_t i = 0; i + 1 < v.size(); i++)
            spans.emplace_back(v[i], v[i + 1]);
    }
    std::vector<std::pair<int, int>> ok;
    for (auto [a, b] : spans) {
        a = std::clamp(a, 0, limit);
        b = std::clamp(b, 0, limit);
        if (b > a)
            ok.emplace_back(a, b);
    }
    return ok;
}

std::vector<sf::IntRect> makeCells(const std::vector<std::string>& xLists, const std::string& yList,
                                   sf::Vector2u size) {
    std::vector<sf::IntRect> out;
    if (xLists.empty() || yList.empty())
        return out;
    const auto rows = toSpans(parseInts(yList), static_cast<int>(size.y));
    for (size_t r = 0; r < rows.size(); r++) {
        const auto& xs = xLists[std::min(r, xLists.size() - 1)];
        for (const auto& c : toSpans(parseInts(xs), static_cast<int>(size.x)))
            out.push_back(sf::IntRect({c.first, rows[r].first},
                                      {c.second - c.first, rows[r].second - rows[r].first}));
    }
    return out;
}

void loadSound(std::optional<sf::SoundBuffer>& bf, std::optional<sf::Sound>& sd,
               const std::string& path) {
    bf.emplace();
    if (!bf->loadFromFile(path)) {
        std::cerr << "Wall: cannot load sound " << path << std::endl;
        bf.reset();
        sd.reset();
        return;
    }
    sd.emplace(*bf);
}

const std::set<std::string> KNOWN_KEYS = {
    "char",        "texture",         "text_sp_x",  "text_sp_y",  "closed_rect",
    "hit_texture", "hit_sp_x",        "hit_sp_y",   "hit_sd",     "open_sd",
    "break_sd",    "is_destructible", "is_door",    "hp",         "default",
    "open_time",   "hit_time",        "break_time", "tex_height", "height"};

} // namespace

Wall::Wall(const std::vector<std::string>& content, bool isDebug) {
    std::vector<std::string> tokens;
    for (size_t i = 1; i < content.size(); i++)
        for (const auto& t : split(content[i], ':'))
            tokens.push_back(t);
    for (size_t i = 0; i + 1 < tokens.size(); i++) {
        const std::string key = lower(tokens[i]);
        if (!KNOWN_KEYS.count(key))
            continue;
        try {
            applyOption(key, tokens[i + 1], isDebug);
        } catch (const std::exception&) {
            std::cerr << "Wall: invalid value for '" << key << "': " << tokens[i + 1] << std::endl;
        }
        i++;
    }
    buildCells(isDebug);
    if (isDebug)
        std::cout << "WALL LOADED: '" << _char << "' door=" << _isDoor
                  << " destructible=" << _isDestructible << " hp=" << hp
                  << " textCells=" << _textCells.size() << " hitCells=" << _hitCells.size()
                  << std::endl;
}

void Wall::applyOption(const std::string& k, const std::string& v, bool) {
    if (k == "char")
        _char = v[0];
    else if (k == "texture") {
        if (!_texture.loadFromFile(v))
            std::cerr << "Wall: cannot load texture " << v << std::endl;
    } else if (k == "hit_texture") {
        _hitTxt.emplace();
        if (!_hitTxt->loadFromFile(v)) {
            std::cerr << "Wall: cannot load texture " << v << std::endl;
            _hitTxt.reset();
        }
    } else if (k == "text_sp_x")
        _textSp_x = split(v, '|');
    else if (k == "text_sp_y")
        _textSp_y = v;
    else if (k == "hit_sp_x")
        _hitSp_x = split(v, '|');
    else if (k == "hit_sp_y")
        _hitSp_y = v;
    else if (k == "closed_rect")
        _closedRectRaw = v;
    else if (k == "hit_sd")
        loadSound(_hitBf, _hitSd, v);
    else if (k == "open_sd")
        loadSound(_openBf, _openSd, v);
    else if (k == "break_sd")
        loadSound(_breakBf, _breakSd, v);
    else if (k == "is_destructible")
        _isDestructible = toBool(v);
    else if (k == "is_door")
        _isDoor = toBool(v);
    else if (k == "default")
        _isDefault = toBool(v);
    else if (k == "hp")
        hp = std::stoi(v);
    else if (k == "open_time")
        setOpenDuration(std::stof(v));
    else if (k == "hit_time")
        setHitDuration(std::stof(v));
    else if (k == "break_time")
        setBreakDuration(std::stof(v));
    else if (k == "tex_height")
        setTexWorldHeight(std::stof(v));
    else if (k == "height")
        setHeight(std::stof(v));
}

void Wall::buildCells(bool isDebug) {
    _textCells = makeCells(_textSp_x, _textSp_y, _texture.getSize());
    if (_hitTxt)
        _hitCells = makeCells(_hitSp_x, _hitSp_y, _hitTxt->getSize());
    if (!_closedRectRaw.empty() && !_textSp_x.empty() && !_textSp_y.empty()) {
        const auto X = parseInts(_textSp_x.front()).v;
        const auto Y = parseInts(_textSp_y).v;
        const auto pts = split(_closedRectRaw, ',');
        bool ok = pts.size() == 2;
        int px[2] = {0, 0}, py[2] = {0, 0};
        for (size_t i = 0; ok && i < 2; i++) {
            const auto ij = split(pts[i], '-');
            ok = ij.size() == 2;
            if (!ok)
                break;
            const int xi = std::stoi(ij[0]), yj = std::stoi(ij[1]);
            ok = xi >= 1 && xi <= static_cast<int>(X.size()) && yj >= 1 &&
                 yj <= static_cast<int>(Y.size());
            if (ok) {
                px[i] = X[xi - 1];
                py[i] = Y[yj - 1];
            }
        }
        if (ok) {
            const sf::Vector2u ts = _texture.getSize();
            const int x0 = std::clamp(std::min(px[0], px[1]), 0, static_cast<int>(ts.x));
            const int x1 = std::clamp(std::max(px[0], px[1]), 0, static_cast<int>(ts.x));
            const int y0 = std::clamp(std::min(py[0], py[1]), 0, static_cast<int>(ts.y));
            const int y1 = std::clamp(std::max(py[0], py[1]), 0, static_cast<int>(ts.y));
            if (x1 > x0 && y1 > y0)
                _closedRect = sf::IntRect({x0, y0}, {x1 - x0, y1 - y0});
            else
                ok = false;
        }
        if (!ok)
            std::cerr << "Wall: invalid closed_rect '" << _closedRectRaw
                      << "' (expected i-j,k-l with 1-based indices into text_sp_x / text_sp_y)"
                      << std::endl;
    }
    if (isDebug) {
        std::cout << "  text frames: " << _textCells.size() << ", hit frames: " << _hitCells.size();
        if (_closedRect)
            std::cout << ", closed rect: x=" << _closedRect->position.x
                      << " y=" << _closedRect->position.y << " w=" << _closedRect->size.x
                      << " h=" << _closedRect->size.y;
        std::cout << std::endl;
    }
}

WallFrame Wall::baseFrame() const {
    const sf::Vector2u s = _texture.getSize();
    if (s.x == 0 || s.y == 0)
        return {};
    if (_closedRect)
        return {&_texture, *_closedRect};
    if (!_textCells.empty())
        return {&_texture, _textCells.front()};
    return {&_texture, sf::IntRect({0, 0}, {static_cast<int>(s.x), static_cast<int>(s.y)})};
}

WallFrame Wall::openFrame(float p) const {
    if (_textCells.empty())
        return baseFrame();
    const int n = static_cast<int>(_textCells.size());
    return {&_texture, _textCells[std::clamp(static_cast<int>(p * n), 0, n - 1)]};
}

WallFrame Wall::hitFrame(float p) const {
    if (!hasHitOverlay())
        return {};
    const int n = static_cast<int>(_hitCells.size());
    return {&*_hitTxt, _hitCells[std::clamp(static_cast<int>(p * n), 0, n - 1)]};
}

void Wall::playHit() {
    if (_hitSd)
        _hitSd->play();
}

void Wall::playOpen() {
    if (_openSd)
        _openSd->play();
}

void Wall::playBreak() {
    if (_breakSd)
        _breakSd->play();
    else
        playHit();
}

void Wall::setVolume(float v) {
    if (_hitSd)
        _hitSd->setVolume(v);
    if (_openSd)
        _openSd->setVolume(v);
    if (_breakSd)
        _breakSd->setVolume(v);
}
