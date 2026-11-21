#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"

// Pilka odbija sie od scian i paletki.
class Pilka {
private:
    sf::CircleShape shape;
    sf::Vector2f velocity;

public:
    Pilka(float radius, sf::Color color,
        sf::Vector2f startPos, sf::Vector2f startVel)
        : shape(radius), velocity(startVel) {
        shape.setFillColor(color);
        shape.setPosition(startPos);
    }

    void update(float dt, const sf::RenderWindow& window) {
        shape.move(velocity * dt);
        sf::Vector2f pos = shape.getPosition();
        const float diameter = 2.f * shape.getRadius();
        const float W = static_cast<float>(window.getSize().x);

        if (pos.x < 0.f) {
            pos.x = 0.f;
            odbijX();
        }
        else if (pos.x + diameter > W) {
            pos.x = W - diameter;
            odbijX();
        }
        if (pos.y < 0.f) {
            pos.y = 0.f;
            odbijY();
        }
        shape.setPosition(pos);
    }

    void kolizjaZPaletka(const Paletka& paletka) {
        // Odbicie tylko przy spadaniu, aby nie odbijac ponownie
        // podczas pozostawania pilki wewnatrz obszaru paletki.
        if (velocity.y <= 0.f) return;

        const sf::FloatRect ball = shape.getGlobalBounds();
        const sf::FloatRect paddle = paletka.getBounds();
        const bool collision =
            ball.position.x < paddle.position.x + paddle.size.x &&
            ball.position.x + ball.size.x > paddle.position.x &&
            ball.position.y < paddle.position.y + paddle.size.y &&
            ball.position.y + ball.size.y > paddle.position.y;

        if (collision) {
            // Umiesc pilke nad paletka, zeby uniknac wielokrotnej kolizji.
            sf::Vector2f pos = shape.getPosition();
            pos.y = paddle.position.y - 2.f * shape.getRadius();
            shape.setPosition(pos);
            odbijY();

            // Kierunek odbicia zalezy od miejsca trafienia w paletke.
            const float paddleCenter = paddle.position.x + paddle.size.x / 2.f;
            const float ballCenter = pos.x + shape.getRadius();
            velocity.x = (ballCenter - paddleCenter) * 5.f;
        }
    }

    bool pozaDolnaKrawedzia(const sf::RenderWindow& window) const {
        return shape.getPosition().y > static_cast<float>(window.getSize().y);
    }

    void reset(sf::Vector2f pos, sf::Vector2f vel) {
        shape.setPosition(pos);
        velocity = vel;
    }

    void odbijX() { velocity.x = -velocity.x; }
    void odbijY() { velocity.y = -velocity.y; }
    void draw(sf::RenderWindow& window) const { window.draw(shape); }
};

