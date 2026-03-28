#pragma once
#include "Apple.hpp"
#include "Snake.hpp"

class GreenApple : public Apple {
public:
    GreenApple(int tileSize, int width, int height);
    void spawn() override;
    void render(sf::RenderWindow& window) override;
    void applyEffect(Snake& snake) override;
    sf::Vector2i getPosition() const override;

private:
    sf::Vector2i position;
    int tileSize;
    int width, height;
    sf::Texture texture;
    sf::Sprite sprite;
};

