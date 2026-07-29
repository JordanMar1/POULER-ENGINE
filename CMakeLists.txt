cmake_minimum_required(VERSION 3.23)

project(poulerEngine LANGUAGES CXX)

add_executable(poulerEngine)

target_sources(poulerEngine PRIVATE
    src/main.cpp
    src/Error/ErrorHandler.cpp
    src/GameData/GameData.cpp
    src/Window/Window.cpp
    src/GameCore/GameCore.cpp
    src/Menu/Menu.cpp
    src/Map/map.cpp
    src/Map/mapContent.cpp
    src/Weapons/Weapon.cpp
    src/Binds/Binds.cpp
    src/Player/Player.cpp
)

target_compile_features(poulerEngine PRIVATE cxx_std_17)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)

target_link_libraries(poulerEngine PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)
