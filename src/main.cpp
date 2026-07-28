#include "Error/ErrorHandler.hpp"
#include "GameData/GameData.hpp"
#include "GameCore/GameCore.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>

int main(int argc, char *argv[])
{
    ErrorHandler errorHandler(argc, argv);
    GameData gameData(errorHandler.getFilepath());
    GameCore gameCore(gameData, errorHandler.getDebug());
    gameCore.runMenu(errorHandler.getDebug());
    return 0;
}
