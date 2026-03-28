#include "HUD.hpp"
#include <sstream>
#include <iomanip>

HUD::HUD(const sf::Font& font) {
    scoreText.setFont(font);
    scoreText.setCharacterSize(25);
    scoreText.setFillColor(sf::Color::Black);
    scoreText.setPosition(30, 30);

    timeText.setFont(font);
    timeText.setCharacterSize(25);
    timeText.setFillColor(sf::Color::Black);
    timeText.setPosition(30, 55);
}

void HUD::update(int score, float elapsedTime) {
    scoreText.setString("Score: " + std::to_string(score));

    std::ostringstream ss;
    ss << "Time: " << std::fixed << std::setprecision(1) << elapsedTime << "s";
    timeText.setString(ss.str());
}

void HUD::render(sf::RenderWindow& window) {
    window.draw(scoreText);
    window.draw(timeText);
}