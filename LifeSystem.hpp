#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class LifeSystem {
public:
    LifeSystem(int maxLives, int tileSize);
    void loseLife();
    void reset();
    void render(sf::RenderWindow& window);
    int getLives() const;

private:
    int maxLives;
    int currentLives;
    int tileSize;

    sf::Texture redHeartTexture;
    sf::Texture blackHeartTexture;
    std::vector<sf::Sprite> heartSprites;
};