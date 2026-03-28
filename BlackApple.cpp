#include "BlackApple.hpp"
#include <cstdlib>

BlackApple::BlackApple(int tileSize, int width, int height)
    : tileSize(tileSize), width(width), height(height) {
    texture.loadFromFile("assets/black_apple.png");  
    sprite.setTexture(texture);
    
    //dopasowanie wielkoœci jab³ka do siatki gry
    float scaleX = tileSize / static_cast<float>(texture.getSize().x);
    float scaleY = tileSize / static_cast<float>(texture.getSize().y);
    sprite.setScale(scaleX, scaleY);
    
    spawn();
}

//losowanie pozycji jab³ka na siatce
void BlackApple::spawn() {
    position.x = rand() % (width / tileSize);
    position.y = rand() % (height / tileSize);
}

//rysowanie jab³ka 
void BlackApple::render(sf::RenderWindow& window) {
    sprite.setPosition(position.x * tileSize, position.y * tileSize);
    window.draw(sprite);
}

//funkcja odpowiedzialna za w³aœciowoœæ czarnego jab³ka- skracanie
void BlackApple::applyEffect(Snake& snake) {
    snake.shrink();
}


sf::Vector2i BlackApple::getPosition() const {
    return position;
}