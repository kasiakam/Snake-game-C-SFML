#include "Nick.hpp"

Nick::Nick(const sf::Font& font, float x, float y)
    : nicknameRegex("^[a-zA-Z0-9]{1,12}$"), cursorVisible(true)
{
    inputText.setFont(font);
    inputText.setCharacterSize(32);
    inputText.setFillColor(sf::Color::White);
    inputText.setPosition(311, 320);

    cursor.setSize(sf::Vector2f(2, 32));
    cursor.setFillColor(sf::Color::White);
    cursorBlinkClock.restart();
}

void Nick::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::TextEntered) {
        if (event.text.unicode == '\b' && !currentInput.empty()) {
            currentInput.pop_back();
        }
        else if (event.text.unicode < 128) {
            //  Dodajemy wszystko, co gracz wpisze, nawet jeœli jest b³êdne
            currentInput += static_cast<char>(event.text.unicode);
        }
    }

    if (cursorBlinkClock.getElapsedTime().asSeconds() > 0.5f) {
        cursorVisible = !cursorVisible;
        cursorBlinkClock.restart();
    }
}

void Nick::render(sf::RenderWindow& window) {
    inputText.setString(currentInput);

    window.draw(inputText);

    if (cursorVisible) {
        float cursorX = inputText.getPosition().x + inputText.getGlobalBounds().width + 2;
        float cursorY = inputText.getPosition().y;
        cursor.setPosition(cursorX, cursorY);
        window.draw(cursor);
    }
}

std::string Nick::getNickname() const {
    return currentInput;
}

bool Nick::isValid() const {
    return std::regex_match(currentInput, nicknameRegex);
}
void Nick::reset() {
    currentInput.clear();
}