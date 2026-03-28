#pragma once
#include <SFML/Graphics.hpp>
#include<iostream>

class Obstacle {
public:
    Obstacle(const sf::Vector2i& gridPosition, int tileSize, const sf::Texture& texture);
    void render(sf::RenderWindow& window);
    sf::Vector2i getPosition() const;
    sf::FloatRect getBounds() const;
    
private:
    sf::Vector2i gridPos;
    sf::Sprite sprite;
};