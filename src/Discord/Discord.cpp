#include "Discord.hpp"
#include <cstring>
#include <ctime>

void Discord::initDiscord() {
    memset(&handlers, 0, sizeof(handlers));
    Discord_Initialize(APP_ID, &handlers, 1, nullptr);
}

void Discord::updatePresence(const char* details, const char* state) {
    memset(&p, 0, sizeof(p));
    p.details = details;
    p.state = state;
    p.startTimestamp = std::time(nullptr);
    p.largeImageKey = "logo";
    p.largeImageText = "Mon super jeu";
    p.smallImageKey = "icone_petite";
    Discord_UpdatePresence(&p);
}

void Discord::shutdownDiscord() {
    Discord_ClearPresence();
    Discord_Shutdown();
}
