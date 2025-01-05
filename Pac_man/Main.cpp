#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

// Skor yapýsý ve iþlemleri
struct PlayerScore {
    std::string username;
    int score;

    bool operator<(const PlayerScore& other) const {
        return score > other.score; // Skor sýralamasý büyükten küçüðe
    }
};

void saveScore(const std::string& username, int score) {
    std::ofstream file("scores.txt", std::ios::app);
    if (file.is_open()) {
        file << username << " " << score << std::endl;
        file.close();
    }
}

std::vector<PlayerScore> loadScores() {
    std::vector<PlayerScore> scores;
    std::ifstream file("scores.txt");
    if (file.is_open()) {
        std::string username;
        int score;
        while (file >> username >> score) {
            scores.push_back({ username, score });
        }
        file.close();
    }
    return scores;
}

void displayScores(sf::RenderWindow& window, sf::Font& font, const std::vector<PlayerScore>& scores) {
    window.clear();

    sf::Text title("Game Over! Top 10 Scores", font, 36);
    title.setFillColor(sf::Color::White);
    title.setPosition(100.f, 50.f);
    window.draw(title);

    for (size_t i = 0; i < std::min(scores.size(), size_t(10)); ++i) {
        sf::Text scoreText(std::to_string(i + 1) + ". " + scores[i].username + ": " + std::to_string(scores[i].score), font, 24);
        scoreText.setFillColor(sf::Color::Yellow);
        scoreText.setPosition(200.f, 100.f + i * 30.f);
        window.draw(scoreText);
    }

    sf::Text exitText("Press Enter to Exit or Esc to Restart", font, 24);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(200.f, 500.f);
    window.draw(exitText);

    window.display();
}

// Baþlangýç ekranýný göster
void displayStartScreen(sf::RenderWindow& window, sf::Font& font) {
    window.clear();

    // Baþlýk
    sf::Text title("Pacman Game", font, 48);
    title.setFillColor(sf::Color::Yellow);
    title.setPosition(250.f, 150.f);
    window.draw(title);

    // Oyuna baþlama yazýsý
    sf::Text startText("Press Enter to Start", font, 24);
    startText.setFillColor(sf::Color::White);
    startText.setPosition(280.f, 300.f);
    window.draw(startText);

    window.display();
}

// Harita sýnýfý
class Map {
public:
    Map(const std::string& filename) : filename(filename), totalFood(0) {
        loadFromFile();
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

    bool isWall(int x, int y) const {
        if (x < 0 || y < 0 || x >= static_cast<int>(layout.size()) || y >= static_cast<int>(layout[0].size()))
            return true;
        return layout[x][y] == 1;
    }

    bool collect(int x, int y) {
        if (x >= 0 && y >= 0 && x < static_cast<int>(layout.size()) && y < static_cast<int>(layout[0].size()) && layout[x][y] == 2) {
            layout[x][y] = 0; // Beyaz noktayý sil
            totalFood--;
            return true;
        }
        return false;
    }

    int getTotalFood() const {
        return totalFood;
    }

private:
    std::vector<std::vector<int>> layout;
    std::string filename;
    int totalFood;

    void loadFromFile() {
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
                    if (c == '2') totalFood++; // Yiyecekleri say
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

// Pacman sýnýfý
class Pacman : public Character {
public:
    Pacman(int x, int y) : Character(x, y, sf::Color::Yellow), lives(3), score(0), lostLife(false), invincibilityTimer(0.f), invincibilityDuration(3.f) {}

    void move(const std::string& direction, Map& gameMap) {
        int dx = 0, dy = 0;
        if (direction == "up") dx = -1;
        else if (direction == "down") dx = 1;
        else if (direction == "left") dy = -1;
        else if (direction == "right") dy = 1;

        int newX = x + dx;
        int newY = y + dy;

        if (!gameMap.isWall(newX, newY)) {
            x = newX;
            y = newY;

            // Eðer beyaz bir noktaya gelirse
            if (gameMap.collect(x, y)) {
                score += 10;
            }
        }
    }

    int getLives() const { return lives; }
    int getScore() const { return score; }

    void loseLife() {
        if (lives > 0 && invincibilityTimer <= 0.f) {  // Can kaybý sadece dokunulmazlýk süresi yoksa olsun
            --lives;
            lostLife = true;
            invincibilityTimer = invincibilityDuration;  // Dokunulmazlýk süresini baþlat
        }
    }

    void resetLifeFlag() { lostLife = false; } // Çarpýþma sonrasý flag'i sýfýrlýyoruz

    void update(float deltaTime) {
        // Dokunulmazlýk süresi azaltýlýyor
        if (invincibilityTimer > 0.f) {
            invincibilityTimer -= deltaTime;
        }
    }

private:
    int lives;
    int score;
    bool lostLife;  // Her çarpýþmada can kaybý yalnýzca bir kez olsun diye flag ekledik
    float invincibilityTimer;  // Dokunulmazlýk süresi
    const float invincibilityDuration;  // Dokunulmazlýk süresinin uzunluðu (saniye)
};

// Ghost sýnýfý
class Ghost : public Character {
public:
    Ghost(int x, int y, sf::Color color) : Character(x, y, color) {}

    void moveTowardsPacman(int pacmanX, int pacmanY, const Map& gameMap) {
        int dx = 0, dy = 0;

        if (pacmanX > x) dx = 1;
        else if (pacmanX < x) dx = -1;

        if (pacmanY > y) dy = 1;
        else if (pacmanY < y) dy = -1;

        int newX = x + dx;
        int newY = y + dy;

        if (!gameMap.isWall(newX, newY)) {
            x = newX;
            y = newY;
        }
    }

    void randomMove(const Map& gameMap) {
        const std::vector<std::string> directions = { "up", "down", "left", "right" };
        std::string direction = directions[rand() % directions.size()];

        int dx = 0, dy = 0;
        if (direction == "up") dx = -1;
        else if (direction == "down") dx = 1;
        else if (direction == "left") dy = -1;
        else if (direction == "right") dy = 1;

        int newX = x + dx;
        int newY = y + dy;

        if (!gameMap.isWall(newX, newY)) {
            x = newX;
            y = newY;
        }
    }
};

void displayGameOverScreen(sf::RenderWindow& window, sf::Font& font, int score) {
    window.clear();

    // Game Over baþlýðý
    sf::Text gameOverText("Game Over", font, 48);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(300.f, 200.f);
    window.draw(gameOverText);

    // Skor bilgisi
    sf::Text scoreText("Your Score: " + std::to_string(score), font, 36);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(300.f, 300.f);
    window.draw(scoreText);

    // "Enter" ile çýkýþ veya "Esc" ile yeniden baþlama yazýsý
    sf::Text exitText("Press Enter to Exit or Esc to Restart", font, 24);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(200.f, 400.f);
    window.draw(exitText);

    window.display();
}

int main() {
    srand(static_cast<unsigned>(time(0)));
    sf::RenderWindow window(sf::VideoMode(800, 800), "Pacman Game");

    sf::Font font;
    if (!font.loadFromFile("C:\\Users\\berka\\Desktop\\DejaVuSans-Bold.ttf")) {
        return -1;
    }
    // Baþlangýç ekraný
    bool gameStarted = false;
    while (window.isOpen() && !gameStarted) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Enter) {
                    gameStarted = true;
                }
            }
        }

        // Baþlangýç ekranýný göster
        displayStartScreen(window, font);
    }

    // Kullanýcýdan isim al
    std::string username;
    sf::Text inputText;
    inputText.setFont(font);
    inputText.setCharacterSize(24);
    inputText.setFillColor(sf::Color::White);
    inputText.setPosition(200.f, 200.f);

    bool usernameEntered = false;

    // Oyun penceresinde kullanýcý adýný alma
    while (window.isOpen() && !usernameEntered) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode == 13) {  // Enter tuþuna basýldýðýnda
                    username = inputText.getString();
                    usernameEntered = true;
                }
                else if (event.text.unicode == 8) {  // Backspace tuþuna basýldýðýnda
                    std::string currentText = inputText.getString();
                    if (!currentText.empty()) {
                        currentText.pop_back();
                        inputText.setString(currentText);
                    }
                }
                else if (event.text.unicode < 128) {
                    inputText.setString(inputText.getString() + static_cast<char>(event.text.unicode));
                }
            }
        }

        window.clear();
        sf::Text prompt("Enter Usermane:", font, 24);
        prompt.setFillColor(sf::Color::White);
        prompt.setPosition(200.f, 150.f);
        window.draw(prompt);
        window.draw(inputText);
        window.display();
    }

    // Harita yükle
    Map gameMap("map.txt");

    // Pacman ve Ghost'larý baþlat
    Pacman pacman(2, 2);
    std::vector<Ghost> ghosts = {
        Ghost(5, 5, sf::Color::Red),
        Ghost(10, 10, sf::Color::Cyan),
        Ghost(15, 15, sf::Color::Magenta),
        Ghost(20, 20, sf::Color::Green),
        Ghost(25, 25, sf::Color::Blue),
        Ghost(30, 30, sf::Color::White)
    };

    // Oyun döngüsü
    sf::Clock clock;
    float ghostSpeed = 1.0f;
    bool gameOver = false;

    while (window.isOpen() && !gameOver) {
        float deltaTime = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::W) pacman.move("up", gameMap);
                else if (event.key.code == sf::Keyboard::S) pacman.move("down", gameMap);
                else if (event.key.code == sf::Keyboard::A) pacman.move("left", gameMap);
                else if (event.key.code == sf::Keyboard::D) pacman.move("right", gameMap);
            }
        }

        // Dokunulmazlýk süresi güncellemesi
        pacman.update(deltaTime);

        // Ghost'larýn hareketi
        static float ghostTimer = 0;
        ghostTimer += deltaTime;

        if (ghostTimer >= ghostSpeed) {
            for (auto& ghost : ghosts) {
                if (std::abs(ghost.getX() - pacman.getX()) <= 5 &&
                    std::abs(ghost.getY() - pacman.getY()) <= 5) {
                    ghost.moveTowardsPacman(pacman.getX(), pacman.getY(), gameMap);
                }
                else {
                    ghost.randomMove(gameMap);
                }
            }
            ghostTimer = 0;
        }

        // Ghost-Pacman çarpýþma kontrolü
        for (const auto& ghost : ghosts) {
            if (ghost.getX() == pacman.getX() && ghost.getY() == pacman.getY()) {
                pacman.loseLife();
                if (pacman.getLives() == 0) {
                    gameOver = true;
                    // Skoru kaydediyoruz
                    saveScore(username, pacman.getScore());
                    break;
                }
            }
        }

        // Tüm yiyecekler toplandýysa oyunu bitir
        if (gameMap.getTotalFood() == 0) {
            gameOver = true;
            // Skoru kaydediyoruz
            saveScore(username, pacman.getScore());
        }

        // Çizim iþlemleri
        window.clear();
        gameMap.display(window);
        pacman.draw(window);
        for (const auto& ghost : ghosts) {
            ghost.draw(window);
        }

        sf::Text statsText("Lives: " + std::to_string(pacman.getLives()) + " Score: " + std::to_string(pacman.getScore()), font, 24);
        statsText.setFillColor(sf::Color::White);
        statsText.setPosition(10.f, 10.f);
        window.draw(statsText);

        window.display();
    }

    // Oyun sonu ekraný ve yüksek skorlarý göster
    std::vector<PlayerScore> scores = loadScores();
    displayGameOverScreen(window, font, pacman.getScore());
    displayScores(window, font, scores);

    // Enter tuþuna basýlmasýný bekliyoruz
    bool exitPressed = false;
    while (!exitPressed) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Enter) {
                    exitPressed = true;
                }
                if (event.key.code == sf::Keyboard::Escape) {
                    // Oyunun baþýna dön
                    exitPressed = true;
                    gameStarted = false; // Baþlangýç ekranýna geri dön
                }
            }
        }
    }

    // Baþlangýç ekranýný göster
    while (window.isOpen() && !gameStarted) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Enter) {
                    gameStarted = true;
                }
            }
        }

        // Baþlangýç ekranýný göster
        displayStartScreen(window, font);
    }

    return 0;
}