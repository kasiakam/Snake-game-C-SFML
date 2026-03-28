#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <ranges>
#include <algorithm>
#include <iostream>
#include <string>
#include <filesystem>



struct ScoreEntry {
    std::string nickname;
    int score;
    
};

class Ranking {
public:
    Ranking(const std::string& filePath);
    void loadFromFile();
    void saveToFile();
    void updateRanking(const std::string& nickname, int score);
    void render(sf::RenderWindow& window, const sf::Font& font);
    bool isBackToMenuClicked(const sf::Vector2i& mousePos);

private:
    std::string filePath;
    std::vector<ScoreEntry> entries;

    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;

   
    int lastScore = 0;
    void ensureFileExists();
};