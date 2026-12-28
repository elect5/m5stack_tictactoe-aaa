/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              AUTO-DISCOVERY GAME REGISTRY HEADER                         ║
 * ║                Dynamic game registration and management                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef AUTO_DISCOVERY_GAME_REGISTRY_H
#define AUTO_DISCOVERY_GAME_REGISTRY_H

#include <Arduino.h>
#include <vector>
#include <String>
#include <memory>
#include <Preferences.h>

// ╔═══════════════════════════════════════════════════════════════════════════╗
// ║                    GAME DESCRIPTOR STRUCTURES                            ║
// ╚═══════════════════════════════════════════════════════════════════════════╝

/**
 * @brief Game type enumeration
 */
enum class GameType {
    UNKNOWN = 0,
    PUZZLE,
    ARCADE,
    ACTION,
    STRATEGY,
    SIMULATION,
    SPORTS,
    RACING,
    ADVENTURE,
    EDUCATIONAL,
    DEMO
};

/**
 * @brief Game difficulty levels
 */
enum class GameDifficulty {
    UNKNOWN = 0,
    EASY,
    MEDIUM,
    HARD,
    EXPERT,
    CUSTOM
};

/**
 * @brief Comprehensive game descriptor
 */
struct GameDescriptor {
    String id;                    // Unique identifier
    String name;                  // Display name
    String description;           // Brief description
    String version;               // Game version
    String author;                // Game author/developer
    GameType type;                // Game category
    GameDifficulty difficulty;    // Difficulty level
    uint32_t memoryRequirement;   // Memory required in bytes
    bool requiresNetwork;         // Network connectivity required
    std::vector<String> dependencies; // Required system dependencies
    int priority;                 // Priority in menu (higher = first)
    bool enabled;                 // Is game enabled
    String path;                  // Game file path
    String source;                // Source type (builtin, filesystem, dynamic)
};

// ╔═══════════════════════════════════════════════════════════════════════════╗
// ║                    AUTO-DISCOVERY REGISTRY CLASS                         ║
// ╚═══════════════════════════════════════════════════════════════════════════╝

class AutoDiscoveryGameRegistry {
private:
    static const int MAX_GAMES = 20;       // Maximum number of games
    static const size_t MAX_GAME_MEMORY = 256 * 1024; // 256KB max per game

    std::vector<GameDescriptor> gameRegistry;
    int totalGames;
    bool initialized;
    Preferences* preferences;

public:
    /**
     * @brief Constructor
     */
    AutoDiscoveryGameRegistry();

    /**
     * @brief Destructor
     */
    ~AutoDiscoveryGameRegistry();

    /**
     * @brief Initialize the auto-discovery system
     * @return True if initialization successful
     */
    bool initialize();

    /**
     * @brief Shutdown the registry and cleanup resources
     */
    void shutdown();

    /**
     * @brief Scan for and register all available games
     * @return True if games were discovered successfully
     */
    bool scanForGames();

    /**
     * @brief Get list of all available games
     * @return Vector of game descriptors
     */
    std::vector<GameDescriptor> getAvailableGames() const;

    /**
     * @brief Get descriptor for specific game
     * @param gameId Game ID to search for
     * @return Game descriptor (empty if not found)
     */
    GameDescriptor getGameDescriptor(const String& gameId) const;

    /**
     * @brief Enable or disable a specific game
     * @param gameId Game ID
     * @param enabled Enable state
     * @return True if operation successful
     */
    bool enableGame(const String& gameId, bool enabled);

    /**
     * @brief Set game priority
     * @param gameId Game ID
     * @param priority Priority level (higher = more important)
     * @return True if operation successful
     */
    bool setGamePriority(const String& gameId, int priority);

    /**
     * @brief Refresh the registry (rescan and re-register)
     */
    void refreshRegistry();

    /**
     * @brief Print registry information to serial
     */
    void printRegistryInfo() const;

    /**
     * @brief Get total number of discovered games
     * @return Total game count
     */
    int getTotalGames() const { return totalGames; }

    /**
     * @brief Get singleton instance
     * @return Reference to registry instance
     */
    static AutoDiscoveryGameRegistry& getInstance();

private:
    /**
     * @brief Scan for built-in games
     */
    void scanBuiltInGames();

    /**
     * @brief Scan filesystem for additional games
     */
    void scanFileSystemGames();

    /**
     * @brief Scan for dynamically registered games
     */
    void scanDynamicGames();

    /**
     * @brief Parse game manifest from JSON file
     * @param manifestPath Path to manifest file
     * @return Game descriptor
     */
    GameDescriptor parseGameManifest(const String& manifestPath);

    /**
     * @brief Validate game descriptor
     * @param game Game to validate
     * @return True if valid
     */
    bool validateGame(const GameDescriptor& game);

    /**
     * @brief Check if dependency is available
     * @param dependency Dependency name
     * @return True if available
     */
    bool isDependencyAvailable(const String& dependency);

    /**
     * @brief Sort games by priority and name
     */
    void sortGames();

    /**
     * @brief Load saved game configurations
     */
    void loadGameConfigurations();

    /**
     * @brief Save game configuration to persistent storage
     * @param game Game to save configuration for
     */
    void saveGameConfiguration(const GameDescriptor& game);

    /**
     * @brief Parse game configuration string
     * @param game Game to update
     * @param config Configuration string
     */
    void parseGameConfiguration(GameDescriptor& game, const String& config);

    /**
     * @brief Register discovered games with GameManager
     * @return True if successful
     */
    bool registerDiscoveredGames();

    /**
     * @brief Register single game with GameManager
     * @param game Game descriptor
     * @param gameManager GameManager instance
     * @return True if successful
     */
    bool registerSingleGame(const GameDescriptor& game,
                           class HiveEngine::GameManager& gameManager);

    // JSON parsing helpers
    String extractJsonField(const String& json, const String& fieldName);
    int extractJsonIntField(const String& json, const String& fieldName);
    bool extractJsonBoolField(const String& json, const String& fieldName);
    void parseDependencies(const String& depsStr, std::vector<String>& dependencies);
};

// ╔═══════════════════════════════════════════════════════════════════════════╗
// ║                    C API FOR EXTERNAL INTEGRATION                        ║
// ╚═══════════════════════════════════════════════════════════════════════════╝

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize auto-discovery registry (C interface)
 * @return True if successful
 */
bool InitializeAutoDiscoveryRegistry();

/**
 * @brief Refresh game registry (C interface)
 */
void RefreshGameRegistry();

/**
 * @brief Get count of available games (C interface)
 * @return Number of available games
 */
int GetAvailableGameCount();

/**
 * @brief Enable/disable game (C interface)
 * @param gameId Game ID
 * @param enabled Enable state
 * @return True if successful
 */
bool EnableGame(const char* gameId, bool enabled);

/**
 * @brief Print registry information (C interface)
 */
void PrintGameRegistry();

#ifdef __cplusplus
}
#endif

#endif // AUTO_DISCOVERY_GAME_REGISTRY_H