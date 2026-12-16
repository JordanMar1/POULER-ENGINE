#pragma once

#include "Common.hpp"
#include "FPS/FpsCounter.hpp"
#include "Inventory/WeaponInventory.hpp"

enum class GameState { Menu, Options, LevelChoice, WeaponChoice, Playing, Credits, Exit };

struct GameContext {
    GameContext(Window& w, Menu& m, Binds& b, Map& mp, Discord& d, FpsCounter& f,
                WeaponInventory& wi)
        : window(w), menu(m), binds(b), map(mp), discord(d), fps(f), weapons(wi) {
    }

    Window& window;
    Menu& menu;
    Binds& binds;
    Map& map;
    Discord& discord;
    FpsCounter& fps;
    WeaponInventory& weapons;
    GameState state = GameState::Menu;
    int chosenLevel = 0; // ex _choosedLevel
};
