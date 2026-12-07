#include "GameCore.hpp"

GameCore::GameCore(const GameData& gamedata, bool isDebug) {
    std::vector<std::vector<std::string>> content = gamedata.getGameArray();

    _onTeleporter = false;
    _map = std::make_unique<Map>();
    for (int i = 0; i < content.size(); i++) {
        if (content[i][0].compare("program") == 0)
            _window = std::make_unique<Window>(content[i], isDebug, _binds);
        if (content[i][0].compare("menu") == 0)
            _menu = std::make_unique<Menu>(content[i], isDebug);
        if (content[i][0].compare("menu_button") == 0)
            _menu->pushButton(content[i], isDebug);
        if (content[i][0].compare("weapon") == 0) {
            Weapon wp(content[i], isDebug);
            _weapons.push_back(std::make_unique<Weapon>(content[i], isDebug));
        }
        if (content[i][0].compare("credits") == 0 && content[i].size() == 2) {
            if (isDebug)
                std::cout << "CREDITS LOADED ON PATH: " << content[i][1];
            _creditsPath = content[i][1];
        }
        if (content[i][0].compare("map") == 0)
            _map->pushMap(content[i], isDebug);
        if (content[i][0].compare("player") == 0)
            _player = std::make_unique<Player>(content[i], isDebug);
        if (content[i][0].compare("enemy") == 0)
            loadEnemyType(content[i], isDebug);
        if (content[i][0].compare("interface_item") == 0)
            _hud.load(content, isDebug);
        if (content[i][0].compare("wall") == 0)
            loadWallType(content[i], isDebug);
        if (content[i][0].compare("head") == 0)
            std::cout << "head to add" << std::endl;
    }
}

GameCore::~GameCore() {
}

// MAIN LOOP
void GameCore::run(bool isDebug) {
    _discord.initDiscord();
    std::string lvlPres = "Level - " + _map->getMap(_choosedLevel)._name;
    _binds.load();
    _binds.getSettings().load();
    applySettings();
    _binds.getSettings().consumeChanged();
    while (_window->getWindow().isOpen() && _state != GameState::Exit) {
        switch (_state) {
        case GameState::Menu:
            _discord.updatePresence("In Menu", "Waiting...");
            runMenu(isDebug);
            break;
        case GameState::Options:
            _discord.updatePresence("Changing Settings", "Waiting...");
            runOptions(isDebug);
            break;
        case GameState::LevelChoice:
            _discord.updatePresence("Choosing Level", "Waiting...");
            runLevelChoice(isDebug);
            break;
        case GameState::WeaponChoice:
            lvlPres = "Level choosed :" + _map->getMap(_choosedLevel)._name;
            _discord.updatePresence("Choosing Weapons", lvlPres.c_str());
            runWeaponChoice(isDebug);
            break;
        case GameState::Playing:
            lvlPres = "Level - " + _map->getMap(_choosedLevel)._name;
            if (_map->getMap(_choosedLevel)._begCutsc) {
                _discord.updatePresence("Checking Briefing...", lvlPres.c_str());
                playVideo(_map->getMap(_choosedLevel)._begCutsc.value());
            }
            _discord.updatePresence("Playing...", lvlPres.c_str());
            runGame(isDebug);
            break;
        case GameState::Credits:
            _discord.updatePresence("Playing Credits", "By JordanMar1");
            playVideo(_creditsPath);
            _state = GameState::Menu;
            break;
        case GameState::Exit:
            _discord.shutdownDiscord();
            return;
        default:
            break;
        }
    }
}
