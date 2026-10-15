#include "mapContent.hpp"
#include "../Error/Error.hpp"
#include <iostream>
#include <string>
#include <vector>

mapContent::mapContent(std::vector<std::string> content, bool isDebug) {
    std::string msName;
    for (int i = 1; i < content.size(); i++) {
        if (content[i].compare("name") == 0 && i + 1 < content.size())
            _name = content[i + 1];
        if (content[i].compare("music") == 0 && i + 1 < content.size()) {
            msName = content[i + 1];
            if (!_music.get()->openFromFile(msName)) {
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("stair_size") == 0 && i + 1 < content.size())
            _stairSize = std::stof(content[i + 1]);
        if (content[i].compare("MAX_SU") == 0 && i + 1 < content.size())
            _maxStepUp = std::stoi(content[i + 1]);
        if (content[i].compare("content") == 0) {
            while (content[i + 1] != "end" && i + 1 < content.size()) {
                _mapArray.push_back(content[i + 1]);
                i++;
            }
        }
        if (content[i].compare("heatmap") == 0) {
            while (content[i + 1] != "end" && i + 1 < content.size()) {
                std::vector<int> line;
                for (int j = 0; j < content[i + 1].size(); j++) {
                    if (content[i + 1][j] - 48 > 0)
                        line.push_back(content[i + 1][j] - 48);
                    else {
                        line.push_back(0);
                    }
                }
                _Heatmap.push_back(line);
                i++;
            }
        }
    }
    if (isDebug) {
        std::cout << "MAP : " << _name << std::endl;
        std::cout << "Music : " << msName << std::endl;
        std::cout << "Content : " << std::endl;
        for (int i = 0; i < _mapArray.size(); i++) {
            std::cout << _mapArray[i] << std::endl;
        }
        std::cout << "Heatmap : " << std::endl;
        for (int i = 0; i < _Heatmap.size(); i++) {
            for (int j = 0; j < _Heatmap[i].size(); j++)
                std::cout << _Heatmap[i][j];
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
