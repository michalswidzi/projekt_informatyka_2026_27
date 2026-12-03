#include "GameSave.h"
#include "Game.h"

Game::Game()
    : m_paletka(120.f, 20.f, sf::Color::Green, { 340.f, 550.f }, 450.f),
    m_pilka(12.f, sf::Color::Red, { 388.f, 250.f }, { 180.f, 230.f })
{
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (800.f - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(sf::Vector2f{ posX, posY },
                sf::Vector2f{ ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y }, L);
        }
    }

    m_poczatkoweBloki = m_bloki;

    const char* fontPaths[] = {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    };
    for (const char* path : fontPaths) {
        if (m_font.openFromFile(path)) {
            m_fontLoaded = true;
            break;
        }
    }
}

void Game::reset() {
    m_pilka.reset({ 388.f, 250.f }, { 180.f, 230.f });
    m_paletka = Paletka(120.f, 20.f, sf::Color::Green, { 340.f, 550.f }, 450.f);

    m_bloki = m_poczatkoweBloki;
    m_gameOver = false;
}

void Game::update(sf::Time dt) {
    if (m_gameOver) return;
    float seconds = dt.asSeconds();
    if (seconds > 0.05f) seconds = 0.05f;

    m_paletka.update(seconds, sf::Vector2u{ 800, 600 });
    const sf::FloatRect poprzedniaPilka = m_pilka.getBounds();
    m_pilka.update(seconds, sf::Vector2u{ 800, 600 });
    m_pilka.kolizjaZPaletka(m_paletka);

    for (auto it = m_bloki.begin(); it != m_bloki.end(); ++it) {
        const sf::FloatRect pilkaBounds = m_pilka.getBounds();
        const sf::FloatRect blokBounds = it->getGlobalBounds();
        if (pilkaBounds.findIntersection(blokBounds)) {
            it->trafienie();
            m_pilka.cofnijRuch(seconds);
            if (poprzedniaPilka.position.x + poprzedniaPilka.size.x <= blokBounds.position.x ||
                poprzedniaPilka.position.x >= blokBounds.position.x + blokBounds.size.x)
                m_pilka.odbijX();
            else
                m_pilka.odbijY();
            if (it->isDestroyed()) m_bloki.erase(it);
            break;
        }
    }

    if (m_pilka.pozaDolnaKrawedzia(sf::Vector2u{ 800, 600 })) {
        m_gameOver = true;
    }
}

void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    for (const auto& blok : m_bloki) blok.draw(target);
    if (!m_gameOver) m_pilka.draw(target);

    if (m_gameOver && m_fontLoaded) {
        sf::Text message(m_font, "GAME OVER", 64);
        message.setFillColor(sf::Color::Red);
        const sf::FloatRect bounds = message.getLocalBounds();
        message.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
                           bounds.position.y + bounds.size.y / 2.f });
        message.setPosition({ 400.f, 270.f });
        target.draw(message);

        sf::Text hint(m_font, "R - nowa gra    ESC - menu", 22);
        hint.setFillColor(sf::Color::White);
        const sf::FloatRect hintBounds = hint.getLocalBounds();
        hint.setOrigin({ hintBounds.position.x + hintBounds.size.x / 2.f,
                        hintBounds.position.y + hintBounds.size.y / 2.f });
        hint.setPosition({ 400.f, 350.f });
        target.draw(hint);
    }
}

void Game::captureState(GameSave& state) const {
    state.capture(m_paletka, m_pilka, m_bloki);
}

void Game::applyState(const GameSave& state) {
    state.apply(m_paletka, m_pilka, m_bloki);
    m_gameOver = false;
}
