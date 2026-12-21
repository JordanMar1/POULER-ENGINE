#pragma once

#include "../Controller/PlayerController.hpp"
#include "IScreen.hpp"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <optional>

class WeaponChoiceScreen : public IScreen {
  public:
    WeaponChoiceScreen(GameContext& ctx, PlayerController& player) : IScreen(ctx), _player(player) {
    }
    void run(bool isDebug, Steam& st, bool isArena) override;

  protected:
    void handleEvents(bool isDebug) override;

  private:
    void drawWeapons(bool isArena);
    void layoutPlayButton();
    void drawPlayButton(bool isArena);

    PlayerController& _player;
    int _cursor = 0;
    sf::RectangleShape _button;
    sf::Font _playFont;
    std::optional<sf::Text> _playText;
    sf::Vector2u _buttonLayoutSize;
};
