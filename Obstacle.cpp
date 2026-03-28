#include "Obstacle.hpp"

Obstacle::Obstacle(const sf::Vector2i& gridPosition, int tileSize, const sf::Texture& texture)
    : gridPos(gridPosition) {
    sprite.setTexture(texture);
    sprite.setPosition(gridPosition.x * tileSize, gridPosition.y * tileSize);

    float scaleX = tileSize / static_cast<float>(texture.getSize().x);
    float scaleY = tileSize / static_cast<float>(texture.getSize().y);
    //sprite.setScale(scaleX, scaleY); 
}

void Obstacle::render(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::Vector2i Obstacle::getPosition() const {
    return gridPos;
}
sf::FloatRect Obstacle::getBounds() const {
    return sprite.getGlobalBounds();
}