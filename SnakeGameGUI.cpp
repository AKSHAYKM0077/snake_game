/* Snake Game GUI using C++ and SFML
   Based on original console version by TheKittyKat and Nazim Nazari
   Converted to GUI by AI Assistant */

#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <iostream>

class SnakeGame {
private:
    // Window settings
    static const int WINDOW_WIDTH = 800;
    static const int WINDOW_HEIGHT = 600;
    static const int GRID_SIZE = 20;
    static const int CELL_SIZE = WINDOW_WIDTH / GRID_SIZE;
    
    // Game objects
    sf::RenderWindow window;
    sf::Font font;
    sf::Text scoreText;
    sf::Text gameOverText;
    sf::Text foodPositionText; // New: Show food position
    
    // Snake and food
    std::vector<sf::Vector2i> snake;
    sf::Vector2i food;
    sf::Vector2i direction;
    
    // Game state
    bool running;
    int score;
    float moveTimer;
    float moveDelay;
    
    // Random number generation
    std::random_device rd;
    std::mt19937 gen;
    std::uniform_int_distribution<> dis;
    
    // Colors
    sf::Color snakeColor = sf::Color::Green;
    sf::Color foodColor = sf::Color::Red;
    sf::Color backgroundColor = sf::Color(50, 50, 50);
    sf::Color gridColor = sf::Color(80, 80, 80);

public:
    SnakeGame() : 
        window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Snake Game - GUI Version"),
        gen(rd()),
        dis(0, GRID_SIZE - 1),
        running(true),
        score(0),
        moveTimer(0.0f),
        moveDelay(0.08f) {
        
        window.setFramerateLimit(60);
        
        // Load font
        if (!font.loadFromFile("arial.ttf")) {
            // Fallback to system font if arial.ttf not found
            std::cout << "Font not found, using system default" << std::endl;
        }
        
        // Setup text
        scoreText.setFont(font);
        scoreText.setCharacterSize(24);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition(10, 10);
        
        gameOverText.setFont(font);
        gameOverText.setCharacterSize(48);
        gameOverText.setFillColor(sf::Color::Red);
        gameOverText.setString("GAME OVER!\nPress R to Restart");
        gameOverText.setPosition(WINDOW_WIDTH/2 - 150, WINDOW_HEIGHT/2 - 50);
        
        // Setup food position text
        foodPositionText.setFont(font);
        foodPositionText.setCharacterSize(18);
        foodPositionText.setFillColor(sf::Color::Yellow);
        foodPositionText.setPosition(10, 40);
        
        initGame();
    }
    
    void initGame() {
        // Initialize snake at center
        snake.clear();
        snake.push_back(sf::Vector2i(GRID_SIZE/2, GRID_SIZE/2));
        snake.push_back(sf::Vector2i(GRID_SIZE/2, GRID_SIZE/2 + 1));
        snake.push_back(sf::Vector2i(GRID_SIZE/2, GRID_SIZE/2 + 2));
        
        // Initial direction (up)
        direction = sf::Vector2i(0, -1);
        
        // Generate first food
        generateFood();
        
        score = 0;
        running = true;
        moveTimer = 0.0f;
    }
    
    void generateFood() {
        int attempts = 0;
        const int maxAttempts = 100; // Prevent infinite loop
        
        std::cout << "=== GENERATING RANDOM FOOD ===" << std::endl;
        
        // Generate random food position within the grid
        do {
            food.x = dis(gen);
            food.y = dis(gen);
            attempts++;
            
            // If we can't find a free spot after many attempts, 
            // just place it anywhere (game is probably full anyway)
            if (attempts >= maxAttempts) {
                std::cout << "Warning: Could not find free spot after " << maxAttempts << " attempts" << std::endl;
                break;
            }
        } while (isSnakeBody(food.x, food.y));
        
        // Ensure food is within bounds
        food.x = std::max(0, std::min(food.x, GRID_SIZE - 1));
        food.y = std::max(0, std::min(food.y, GRID_SIZE - 1));
        
        // Final safety check - if food is still on snake, force it to a safe location
        if (isSnakeBody(food.x, food.y)) {
            std::cout << "Food spawned on snake - forcing to safe location" << std::endl;
            // Find any free spot by scanning the grid
            for (int x = 0; x < GRID_SIZE; x++) {
                for (int y = 0; y < GRID_SIZE; y++) {
                    if (!isSnakeBody(x, y)) {
                        food.x = x;
                        food.y = y;
                        std::cout << "Forced food to: (" << x << ", " << y << ")" << std::endl;
                        goto foodFound;
                    }
                }
            }
            // If still no spot, place at top-left corner
            food.x = 0;
            food.y = 0;
            std::cout << "Emergency food placement at (0, 0)" << std::endl;
        }
        
        foodFound:
        std::cout << "New food spawned at: (" << food.x << ", " << food.y << ") after " << attempts << " attempts" << std::endl;
        std::cout << "Food generation completed successfully!" << std::endl;
    }
    
    bool isSnakeBody(int x, int y) {
        for (const auto& segment : snake) {
            if (segment.x == x && segment.y == y) return true;
        }
        return false;
    }
    
    void handleInput() {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                running = false;
            }
            
            if (event.type == sf::Event::KeyPressed) {
                if (!running) {
                    if (event.key.code == sf::Keyboard::R) {
                        initGame();
                    }
                    continue;
                }
                
                switch (event.key.code) {
                    case sf::Keyboard::W:
                    case sf::Keyboard::Up:
                        if (direction.y == 0) direction = sf::Vector2i(0, -1);
                        break;
                    case sf::Keyboard::S:
                    case sf::Keyboard::Down:
                        if (direction.y == 0) direction = sf::Vector2i(0, 1);
                        break;
                    case sf::Keyboard::A:
                    case sf::Keyboard::Left:
                        if (direction.x == 0) direction = sf::Vector2i(-1, 0);
                        break;
                    case sf::Keyboard::D:
                    case sf::Keyboard::Right:
                        if (direction.x == 0) direction = sf::Vector2i(1, 0);
                        break;
                    case sf::Keyboard::F:
                        // Test key: Force generate new food
                        std::cout << "F key pressed - Testing food generation..." << std::endl;
                        generateFood();
                        break;
                }
            }
        }
    }
    
    void update(float deltaTime) {
        if (!running) return;
        
        moveTimer += deltaTime;
        if (moveTimer >= moveDelay) {
            moveTimer = 0.0f;
            moveSnake();
        }
        
        // Force immediate food respawn if needed (for instant response)
        static bool foodEatenThisFrame = false;
        if (foodEatenThisFrame) {
            foodEatenThisFrame = false;
            // Force a render update to show new food immediately
            render();
        }
    }
    
    void moveSnake() {
        // Calculate new head position
        sf::Vector2i newHead = snake[0] + direction;
        
        // Wall wrapping - snake goes through walls to opposite side
        if (newHead.x < 0) {
            newHead.x = GRID_SIZE - 1;
        } else if (newHead.x >= GRID_SIZE) {
            newHead.x = 0;
        }
        if (newHead.y < 0) {
            newHead.y = GRID_SIZE - 1;
        } else if (newHead.y >= GRID_SIZE) {
            newHead.y = 0;
        }
        
        // Check self collision
        if (isSnakeBody(newHead.x, newHead.y)) {
            gameOver();
            return;
        }
        
        // Add new head
        snake.insert(snake.begin(), newHead);
        
        // Check food collision
        if (newHead.x == food.x && newHead.y == food.y) {
            score += 10;
            std::cout << "=== FOOD EATEN! ===" << std::endl;
            std::cout << "Score: " << score << " Snake size: " << snake.size() << std::endl;
            std::cout << "Generating new food immediately..." << std::endl;
            
            // Generate new food immediately
            generateFood();
            
            // Verify food was generated
            std::cout << "New food position: (" << food.x << ", " << food.y << ")" << std::endl;
            
            // Force immediate visual update for instant food respawn
            render();
            
            // Increase speed more aggressively for faster gameplay
            moveDelay = std::max(0.03f, moveDelay - 0.01f);
            // Snake grows! (tail is NOT removed when food is eaten)
        } else {
            // Remove tail if no food eaten
            snake.pop_back();
        }
    }
    
    void gameOver() {
        running = false;
    }
    
    void render() {
        window.clear(backgroundColor);
        
        // Draw grid (optional)
        drawGrid();
        
        // Draw snake
        drawSnake();
        
        // Draw food
        drawFood();
        
        // Draw UI
        drawUI();
        
        window.display();
    }
    
    void drawGrid() {
        sf::RectangleShape line(sf::Vector2f(1, WINDOW_HEIGHT));
        line.setFillColor(gridColor);
        
        for (int x = 0; x <= WINDOW_WIDTH; x += CELL_SIZE) {
            line.setPosition(x, 0);
            window.draw(line);
        }
        
        line.setSize(sf::Vector2f(WINDOW_WIDTH, 1));
        for (int y = 0; y <= WINDOW_HEIGHT; y += CELL_SIZE) {
            line.setPosition(0, y);
            window.draw(line);
        }
    }
    
    void drawSnake() {
        sf::RectangleShape segment(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));
        segment.setFillColor(snakeColor);
        
        for (size_t i = 0; i < snake.size(); ++i) {
            // Make head slightly different
            if (i == 0) {
                segment.setFillColor(sf::Color::Yellow);
            } else {
                segment.setFillColor(snakeColor);
            }
            
            segment.setPosition(
                snake[i].x * CELL_SIZE + 1,
                snake[i].y * CELL_SIZE + 1
            );
            window.draw(segment);
        }
    }
    
    void drawFood() {
        // DEBUG: Print every time we try to draw food
        static int drawCount = 0;
        drawCount++;
        if (drawCount % 30 == 0) { // Print every 30 frames (twice per second)
            std::cout << "=== DRAWING FOOD ===" << std::endl;
            std::cout << "Frame: " << drawCount << std::endl;
            std::cout << "Food position: (" << food.x << ", " << food.y << ")" << std::endl;
            std::cout << "Food pixel position: (" << (food.x * CELL_SIZE) << ", " << (food.y * CELL_SIZE) << ")" << std::endl;
            std::cout << "Cell size: " << CELL_SIZE << std::endl;
        }
        
        // Make food more visible with a glow effect
        sf::CircleShape foodGlow(CELL_SIZE / 2 + 2);
        foodGlow.setFillColor(sf::Color(255, 100, 100, 100)); // Semi-transparent red glow
        foodGlow.setPosition(
            food.x * CELL_SIZE,
            food.y * CELL_SIZE
        );
        window.draw(foodGlow);
        
        // Main food circle
        sf::CircleShape foodShape(CELL_SIZE / 2 - 2);
        foodShape.setFillColor(foodColor);
        foodShape.setPosition(
            food.x * CELL_SIZE + 2,
            food.y * CELL_SIZE + 2
        );
        window.draw(foodShape);
        
        // Add a bright center to make it more visible
        sf::CircleShape foodCenter(CELL_SIZE / 4);
        foodCenter.setFillColor(sf::Color::White);
        foodCenter.setPosition(
            food.x * CELL_SIZE + CELL_SIZE/2 - CELL_SIZE/8,
            food.y * CELL_SIZE + CELL_SIZE/2 - CELL_SIZE/8
        );
        window.draw(foodCenter);
        
        std::cout << "Food drawing completed for frame " << drawCount << std::endl;
    }
    
    void drawUI() {
        scoreText.setString("Score: " + std::to_string(score));
        window.draw(scoreText);
        
        // Show food position
        foodPositionText.setString("Food: (" + std::to_string(food.x) + ", " + std::to_string(food.y) + ")");
        window.draw(foodPositionText);
        
        if (!running) {
            window.draw(gameOverText);
        }
    }
    
    void run() {
        sf::Clock clock;
        
        while (window.isOpen() && running) {
            float deltaTime = clock.restart().asSeconds();
            
            handleInput();
            update(deltaTime);
            render();
        }
        
        // Keep window open after game over
        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                }
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R) {
                    initGame();
                }
            }
            
            render();
        }
    }
};

int main() {
    try {
        std::cout << "Starting Snake Game..." << std::endl;
        std::cout << "Testing food generation..." << std::endl;
        
        SnakeGame game;
        
        std::cout << "Game initialized successfully!" << std::endl;
        std::cout << "Starting game loop..." << std::endl;
        
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        std::cout << "Make sure you have SFML installed and linked properly." << std::endl;
        std::cout << "Press any key to exit..." << std::endl;
        std::cin.get();
    }
    
    return 0;
} 