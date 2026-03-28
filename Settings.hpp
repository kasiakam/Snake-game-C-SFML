#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

class Settings {
public:
    Settings();

    void loadResources();
    void render(sf::RenderWindow& window);
    void handleEvent(const sf::Event& event, sf::RenderWindow& window);

    void playSelectedMusic();
    void stopMusic();
    void reset();
    bool isBackClicked(const sf::Vector2i& mousePos) const;

private:
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;

    // Wciœniête przyciski
    sf::Texture pressed1Texture, pressed2Texture, pressed3Texture;
    sf::Texture pressedOnTexture, pressedOffTexture;

    sf::Sprite pressed1Sprite, pressed2Sprite, pressed3Sprite;
    sf::Sprite pressedOnSprite, pressedOffSprite;

    // Hitboxy klikniêæ
    sf::IntRect music1Button, music2Button, music3Button;
    sf::IntRect muteButton, playButton, backButton;

    int selectedMusic = 1;
    std::string selectedMusicPath;
    bool musicEnabled;

    sf::Music music;
};