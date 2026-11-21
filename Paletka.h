
#pragma once
#include <SFML/Graphics.hpp>

class Paletka {
private:
    sf::RectangleShape shape;
    float speed;

public:
    Paletka(float width, float height, sf::Color color,
        sf::Vector2f startPos, float paddleSpeed)
        : shape({ width, height }), speed(paddleSpeed) {
        shape.setFillColor(color);
        shape.setPosition(startPos);
    }

    void update(float dt, const sf::RenderWindow& window) {
        float direction = 0.f;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
            direction -= 1.f;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
            direction += 1.f;

        shape.move({ direction * speed * dt, 0.f });

        sf::Vector2f pos = shape.getPosition();
        const float maxX =
            static_cast<float>(window.getSize().x) - shape.getSize().x;

        if (pos.x < 0.f) pos.x = 0.f;
        if (pos.x > maxX) pos.x = maxX;

        shape.setPosition(pos);
    }

    void draw(sf::RenderWindow& window) const {
        window.draw(shape);
    }

    sf::FloatRect getBounds() const {
        return shape.getGlobalBounds();
    }
};

