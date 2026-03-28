#include "Ranking.hpp"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <numeric>
#include <thread>




Ranking::Ranking(const std::string& path) : filePath(path) {
    ensureFileExists();
    loadFromFile();

    backgroundTexture.loadFromFile("assets/ranking.png");
    backgroundSprite.setTexture(backgroundTexture);

}

void Ranking::ensureFileExists() {
    namespace fs = std::filesystem;
    fs::path p(filePath);

    if (!fs::exists(p.parent_path())) {
        fs::create_directories(p.parent_path());
    }

    if (!fs::exists(p)) {
        std::ofstream file(filePath);
    }
}

void Ranking::loadFromFile() {
    entries.clear();
    std::ifstream file(filePath);
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string nick;
        int score;
        if (iss >> nick >> score) {
            entries.push_back({ nick, score });
        }
    }

    std::sort(entries.begin(), entries.end(), [](auto& a, auto& b) {
        return a.score > b.score;
        });

    if (entries.size() > 3) {
        entries.resize(3);
    }
}

void Ranking::saveToFile() {
    std::ofstream file(filePath);
    for (const auto& entry : entries) {
        file << entry.nickname << " " << entry.score << "\n";
    }
}

void Ranking::updateRanking(const std::string& nickname, int score) {
    lastScore = score;
    entries.push_back({ nickname, score });

    
    std::ranges::sort(entries, [](const ScoreEntry& a, const ScoreEntry& b) {
        return a.score > b.score;
        });

    
    auto top3 = entries | std::views::take(3);
    entries = { std::ranges::begin(top3), std::ranges::end(top3) };

    std::thread saveThread([this]() {
        this->saveToFile();
        });
    saveThread.detach();
    
}


void Ranking::render(sf::RenderWindow& window, const sf::Font& font) {
    window.draw(backgroundSprite);
    sf::Text resultText(std::to_string(lastScore), font, 30);
    resultText.setFillColor(sf::Color::White);
    resultText.setPosition(356.f, 217.f); 
    window.draw(resultText);

    
    std::vector<sf::Vector2f> positions = {
        {298.f, 339.f},
        {298.f, 380.f},
        {298.f, 418.f}
    };

    for (size_t i = 0; i < entries.size() && i < positions.size(); ++i) {
        const auto& entry = entries[i];
        sf::Text entryText(entry.nickname + " - " + std::to_string(entry.score), font, 28);
        entryText.setFillColor(sf::Color::White);
        entryText.setPosition(positions[i]);
        window.draw(entryText);
    }

}

bool Ranking::isBackToMenuClicked(const sf::Vector2i& mousePos) {
   
    return mousePos.x >= 743 && mousePos.x <= 769 && mousePos.y >= 22 && mousePos.y <= 48;
}