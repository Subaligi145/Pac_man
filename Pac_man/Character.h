#ifndef CHARACTER_H
#define CHARACTER_H

#include <SFML/Graphics.hpp>
#include "Map.h"
#include <vector>
#include <string>

class Character {
public:
    Character(int x, int y, sf::Color color) : x(x), y(y), color(color) {}

    virtual void move(const std::string& direction, const Map& gameMap) {
        int dx = 0, dy = 0;
        if (direction == "up") dx = -1;
        else if (direction == "down") dx = 1;
        else if (direction == "left") dy = -1;
        else if (direction == "right") dy = 1;

        int newX = x + dx, newY = y + dy;
        const auto& layout = gameMap.getLayout();
        if (newX >= 0 && newX < layout.size() && newY >= 0 && newY < layout[0].size() &&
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
        if (gameMap.collect(x, y)) ++score;
    }

    int getScore() const { return score; }

private:
    int score;
};

class Ghost : public Character {
public:
    Ghost(int x, int y, sf::Color color) : Character(x, y, color) {}

    void moveTowardsPacman(const Pacman& pacman, const Map& gameMap) {
        const auto& layout = gameMap.getLayout();

        int pacX = pacman.getX();
        int pacY = pacman.getY();

        // Pacman'i ayný satýrda görme
        if (x == pacX) {
            int dir = (pacY > y) ? 1 : -1;
            for (int i = y + dir; i != pacY; i += dir) {
                if (layout[x][i] == 1) return; // Arada duvar var, görmüyor
            }
            y += dir; // Hareket et
            return;
        }

        // Pacman'i ayný sütunda görme
        if (y == pacY) {
            int dir = (pacX > x) ? 1 : -1;
            for (int i = x + dir; i != pacX; i += dir) {
                if (layout[i][y] == 1) return; // Arada duvar var, görmüyor
            }
            x += dir; // Hareket et
            return;
        }

        // Pacman'i göremiyorsa rastgele hareket et
        randomMove(gameMap);
    }

    void randomMove(const Map& gameMap) {
        const auto& layout = gameMap.getLayout();
        const std::vector<std::pair<int, int>> directions = {
            {0, -1}, {0, 1}, {-1, 0}, {1, 0}
        };

        for (int i = 0; i < 4; ++i) {
            int randIndex = rand() % directions.size();
            int newX = x + directions[randIndex].first;
            int newY = y + directions[randIndex].second;

            if (newX >= 0 && newX < layout.size() &&
                newY >= 0 && newY < layout[0].size() &&
                layout[newX][newY] != 1) {
                x = newX;
                y = newY;
                return;
            }
        }
    }
};

 


#endif
