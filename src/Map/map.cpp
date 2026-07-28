#include "map.hpp"
#include "mapContent.hpp"

Map::Map() {
}

Map::~Map() {
}

void Map::pushMap(std::vector<std::string> content, bool isDebug) {
    mapContents.emplace_back(content, isDebug);
}

mapContent& Map::getMap(int id) {
    return mapContents[id];
}
