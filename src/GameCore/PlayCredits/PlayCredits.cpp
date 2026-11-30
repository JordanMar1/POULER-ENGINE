#include "../../Credits/Credits.hpp"
#include "../GameCore.hpp"
#include <SFML/Window/Keyboard.hpp>

void GameCore::playCredits() {
    auto& win = _window->getWindow();

    try {
        VideoPlayer video(_creditsPath);

        sf::Sprite sprite(video.texture());
        const sf::Vector2f winSize(win.getSize());
        const sf::Vector2f vidSize(video.size());
        sprite.setScale({winSize.x / vidSize.x, winSize.y / vidSize.y});

        if (_menu)
            _menu->stopMusic(); // sinon la musique du menu se mélange à l'audio

        video.start();

        bool running = true;
        while (running && win.isOpen()) {
            while (const std::optional event = win.pollEvent()) {
                if (event->is<sf::Event::Closed>())
                    win.close();
                else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Escape)
                        running = false;
                }
            }

            video.update();
            if (video.finished())
                running = false;

            win.clear();
            win.draw(sprite);
            win.display();
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }
}
