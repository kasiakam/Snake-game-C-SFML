#include "Snake.hpp"
#include <iostream>

Snake::Snake(int tileSize) : tileSize(tileSize) {
    body.push_back({ 5, 5 });
    direction = Direction::Right;
}

void Snake::setSkin(const std::string& headPath, const std::string& bodyPath) {
    if (!headTexture.loadFromFile(headPath))
        std::cerr << "Nie uda³o siê za³adowaæ tekstury g³owy!\n";
    if (!bodyTexture.loadFromFile(bodyPath))
        std::cerr << "Nie uda³o siê za³adowaæ tekstury segmentu!\n";

    headTexture.setSmooth(false);
    bodyTexture.setSmooth(false);

    headSprite.setTexture(headTexture);
    bodySprite.setTexture(bodyTexture);

    float scaleX = tileSize / static_cast<float>(headTexture.getSize().x);
    float scaleY = tileSize / static_cast<float>(headTexture.getSize().y);

    headSprite.setScale(scaleX, scaleY);
    bodySprite.setScale(scaleX, scaleY);

    headSprite.setOrigin(headTexture.getSize().x / 2.f, headTexture.getSize().y / 2.f);
    bodySprite.setOrigin(bodyTexture.getSize().x / 2.f, bodyTexture.getSize().y / 2.f);

   
}

void Snake::move() {
    sf::Vector2i offset;
    switch (direction) {
    case Direction::Up: offset = { 0, -1 }; break;
    case Direction::Down: offset = { 0, 1 }; break;
    case Direction::Left: offset = { -1, 0 }; break;
    case Direction::Right: offset = { 1, 0 }; break;
    }

    sf::Vector2i newHead = body.front() + offset;
    body.push_front(newHead);

    if (!growNext)
        body.pop_back();
    else
        growNext = false;
}

void Snake::render(sf::RenderWindow& window) {
    for (size_t i = 0; i < body.size(); ++i) {
        sf::Vector2f pos((body[i].x + 0.5f) * tileSize, (body[i].y + 0.5f) * tileSize);

        if (i == 0) {
            headSprite.setPosition(pos);
            switch (direction) {
            case Direction::Up: headSprite.setRotation(0); break;
            case Direction::Right: headSprite.setRotation(90); break;
            case Direction::Down: headSprite.setRotation(180); break;
            case Direction::Left: headSprite.setRotation(270); break;
            }
            window.draw(headSprite);
        }
        else {
            bodySprite.setPosition(pos);
            window.draw(bodySprite);
        }
    }
}

void Snake::handleInput(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Up && direction != Direction::Down)
        direction = Direction::Up;
    else if (key == sf::Keyboard::Down && direction != Direction::Up)
        direction = Direction::Down;
    else if (key == sf::Keyboard::Left && direction != Direction::Right)
        direction = Direction::Left;
    else if (key == sf::Keyboard::Right && direction != Direction::Left)
        direction = Direction::Right;
}

void Snake::grow(int amount) {
    if (!body.empty()) {
        sf::Vector2i lastSegment = body.back();
        sf::Vector2i beforeLast = body.size() > 1 ? body[body.size() - 2] : lastSegment;
        sf::Vector2i dir = lastSegment - beforeLast;
        if (dir == sf::Vector2i(0, 0)) {
            switch (direction) {
            case Direction::Up: dir = { 0, 1 }; break;
            case Direction::Down: dir = { 0, -1 }; break;
            case Direction::Left: dir = { 1, 0 }; break;
            case Direction::Right: dir = { -1, 0 }; break;
            }
        }
        for (int i = 0; i < amount; ++i) {
            lastSegment += dir;
            body.push_back(lastSegment);
        }
    }
}

void Snake::shrink() {
    if (body.size() > 1) {
        body.pop_back();
    }
}

sf::Vector2i Snake::getHeadPosition() const {
    return body.front();
}

bool Snake::isCollidingWithSelf() const {
    const sf::Vector2i& head = body.front();
    for (size_t i = 1; i < body.size(); ++i) {
        if (body[i] == head)
            return true;
    }
    return false;
}

bool Snake::isCollidingWithWall(int width, int height) const {
    const sf::Vector2i& head = body.front();
    return head.x < 0 || head.y < 0 || head.x * tileSize >= width || head.y * tileSize >= height;
}

int Snake::getLength() const {
    return body.size();
}
void Snake::reset() {
    body.clear();
    body.push_back({ 10,10 });
    direction = Direction::Right;
 }

void Snake::clearSkin() {
    headTexture = sf::Texture();
    bodyTexture = sf::Texture();
    headSprite = sf::Sprite();
    bodySprite = sf::Sprite();
}