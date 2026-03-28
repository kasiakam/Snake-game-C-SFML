#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class SnakeCustomization {
public:
    SnakeCustomization(const sf::Font& font);

    void render(sf::RenderWindow& window);
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    bool isStyleChosen() const;
    std::string getHeadTexturePath() const;
    std::string getBodyTexturePath() const;
    void reset();
private:
    struct SnakeStyle {
        std::string name;
        std::string headPath;
        std::string bodyPath;
        sf::FloatRect clickableArea;
    };

    std::vector<SnakeStyle> styles;
    int selectedIndex = -1;
    const sf::Font& font;
};