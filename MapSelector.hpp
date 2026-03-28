#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <map>

class MapSelector {
public:
    MapSelector();

    void selectMap(const std::string& name);         // Ustawia aktywn¹ mapê
    void render(sf::RenderWindow& window);           // Rysuje aktywne t³o
    std::string getCurrentMapName() const;           // Zwraca nazwê aktualnej mapy

private:
    std::map<std::string, sf::Texture> mapTextures;  // Przechowuje tekstury
    sf::Sprite mapSprite;                            // Aktywna mapa jako sprite
    std::string currentMap;
};