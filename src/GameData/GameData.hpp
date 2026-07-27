#pragma once
#include <vector>
#include <string>

class GameData {
    public:
        GameData(std::string filepath);
        ~GameData();
    private:
        std::vector<std::vector<std::string>> GameArray;
        void setupGameArray(std::ifstream &file);
};
