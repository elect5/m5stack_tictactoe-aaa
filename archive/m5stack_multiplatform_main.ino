/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    M5STACK AAA MULTI-GAME PLATFORM                          ║
 * ║                      Initial Release v1.0.0                                 ║
 * ║  Professional Gaming Suite for M5Stack Core2                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include <M5Core2.h>
#include <memory>
#include <vector>
#include <string>

// Game Engine Systems
#include "src/engine/GameEngine.h"
#include "src/menu/MenuManager.h"

// Individual Games
#include "src/games/TicTacToeGame.h"
#include "src/games/TetrisGame.h"

// =============================================================================
// GLOBAL SYSTEMS
// =============================================================================

GameEngine* gameEngine = nullptr;
MenuManager* menuManager = nullptr;
std::vector<std::unique_ptr<IGame>> games;

// Current game state
enum class SystemState {
    MENU,
    PLAYING,
    TRANSITION
} systemState = SystemState::MENU;

int currentGameIndex = -1;

// Screen settings
constexpr int SCREEN_WIDTH = 320;
constexpr int SCREEN_HEIGHT = 240;
constexpr int FPS = 60;

// Performance tracking
unsigned long lastFrameTime = 0;
int frameCount = 0;
float currentFPS = 0.0f;

// =============================================================================
// SETUP FUNCTION
// =============================================================================

void setup() {
    // Initialize M5Stack
    M5.begin();
    M5.Lcd.fillScreen(TFT_BLACK);

    // Set up the screen
    M5.Lcd.setRotation(1); // Landscape mode
    M5.Lcd.setTextSize(1);

    // Show boot screen
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(50, 80);
    M5.Lcd.println("AAA Gaming Platform");
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(100, 120);
    M5.Lcd.println("M5Stack Core2 Edition");
    M5.Lcd.setCursor(120, 140);
    M5.Lcd.println("v1.0.0");
    M5.Lcd.setCursor(80, 180);
    M5.Lcd.println("Loading...");

    delay(2000);

    // Initialize game engine
    gameEngine = new GameEngine();
    if (!gameEngine->initialize()) {
        M5.Lcd.fillScreen(TFT_RED);
        M5.Lcd.setTextColor(TFT_WHITE);
        M5.Lcd.setCursor(50, 100);
        M5.Lcd.println("ENGINE INIT ERROR");
        while (true) { delay(1000); }
    }

    // Initialize menu manager
    menuManager = new MenuManager(*gameEngine);

    // Create and register games
    setupGames();

    // Initialize menu system
    setupMenu();

    // Show success message
    M5.Lcd.fillScreen(TFT_BLACK);
    M5.Lcd.setTextColor(TFT_GREEN);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(80, 80);
    M5.Lcd.println("System Ready!");
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(60, 140);
    M5.Lcd.print("Games Loaded: ");
    M5.Lcd.println(games.size());
    M5.Lcd.setCursor(40, 160);
    M5.Lcd.println("Touch to begin...");

    systemState = SystemState::MENU;
    lastFrameTime = millis();
}

// =============================================================================
// GAME SETUP
// =============================================================================

void setupGames() {
    // Create Tic-Tac-Toe game
    auto tictactoe = std::make_unique<TicTacToeGame>();
    if (tictactoe->initialize()) {
        games.push_back(std::move(tictactoe));
        Serial.println("Tic-Tac-Toe loaded successfully");
    } else {
        Serial.println("Failed to load Tic-Tac-Toe");
    }

    // Create Tetris game
    auto tetris = std::make_unique<TetrisGame>();
    if (tetris->initialize()) {
        games.push_back(std::move(tetris));
        Serial.println("Tetris loaded successfully");
    } else {
        Serial.println("Failed to load Tetris");
    }

    // Note: Snake and Tilt-Maze can be added later when their implementations are ready
    Serial.printf("Total games loaded: %d\n", games.size());
}

void setupMenu() {
    if (!menuManager) return;

    // Add games to menu
    for (size_t i = 0; i < games.size(); ++i) {
        auto metadata = games[i]->getMetadata();
        menuManager->addGame(metadata);
    }

    menuManager->initialize();
    Serial.println("Menu system initialized");
}

// =============================================================================
// MAIN LOOP
// =============================================================================

void loop() {
    // Update M5Stack
    M5.update();

    // Calculate delta time
    unsigned long currentTime = millis();
    float deltaTime = (currentTime - lastFrameTime) / 1000.0f;
    lastFrameTime = currentTime;

    // Update FPS counter
    frameCount++;
    if (frameCount >= 30) {
        currentFPS = frameCount / (deltaTime * 30.0f);
        frameCount = 0;
    }

    // Main state machine
    switch (systemState) {
        case SystemState::MENU:
            updateMenu(deltaTime);
            renderMenu();
            break;

        case SystemState::PLAYING:
            updateGame(deltaTime);
            renderGame();
            break;

        case SystemState::TRANSITION:
            handleTransition();
            break;
    }

    // Maintain frame rate
    delay(1000 / FPS);
}

// =============================================================================
// MENU FUNCTIONS
// =============================================================================

void updateMenu(float deltaTime) {
    if (menuManager) {
        menuManager->update(deltaTime);

        // Check for game selection
        int selectedGame = menuManager->getSelectedGame();
        if (selectedGame >= 0 && selectedGame < games.size()) {
            if (selectedGame != currentGameIndex) {
                startGame(selectedGame);
            }
        }
    }

    // Handle back button (Button C)
    if (M5.BtnC.wasPressed()) {
        if (currentGameIndex >= 0) {
            returnToMenu();
        }
    }
}

void renderMenu() {
    if (menuManager) {
        menuManager->render();
    }

    // Render FPS counter (for debugging)
    renderFPS();
}

void renderFPS() {
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(5, 5);
    M5.Lcd.printf("FPS: %.1f", currentFPS);
}

// =============================================================================
// GAME FUNCTIONS
// =============================================================================

void updateGame(float deltaTime) {
    if (currentGameIndex >= 0 && currentGameIndex < games.size()) {
        games[currentGameIndex]->update(deltaTime);
    }
}

void renderGame() {
    if (currentGameIndex >= 0 && currentGameIndex < games.size()) {
        games[currentGameIndex]->render();
    }

    // Render FPS counter
    renderFPS();

    // Show back button hint
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(5, SCREEN_HEIGHT - 20);
    M5.Lcd.println("Press C for menu");
}

void startGame(int gameIndex) {
    if (gameIndex >= 0 && gameIndex < games.size()) {
        currentGameIndex = gameIndex;
        systemState = SystemState::PLAYING;

        // Initialize the selected game
        games[gameIndex]->initialize();

        Serial.printf("Starting game: %s\n", games[gameIndex]->getMetadata().name.c_str());
    }
}

void returnToMenu() {
    if (currentGameIndex >= 0) {
        games[currentGameIndex]->cleanup();
    }

    currentGameIndex = -1;
    systemState = SystemState::MENU;

    Serial.println("Returned to menu");
}

// =============================================================================
// TRANSITION HANDLING
// =============================================================================

void handleTransition() {
    // Handle any transition animations or loading screens
    systemState = SystemState::MENU;
}

// =============================================================================
// UTILITY FUNCTIONS
// =============================================================================

void printSystemInfo() {
    Serial.println("=== M5Stack AAA Gaming Platform ===");
    Serial.printf("Version: 1.0.0\n");
    Serial.printf("Screen: %dx%d\n", SCREEN_WIDTH, SCREEN_HEIGHT);
    Serial.printf("Games: %d\n", games.size());
    Serial.printf("FPS Target: %d\n", FPS);
    Serial.printf("Free Heap: %d bytes\n", ESP.getFreeHeap());
    Serial.printf("PSRAM Size: %d bytes\n", ESP.getPsramSize());
    Serial.println("================================");
}