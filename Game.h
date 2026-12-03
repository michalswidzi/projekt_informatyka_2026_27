
#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class GameSave;
class Game {
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    std::vector<Stone> m_poczatkoweBloki;

    sf::Font m_font;
    bool m_fontLoaded = false;
    bool m_gameOver = false;

public:
    Game();
    void captureState(GameSave& state) const;
    void applyState(const GameSave& state);
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    void reset();
    bool isGameOver() const { return m_gameOver; }
};
