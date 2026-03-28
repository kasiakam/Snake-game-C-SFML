#include "RedApple.hpp"
#include <cstdlib>



RedApple::RedApple(int tileSize, int width, int height)
    : tileSize(tileSize), width(width), height(height) {
    texture.loadFromFile("assets/red_apple.png"); 
    sprite.setTexture(texture);

    // Dopasuj rozmiar sprite'a do tileSize
    float scaleX = tileSize / static_cast<float>(texture.getSize().x);
    float scaleY = tileSize / static_cast<float>(texture.getSize().y);
    sprite.setScale(scaleX, scaleY);

    spawn();
}

void RedApple::spawn() {
    position.x = rand() % (width / tileSize);
    position.y = rand() % (height / tileSize);
}

void RedApple::render(sf::RenderWindow& window) {
    sprite.setPosition(position.x * tileSize, position.y * tileSize);
    window.draw(sprite);
}

void RedApple::applyEffect(Snake& snake) {
    snake.grow(1);
}

sf::Vector2i RedApple::getPosition() const {
    return position;
}