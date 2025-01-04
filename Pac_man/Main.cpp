#include <SFML/Graphics.hpp>
#include "Map.h"
#include "Character.h"
#include "GameUI.h"
#include "StartScreen.h"
#include <cstdlib>
#include <ctime>

sf::Vector2i getRandomPosition(const Map& map) {
    const auto& layout = map.getLayout();
    int rows = layout.size();
    int cols = layout[0].size();

    while (true) {
        int x = rand() % rows;
        int y = rand() % cols;

        if (layout[x][y] == 0 || layout[x][y] == 2) {
            return sf::Vector2i(x, y);
        }
    }
}

int main() {
    srand(static_cast<unsigned>(time(0)));

    sf::RenderWindow window(sf::VideoMode(800, 800), "Pacman Game");
    StartScreen startScreen;

    bool startGame = false;
    while (!startGame && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
                startGame = true;
        }
        startScreen.display(window);
    }

    Map gameMap("map.txt");
    Pacman pacman(1, 1); 

   
    sf::Vector2i ghost1Pos = getRandomPosition(gameMap);
    sf::Vector2i ghost2Pos = getRandomPosition(gameMap);
    sf::Vector2i ghost3Pos = getRandomPosition(gameMap);
    sf::Vector2i ghost4Pos = getRandomPosition(gameMap);

    Ghost ghost1(ghost1Pos.x, ghost1Pos.y, sf::Color::Red);
    Ghost ghost2(ghost2Pos.x, ghost2Pos.y, sf::Color::Cyan);
    Ghost ghost3(ghost3Pos.x, ghost3Pos.y, sf::Color::Magenta);
    Ghost ghost4(ghost4Pos.x, ghost4Pos.y, sf::Color::Green);

    sf::Font font;
    if (!font.loadFromFile("C:\\Users\\berka\\Desktop\\DejaVuSans-Bold.ttf")) {
        return -1;
    }

    int lives = 3;
    bool gameOver = false;
    sf::Clock clock;

    float ghostSpeed = 0.5f; 
    float ghostTimer = 0.0f; 

    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        ghostTimer += deltaTime; 

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            if (event.type == sf::Event::KeyPressed && !gameOver) {
                if (event.key.code == sf::Keyboard::W) pacman.move("up", gameMap);
                else if (event.key.code == sf::Keyboard::S) pacman.move("down", gameMap);
                else if (event.key.code == sf::Keyboard::A) pacman.move("left", gameMap);
                else if (event.key.code == sf::Keyboard::D) pacman.move("right", gameMap);
            }
        }

        if (!gameOver) {
            if (ghostTimer >= ghostSpeed) { 
                ghost1.moveTowardsPacman(pacman, gameMap);
                ghost2.moveTowardsPacman(pacman, gameMap);
                ghost3.moveTowardsPacman(pacman, gameMap);
                ghost4.moveTowardsPacman(pacman, gameMap);
                ghostTimer = 0.0f; 
            }

          
            if ((pacman.getX() == ghost1.getX() && pacman.getY() == ghost1.getY()) ||
                (pacman.getX() == ghost2.getX() && pacman.getY() == ghost2.getY()) ||
                (pacman.getX() == ghost3.getX() && pacman.getY() == ghost3.getY()) ||
                (pacman.getX() == ghost4.getX() && pacman.getY() == ghost4.getY())) {
                lives--;
                if (lives <= 0) {
                    gameOver = true;
                }
                else {
                    pacman = Pacman(1, 1); 
                }
            }
        }

        window.clear();
        gameMap.display(window);
        pacman.draw(window);
        ghost1.draw(window);
        ghost2.draw(window);
        ghost3.draw(window);
        ghost4.draw(window);
        drawUI(window, font, pacman.getScore(), lives);

        if (gameOver) {
            sf::Text gameOverText;
            gameOverText.setFont(font);
            gameOverText.setString("Game Over!\nFinal Score: " + std::to_string(pacman.getScore()));
            gameOverText.setCharacterSize(40);
            gameOverText.setFillColor(sf::Color::Red);
            gameOverText.setPosition(200.f, 300.f);
            window.draw(gameOverText);
        }

        window.display();
    }

    return 0;
}
