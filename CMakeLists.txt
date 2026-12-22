cmake_minimum_required(VERSION 3.14)

project(poulerEngine LANGUAGES CXX)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)
find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET
    libavformat libavcodec libswscale libswresample libavutil)

# ==============================================================================
# 1. Dépendances (récupérées avec git)
# ==============================================================================
include(FetchContent)

FetchContent_Declare(
    discord_rpc_src
    GIT_REPOSITORY https://github.com/discord/discord-rpc.git
    GIT_TAG        v3.4.0
    GIT_SHALLOW    TRUE
    SOURCE_SUBDIR  pas_de_cmake
)
FetchContent_Declare(
    rapidjson_src
    GIT_REPOSITORY https://github.com/Tencent/rapidjson.git
    GIT_TAG        v1.1.0
    GIT_SHALLOW    TRUE
    SOURCE_SUBDIR  pas_de_cmake
)
FetchContent_MakeAvailable(discord_rpc_src rapidjson_src)

# ==============================================================================
# 2. Discord RPC
# ==============================================================================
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
    PRIVATE ${rapidjson_src_SOURCE_DIR}/include ${DRPC}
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
    src/Settings/Settings.cpp
    src/Wall/Wall.cpp
    src/GameCore/GameCore.cpp
    src/GameCore/steamworks/steam.cpp
    src/GameCore/FPS/FpsCounter.cpp
    src/GameCore/Views/ViewManager.cpp
    src/GameCore/PlayVideo/CutscenePlayer.cpp
    src/GameCore/openURL/openURL.cpp
    src/GameCore/Hud/HudBuilder.cpp
    src/GameCore/Inventory/WeaponInventory.cpp
    src/GameCore/Walls/WallManager.cpp
    src/GameCore/World/LevelWorld.cpp
    src/GameCore/Enemies/EnemyManager.cpp
    src/GameCore/ArenaDirector/ArenaDirector.cpp
    src/GameCore/Controller/PlayerController.cpp
    src/GameCore/Render/Raycaster.cpp
    src/GameCore/Screens/MenuScreen.cpp
    src/GameCore/Screens/OptionsScreen.cpp
    src/GameCore/Screens/LevelChoiceScreen.cpp
    src/GameCore/Screens/WeaponChoiceScreen.cpp
    src/GameCore/Screens/GameplayScreen.cpp
    src/Head/Head.cpp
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

# ==============================================================================
# 4. Steamworks (activé seulement si le SDK est présent)
# ==============================================================================
set(STEAM_SDK ${CMAKE_CURRENT_SOURCE_DIR}/src/steam/sdk)

if(EXISTS ${STEAM_SDK}/public/steam/steam_api.h)
    add_library(steam_api SHARED IMPORTED)
    set_target_properties(steam_api PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES ${STEAM_SDK}/public)

    if(WIN32)
        set_target_properties(steam_api PROPERTIES
            IMPORTED_IMPLIB   ${STEAM_SDK}/redistributable_bin/win64/steam_api64.lib
            IMPORTED_LOCATION ${STEAM_SDK}/redistributable_bin/win64/steam_api64.dll)
    elseif(APPLE)
        set_target_properties(steam_api PROPERTIES
            IMPORTED_LOCATION ${STEAM_SDK}/redistributable_bin/osx/libsteam_api.dylib)
    else()
        set_target_properties(steam_api PROPERTIES
            IMPORTED_LOCATION ${STEAM_SDK}/redistributable_bin/linux64/libsteam_api.so)
        set_target_properties(poulerEngine PROPERTIES BUILD_RPATH "$ORIGIN")
    endif()

    target_link_libraries(poulerEngine PRIVATE steam_api)
    target_compile_definitions(poulerEngine PRIVATE POULER_STEAM)

    add_custom_command(TARGET poulerEngine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:steam_api> $<TARGET_FILE_DIR:poulerEngine>)
    message(STATUS "Steamworks : activé")
else()
    message(STATUS "Steamworks : SDK absent de ${STEAM_SDK}, compilation sans Steam")
endif()
