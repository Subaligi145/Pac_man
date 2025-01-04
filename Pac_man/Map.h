#ifndef MAP_H
#define MAP_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>

class Map {
public:
    Map(const std::string& filename) { loadFromFile(filename); }

    void display(sf::RenderWindow& window) const {
        for (size_t i = 0; i < layout.size(); ++i) {
            for (size_t j = 0; j < layout[i].size(); ++j) {
                sf::RectangleShape cell(sf::Vector2f(20.f, 20.f));
                cell.setPosition(j * 20.f, i * 20.f);
                if (layout[i][j] == 1) cell.setFillColor(sf::Color::Blue);
                else if (layout[i][j] == 0) cell.setFillColor(sf::Color::Black);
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

    const std::vector<std::vector<int>>& getLayout() const { return layout; }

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
                if (c == '0' || c == '1' || c == '2') row.push_back(c - '0');
            }
            layout.push_back(row);
        }
        file.close();
    }
};

#endif
