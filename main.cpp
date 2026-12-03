
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Menu.h"
#include "GameSave.h"
#include <iostream>

enum class GameState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ 800, 600 }), "Arkanoid"
    );

    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;

    GameState currentState = GameState::Menu;

    sf::Clock clock;

    while (window.isOpen())
    {
        
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                currentState = GameState::Exiting;
                window.close();
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                
                if (currentState == GameState::Menu)
                {
                    if (key->scancode == sf::Keyboard::Scancode::Up)
                        menu.przesunG();

                    if (key->scancode == sf::Keyboard::Scancode::Down)
                        menu.przesunD();

                    if (key->scancode == sf::Keyboard::Scancode::Enter)
                    {

                        if (menu.getSelectedItem() == 0)
                        {
                            game.reset();
                            currentState = GameState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1)
                        {
                            GameSave state;

                            if (state.loadFromFile("zapis.txt"))
                            {
                                game.applyState(state);
                                currentState = GameState::Playing;
                            }
                            else
                            {
                                std::cout << "Nie udalo sie wczytac gry!"
                                    << std::endl;
                            }
                        }
                        else if (menu.getSelectedItem() == 2)
                        {
                            currentState = GameState::Scores;
                        }
                        else if (menu.getSelectedItem() == 3)
                        {
                            currentState = GameState::Exiting;
                            window.close();
                        }

                    }
                }

               
                else if (currentState == GameState::Playing)
                {
                    if (key->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = GameState::Menu;
                    }

                    if (key->scancode == sf::Keyboard::Scancode::F5)
                    {
                        GameSave state;
                        game.captureState(state);

                        if (state.saveToFile("zapis.txt"))
                        {
                            std::cout << "Gra zapisana!" << std::endl;
                        }
                    }

                    if (game.isGameOver() &&
                        key->scancode == sf::Keyboard::Scancode::R)
                    {
                        game.reset();
                    }
                }

               
                else if (currentState == GameState::Scores)
                {
                    if (key->scancode == sf::Keyboard::Scancode::Escape ||
                        key->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        currentState = GameState::Menu;
                    }
                }
            }
        }

       
        sf::Time dt = clock.restart();

        
        if (currentState == GameState::Playing)
        {
            game.update(dt);
        }

    
        window.clear(sf::Color::Black);

        if (currentState == GameState::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == GameState::Playing)
        {
            game.render(window);
        }

        window.display();
    }

    return 0;
}
