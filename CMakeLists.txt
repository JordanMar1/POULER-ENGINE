cmake_minimum_required(VERSION 3.23)

project(poulerEngine)
add_executable(poulerEngine)

target_sources(poulerEngine
    PRIVATE
    src/main.cpp
    src/Error/ErrorHandler.cpp
    src/GameData/GameData.cpp
)
