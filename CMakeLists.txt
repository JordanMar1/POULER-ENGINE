cmake_minimum_required(VERSION 3.14)

project(poulerEngine LANGUAGES CXX)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)
find_package(Threads REQUIRED)

# --- discord-rpc + rapidjson (header-only), compilés/récupérés depuis les sources ---
include(FetchContent)
FetchContent_Declare(
    discord_rpc_src
    GIT_REPOSITORY https://github.com/discord/discord-rpc.git
    GIT_TAG        v3.4.0
    SOURCE_SUBDIR  pas_de_cmake
)
FetchContent_Declare(
    rapidjson_src
    GIT_REPOSITORY https://github.com/Tencent/rapidjson.git
    GIT_TAG        v1.1.0
    SOURCE_SUBDIR  pas_de_cmake
)
FetchContent_MakeAvailable(discord_rpc_src rapidjson_src)

add_library(discord_rpc_lib STATIC
    ${discord_rpc_src_SOURCE_DIR}/src/discord_rpc.cpp
    ${discord_rpc_src_SOURCE_DIR}/src/rpc_connection.cpp
    ${discord_rpc_src_SOURCE_DIR}/src/serialization.cpp
    ${discord_rpc_src_SOURCE_DIR}/src/connection_unix.cpp
    ${discord_rpc_src_SOURCE_DIR}/src/discord_register_linux.cpp
)
target_include_directories(discord_rpc_lib
    PUBLIC  ${discord_rpc_src_SOURCE_DIR}/include
    PRIVATE ${rapidjson_src_SOURCE_DIR}/include
)
target_compile_features(discord_rpc_lib PRIVATE cxx_std_17)
target_compile_options(discord_rpc_lib PRIVATE -include cstdint -w)
target_link_libraries(discord_rpc_lib PRIVATE Threads::Threads)

# --- Jeu ---
add_executable(poulerEngine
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
    src/Discord/Discord.cpp
)

target_compile_features(poulerEngine PRIVATE cxx_std_20)

target_link_libraries(poulerEngine PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
    discord_rpc_lib
    Threads::Threads
)
target_compile_options(discord_rpc_lib PRIVATE -include cstdint -fpermissive -w)
