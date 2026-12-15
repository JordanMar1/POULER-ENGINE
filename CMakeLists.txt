cmake_minimum_required(VERSION 3.14)

project(poulerEngine LANGUAGES CXX)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)
find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET
    libavformat libavcodec libswscale libswresample libavutil)
include(FetchContent)

FetchContent_Declare(
    discord_rpc_src
    URL https://github.com/discord/discord-rpc/archive/refs/tags/v3.4.0.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/discord-rpc
    SOURCE_SUBDIR pas_de_cmake
)
FetchContent_Declare(
    rapidjson_src
    URL https://github.com/Tencent/rapidjson/archive/refs/tags/v1.1.0.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/rapidjson
    SOURCE_SUBDIR pas_de_cmake
)

FetchContent_MakeAvailable(discord_rpc_src rapidjson_src)

set(DRPC ${discord_rpc_src_SOURCE_DIR}/src)

set(DISCORD_SRC
    ${DRPC}/discord_rpc.cpp
    ${DRPC}/rpc_connection.cpp
    ${DRPC}/serialization.cpp
)

if(WIN32)
    list(APPEND DISCORD_SRC
        ${DRPC}/connection_win.cpp
        ${DRPC}/discord_register_win.cpp
    )
elseif(APPLE)
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/discord_register_stub.cpp
"#include \"discord_register.h\"
extern \"C\" {
void Discord_Register(const char*, const char*) {}
void Discord_RegisterSteamGame(const char*, const char*) {}
}
")
    list(APPEND DISCORD_SRC
        ${DRPC}/connection_unix.cpp
        ${CMAKE_CURRENT_BINARY_DIR}/discord_register_stub.cpp
    )
else()
    list(APPEND DISCORD_SRC
        ${DRPC}/connection_unix.cpp
        ${DRPC}/discord_register_linux.cpp
    )
endif()

add_library(discord_rpc_lib STATIC ${DISCORD_SRC})

target_include_directories(discord_rpc_lib
    PUBLIC  ${discord_rpc_src_SOURCE_DIR}/include
    PRIVATE ${rapidjson_src_SOURCE_DIR}/include
)
target_compile_features(discord_rpc_lib PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(discord_rpc_lib PRIVATE /w)
else()
    target_compile_options(discord_rpc_lib PRIVATE -include cstdint -fpermissive -w)
endif()

target_link_libraries(discord_rpc_lib PRIVATE Threads::Threads)
if(WIN32)
    target_link_libraries(discord_rpc_lib PRIVATE advapi32 psapi)
endif()

# ==============================================================================
# 3. Exécutable principal (poulerEngine)
# ==============================================================================
add_executable(poulerEngine
    src/main.cpp
    src/Error/ErrorHandler.cpp
    src/GameData/GameData.cpp
    src/Window/Window.cpp
    src/GameCore/GameCore.cpp
    src/GameCore/Game/GameCoreEnemies.cpp
    src/GameCore/Game/GameLoop.cpp
    src/GameCore/Game/GameSettings.cpp
    src/GameCore/Menus/LevelChoice.cpp
    src/GameCore/Menus/MainMenu.cpp
    src/GameCore/Menus/Options.cpp
    src/GameCore/Menus/WeaponChoice.cpp
    src/Menu/Menu.cpp
    src/Map/map.cpp
    src/Map/mapContent.cpp
    src/Weapons/Weapon.cpp
    src/Binds/Binds.cpp
    src/Player/Player.cpp
    src/Discord/Discord.cpp
    src/Enemy/Enemy.cpp
    src/InterfaceItems/InterfaceItems.cpp
    src/Credits/Credits.cpp
    src/GameCore/PlayVideo/PlayVideo.cpp
    src/GameCore/openURL/openURL.cpp
    src/GameCore/FPS/fps.cpp
    src/GameCore/Views/Views.cpp
    src/Settings/Settings.cpp
    src/Wall/Wall.cpp
    src/GameCore/Game/GameCoreWalls.cpp
)

target_compile_features(poulerEngine PRIVATE cxx_std_20)

if(WIN32)
    target_compile_definitions(poulerEngine PRIVATE NOMINMAX)
endif()

target_link_libraries(poulerEngine PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
    discord_rpc_lib
    PkgConfig::FFMPEG
    Threads::Threads
)
