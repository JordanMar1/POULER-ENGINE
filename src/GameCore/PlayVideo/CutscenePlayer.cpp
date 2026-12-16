#include "CutscenePlayer.hpp"
#include "../../Credits/Credits.hpp"
#include "../Common.hpp"
#include "../Views/ViewManager.hpp"
#include <SFML/Window/Keyboard.hpp>

void CutscenePlayer::play(const std::string& path, sf::RenderWindow& win, Menu* menu, Steam st) {
    ViewManager::applyPixelView(win);
    try {
        VideoPlayer video(path);
        sf::Sprite sprite(video.texture());
        const sf::Vector2f winSize(win.getSize());
        const sf::Vector2f vidSize(video.size());
        sprite.setScale({winSize.x / vidSize.x, winSize.y / vidSize.y});
        if (menu)
            menu->stopMusic();
        video.start();
        bool running = true;
        while (running && win.isOpen()) {
            while (const std::optional event = win.pollEvent()) {
                if (event->is<sf::Event::Closed>())
                    win.close();
                else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Escape)
                        running = false;
                } else if (event->is<sf::Event::Resized>())
                    ViewManager::applyPixelView(win);
            }
            video.update();
            if (video.finished())
                running = false;
            win.clear();
            win.draw(sprite);
            st.update();
            win.display();
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }
}
