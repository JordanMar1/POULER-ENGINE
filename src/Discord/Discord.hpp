#pragma once
#include <discord_rpc.h>

static const char* APP_ID = "1560414737819238484";

class Discord {
  public:
    void initDiscord();
    void updatePresence(const char* details, const char* state);
    void shutdownDiscord();

  private:
    DiscordEventHandlers handlers;
    DiscordRichPresence p;
};
