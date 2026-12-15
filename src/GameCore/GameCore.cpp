#include "GameCore.hpp"
#include "PlayVideo/CutscenePlayer.hpp"

GameCore::GameCore(const GameData& gamedata, bool isDebug) : _world(_walls) {
    std::vector<std::vector<std::string>> content = gamedata.getGameArray();

    _map = std::make_unique<Map>();
    for (size_t i = 0; i < content.size(); i++) {
        if (content[i][0].compare("program") == 0)
            _window = std::make_unique<Window>(content[i], isDebug, _binds);
        if (content[i][0].compare("menu") == 0)
            _menu = std::make_unique<Menu>(content[i], isDebug);
        if (content[i][0].compare("menu_button") == 0)
            _menu->pushButton(content[i], isDebug);
        if (content[i][0].compare("weapon") == 0)
            _weapons.add(std::make_unique<Weapon>(content[i], isDebug));
        if (content[i][0].compare("credits") == 0 && content[i].size() == 2) {
            if (isDebug)
                std::cout << "CREDITS LOADED ON PATH: " << content[i][1];
            _creditsPath = content[i][1];
        }
        if (content[i][0].compare("map") == 0)
            _map->pushMap(content[i], isDebug);
        if (content[i][0].compare("player") == 0)
            _player.load(content[i], isDebug);
        if (content[i][0].compare("enemy") == 0)
            _enemies.loadType(content[i], isDebug);
        if (content[i][0].compare("interface_item") == 0)
            _hud.load(content, isDebug);
        if (content[i][0].compare("wall") == 0)
            _walls.loadType(content[i], isDebug);
        if (content[i][0].compare("head") == 0)
            std::cout << "head to add" << std::endl;
    }

    _ctx = std::make_unique<GameContext>(*_window, *_menu, _binds, *_map, _discord, _fps,
                                         _weapons);
    _menuScreen = std::make_unique<MenuScreen>(*_ctx);
    _optionsScreen = std::make_unique<OptionsScreen>(*_ctx, [this] { applySettings(); });
    _levelScreen = std::make_unique<LevelChoiceScreen>(*_ctx);
    _weaponScreen = std::make_unique<WeaponChoiceScreen>(*_ctx, _player);
    _gameScreen = std::make_unique<GameplayScreen>(*_ctx, _player, _enemies, _walls, _world,
                                                   _raycaster, _hud);
}

GameCore::~GameCore() {
}

// Sends settings to all classes using it
void GameCore::applySettings() {
    Settings& s = _binds.getSettings();
    _window->getWindow().setFramerateLimit(static_cast<unsigned>(_binds.fps));
    _menu->setMusicVol(s.getMusicVolume());
    const int sfx = s.getSfxVolume();
    _enemies.setVolume(sfx);
    _walls.setVolume(sfx);
    _weapons.setVolume(sfx);
}

// MAIN LOOP
void GameCore::run(bool isDebug) {
    _discord.initDiscord();
    std::string lvlPres = "Level - " + _map->getMap(_ctx->chosenLevel)._name;
    _binds.load();
    _binds.getSettings().load();
    applySettings();
    _binds.getSettings().consumeChanged();
    while (_window->getWindow().isOpen() && _ctx->state != GameState::Exit) {
        switch (_ctx->state) {
        case GameState::Menu:
            _discord.updatePresence("In Menu", "Waiting...");
            _menuScreen->run(isDebug);
            break;
        case GameState::Options:
            _discord.updatePresence("Changing Settings", "Waiting...");
            _optionsScreen->run(isDebug);
            break;
        case GameState::LevelChoice:
            _discord.updatePresence("Choosing Level", "Waiting...");
            _levelScreen->run(isDebug);
            break;
        case GameState::WeaponChoice:
            lvlPres = "Level choosed :" + _map->getMap(_ctx->chosenLevel)._name;
            _discord.updatePresence("Choosing Weapons", lvlPres.c_str());
            _weaponScreen->run(isDebug);
            break;
        case GameState::Playing:
            lvlPres = "Level - " + _map->getMap(_ctx->chosenLevel)._name;
            if (_map->getMap(_ctx->chosenLevel)._begCutsc) {
                _discord.updatePresence("Checking Briefing...", lvlPres.c_str());
                CutscenePlayer::play(_map->getMap(_ctx->chosenLevel)._begCutsc.value(),
                                     _window->getWindow(), _menu.get());
            }
            _discord.updatePresence("Playing...", lvlPres.c_str());
            _gameScreen->run(isDebug);
            break;
        case GameState::Credits:
            _discord.updatePresence("Playing Credits", "By JordanMar1");
            CutscenePlayer::play(_creditsPath, _window->getWindow(), _menu.get());
            _ctx->state = GameState::Menu;
            break;
        case GameState::Exit:
            _discord.shutdownDiscord();
            return;
        default:
            break;
        }
    }
}
