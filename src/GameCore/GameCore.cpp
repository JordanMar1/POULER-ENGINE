#include "GameCore.hpp"
#include "PlayVideo/CutscenePlayer.hpp"
#include "steamworks/steam.hpp"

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

    _ctx = std::make_unique<GameContext>(*_window, *_menu, _binds, *_map, _discord, _fps, _weapons);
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

void GameCore::PlayEndCutsc(std::optional<bool> win) {
    if (!win)
        return;
    std::string lvlPres = "Level - " + _map->getMap(_ctx->chosenLevel)._name;
    if (win.value() && _map->getMap(_ctx->chosenLevel)._endCutsc) {
        _discord.updatePresence("Checking Debriefing...", lvlPres.c_str());
        _st.setStatus("Checking Debriefing - " + lvlPres);
        CutscenePlayer::play(_map->getMap(_ctx->chosenLevel)._endCutsc.value(),
                             _window->getWindow(), _menu.get(), _st);
    } else {
        if (_map->getMap(_ctx->chosenLevel)._deathCutsc) {
            _discord.updatePresence("Died on level - ", lvlPres.c_str());
            _st.setStatus("Died on level - " + lvlPres);
            CutscenePlayer::play(_map->getMap(_ctx->chosenLevel)._deathCutsc.value(),
                                 _window->getWindow(), _menu.get(), _st);
        }
    }
}

// MAIN LOOP
void GameCore::run(bool isDebug) {
    _st.init();
    std::optional<bool> win;
    bool arena = false;
    _discord.initDiscord();
    std::string lvlPres = "Level - " + _map->getMap(_ctx->chosenLevel)._name;
    _binds.load();
    _binds.getSettings().load();
    applySettings();
    _binds.getSettings().consumeChanged();
    while (_window->getWindow().isOpen() && _ctx->state != GameState::Exit) {
        switch (_ctx->state) {
        case GameState::Menu:
            _st.setStatus("In menu - Waiting");
            _discord.updatePresence("In Menu", "Waiting...");
            _menuScreen->run(isDebug, _st, arena);
            break;
        case GameState::Options:
            _discord.updatePresence("Changing Settings", "Waiting...");
            _st.setStatus("Changing Settings - Waiting...");
            _optionsScreen->run(isDebug, _st, arena);
            break;
        case GameState::LevelChoice:
            _discord.updatePresence("Choosing Level", "Waiting...");
            _st.setStatus("Choosing Level - Waiting...");
            _levelScreen->run(isDebug, _st, arena);
            arena = _levelScreen->_arenaValue;
            break;
        case GameState::WeaponChoice:
            lvlPres = std::string(arena ? "Arena" : "Level") +
                      " chosen : " + _map->getMap(_ctx->chosenLevel)._name;
            _discord.updatePresence("Choosing Weapons", lvlPres.c_str());
            _st.setStatus("Choosing Weapons - Waiting...\n" + lvlPres);
            _weaponScreen->run(isDebug, _st, arena);
            break;
        case GameState::Playing:
            lvlPres = std::string(arena ? "Arena" : "Level") + " - " +
                      _map->getMap(_ctx->chosenLevel)._name;
            if (_map->getMap(_ctx->chosenLevel)._begCutsc && !arena) {
                _discord.updatePresence("Checking Briefing...", lvlPres.c_str());
                _st.setStatus("Checking Briefing - " + lvlPres);
                CutscenePlayer::play(_map->getMap(_ctx->chosenLevel)._begCutsc.value(),
                                     _window->getWindow(), _menu.get(), _st);
            }
            _st.setStatus("Playing -" + lvlPres);
            win = _gameScreen->play(isDebug, _st, arena);
            if (!arena)
                PlayEndCutsc(win);
            _discord.updatePresence("Playing - ", lvlPres.c_str());
            break;
        case GameState::Credits:
            _st.setStatus("Playing Credits - By JordanMar1");
            _discord.updatePresence("Playing Credits", "By JordanMar1");
            CutscenePlayer::play(_creditsPath, _window->getWindow(), _menu.get(), _st);
            _ctx->state = GameState::Menu;
            break;
        case GameState::Exit:
            _st.shutdown();
            _discord.shutdownDiscord();
            return;
        default:
            break;
        }
    }
}
