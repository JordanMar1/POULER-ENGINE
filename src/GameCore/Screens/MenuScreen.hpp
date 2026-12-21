#pragma once

#include "IScreen.hpp"

class MenuScreen : public IScreen {
  public:
    using IScreen::IScreen;
    void run(bool isDebug, Steam& st, bool isArena) override;

  protected:
    void handleEvents(bool isDebug) override;
};
