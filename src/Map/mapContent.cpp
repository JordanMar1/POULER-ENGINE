#include "mapContent.hpp"
#include "../Error/Error.hpp"
#include <iostream>
#include <string>
#include <vector>

sf::Image mapContent::makeSeamless(const sf::Image& src, float blendFrac) {
    const sf::Vector2u size = src.getSize();
    const unsigned blend = std::max(1u, static_cast<unsigned>(size.x * blendFrac));
    if (blend * 2 >= size.x)
        return src;
    const unsigned newW = size.x - blend;
    sf::Image out(sf::Vector2u(newW, size.y), sf::Color::Black);
    for (unsigned y = 0; y < size.y; y++) {
        for (unsigned x = 0; x < newW; x++) {
            sf::Color c = src.getPixel({x, y});
            if (x < blend) {
                float t = static_cast<float>(x) / blend;
                sf::Color tail = src.getPixel({newW + x, y});
                c.r = static_cast<std::uint8_t>(tail.r + (c.r - tail.r) * t);
                c.g = static_cast<std::uint8_t>(tail.g + (c.g - tail.g) * t);
                c.b = static_cast<std::uint8_t>(tail.b + (c.b - tail.b) * t);
                c.a = 255;
            }
            out.setPixel({x, y}, c);
        }
    }
    return out;
}

mapContent::mapContent(const std::vector<std::string> content, bool isDebug) {
    std::string msName;
    const size_t n = content.size();
    for (size_t i = 1; i < n; i++) {
        if (content[i] == "begCutsc" && i + 1 < n)
            _begCutsc = content[i + 1];
        if (content[i] == "endCutsc" && i + 1 < n)
            _endCutsc = content[i + 1];
        if (content[i] == "deaCutsc" && i + 1 < n)
            _deathCutsc = content[i + 1];
        if (content[i] == "name" && i + 1 < n)
            _name = content[i + 1];
        if (content[i] == "music" && i + 1 < n) {
            msName = content[i + 1];
            if (!_music.get()->openFromFile(msName))
                throw Error::FileFailureException();
        }
        if (content[i] == "stair_size" && i + 1 < n)
            _stairSize = std::stof(content[i + 1]);
        if (content[i] == "MAX_SU" && i + 1 < n)
            _maxStepUp = std::stoi(content[i + 1]);
        if (content[i] == "content") {
            while (i + 1 < n && content[i + 1] != "end") {
                _mapArray.push_back(content[i + 1]);
                i++;
            }
        }
        if (content[i] == "heatmap") {
            while (i + 1 < n && content[i + 1] != "end") {
                std::vector<int> line;
                for (char ch : content[i + 1])
                    line.push_back(std::max(0, ch - '0'));
                _Heatmap.push_back(line);
                i++;
            }
        }
        if (content[i] == "type") {
            if (content[i + 1] == "arena")
                _arena = true;
            if (content[i + 1] == "default")
                _arena = false;
        }
        if ((content[i] == "skybox" || content[i] == "floor") && i + 3 < n &&
            content[i + 1] == "l") {
            TexEntry e;
            const std::string& r = content[i + 2];
            size_t dash = r.find('-');
            e.from = std::stoi(r.substr(0, dash));
            e.to = (dash == std::string::npos) ? e.from : std::stoi(r.substr(dash + 1));
            e.path = content[i + 3];
            e.isDefault = (i + 4 < n && content[i + 4] == "d");
            e.img = std::make_shared<sf::Image>();
            e.tex = std::make_shared<sf::Texture>();
            if (!e.img->loadFromFile(e.path) || !e.tex->loadFromImage(*e.img))
                throw Error::FileFailureException();
            if (content[i] == "skybox") {
                *e.img = makeSeamless(*e.img);
                _skyboxes.push_back(std::move(e));
            } else
                _floors.push_back(std::move(e));
        }
    }
    if (isDebug) {
        std::cout << "MAP : " << _name << std::endl;
        std::cout << "Music : " << msName << std::endl;
        std::cout << "Content : " << std::endl;
        for (const auto& l : _mapArray)
            std::cout << l << std::endl;
        std::cout << "Heatmap : " << std::endl;
        for (const auto& row : _Heatmap) {
            for (int v : row)
                std::cout << v;
            std::cout << std::endl;
        }
    }
}

void mapContent::playMusic() {
    if (_music) {
        _music->setLooping(true);
        _music->play();
        return;
    }
}

void mapContent::stopMusic() {
    if (_music) {
        _music->setLooping(false);
        _music->stop();
        return;
    }
}

const TexEntry* mapContent::findTex(const std::vector<TexEntry>& v, int row) {
    const TexEntry* def = nullptr;
    for (const auto& e : v) {
        if (row >= e.from && row <= e.to)
            return &e;
        if (e.isDefault && !def)
            def = &e;
    }
    return def;
}

void mapContent::setMusicVol(int vol) {
    if (_music) {
        _music->setVolume(vol);
    }
}
