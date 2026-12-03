
#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameSave {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& p, const Pilka& b,
        const std::vector<Stone>& stones) {
        paddlePosition = p.getPosition();
        ballPosition = b.getPosition();
        ballVelocity = b.getVelocity();

        blocks.clear();

        for (const auto& stone : stones) {
            blocks.push_back({
                stone.getPosition().x,
                stone.getPosition().y,
                stone.getHP()
                });
        }
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);

        if (!file.is_open())
            return false;

        // Zapis paletki
        file << "PADDLE " << paddlePosition.x << " "
            << paddlePosition.y << "\n";

        // Zapis pilki
        file << "BALL " << ballPosition.x << " "
            << ballPosition.y << " "
            << ballVelocity.x << " "
            << ballVelocity.y << "\n";

        // Zapis liczby blokow
        file << "BLOCKS_COUNT " << blocks.size() << "\n";

        // Zapis blokow
        for (const auto& block : blocks) {
            file << block.x << " "
                << block.y << " "
                << block.hp << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        std::string label;
        sf::Vector2f paddle, ball, velocity;
        int blocksCount;

        if (!(file >> label) || label != "PADDLE" ||
            !(file >> paddle.x >> paddle.y)) return false;

        if (!(file >> label) || label != "BALL" ||
            !(file >> ball.x >> ball.y >> velocity.x >> velocity.y))
            return false;

        if (!(file >> label) || label != "BLOCKS_COUNT" ||
            !(file >> blocksCount) ||
            blocksCount < 0 || blocksCount > 42)
            return false;

        std::vector<BlockData> loadedBlocks;

        for (int i = 0; i < blocksCount; ++i) {
            BlockData block;
            
            if (!(file >> block.x >> block.y >> block.hp))
                return false;

            if (block.hp < 1 || block.hp > 3)
                return false;

            loadedBlocks.push_back(block);
        }

        paddlePosition = paddle;
        ballPosition = ball;
        ballVelocity = velocity;
        blocks = loadedBlocks;

        return true;
    }

    void apply(Paletka& p, Pilka& b,
        std::vector<Stone>& stones) const {

        p.setPosition(paddlePosition);
        b.reset(ballPosition, ballVelocity);

        stones.clear();

        const float width = (800.f - (6 - 1) * 2.f) / 6;
        const sf::Vector2f size{ width, 25.f };

        for (const auto& block : blocks) {
            stones.emplace_back(
                sf::Vector2f{ block.x, block.y },
                size,
                block.hp
            );
        }
    }

};
