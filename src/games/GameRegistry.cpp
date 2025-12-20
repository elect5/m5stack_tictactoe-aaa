/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    GAME REGISTRATION HELPER                               ║
 * ║                     HiveEngine Integration Layer                          ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Registers TicTacToeGame with the unified GameManager                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "TicTacToeGame.h"
#include "../../include/engine/GameManager.h"

namespace HiveEngine {

/**
 * @brief Register all available games with the GameManager
 * @param gameManager Reference to the GameManager instance
 * @return True if all games registered successfully
 */
bool registerAllGames(GameManager& gameManager) {
    try {
        // Register TicTacToe AAA Edition
        GameMetadata tictactoeMeta;
        tictactoeMeta.id = "tictactoe-aaa";
        tictactoeMeta.name = "Tic-Tac-Toe AAA Edition";
        tictactoeMeta.description = "Premium Tic-Tac-Toe with particle effects, themes, and AI opponents";
        tictactoeMeta.version = "1.0.0";
        tictactoeMeta.author = "Hive Engine Studios";
        tictactoeMeta.memoryRequirement = 32768; // ~32KB estimated
        tictactoeMeta.requiresNetwork = false;
        tictactoeMeta.dependencies = {};

        bool registered = gameManager.registerGame(tictactoeMeta, []() -> std::unique_ptr<IGame> {
            return std::make_unique<TicTacToeGame>();
        });

        if (!registered) {
            return false;
        }

        // Initialize TicTacToe game with default configuration
        GameConfig tictactoeConfig;
        tictactoeConfig.gameId = "tictactoe-aaa";
        tictactoeConfig.soundEnabled = true;
        tictactoeConfig.brightness = 128;
        tictactoeConfig.autoSave = true;
        tictactoeConfig.transitionSpeed = 500;

        // TicTacToe-specific settings
        tictactoeConfig.boolSettings["soundEnabled"] = true;
        tictactoeConfig.boolSettings["hapticsEnabled"] = true;
        tictactoeConfig.boolSettings["particlesEnabled"] = true;
        tictactoeConfig.intSettings["difficulty"] = 1; // AI_EASY
        tictactoeConfig.intSettings["theme"] = 0; // THEME_NEON
        tictactoeConfig.floatSettings["particleIntensity"] = 1.0f;
        tictactoeConfig.floatSettings["animationSpeed"] = 1.0f;

        gameManager.saveGameConfig("tictactoe-aaa", tictactoeConfig);

        // Set TicTacToe as default demo game for engine showcase
        gameManager.setSharedMemory("demo_game", "tictactoe-aaa", "system");
        gameManager.setSharedMemory("engine_demo_enabled", "true", "tictactoe-aaa");

        return true;

    } catch (...) {
        return false;
    }
}

/**
 * @brief Initialize TicTacToe game demonstration mode
 * This function showcases the unified engine capabilities
 */
void initializeTicTacToeDemo() {
    // Get game manager instance
    GameManager& gameManager = GameManager::getInstance();

    // Set demo-specific shared memory values
    gameManager.setSharedMemory("tictactoe_difficulty", "medium", "tictactoe-aaa");
    gameManager.setSharedMemory("tictactoe_theme", "neon", "tictactoe-aaa");
    gameManager.setSharedMemory("tictactoe_particles_enabled", "true", "tictactoe-aaa");
    gameManager.setSharedMemory("tictactoe_haptics_enabled", "true", "tictactoe-aaa");
    gameManager.setSharedMemory("tictactoe_engine_demo", "active", "tictactoe-aaa");
}

/**
 * @brief Get TicTacToe engine demonstration status
 */
bool isTicTacToeDemoActive() {
    GameManager& gameManager = GameManager::getInstance();
    std::string demoStatus = gameManager.getSharedMemory("tictactoe_engine_demo");
    return demoStatus == "active";
}

/**
 * @brief Get list of available game IDs
 * @return Vector of game IDs that can be launched
 */
std::vector<std::string> getAvailableGameIds() {
    std::vector<std::string> gameIds;
    gameIds.push_back("tictactoe-aaa");
    // Add more game IDs as they're implemented
    return gameIds;
}

/**
 * @brief Check if a specific game is available
 * @param gameId ID of the game to check
 * @return True if game is available
 */
bool isGameAvailable(const std::string& gameId) {
    auto gameIds = getAvailableGameIds();
    return std::find(gameIds.begin(), gameIds.end(), gameId) != gameIds.end();
}

/**
 * @brief Get metadata for all registered games
 * @param gameManager Reference to the GameManager instance
 * @return Vector of game metadata
 */
std::vector<GameMetadata> getAllGameMetadata(GameManager& gameManager) {
    std::vector<GameMetadata> allMetadata;

    // Get TicTacToe metadata
    if (isGameAvailable("tictactoe-aaa")) {
        allMetadata.push_back(gameManager.getGameMetadata("tictactoe-aaa"));
    }

    // Add more games as they're implemented

    return allMetadata;
}

} // namespace HiveEngine

// C-style interface for easy integration
extern "C" {

/**
 * @brief Register all games (C interface)
 */
bool RegisterHiveGames() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();
    return HiveEngine::registerAllGames(gameManager);
}

/**
 * @brief Initialize TicTacToe demo (C interface)
 */
void InitializeTicTacToeDemo() {
    HiveEngine::initializeTicTacToeDemo();
}

/**
 * @brief Check if TicTacToe demo is active (C interface)
 */
bool IsTicTacToeDemoActive() {
    return HiveEngine::isTicTacToeDemoActive();
}

} // extern "C"