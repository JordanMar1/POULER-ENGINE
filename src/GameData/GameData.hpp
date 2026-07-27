#pragma once
#include <vector>
#include <string>

class GameData {
    public:
        GameData(std::string filepath);
        ~GameData();
        std::vector<std::vector<std::string>> getGameArray() const;
    private:
        std::vector<std::vector<std::string>> _GameArray;
        void setupGameArray(std::ifstream &file);
};
