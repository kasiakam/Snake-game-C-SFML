#pragma once
#include <SFML/Graphics.hpp>
#include <deque>
#include <string>

class Snake {
public:
    enum class Direction { Up, Down, Left, Right };

    Snake(int tileSize);
    void move();
    void render(sf::RenderWindow& window);
    void handleInput(sf::Keyboard::Key key);
    void grow(int amount);       // dodaje segmenty
    void shrink();               // usuwa ostatni segment
    sf::Vector2i getHeadPosition() const;
    bool isCollidingWithSelf() const;
    bool isCollidingWithWall(int width, int height) const;
    int getLength() const;

    void setSkin(const std::string& headPath, const std::string& bodyPath);
    void reset();
    void clearSkin();

private:
    std::deque<sf::Vector2i> body;
    Direction direction = Direction::Right;
    bool growNext = false;
    int tileSize;

    // Tekstury i sprite'y
    sf::Texture headTexture;
    sf::Texture bodyTexture;
    sf::Sprite headSprite;
    sf::Sprite bodySprite;
};