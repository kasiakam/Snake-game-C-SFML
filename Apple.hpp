#pragma once
#include <SFML/Graphics.hpp>

class Snake; 

class Apple {
public:
    virtual ~Apple() = default;
    virtual void spawn() = 0;
    virtual void render(sf::RenderWindow& window) = 0;
    virtual void applyEffect(Snake& snake) = 0;
    virtual sf::Vector2i getPosition() const = 0;
};