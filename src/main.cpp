#include "Error/ErrorHandler.hpp"
#include "GameData/GameData.hpp"
#include "Window/Window.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>

int main(int argc, char *argv[])
{
    ErrorHandler errorHandler(argc, argv);
    GameData gameData(errorHandler.getFilepath());
    Window window(gameData, errorHandler.getDebug());
    sf::RenderWindow& win = window.getWindow();
    while (win.isOpen()) {
        while (const std::optional event = win.pollEvent()) {
            win.clear();
            if (event->is<sf::Event::Closed>())
            {
                win.close();
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::F11)) {
                window.toggleFullscreen(errorHandler.getDebug());
            }
        }
        window.getWindow().display();
    }
    return 0;
}
