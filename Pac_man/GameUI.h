#ifndef GAMEUI_H
#define GAMEUI_H

#include <SFML/Graphics.hpp>
#include <string>

void drawUI(sf::RenderWindow& window, const sf::Font& font, int score, int lives) {
    sf::RectangleShape uiBackground(sf::Vector2f(800.f, 50.f));
    uiBackground.setFillColor(sf::Color(0, 0, 0, 200));
    window.draw(uiBackground);

    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setString("Score: " + std::to_string(score));
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10.f, 10.f);
    window.draw(scoreText);

    sf::Text livesText;
    livesText.setFont(font);
    livesText.setString("Lives: " + std::to_string(lives));
    livesText.setCharacterSize(20);
    livesText.setFillColor(sf::Color::White);
    livesText.setPosition(200.f, 10.f);
    window.draw(livesText);
}

#endif
