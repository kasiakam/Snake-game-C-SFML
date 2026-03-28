#include "Game.hpp"
#include "RedApple.hpp"
#include "GreenApple.hpp"
#include "BlackApple.hpp"
#include <thread>


Game::Game()
    : window(sf::VideoMode(800, 600), "Snake Game"),

    snake(20),
    score(0),
    isGameOver(false),
    moveDelay(0.15f),
    state(GameState::Menu),
    hud(font),
    nick(font, 300, 300),
    ranking("data/ranking.txt"),
    obstacleManager(20)
{
   
    obstacleManager.loadObstaclesForMap(mapSelector.getCurrentMapName());
    
    window.setFramerateLimit(60); //ustawienie limitu klatek
    font.loadFromFile("assets/Minecraft.ttf");

    hud = HUD(font);
    
    //wyœwietlanie wyniku
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10, 10);

    snakeCustomization = std::make_unique<SnakeCustomization>(font);

    //game over
    gameOverText.setFont(font);
    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(64);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(800 / 2 - 160, 600 / 2 - 50);

    //wczytanie okna menu
    menuTexture.loadFromFile("assets/menu.png");
    menuSprite.setTexture(menuTexture);
    float scaleX = 800.0f / menuTexture.getSize().x;
    float scaleY = 600.0f / menuTexture.getSize().y;
    float uniformScale = std::min(scaleX, scaleY);
    menuSprite.setScale(uniformScale, uniformScale);
    menuSprite.setPosition(
        (800 - menuTexture.getSize().x * uniformScale) / 2.0f,
        (600 - menuTexture.getSize().y * uniformScale) / 2.0f
    );

    //wczytanie okna do wpisania nicku
    nickTexture.loadFromFile("assets/nick.png");
    nickSprite.setTexture(nickTexture);
    float nickScaleX = 800.0f / nickTexture.getSize().x;
    float nickScaleY = 600.0f / nickTexture.getSize().y;
    float uniformScaleNick = std::min(nickScaleX, nickScaleY);
    nickSprite.setScale(uniformScaleNick, uniformScaleNick);
    nickSprite.setPosition(
        (800 - nickTexture.getSize().x * uniformScaleNick) / 2.0f,
        (600 - nickTexture.getSize().y * uniformScaleNick) / 2.0f
    );

    //wczyatnie b³êdu przy wpisywaniu nicku
    if (!warningTexture.loadFromFile("assets/warning.png")) {
        std::cerr << "Nie uda³o siê za³adowaæ tekstury warning.png!" << std::endl;
    }
    warningSprite.setTexture(warningTexture);

    // Ustawiamy œrodek okna (na overlay)
    warningSprite.setPosition((800 - warningTexture.getSize().x) / 2.0f,
        (600 - warningTexture.getSize().y) / 2.0f);

    showWarning = false;

    //konfiguracja kursora przy wpisywaniu nicku
    cursor.setSize(sf::Vector2f(2, 32)); 
    cursor.setFillColor(sf::Color::White);
    cursorVisible = true;
    cursorBlinkClock.restart();

    //wczytanie okna instrukcji
    if (!instructionTexture.loadFromFile("assets/instruction.png")) {
        std::cerr << "Nie uda³o siê za³adowaæ tekstury instruction.png!" << std::endl;
    }
    instructionSprite.setTexture(instructionTexture);

    float InscaleX = 800.0f / instructionTexture.getSize().x;
    float InscaleY = 600.0f / instructionTexture.getSize().y;
    float uniformScaleIns = std::min(InscaleX, InscaleY);
    instructionSprite.setScale(uniformScaleIns, uniformScaleIns);
    instructionSprite.setPosition(
        (800 - instructionTexture.getSize().x * uniformScaleIns) / 2.0f,
        (600 - instructionTexture.getSize().y * uniformScaleIns) / 2.0f
    );

    // ono wyboru mapy domyœlnie "trawa"
    mapSelector.selectMap("Trawa");
    if (!mapChoiceTexture.loadFromFile("assets/map.png")) {
        std::cerr << "Nie uda³o siê za³adowaæ map.png!" << std::endl;
    }
    mapChoiceSprite.setTexture(mapChoiceTexture);

    float mapScaleX = 800.f / mapChoiceTexture.getSize().x;
    float mapScaleY = 600.f / mapChoiceTexture.getSize().y;
    float mapScale = std::min(mapScaleX, mapScaleY);
    mapChoiceSprite.setScale(mapScale, mapScale);
    mapChoiceSprite.setPosition(
        (800 - mapChoiceTexture.getSize().x * mapScale) / 2.f,
        (600 - mapChoiceTexture.getSize().y * mapScale) / 2.f
    );

    //okno wyboru wygl¹du wê¿a
    if (!skinSelectTexture.loadFromFile("assets/snake_custom.png")) {
        std::cerr << "Nie uda³o siê za³adowaæ snake_custom.png!" << std::endl;
    }
    skinSelectSprite.setTexture(skinSelectTexture);
    float skinScaleX = 800.f / skinSelectTexture.getSize().x;
    float skinScaleY = 600.f / skinSelectTexture.getSize().y;
    skinSelectSprite.setScale(skinScaleX, skinScaleY);

    //system ¿yæ
    obstacleManager = ObstacleManager(20);
    lifeSystem = std::make_unique<LifeSystem>(3, 32);

    //uruchomanie muzyki od razu po za³adowaniu menu
    settings.playSelectedMusic();

}

//g³ówna pêtla gry
void Game::run() {
    while (window.isOpen()) {
        processEvents(); //obs³uga zdarzeñ

        //renderowanie odpowiednich okien na podstawie stanu gry
        switch (state) {
        case GameState::Menu:
            renderMenu();
            break;
        case GameState::ChooseMap:
             window.clear();
             window.draw(mapChoiceSprite);
             window.display();
             break;
        case GameState::SkinSelect:
            window.clear();
            window.draw(skinSelectSprite);
            snakeCustomization->render(window);
            window.display();
            break;
        case GameState::EnterNickname:
            renderNicknameEntry();
            break;

        case GameState::Playing:
            update();
            render();
            break;
        case GameState::GameOver:
            update();
            render();
            break;
        case GameState::Instructions: 
            renderInstructions();
            break;
        case GameState::Settings:
            window.clear();
            settings.render(window);
            window.display();
            break;
        case GameState::ShowRanking:
            ranking.render(window, font);
            window.display();
            break;
        }
    }
}

//obs³uga zdarzeñ
void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();

        if (state == GameState::Menu) {
            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (mousePos.x >= 321 && mousePos.x <= 492 && mousePos.y >= 277 && mousePos.y <= 318) {
                    state = GameState::ChooseMap;
                }
                else if (mousePos.x >= 323 && mousePos.x <= 496 && mousePos.y >= 336 && mousePos.y <= 378) {
                    state = GameState::Instructions;
                }
                else if (mousePos.x >= 321 && mousePos.x <= 492 && mousePos.y >= 395 && mousePos.y <= 435) { 
                    state = GameState::Settings;
                }
                else if (mousePos.x >= 322 && mousePos.x <= 492 && mousePos.y >= 453 && mousePos.y <= 493) {
                    window.close();
                }
            }
        }
        else if (state == GameState::ChooseMap) {
            if (event.type == sf::Event::MouseButtonPressed) {
               sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                    if (mousePos.x >= 122 && mousePos.x <= 346 && mousePos.y >= 122 && mousePos.y <= 279) {
                       mapSelector.selectMap("Trawa");
                    } else if (mousePos.x >= 461 && mousePos.x <= 686 && mousePos.y >= 123 && mousePos.y <= 280) {
                        mapSelector.selectMap("Pustynia");
                    } else if (mousePos.x >= 124 && mousePos.x <= 341 && mousePos.y >= 342 && mousePos.y <= 497) {
                        mapSelector.selectMap("Lodowa kraina");
                    } else if (mousePos.x >= 458 && mousePos.x <=684  && mousePos.y >= 342 && mousePos.y <= 501) {
                         mapSelector.selectMap("Miasto");
                    }
                    state = GameState::SkinSelect;
                 }
             }
        else if (state == GameState::SkinSelect) {
            snakeCustomization->handleEvent(event, window);
            if (snakeCustomization->isStyleChosen()) {
                snake.setSkin(
                    snakeCustomization->getHeadTexturePath(),
                    snakeCustomization->getBodyTexturePath()
                );
                obstacleManager.loadObstaclesForMap(mapSelector.getCurrentMapName());
                state = GameState::EnterNickname;
            }
        }
        else if (state == GameState::EnterNickname) {
            nick.handleEvent(event);

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                
                if (mousePos.x >= 332 && mousePos.x <= 455 && mousePos.y >= 415 && mousePos.y <= 453) {
                    if (nick.isValid()) {
                        nickname = nick.getNickname();
                        hasMovedOnce = false;
                        state = GameState::Playing;

                        gameTimer.restart();

                        // Generuj jab³ka na start
                        for (int i = 0; i < 3; ++i) {
                            int type = rand() % 3;
                            if (type == 0)
                                apples.push_back(std::make_unique<RedApple>(20, 800, 600));
                            else if (type == 1)
                                apples.push_back(std::make_unique<GreenApple>(20, 800, 600));
                            else
                                apples.push_back(std::make_unique<BlackApple>(20, 800, 600));
                        }
                    }
                    else {
                        showWarning = true;
                    }
                }
            }
        }
        if (showWarning && event.type == sf::Event::MouseButtonPressed) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f spritePos = warningSprite.getPosition(); 

            
            float localLeft = 85.f;    
            float localTop = 237.f;    
            float width = 123.f;      
            float height = 39.f;       

            
            sf::FloatRect okButtonRect(spritePos.x + localLeft, spritePos.y + localTop, width, height);

            if (okButtonRect.contains(static_cast<sf::Vector2f>(mousePos))) {
                showWarning = false;
            }
        }
        else if (state == GameState::Playing && event.type == sf::Event::KeyPressed && !isGameOver) {
            snake.handleInput(event.key.code);
        }
      
        else if (state == GameState::Instructions) {
            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                //  Jeœli klikniêto strza³kê
                if (mousePos.x >= 20 && mousePos.x <= 60 && mousePos.y >= 20 && mousePos.y <= 60) {
                    state = GameState::Menu;
                }
            }
        }
        else if (state == GameState::Settings) {
            settings.handleEvent(event, window);

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (settings.isBackClicked(mousePos)) {
                    state = GameState::Menu;  // wróæ do menu
                }
            }
        }
        if (state == GameState::ShowRanking && event.type == sf::Event::MouseButtonPressed) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            if (ranking.isBackToMenuClicked(mousePos)) {
                apples.clear();
                score = 0;
                isGameOver = false;
                snake.reset();
                snake.clearSkin();
                lifeSystem->reset(); 
                mapSelector.selectMap(""); 
                obstacleManager.loadObstaclesForMap(mapSelector.getCurrentMapName());
                snakeCustomization->reset();
                nick.reset();
                gameTimer.restart();
                state = GameState::Menu;
            }
        }
    }
}


//aktuaizacja stanu gry w trakcie rozgrywki
void Game::update() {
    if (state == GameState::Playing && !isGameOver && clock.getElapsedTime().asSeconds() > moveDelay) {
        snake.move(); //ruch wê¿a
        hasMovedOnce = true;
        handleCollision();

        //sprawdzenie kolizji z samym sob¹ lub ze œcian¹
        if (snake.isCollidingWithWall(800, 600) || snake.isCollidingWithSelf()) {
            isGameOver = true;
            gameOverClock.restart();  
            state = GameState::GameOver;
        }

        clock.restart();

        // aktualizacja HUD z aktualnym wynikiem i czasem gry
        float elapsedTime = gameTimer.getElapsedTime().asSeconds();
        hud.update(score, elapsedTime);
    }
    // po 2 s pokazuje ranking
    if (state == GameState::GameOver && gameOverClock.getElapsedTime().asSeconds() >= 2.0f) {
        ranking.updateRanking(nickname, score);
        state = GameState::ShowRanking;
    }

    scoreText.setString("Score: " + std::to_string(score));
}

//renederowanie map, przeszkód, wê¿a, jab³ek..
void Game::render() {
    window.clear();
    mapSelector.render(window);

    obstacleManager.render(window);

    if (state == GameState::GameOver) {
        window.draw(gameOverText);
    }
    else {
        snake.render(window);
        for (auto& apple : apples)
            apple->render(window);
        hud.render(window);

    }
    lifeSystem->render(window);

    window.display();
}

void Game::renderMenu() {
    window.clear();
    window.draw(menuSprite);
    window.display();
}

void Game::renderNicknameEntry() {
    window.clear();
    window.draw(nickSprite);       
    nick.render(window);  

    // Jeœli jest b³¹d, poka¿ overlay
    if (showWarning) {
        sf::RectangleShape overlay(sf::Vector2f(800, 600));
        overlay.setFillColor(sf::Color(0, 0, 0, 150)); // Lekko przyciemnione t³o
        window.draw(overlay);
        window.draw(warningSprite); // Rysujemy okienko b³êdu
    }
    window.display();

}
void Game::renderInstructions() {
    window.clear();
    window.draw(instructionSprite);
    window.display();
}


void Game::handleCollision() {
    std::vector<std::unique_ptr<Apple>> newApples;

    //sprawdzenie kolizji wê¿a z jab³kami
    for (auto it = apples.begin(); it != apples.end();) {
        if (snake.getHeadPosition() == (*it)->getPosition()) {
            (*it)->applyEffect(snake);

            //aktualizacja d³ugoœci wê¿a w zale¿noœci od zjedzonego jab³ka
            if (dynamic_cast<RedApple*>(it->get())) score += 1;
            else if (dynamic_cast<GreenApple*>(it->get())) score += 2;
            else if (dynamic_cast<BlackApple*>(it->get()) && score > 0) score -= 1;

            it = apples.erase(it); // usuniêcie zjedzonego jab³ka

            //przynajmniej jedno jab³ko "nieczarne" na planszy
            bool hasGoodApple = false;
            for (const auto& a : apples) {
                if (dynamic_cast<RedApple*>(a.get()) || dynamic_cast<GreenApple*>(a.get())) {
                    hasGoodApple = true;
                    break;
                }
            }

            //funkcja do genrowanie jab³ek nie w miejscu przeszkody
            auto generateSafeApple = [this](int forceType = -1) -> std::unique_ptr<Apple> {
                std::unique_ptr<Apple> apple;
                int attempts = 0;

                do {
                    int type = (forceType == -1) ? rand() % 3 : forceType;
                    if (type == 0)
                        apple = std::make_unique<RedApple>(20, 800, 600);
                    else if (type == 1)
                        apple = std::make_unique<GreenApple>(20, 800, 600);
                    else
                        apple = std::make_unique<BlackApple>(20, 800, 600);

                    attempts++;
                    if (attempts > 50) break;
                } while (obstacleManager.isOccupied(apple->getPosition()));

                return apple;
                };

            // Jeœli nie ma dobrego jab³ka — wymuœ jeden z nich
            if (!hasGoodApple) {
                int goodType = rand() % 2; 
                auto forcedApple = generateSafeApple(goodType);
                if (forcedApple) newApples.push_back(std::move(forcedApple));
            }
            else {
                auto anyApple = generateSafeApple(); 
                if (anyApple) newApples.push_back(std::move(anyApple));
            }
        }
        else {
            ++it;
        }
    }

    // Dodanie jab³ka po sprawdzeniu kolizji
    for (auto& apple : newApples) {
        apples.push_back(std::move(apple));
    }

    //sprawdzenie kolizji wê¿a z przeszkod¹
    if (hasMovedOnce && obstacleManager.checkCollision(snake.getHeadPosition())) {
        if (!recentlyHitObstacle || obstacleHitClock.getElapsedTime().asSeconds() > 0.5f) {
            recentlyHitObstacle = true;
            obstacleHitClock.restart();

            std::thread pauseThread([]() {
                std::this_thread::sleep_for(std::chrono::milliseconds(300));
                });
            pauseThread.detach();

            //jeœli to ostatnie ¿ycie to koñczymy grê, jeœli nie do tracimy jedno
            if (lifeSystem->getLives() > 1) {
                lifeSystem->loseLife();
            }
            else {
                lifeSystem->loseLife();
                isGameOver = true;
                gameOverClock.restart();
                state = GameState::GameOver;
            }
        }
    }
    else {
        recentlyHitObstacle = false; // reset flagi, po wyjœciu z kolizji
    }
}