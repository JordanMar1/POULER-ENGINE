#include "GameData.hpp"
#include "../Error/Error.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

void GameData::setupGameArray(std::ifstream& file) {
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string file_content = buffer.str();
    if (file_content.empty())
        throw Error::FileContentFailureException();
    std::vector<std::vector<std::string>> gameArr;
    std::stringstream first_split(file_content);
    std::string block;
    while (std::getline(first_split, block, '#')) {
        std::vector<std::string> row;
        std::string current;
        for (char c : block) {
            if (c == ':' || c == '\n') {
                if (!current.empty()) {
                    row.push_back(current);
                    current.clear();
                }
            } else if (c != '\r')
                current += c;
        }
        if (!current.empty())
            row.push_back(current);

        if (!row.empty())
            gameArr.push_back(row);
    }
    _GameArray = gameArr;
}

GameData::GameData(std::string filepath) {
    std::ifstream file(filepath);

    if (!file.is_open()) {
        throw ::Error::FileFailureException();
    }
    setupGameArray(file);
    file.close();
}

GameData::~GameData() {
    _GameArray.clear();
}

const std::vector<std::vector<std::string>> GameData::getGameArray() const {
    return (const std::vector<std::vector<std::string>>)_GameArray;
}
