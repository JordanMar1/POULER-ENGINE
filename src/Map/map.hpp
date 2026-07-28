#pragma once

#include "mapContent.hpp"

class Map {
    public:
        Map();
        ~Map();
        void pushMap(std::vector<std::string> content, bool isDebug);
        mapContent& getMap(int id);
    private:
        std::vector<mapContent> mapContents;
};
