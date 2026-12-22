#pragma once

#include "../GameContext.hpp"
#include "../steamworks/steam.hpp"

class IScreen {
  public:
    explicit IScreen(GameContext& ctx) : _ctx(ctx) {
    }
    virtual ~IScreen() = default;
    virtual void run(bool isDebug, Steam& st, bool isArena = false) = 0;

  protected:
    virtual void handleEvents(bool isDebug) = 0;
    sf::RenderWindow& win() {
        return _ctx.window.getWindow();
    }

    GameContext& _ctx;
};
