#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "StartScreen.h"

int main() {
    srand(static_cast<unsigned>(time(0)));
    sf::RenderWindow window(sf::VideoMode(800,800), "Pacman Game");

    StartScreen startScreen;

    bool startGame = false;
    while (!startGame && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                startGame = true;
            }
        }

        startScreen.display(window);
    }

    class Map {
    public:
        Map(const std::string& filename) {
            loadFromFile(filename);
        }

        void display(sf::RenderWindow& window) {
            for (size_t i = 0; i < layout.size(); ++i) {
                for (size_t j = 0; j < layout[i].size(); ++j) {
                    sf::RectangleShape cell(sf::Vector2f(20.f, 20.f));
                    cell.setPosition(j * 20.f, i * 20.f);
                    if (layout[i][j] == 1) {
                        cell.setFillColor(sf::Color::Blue);
                    }
                    else if (layout[i][j] == 0) {
                        cell.setFillColor(sf::Color::Black);
                    }
                    window.draw(cell);

                    if (layout[i][j] == 2) {
                        sf::CircleShape collectible(5.f);
                        collectible.setPosition(j * 20.f + 7.5f, i * 20.f + 7.5f);
                        collectible.setFillColor(sf::Color::White);
                        window.draw(collectible);
                    }
                }
            }
        }

        bool collect(int x, int y) {
            if (layout[x][y] == 2) {
                layout[x][y] = 0;
                return true;
            }
            return false;
        }

        const std::vector<std::vector<int>>& getLayout() const {
            return layout;
        }

    private:
        std::vector<std::vector<int>> layout;

        void loadFromFile(const std::string& filename) {
            std::ifstream file(filename);
            if (!file.is_open()) {
                std::cerr << "Error: Could not open file " << filename << std::endl;
                return;
            }

            std::string line;
            while (std::getline(file, line)) {
                std::vector<int> row;
                for (char c : line) {
                    if (c == '0' || c == '1' || c == '2') {
                        row.push_back(c - '0');
                    }
                }
                layout.push_back(row);
            }

            file.close();
        }
    };

    class Character {
    public:
        Character(int x, int y, sf::Color color) : x(x), y(y), color(color) {}

        virtual void move(const std::string& direction, const Map& gameMap) {
            int dx = 0, dy = 0;
            if (direction == "up") dx = -1;
            else if (direction == "down") dx = 1;
            else if (direction == "left") dy = -1;
            else if (direction == "right") dy = 1;

            int newX = x + dx;
            int newY = y + dy;

            const auto& layout = gameMap.getLayout();
            if (newX >= 0 && newX < layout.size() &&
                newY >= 0 && newY < layout[0].size() &&
                layout[newX][newY] != 1) {
                x = newX;
                y = newY;
            }
        }

        virtual void draw(sf::RenderWindow& window) const {
            sf::CircleShape shape(10.f);
            shape.setPosition(y * 20.f, x * 20.f);
            shape.setFillColor(color);
            window.draw(shape);
        }

        int getX() const { return x; }
        int getY() const { return y; }

    protected:
        int x, y;
        sf::Color color;
    };

    class Pacman : public Character {
    public:
        Pacman(int x, int y) : Character(x, y, sf::Color::Yellow), score(0) {}

        void move(const std::string& direction, Map& gameMap) {
            Character::move(direction, gameMap);
            if (gameMap.collect(x, y)) {
                ++score;
            }
        }

        int getScore() const { return score; }

    private:
        int score;
    };

    class Ghost : public Character {
    public:
        Ghost(int x, int y, sf::Color color) : Character(x, y, color) {}

        void randomMove(const Map& gameMap, float deltaTime, float& timer, float speed) {
            timer += deltaTime;
            if (timer >= speed) {
                const std::vector<std::string> directions = { "up", "down", "left", "right" };
                move(directions[rand() % directions.size()], gameMap);
                timer = 0;
            }
        }
    };

    Map gameMap("map.txt");
    Pacman pacman(2, 2);

    Ghost ghost1(3, 3, sf::Color::Red);
    Ghost ghost2(5, 5, sf::Color::Cyan);
    Ghost ghost3(7, 7, sf::Color::Magenta);

    float ghost1Timer = 0, ghost2Timer = 0, ghost3Timer = 0;
    float ghostSpeed = 0.5f;

    sf::Clock clock;

    sf::Font font;
    if (!font.loadFromFile("C:\\Users\\berka\\Desktop\\DejaVuSans-Bold.ttf")) {
        std::cerr << "Error: Could not load font from fonts/DejaVuSans-Bold.ttf!" << std::endl;
        return -1;
    }

    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::W) pacman.move("up", gameMap);
                else if (event.key.code == sf::Keyboard::S) pacman.move("down", gameMap);
                else if (event.key.code == sf::Keyboard::A) pacman.move("left", gameMap);
                else if (event.key.code == sf::Keyboard::D) pacman.move("right", gameMap);
            }
        }

        ghost1.randomMove(gameMap, deltaTime, ghost1Timer, ghostSpeed);
        ghost2.randomMove(gameMap, deltaTime, ghost2Timer, ghostSpeed);
        ghost3.randomMove(gameMap, deltaTime, ghost3Timer, ghostSpeed);

        window.clear();
        gameMap.display(window);
        pacman.draw(window);
        ghost1.draw(window);
        ghost2.draw(window);
        ghost3.draw(window);

        sf::RectangleShape scoreBackground(sf::Vector2f(220.f, 50.f));
        scoreBackground.setFillColor(sf::Color(0, 0, 0, 200));
        scoreBackground.setOutlineThickness(2.f);
        scoreBackground.setOutlineColor(sf::Color::Yellow);
        scoreBackground.setPosition(5.f, 5.f);

        sf::Text scoreText;
        scoreText.setFont(font);
        scoreText.setString("Score: " + std::to_string(pacman.getScore()));
        scoreText.setCharacterSize(24);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setStyle(sf::Text::Bold | sf::Text::Italic);
        scoreText.setPosition(20.f, 15.f);

        window.draw(scoreBackground);
        window.draw(scoreText);
        window.display();
    }

    return 0;
}
