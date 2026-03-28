#include "ObstacleManager.hpp"
#include <random>
#include <set>

ObstacleManager::ObstacleManager(int tileSize)
    : tileSize(tileSize) {}

void ObstacleManager::loadObstaclesForMap(const std::string& mapName) {
    obstacles.clear();
    textures.clear();

    std::vector<std::string> texturePaths;
    std::vector<sf::Vector2i> positions = {
        {4, 5},{12, 11},{28, 6},{8, 20},{20, 24},{33, 18}}; // Sta³e pozycje dla wszystkich map 

    if (mapName == "Trawa") {
        texturePaths = { "assets/rock.png", "assets/trunk.png" };
    }
    else if (mapName == "Pustynia") {
        texturePaths = { "assets/cactus.png", "assets/bush.png" };
    }
    else if (mapName == "Lodowa kraina") {
        texturePaths = { "assets/ice_block.png", "assets/tree.png" };
    }
    else if (mapName == "Miasto") {
        texturePaths = { "assets/car.png", "assets/lantern.png" };
    }

    // Wczytywanie tekstur do vectora
    for (const auto& path : texturePaths) {
        sf::Texture tex;
        if (!tex.loadFromFile(path)) {
            std::cerr << "Nie uda³o siê za³adowaæ tekstury: " << path << "\n";
        }
        textures.push_back(tex);
    }

    // Losowy wybór tekstury
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distr(0, static_cast<int>(textures.size()) - 1);

    // Przypisz teksturê do ka¿dej pozycji
    for (const auto& pos : positions) {
        int randIndex = distr(gen);
        obstacles.emplace_back(pos, tileSize, textures[randIndex]);
    }
}

void ObstacleManager::render(sf::RenderWindow& window) {
    for (auto& obstacle : obstacles)
        obstacle.render(window);
}


bool ObstacleManager::checkCollision(const sf::Vector2i& snakeHead) const {
    sf::FloatRect headRect(
        static_cast<float>(snakeHead.x * tileSize),
        static_cast<float>(snakeHead.y * tileSize),
        static_cast<float>(tileSize),
        static_cast<float>(tileSize)
    );

    for (const auto& obstacle : obstacles) {
        if (obstacle.getBounds().intersects(headRect)) {
            return true;
        }
    }

    return false;
}

bool ObstacleManager::isOccupied(const sf::Vector2i& position) const {
    for (const auto& obstacle : obstacles) {
        if (obstacle.getPosition() == position)
            return true;
    }
    return false;
}