#ifdef POULER_STEAM
#include <steam/steam_api.h>
#endif
#include <iostream>
#include "steam.hpp"

bool Steam::init() {
#ifdef POULER_STEAM
    return SteamAPI_Init();
#else
    std::cout << "Why don't you like gaben ?";
    return true;
#endif
}

void Steam::update() {
#ifdef POULER_STEAM
    SteamAPI_RunCallbacks();
#endif
}

void Steam::shutdown() {
#ifdef POULER_STEAM
    SteamAPI_Shutdown();
#endif
}

void Steam::setStatus([[maybe_unused]] std::string st) {
#ifdef POULER_STEAM
    SteamFriends()->SetRichPresence("status", st.c_str());
    SteamFriends()->SetRichPresence("steam_display", "#StatusWithoutScore");
#endif
}
