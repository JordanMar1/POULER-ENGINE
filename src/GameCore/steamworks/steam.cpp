#ifdef POULER_STEAM
#include <steam/steam_api.h>
#endif
#include <iostream>
#include "steam.hpp"

bool Steam::init() {
#ifdef POULER_STEAM
    if (SteamAPI_InitEx(nullptr) != k_ESteamAPIInitResult_OK) {
        std::cout << "Why don't you like gaben ?" << std::endl;
        _isPb = true;
        return true;
    }
    _isPb = false;
    return true;
#else
    std::cout << "Why don't you like gaben ?" << std::endl;
    _isPb = true;
    return true;
#endif
}

void Steam::update() {
    if (_isPb)
        return;
#ifdef POULER_STEAM
    SteamAPI_RunCallbacks();
#endif
}

void Steam::shutdown() {
    if (_isPb)
        return;
#ifdef POULER_STEAM
    SteamAPI_Shutdown();
#endif
}

void Steam::setStatus([[maybe_unused]] const std::string& st) {
    if (_isPb)
        return;
#ifdef POULER_STEAM
    SteamFriends()->SetRichPresence("status", st.c_str());
    SteamFriends()->SetRichPresence("steam_display", "#StatusWithoutScore");
#endif
}
