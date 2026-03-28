#include "SnakeCustomization.hpp"
SnakeCustomization::SnakeCustomization(const sf::Font& font)
    : font(font), selectedIndex(-1)
{
    styles = {
        {"Niebieski", "assets/blue_head.png", "assets/blue_body.png", {150, 171, 206, 134}},
        {"Ró¿owy",    "assets/pink_head.png", "assets/pink_body.png", {399, 171, 209, 132}},
        {"Bia³y",     "assets/white_head.png", "assets/white_body.png", {147, 347, 211, 133}},
        {"Zielony",   "assets/green_head.png", "assets/green_body.png", {399, 347, 210, 133}}
    };
}

void SnakeCustomization::render(sf::RenderWindow& window) {
    
}

void SnakeCustomization::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        for (size_t i = 0; i < styles.size(); ++i) {
            if (styles[i].clickableArea.contains(static_cast<sf::Vector2f>(mousePos))) {
                selectedIndex = static_cast<int>(i);
                break;
            }
        }
    }
}

bool SnakeCustomization::isStyleChosen() const {
    return selectedIndex != -1;
}

std::string SnakeCustomization::getHeadTexturePath() const {
    return styles[selectedIndex].headPath;
}

std::string SnakeCustomization::getBodyTexturePath() const {
    return styles[selectedIndex].bodyPath;
}

void SnakeCustomization::reset() {
    selectedIndex = -1;
}