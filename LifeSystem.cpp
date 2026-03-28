#include "LifeSystem.hpp"

#include <iostream>

LifeSystem::LifeSystem(int maxLives, int tileSize)
    : maxLives(maxLives), currentLives(maxLives), tileSize(tileSize)
{
    if (!redHeartTexture.loadFromFile("assets/red_heart.png"))
        std::cerr << "Nie uda³o siê za³adowaæ red_heart.png\n";
    if (!blackHeartTexture.loadFromFile("assets/black_heart.png"))
        std::cerr << "Nie uda³o siê za³adowaæ black_heart.png\n";

    for (int i = 0; i < maxLives; ++i) {
        sf::Sprite sprite;
        sprite.setTexture(redHeartTexture);
        sprite.setScale(tileSize / (float)redHeartTexture.getSize().x,
            tileSize / (float)redHeartTexture.getSize().y);
        sprite.setPosition(800 - (i + 1) * (tileSize + 5), 10);  // prawy górny róg
        heartSprites.push_back(sprite);
    }
}

void LifeSystem::loseLife() {
    if (currentLives > 0) {
        --currentLives;
        heartSprites[currentLives].setTexture(blackHeartTexture);
    }
}

void LifeSystem::reset() {
    currentLives = maxLives;
    for (int i = 0; i < maxLives; ++i)
        heartSprites[i].setTexture(redHeartTexture);
}

int LifeSystem::getLives() const {
    return currentLives;
}

void LifeSystem::render(sf::RenderWindow& window) {
    for (const auto& heart : heartSprites)
        window.draw(heart);
}