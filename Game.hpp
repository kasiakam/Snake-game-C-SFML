#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <iostream>
#include "Snake.hpp"
#include "Apple.hpp"
#include "HUD.hpp"
#include "Nick.hpp"
#include "Ranking.hpp"
#include "MapSelector.hpp"
#include "SnakeCustomization.hpp"
#include "ObstacleManager.hpp"
#include "LifeSystem.hpp"
#include "Settings.hpp"

enum class GameState {
    Menu,
    ChooseMap,
    SkinSelect,
    EnterNickname,
    Playing,
    GameOver,
    Instructions,
    ShowRanking,
    Settings
    
};

class Game {
public:
    Game();
    void run();

private:
    sf::RenderWindow window; //okno g³ówne
    Snake snake; 
    std::vector<std::unique_ptr<Apple>> apples;//lista jab³ek na planszy

    sf::Font font;
    sf::Text scoreText;
    sf::Text gameOverText;

    sf::Clock clock;
    sf::Clock gameOverClock;
    float moveDelay;
    int score;
    bool isGameOver;
    bool hasMovedOnce = false;

    HUD hud; //pasek z wynikiem i czasem
    sf::Clock gameTimer;

    Nick nick;
    sf::RectangleShape cursor;    // kursor
    sf::Clock cursorBlinkClock;   // zegar do migania
    bool cursorVisible;           // flaga, czy kursor ma byæ widoczny

    MapSelector mapSelector;
    sf::Texture mapChoiceTexture;
    sf::Sprite mapChoiceSprite;

    std::unique_ptr<SnakeCustomization> snakeCustomization;
    sf::Texture skinSelectTexture;
    sf::Sprite skinSelectSprite;

    std::unique_ptr<LifeSystem> lifeSystem;
    ObstacleManager obstacleManager;

    sf::Texture warningTexture;
    sf::Sprite warningSprite;
    bool showWarning;

    GameState state;

    std::string nickname;
    std::string currentInput;

    // Tekstury dla ró¿nych okien
    sf::Texture menuTexture;
    sf::Sprite menuSprite;

    sf::Texture nickTexture;
    sf::Sprite nickSprite;

    sf::Texture instructionTexture;
    sf::Sprite instructionSprite;

    Ranking ranking;

   Settings settings;
   sf::Clock obstacleHitClock;
   bool recentlyHitObstacle = false;


    // mteody
    void processEvents(); //obs³uga zdarzeñ SFML
    void update();        // aktualizacja logiki gry
    void render();

    void renderMenu();
    void renderNicknameEntry();
    void renderInstructions();
    void handleCollision();  // obs³uga kolizji
};