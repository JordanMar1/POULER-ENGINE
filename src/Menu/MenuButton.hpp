#pragma once

#include <tuple>
#include <utility>
#include <string>
class MenuButton {
    public:
        std::pair<int, int> _pos;
        std::pair<int, int> _size;
        std::tuple<int, int, int> _color;
        std::tuple<int, int, int> _textColor;
        std::string _text;
        int _textSize;
        int id;
        double scale;
};
