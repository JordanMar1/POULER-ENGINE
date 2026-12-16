#pragma once

#include "IScreen.hpp"

class LevelChoiceScreen : public IScreen {
  public:
    using IScreen::IScreen;
    void run(bool isDebug) override;

  protected:
    void handleEvents(bool isDebug) override;
};
