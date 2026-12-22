#pragma once

#include "IScreen.hpp"

class OptionsScreen : public IScreen {
  public:
    OptionsScreen(GameContext& ctx, std::function<void()> onSettingsChanged)
        : IScreen(ctx), _onSettingsChanged(std::move(onSettingsChanged)) {
    }
    void run(bool isDebug, Steam& st, bool isArena) override;

  protected:
    void handleEvents(bool isDebug) override;

  private:
    void drawBinds(float smoothedFps, Steam& st);
    std::function<void()> _onSettingsChanged;
};
