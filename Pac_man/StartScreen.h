#ifndef START_SCREEN_H
#define START_SCREEN_H

#include <SFML/Graphics.hpp>

class StartScreen {
public:
    StartScreen() {
        if (!font.loadFromFile("C:\\Users\\berka\\Desktop\\DejaVuSans-Bold.ttf")) {
            throw std::runtime_error("Error: Could not load font for Start Screen!");
        }

        titleText.setFont(font);
        titleText.setString("Pacman Game");
        titleText.setCharacterSize(50);
        titleText.setFillColor(sf::Color::Yellow);
        titleText.setStyle(sf::Text::Bold | sf::Text::Italic);
        titleText.setPosition((800.f - titleText.getLocalBounds().width) / 2.f, 200.f);

        promptText.setFont(font);
        promptText.setString("Press Enter to Start");
        promptText.setCharacterSize(30);
        promptText.setFillColor(sf::Color::White);
        promptText.setPosition((800.f - promptText.getLocalBounds().width) / 2.f, 400.f);

        background.setSize(sf::Vector2f(800.f, 800.f));
        background.setFillColor(sf::Color::Black);

    }

    void display(sf::RenderWindow& window) {
        window.clear();
        window.draw(background);
        window.draw(titleText);
        window.draw(promptText);
        window.display();
    }

private:
    sf::Font font;
    sf::Text titleText;
    sf::Text promptText;
    sf::RectangleShape background;
};

#endif
