#pragma once

#include "IScreen.hpp"

class LevelChoiceScreen : public IScreen {
  public:
    using IScreen::IScreen;
    void run(bool isDebug, Steam& st, bool isArena) override;
    bool _arenaValue = false;

  protected:
    void handleEvents(bool isDebug) override;
};
