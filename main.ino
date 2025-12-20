/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    MAIN APPLICATION - ENGINE INTEGRATION                 ║
 * ║                     HiveEngine Unified Architecture                       ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Entry point for M5Stack Core2 using the unified game engine             ║
 * ║  Demonstrates IGame interface integration with TicTacToeGame            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include <M5Core2.h>
#include "games/TicTacToeGame.h"

// Global game instance
std::unique_ptr<TicTacToeGame> game;
HiveEngine::GameManager* gameManager = nullptr;

// Performance tracking
unsigned long lastFrameTime = 0;
float currentFPS = 0.0f;
unsigned long frameCount = 0;
unsigned long fpsUpdateTime = 0;

// Application state
bool initialized = false;
String lastError = "";

// ============================================================================
// SETUP AND INITIALIZATION
// ============================================================================

void setup() {
    // Initialize M5Stack
    M5.begin();
    M5.Lcd.setRotation(1);

    // Clear screen and show initialization
    M5.Lcd.fillScreen(TFT_BLACK);
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.setTextSize(2);
    M5.Lcd.drawString("HIVE ENGINE", 70, 80);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawString("Initializing...", 110, 120);

    // Seed random generator
    randomSeed(analogRead(0) + millis());

    // Initialize the unified game manager
    try {
        // Get singleton instance
        gameManager = &HiveEngine::GameManager::getInstance();

        // Initialize game manager with configuration
        if (!gameManager->initialize("/game_config.json")) {
            lastError = "GameManager initialization failed";
            showError(lastError);
            return;
        }

        // Create TicTacToe game instance
        game = std::make_unique<TicTacToeGame>();

        // Register the game with the manager
        HiveEngine::GameMetadata metadata = game->getMetadata();
        bool registered = gameManager->registerGame(metadata, []() -> std::unique_ptr<HiveEngine::IGame> {
            return std::make_unique<TicTacToeGame>();
        });

        if (!registered) {
            lastError = "Failed to register TicTacToe game";
            showError(lastError);
            return;
        }

        // Launch the game
        if (!gameManager->launchGame(metadata.id)) {
            lastError = "Failed to launch TicTacToe game";
            showError(lastError);
            return;
        }

        // Initialize game
        if (!game->initialize()) {
            lastError = "Game initialization failed";
            showError(lastError);
            return;
        }

        // Show success message briefly
        M5.Lcd.fillScreen(TFT_BLACK);
        M5.Lcd.setTextColor(TFT_GREEN);
        M5.Lcd.setTextSize(2);
        M5.Lcd.drawString("READY!", 110, 100);
        M5.Lcd.setTextSize(1);
        M5.Lcd.setTextColor(TFT_WHITE);
        M5.Lcd.drawString("Starting game...", 90, 140);

        delay(1000);

        initialized = true;
        lastFrameTime = millis();
        fpsUpdateTime = millis();

    } catch (const std::exception& e) {
        lastError = "Exception during initialization: ";
        lastError += e.what();
        showError(lastError);
        return;
    } catch (...) {
        lastError = "Unknown exception during initialization";
        showError(lastError);
        return;
    }
}

// ============================================================================
// MAIN GAME LOOP
// ============================================================================

void loop() {
    // Calculate delta time
    unsigned long currentTime = millis();
    float deltaTime = (currentTime - lastFrameTime) / 1000.0f;
    lastFrameTime = currentTime;

    // Cap delta time to prevent huge jumps
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    if (!initialized) {
        // Show error screen if initialization failed
        loopError();
        return;
    }

    try {
        // Update game manager
        gameManager->update();

        // Update and render game if it's the current game
        HiveEngine::IGame* currentGame = gameManager->getCurrentGame();
        if (currentGame && game.get() == currentGame) {
            // Update game logic
            currentGame->update(deltaTime);

            // Render game
            currentGame->render();

            // Update FPS counter
            updateFPS(deltaTime);

            // Show FPS in debug mode (optional)
            #ifdef DEBUG_FPS
            drawDebugInfo();
            #endif
        }

        // Target ~40 FPS (25ms per frame)
        unsigned long frameTime = millis() - currentTime;
        if (frameTime < 25) {
            delay(25 - frameTime);
        }

    } catch (const std::exception& e) {
        lastError = "Exception during game loop: ";
        lastError += e.what();
        showError(lastError);
        delay(1000);
    } catch (...) {
        lastError = "Unknown exception during game loop";
        showError(lastError);
        delay(1000);
    }
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

void updateFPS(float deltaTime) {
    frameCount++;

    unsigned long currentTime = millis();
    if (currentTime - fpsUpdateTime >= 1000) {
        currentFPS = frameCount;
        frameCount = 0;
        fpsUpdateTime = currentTime;
    }
}

void showError(const String& error) {
    M5.Lcd.fillScreen(TFT_BLACK);
    M5.Lcd.setTextColor(TFT_RED);
    M5.Lcd.setTextSize(2);
    M5.Lcd.drawString("ERROR", 110, 60);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(TFT_WHITE);

    // Word wrap for long error messages
    int maxWidth = 280;
    int x = 20;
    int y = 100;
    String word = "";
    String line = "";

    for (int i = 0; i < error.length(); i++) {
        char c = error.charAt(i);
        if (c == ' ' || i == error.length() - 1) {
            if (i == error.length() - 1) word += c;

            if (line.length() + word.length() > maxWidth / 6) { // Approximate character width
                M5.Lcd.drawString(line, x, y);
                y += 15;
                line = word;
                word = "";
            } else {
                line += (line.length() > 0 ? " " : "") + word;
                word = "";
            }
        } else {
            word += c;
        }
    }

    if (line.length() > 0) {
        M5.Lcd.drawString(line, x, y);
    }

    M5.Lcd.setTextColor(TFT_YELLOW);
    M5.Lcd.drawString("Press any button to restart", 60, 180);

    initialized = false;
}

void loopError() {
    M5.update();

    // Check for button press to restart
    if (M5.BtnA.wasPressed() || M5.BtnB.wasPressed() || M5.BtnC.wasPressed()) {
        // Restart the system
        ESP.restart();
    }

    delay(100);
}

#ifdef DEBUG_FPS
void drawDebugInfo() {
    // Update M5.Lcd context (since game uses sprite rendering)
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawString("FPS: " + String(currentFPS), 5, 5);

    // Show memory usage
    if (game) {
        uint32_t memUsage = game->getMemoryUsage();
        M5.Lcd.drawString("MEM: " + String(memUsage) + "B", 5, 15);
    }

    // Show game state
    if (gameManager) {
        HiveEngine::GameState state = gameManager->getGameState();
        String stateStr = "UNKNOWN";
        switch (state) {
            case HiveEngine::GameState::MENU: stateStr = "MENU"; break;
            case HiveEngine::GameState::PLAYING: stateStr = "PLAYING"; break;
            case HiveEngine::GameState::PAUSED: stateStr = "PAUSED"; break;
            case HiveEngine::GameState::TRANSITIONING: stateStr = "TRANSITION"; break;
            case HiveEngine::GameState::SHUTDOWN: stateStr = "SHUTDOWN"; break;
        }
        M5.Lcd.drawString("STATE: " + stateStr, 5, 25);
    }
}
#endif

// ============================================================================
// ARDUINO SPECIFIC OVERRIDES
// ============================================================================

// This ensures proper cleanup when the device is reset
void __attribute__((weak)) yield() {
    // Allow background processing
    delay(0);
}