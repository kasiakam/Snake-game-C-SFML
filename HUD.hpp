#pragma once
#include <SFML/Graphics.hpp>

class HUD {
public:
    HUD(const sf::Font& font);

    void update(int score, float elapsedTime);
    void render(sf::RenderWindow& window);

private:
    sf::Text scoreText;
    sf::Text timeText;
};