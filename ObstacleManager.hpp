#pragma once
#include <vector>
#include <string>
#include <SFML/Graphics.hpp>
#include "Obstacle.hpp"

class ObstacleManager {
public:
    ObstacleManager(int tileSize);
    void loadObstaclesForMap(const std::string& mapName);
    void render(sf::RenderWindow& window);
    bool checkCollision(const sf::Vector2i& snakeHead) const;
    bool isOccupied(const sf::Vector2i& position) const;


private:
    int tileSize;
    //sf::Texture texture;
    std::vector<sf::Texture> textures;
    std::vector<Obstacle> obstacles;
};