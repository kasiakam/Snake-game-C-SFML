#include "MapSelector.hpp"

MapSelector::MapSelector() {
    // £adujemy dostêpne mapy
    mapTextures["Trawa"].loadFromFile("assets/grass.png");
    mapTextures["Pustynia"].loadFromFile("assets/desert.png");
    mapTextures["Miasto"].loadFromFile("assets/city.png");
    mapTextures["Lodowa kraina"].loadFromFile("assets/winter.png");

    selectMap("Trawa"); // Domyœlna mapa
}

void MapSelector::selectMap(const std::string& name) {
    if (mapTextures.find(name) != mapTextures.end()) {
        currentMap = name;
        mapSprite.setTexture(mapTextures[name]);

        // Skalowanie do okna gry (800x600)
        float scaleX = 800.f / mapTextures[name].getSize().x;
        float scaleY = 600.f / mapTextures[name].getSize().y;
        mapSprite.setScale(scaleX, scaleY);
    }
}

void MapSelector::render(sf::RenderWindow& window) {
    window.draw(mapSprite);
}

std::string MapSelector::getCurrentMapName() const {
    return currentMap;
}