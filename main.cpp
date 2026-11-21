#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include "Pilka.h"
#include "Paletka.h"

int main() {
    constexpr unsigned int WIDTH = 800;
    constexpr unsigned int HEIGHT = 600;
    const sf::Vector2f startPos{ 388.f, 250.f };
    const sf::Vector2f startVel{ 180.f, 230.f };

    sf::RenderWindow window(sf::VideoMode({ WIDTH, HEIGHT }), "Pilka i paletka - SFML 3");
    window.setFramerateLimit(60);

    Paletka paletka(120.f, 20.f, sf::Color::Green, { 340.f, 550.f }, 450.f);
    Pilka pilka(12.f, sf::Color::Red, startPos, startVel);
    bool gameOver = false;

    // Czcionka systemowa - nie trzeba dodawac czwartego pliku do projektu.
    sf::Font font;
    bool fontLoaded = false;
    const char* fontPaths[] = {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    };
    for (const char* path : fontPaths) {
        if (font.openFromFile(path)) {
            fontLoaded = true;
            break;
        }
    }

    sf::Clock clock;
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape)
                    window.close();

                // R - nowa gra po przegranej.
                if (gameOver && key->code == sf::Keyboard::Key::R) {
                    pilka.reset(startPos, startVel);
                    gameOver = false;
                    window.setTitle("Pilka i paletka - SFML 3");
                    clock.restart();
                }
            }
        }

        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;

        if (!gameOver) {
            paletka.update(dt, window);
            pilka.update(dt, window);
            pilka.kolizjaZPaletka(paletka);

            if (pilka.pozaDolnaKrawedzia(window)) {
                gameOver = true;
                window.setTitle("GAME OVER - R: nowa gra, Esc: wyjscie");
            }
        }

        window.clear(sf::Color::Black);
        paletka.draw(window);
        if (!gameOver)
            pilka.draw(window);

        if (gameOver && fontLoaded) {
            sf::Text message(font, "GAME OVER", 64);
            message.setFillColor(sf::Color::Red);
            const sf::FloatRect bounds = message.getLocalBounds();
            message.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
                               bounds.position.y + bounds.size.y / 2.f });
            message.setPosition({ WIDTH / 2.f, HEIGHT / 2.f - 30.f });
            window.draw(message);

            sf::Text hint(font, "R - nowa gra    ESC - wyjscie", 22);
            hint.setFillColor(sf::Color::White);
            const sf::FloatRect hintBounds = hint.getLocalBounds();
            hint.setOrigin({ hintBounds.position.x + hintBounds.size.x / 2.f,
                            hintBounds.position.y + hintBounds.size.y / 2.f });
            hint.setPosition({ WIDTH / 2.f, HEIGHT / 2.f + 50.f });
            window.draw(hint);
        }
        window.display();
    }
    return 0;
}
