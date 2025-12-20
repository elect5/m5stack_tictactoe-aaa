/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - INTEGRATED SYSTEM                            ║
 * ║                 M5Stack Core2 with AAA Game Engine                           ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Complete game menu system with visual cards                              ║
 * ║  • Smooth transitions between menu and games                                ║
 * ║  • Particle effects and visual feedback                                    ║
 * ║  • Theme management with 8 built-in themes                                 ║
 * ║  • Haptic feedback and sound effects                                       ║
 * ║  • Battery monitoring and system status                                   ║
 * ║  • Multiple games: Tic-Tac-Toe, Tetris, Snake, Tilt Maze                   ║
 * ║  • Performance monitoring and optimization                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include <M5Core2.h>
#include <memory>
#include <string>

// Engine includes
#include "src/engine/GameEngine.h"
#include "src/menu/MenuManager.h"

// Game includes
#include "src/games/TicTacToeGame.h"
#include "src/games/TetrisGame.h"
#include "src/games/SnakeGame.h"
#include "src/games/TiltMazeGame.h"

// =============================================================================
// GLOBAL SYSTEMS
// =============================================================================

std::unique_ptr<GameEngine> gameEngine;
std::unique_ptr<MenuManager> menuManager;

// Current game instance
std::unique_ptr<IGame> currentGame;
std::string currentGameId;

// Application state
bool applicationRunning = true;
unsigned long lastFrameTime = 0;
float deltaTime = 0.0f;

// =============================================================================
// GAME MANAGEMENT
// =============================================================================

void launchGame(const std::string& gameId) {
    if (gameId.empty()) {
        return;
    }

    // Cleanup current game if any
    if (currentGame) {
        currentGame->cleanup();
        currentGame.reset();
    }

    currentGameId = gameId;

    // Create new game instance based on ID
    if (gameId == "tictactoe") {
        currentGame = std::make_unique<TicTacToeGame>(gameEngine.get());
    } else if (gameId == "tetris") {
        currentGame = std::make_unique<TetrisGame>(gameEngine.get());
    } else if (gameId == "snake") {
        currentGame = std::make_unique<SnakeGame>(gameEngine.get());
    } else if (gameId == "tiltmaze") {
        currentGame = std::make_unique<TiltMazeGame>(gameEngine.get());
    }

    // Initialize the new game
    if (currentGame) {
        if (!currentGame->initialize()) {
            // Failed to initialize game, return to menu
            Serial.println("Failed to initialize game: " + gameId);
            menuManager->returnToMenu(true);
            return;
        }

        Serial.println("Launched game: " + gameId);
    }
}

void cleanupCurrentGame() {
    if (currentGame) {
        currentGame->cleanup();
        currentGame.reset();
    }
    currentGameId.clear();
}

// =============================================================================
// APPLICATION LIFECYCLE
// =============================================================================

bool initializeApplication() {
    Serial.begin(115200);
    Serial.println("Initializing HIVE Games...");

    // Create game engine
    gameEngine = std::make_unique<GameEngine>();
    if (!gameEngine) {
        Serial.println("Failed to create game engine");
        return false;
    }

    // Initialize game engine
    EngineConfig config = GameEngine::getDefaultConfig();
    config.screenWidth = 320;
    config.screenHeight = 240;
    config.targetFPS = 40;
    config.performanceMonitoring = true;

    if (!gameEngine->initialize(config)) {
        Serial.println("Failed to initialize game engine");
        return false;
    }

    // Create menu manager
    menuManager = std::make_unique<MenuManager>(gameEngine.get());
    if (!menuManager) {
        Serial.println("Failed to create menu manager");
        return false;
    }

    // Initialize menu manager
    if (!menuManager->initialize()) {
        Serial.println("Failed to initialize menu manager");
        return false;
    }

    // Set up game launcher callback
    menuManager->setGameLauncherCallback(launchGame);

    // Register games with the menu system
    menuManager->registerGame({
        "tictactoe", "Tic-Tac-Toe", "Classic strategy game", "1.0",
        0x07FF, 0xF81F, 2, true, "Strategy", 2, true, 4.5f
    });

    menuManager->registerGame({
        "tetris", "Tetris", "Block stacking puzzle", "1.0",
        0xF800, 0xFFE0, 1, false, "Puzzle", 3, true, 4.8f
    });

    menuManager->registerGame({
        "snake", "Snake", "Classic arcade game", "1.0",
        0x07E0, 0x03E0, 1, false, "Arcade", 2, true, 4.2f
    });

    menuManager->registerGame({
        "tiltmaze", "Tilt Maze", "Motion-controlled puzzle", "1.0",
        0x841F, 0x881F, 1, false, "Physics", 4, true, 4.0f
    });

    // Start the application with menu
    menuManager->start();

    Serial.println("HIVE Games initialized successfully");
    return true;
}

void updateApplication() {
    // Calculate delta time
    unsigned long currentTime = millis();
    deltaTime = (currentTime - lastFrameTime) / 1000.0f;
    lastFrameTime = currentTime;

    // Cap delta time to prevent huge jumps
    if (deltaTime > 0.1f) {
        deltaTime = 0.1f;
    }

    // Update based on current state
    if (menuManager->isInMenu()) {
        // Update menu system
        menuManager->update(deltaTime);
    } else if (menuManager->isInGame() && currentGame) {
        // Update current game
        currentGame->update(deltaTime);

        // Check if game wants to return to menu
        if (currentGame->shouldReturnToMenu()) {
            menuManager->returnToMenu(true);
            cleanupCurrentGame();
        }
    }

    // Update engine systems
    if (gameEngine) {
        gameEngine->update(deltaTime);
    }
}

void renderApplication() {
    // Render based on current state
    if (menuManager->isInMenu()) {
        // Render menu system
        menuManager->render();
    } else if (menuManager->isInGame() && currentGame) {
        // Render current game
        currentGame->render();

        // Render menu overlay if visible
        if (menuManager->isMenuVisible()) {
            menuManager->render();
        }
    }

    // Show performance info if enabled
    if (gameEngine && gameEngine->getPerformanceStats().dropFrames) {
        auto& stats = gameEngine->getPerformanceStats();

        // Performance warning indicator
        int screenWidth, screenHeight;
        gameEngine->getScreenDimensions(screenWidth, screenHeight);

        if (gameEngine->getRenderingUtils()) {
            auto& sprite = gameEngine->getRenderingUtils()->getBackBuffer();
            sprite.setTextColor(0xF800); // Red
            sprite.setTextSize(1);
            sprite.drawString("⚠ LOW FPS", screenWidth - 80, screenHeight - 20);
        }
    }
}

void handleInput() {
    // Update M5Stack input
    M5.update();

    // Handle input based on current state
    if (menuManager->isInMenu() || menuManager->isMenuVisible()) {
        // Let menu manager handle input
        menuManager->handleInput();
    } else if (menuManager->isInGame() && currentGame) {
        // Check for menu toggle
        if (M5.BtnA.wasPressed() && M5.BtnB.isPressed()) {
            // Long press combo to show menu
            unsigned long pressTime = millis();
            while (M5.BtnA.isPressed() && M5.BtnB.isPressed() && (millis() - pressTime) < 1000) {
                M5.update();
                delay(10);
            }

            if (M5.BtnA.isPressed() && M5.BtnB.isPressed()) {
                menuManager->setMenuVisible(true);
                return;
            }
        }

        // Let game handle input
        currentGame->handleInput();
    }

    // Handle engine input
    if (gameEngine) {
        gameEngine->handleInput();
    }
}

void cleanupApplication() {
    Serial.println("Cleaning up HIVE Games...");

    // Cleanup current game
    cleanupCurrentGame();

    // Cleanup menu manager
    menuManager.reset();

    // Cleanup game engine
    if (gameEngine) {
        gameEngine->shutdown();
        gameEngine.reset();
    }

    Serial.println("HIVE Games cleaned up");
}

// =============================================================================
// MAIN APPLICATION LOOP
// =============================================================================

void setup() {
    // Initialize application
    if (!initializeApplication()) {
        Serial.println("Failed to initialize application");
        applicationRunning = false;
        return;
    }

    lastFrameTime = millis();
    Serial.println("HIVE Games started successfully");
}

void loop() {
    if (!applicationRunning) {
        delay(100);
        return;
    }

    try {
        // Update application logic
        updateApplication();

        // Render frame
        renderApplication();

        // Handle input
        handleInput();

        // Target ~40 FPS
        delay(25);

    } catch (...) {
        Serial.println("Application error occurred");
        applicationRunning = false;
    }
}

// =============================================================================
// UTILITY FUNCTIONS
// =============================================================================

// Battery monitoring
void checkBatteryLevel() {
    if (M5.Axp.GetBatVoltage() < 3.2f) {
        // Low battery warning
        Serial.println("LOW BATTERY WARNING");

        if (gameEngine && gameEngine->getRenderingUtils()) {
            auto& sprite = gameEngine->getRenderingUtils()->getBackBuffer();
            sprite.setTextColor(0xF800); // Red
            sprite.setTextSize(1);
            sprite.drawString("⚠ LOW BATTERY", 10, 220);
        }
    }
}

// Performance monitoring
void logPerformanceStats() {
    if (gameEngine && millis() % 5000 < 25) { // Every 5 seconds
        auto stats = gameEngine->getPerformanceStats();
        Serial.printf("Performance: FPS=%.1f, Particles=%d, Animations=%d, Memory=%d bytes\n",
                     stats.currentFPS, stats.particleCount, stats.animationCount, stats.memoryUsage);
    }
}