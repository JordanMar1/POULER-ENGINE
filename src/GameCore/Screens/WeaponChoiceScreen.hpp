#pragma once

#include "../Controller/PlayerController.hpp"
#include "IScreen.hpp"

class WeaponChoiceScreen : public IScreen {
  public:
    WeaponChoiceScreen(GameContext& ctx, PlayerController& player) : IScreen(ctx), _player(player) {
    }
    void run(bool isDebug, Steam st) override;

  protected:
    void handleEvents(bool isDebug) override;

  private:
    void drawWeapons();
    void drawPlayButton();

    PlayerController& _player;
    int _cursor = 0;
};
