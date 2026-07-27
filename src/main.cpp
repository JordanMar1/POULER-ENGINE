#include "Error/ErrorHandler.hpp"
#include "GameData/GameData.hpp"
#include "Window/Window.hpp"
#include <SFML/Window/Event.hpp>

int main(int argc, char *argv[])
{
    ErrorHandler errorHandler(argc, argv);
    GameData gameData(errorHandler.getFilepath());
    Window window(gameData, errorHandler.getDebug());
    while (window.getWindow().isOpen()) {
        while (const std::optional event = window.getWindow().pollEvent()) {
            if (event->is<sf::Event::Closed>())
            {
                window.getWindow().close();
            }
        }
        window.getWindow().display();
    }
    return 0;
}
