#include "Settings.hpp"
#include <iostream>
#include <thread>

Settings::Settings()
    : musicEnabled(true), selectedMusicPath("assets/music1.ogg") {
    loadResources();
}

void Settings::loadResources() {
    
    if (!backgroundTexture.loadFromFile("assets/settings.png"))
        std::cerr << "Nie mo¿na za³adowaæ settings.png" << std::endl;
    backgroundSprite.setTexture(backgroundTexture);

    
    if (!pressed1Texture.loadFromFile("assets/pressed.png"))
        std::cerr << "Nie mo¿na za³adowaæ pressed.png" << std::endl;
    pressed1Sprite.setTexture(pressed1Texture);
    pressed1Sprite.setPosition(300, 318);

    pressed2Sprite.setTexture(pressed1Texture);
    pressed2Sprite.setPosition(388, 318);

    pressed3Sprite.setTexture(pressed1Texture);
    pressed3Sprite.setPosition(475, 318);

    
    if (!pressedOnTexture.loadFromFile("assets/pressed_on.png"))
        std::cerr << "Nie mo¿na za³adowaæ pressed_on.png" << std::endl;
    pressedOnSprite.setTexture(pressedOnTexture);
    pressedOnSprite.setPosition(286, 393);

    if (!pressedOffTexture.loadFromFile("assets/pressed_off.png"))
        std::cerr << "Nie mo¿na za³adowaæ pressed_off.png" << std::endl;
    pressedOffSprite.setTexture(pressedOffTexture);
    pressedOffSprite.setPosition(407, 393);

    // Hitboxy klikniêæ
    music1Button = sf::IntRect(300, 318, 16, 16);
    music2Button = sf::IntRect(388, 318, 16, 16);
    music3Button = sf::IntRect(475, 318, 16, 16);
    playButton = sf::IntRect(286, 393, 86, 38);
    muteButton = sf::IntRect(407, 393, 86, 38);
    backButton = sf::IntRect(25, 20, 30, 30); // strza³ka
}

void Settings::render(sf::RenderWindow& window) {
    window.draw(backgroundSprite);
    if (musicEnabled) {
        // Wciœniêty okr¹g pod wybran¹ muzyk¹
        if (selectedMusic == 1)
            window.draw(pressed1Sprite);
        else if (selectedMusic == 2)
            window.draw(pressed2Sprite);
        else if (selectedMusic == 3)
            window.draw(pressed3Sprite);
    }
    // Wciœniêty przycisk W£/WY£
    if (musicEnabled)
        window.draw(pressedOnSprite);
    else
        window.draw(pressedOffSprite);
}

void Settings::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        if (music1Button.contains(mousePos)) {
            selectedMusic = 1;
            selectedMusicPath = "assets/music1.ogg";
            musicEnabled = true;
            playSelectedMusic();
        }
        else if (music2Button.contains(mousePos)) {
            selectedMusic = 2;
            selectedMusicPath = "assets/music2.ogg";
            musicEnabled = true;
            playSelectedMusic();
        }
        else if (music3Button.contains(mousePos)) {
            selectedMusic = 3;
            selectedMusicPath = "assets/music3.ogg";
            musicEnabled = true;
            playSelectedMusic();
        }
        else if (playButton.contains(mousePos)) {
            musicEnabled = true;
            playSelectedMusic();
        }
        else if (muteButton.contains(mousePos)) {
            musicEnabled = false;
            stopMusic();
        }
    }
}

void Settings::playSelectedMusic() {
    if (musicEnabled) {
        std::thread([this]() {
            music.stop();
            if (!music.openFromFile(selectedMusicPath)) {
                std::cerr << "Nie uda³o siê wczytaæ muzyki: " << selectedMusicPath << std::endl;
                return;
            }
            music.setLoop(true);
            music.play();
            }).detach();
    }
}

void Settings::stopMusic() {
    music.stop();
}

void Settings::reset() {
    selectedMusicPath = "assets/music1.ogg";
    selectedMusic = 1;
    musicEnabled = true;
    stopMusic();
}

bool Settings::isBackClicked(const sf::Vector2i& mousePos) const {
    return backButton.contains(mousePos);
}