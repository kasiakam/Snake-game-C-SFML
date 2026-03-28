#include "GreenApple.hpp"
#include <cstdlib>

GreenApple::GreenApple(int tileSize, int width, int height)
    : tileSize(tileSize), width(width), height(height) {
    texture.loadFromFile("assets/green_apple.png");  
    sprite.setTexture(texture);
    float scaleX = tileSize / static_cast<float>(texture.getSize().x);
    float scaleY = tileSize / static_cast<float>(texture.getSize().y);
    sprite.setScale(scaleX, scaleY);
    spawn();
}

void GreenApple::spawn() {
    position.x = rand() % (width / tileSize);
    position.y = rand() % (height / tileSize);
}

void GreenApple::render(sf::RenderWindow& window) {
    sprite.setPosition(position.x * tileSize, position.y * tileSize);
    window.draw(sprite);
}

void GreenApple::applyEffect(Snake& snake) {
    snake.grow(2); 
}

sf::Vector2i GreenApple::getPosition() const {
    return position;
}