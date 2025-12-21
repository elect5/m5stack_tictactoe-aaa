/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      TETRIS GAME REGISTRATION EXAMPLE                       ║
 * ║               How to register Tetris with the Game Manager                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "TetrisGame.h"
#include "../include/engine/GameManager.h"

namespace HiveGames {

/**
 * @brief Register Tetris game with the game manager
 *
 * This function shows how to properly register the Tetris game
 * with the Hive Engine game manager system.
 */
void registerTetrisGame() {
    // Create game metadata
    HiveEngine::GameMetadata metadata;
    metadata.id = "tetris";
    metadata.name = "Tetris";
    metadata.description = "Classic Tetris with particle effects and touch controls";
    metadata.version = "1.0.0";
    metadata.author = "Hive Games";
    metadata.memoryRequirement = 4096; // 4KB estimated
    metadata.requiresNetwork = false;
    metadata.dependencies = {}; // No dependencies

    // Register game factory function
    auto tetrisFactory = []() -> std::unique_ptr<HiveEngine::IGame> {
        return std::make_unique<TetrisGame>();
    };

    // Get game manager instance and register
    auto& gameManager = HiveEngine::GameManager::getInstance();
    bool registered = gameManager.registerGame(metadata, tetrisFactory);

    // Store registration status in memory
    gameManager.setSharedMemory("hive/registration/tetris",
                               registered ? "success" : "failed",
                               "tetris");
}

/**
 * @brief Example of launching Tetris game
 *
 * This function shows how to launch the Tetris game
 * after it has been registered.
 */
void launchTetrisGame() {
    auto& gameManager = HiveEngine::GameManager::getInstance();

    // Check if Tetris is registered
    if (gameManager.isGameRegistered("tetris")) {
        // Launch the game
        bool launched = gameManager.launchGame("tetris");

        if (launched) {
            // Game successfully launched
            gameManager.setSharedMemory("hive/launch/tetris",
                                       "launched_successfully",
                                       "tetris");
        } else {
            // Failed to launch
            gameManager.setSharedMemory("hive/launch/tetris",
                                       "launch_failed",
                                       "tetris");
        }
    } else {
        // Game not registered
        gameManager.setSharedMemory("hive/launch/tetris",
                                   "not_registered",
                                   "tetris");
    }
}

/**
 * @brief Apply custom Tetris configuration
 *
 * This function shows how to apply custom configuration
 * to the Tetris game.
 */
void applyTetrisConfiguration() {
    auto& gameManager = HiveEngine::GameManager::getInstance();

    // Create custom configuration
    HiveEngine::GameConfig config;
    config.gameId = "tetris";

    // Set custom settings
    config.boolSettings["sound"] = true;
    config.boolSettings["particles"] = true;
    config.boolSettings["ghost_piece"] = true;
    config.boolSettings["next_piece"] = true;
    config.intSettings["brightness"] = 180;
    config.intSettings["target_fps"] = 60;
    config.floatSettings["swipe_sensitivity"] = 0.8f;

    // Apply configuration
    gameManager.saveGameConfig("tetris", config);

    // Store configuration in memory
    gameManager.setSharedMemory("hive/config/tetris",
                               "custom_configuration_applied",
                               "tetris");
}

/**
 * @brief Initialize Tetris game with custom settings
 *
 * This is a comprehensive example showing the complete
 * setup process for the Tetris game.
 */
void initializeTetrisGame() {
    // Step 1: Register the game
    registerTetrisGame();

    // Step 2: Apply custom configuration
    applyTetrisConfiguration();

    // Step 3: Store initialization status
    auto& gameManager = HiveEngine::GameManager::getInstance();
    gameManager.setSharedMemory("hive/initialization/tetris",
                               "initialization_complete",
                               "tetris");

    // Step 4: Optionally launch immediately
    // launchTetrisGame();
}

} // namespace HiveGames

// Usage example:
/*
// In your main setup function:
void setup() {
    // Initialize M5Stack
    M5.begin();

    // Initialize game manager
    auto& gameManager = HiveEngine::GameManager::getInstance();
    gameManager.initialize();

    // Register and initialize Tetris
    HiveGames::initializeTetrisGame();

    // Launch Tetris
    HiveGames::launchTetrisGame();
}

void loop() {
    // Update game manager
    auto& gameManager = HiveEngine::GameManager::getInstance();
    gameManager.update();
    gameManager.render();

    M5.update();
    delay(16); // ~60 FPS
}
*/