#pragma once
#include <SFML/Graphics.hpp>
#include <regex>

class Nick {
public:
    Nick(const sf::Font& font, float x, float y);

    void handleEvent(const sf::Event& event);
    void render(sf::RenderWindow& window);
    std::string getNickname() const;
    bool isValid() const;
    void reset();
     
private:
    sf::Text inputText;
    sf::RectangleShape cursor;
    sf::Clock cursorBlinkClock;
    bool cursorVisible;
    std::string currentInput;
    std::regex nicknameRegex;
};