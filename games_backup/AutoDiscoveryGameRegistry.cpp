/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              AUTO-DISCOVERY GAME REGISTRATION SYSTEM                      ║
 * ║                Dynamic game registration and management                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "AutoDiscoveryGameRegistry.h"
#include "../../include/games/GameRegistry.h"
#include "../engine/GameEngine.h"
#include "../engine/GameManager.h"
#include <Arduino.h>
#include <Preferences.h>
#include <FS.h>
#include <vector>
#include <algorithm>

// ╔═══════════════════════════════════════════════════════════════════════════╗
// ║                    AUTO-DISCOVERY REGISTRY CLASS                          ║
// ╚═══════════════════════════════════════════════════════════════════════════╝

AutoDiscoveryGameRegistry::AutoDiscoveryGameRegistry()
    : initialized(false), totalGames(0), preferences(nullptr) {

}

AutoDiscoveryGameRegistry::~AutoDiscoveryGameRegistry() {
    shutdown();
}

bool AutoDiscoveryGameRegistry::initialize() {
    if (initialized) {
        return true;
    }

    Serial.println("🔍 Initializing Auto-Discovery Game Registry...");

    // Initialize preferences for persistent storage
    preferences = new Preferences();
    preferences->begin("hive_registry", false);

    // Scan for game files and create game registry
    if (!scanForGames()) {
        Serial.println("❌ Failed to scan for games");
        return false;
    }

    // Load saved game configurations
    loadGameConfigurations();

    // Register discovered games with GameManager
    if (!registerDiscoveredGames()) {
        Serial.println("❌ Failed to register discovered games");
        return false;
    }

    initialized = true;

    Serial.printf("✅ Auto-Discovery Registry initialized with %d games\n", totalGames);
    return true;
}

bool AutoDiscoveryGameRegistry::scanForGames() {
    Serial.println("🔍 Scanning for game implementations...");

    // Clear current registry
    gameRegistry.clear();
    totalGames = 0;

    // Scan for built-in games
    scanBuiltInGames();

    // Scan filesystem for additional games
    scanFileSystemGames();

    // Scan for dynamically registered games
    scanDynamicGames();

    // Sort games by priority and name
    sortGames();

    Serial.printf("🎮 Discovered %d total games\n", totalGames);
    return totalGames > 0;
}

void AutoDiscoveryGameRegistry::scanBuiltInGames() {
    Serial.println("📋 Scanning built-in games...");

    // Define built-in games with their metadata
    std::vector<GameDescriptor> builtInGames = {
        {
            "tictactoe-aaa",
            "Tic-Tac-Toe AAA",
            "Premium Tic-Tac-Toe with particle effects and AI",
            "1.0.0",
            "Hive Engine Studios",
            GameType::PUZZLE,
            GameDifficulty::EASY,
            32768,  // 32KB memory requirement
            false,  // No network required
            { "theme_manager", "particle_system" },
            5,      // High priority
            true,   // Always enabled
            "/games/tictactoe",
            "builtin"
        },
        {
            "snake-game",
            "Snake Classic",
            "Classic snake game with modern controls",
            "2.0.0",
            "Hive Engine Studios",
            GameType::ARCADE,
            GameDifficulty::MEDIUM,
            49152,  // 48KB memory requirement
            false,
            { "input_manager", "audio_system" },
            4,      // High priority
            true,
            "/games/snake",
            "builtin"
        },
        {
            "tetris-game",
            "Tetris 2024",
            "Modern tetris with new features",
            "2.1.0",
            "Hive Engine Studios",
            GameType::PUZZLE,
            GameDifficulty::MEDIUM,
            65536,  // 64KB memory requirement
            false,
            { "animation_framework", "audio_system" },
            4,
            true,
            "/games/tetris",
            "builtin"
        },
        {
            "tilt-maze",
            "Tilt Maze",
            "Navigate maze using device tilt controls",
            "1.5.0",
            "Hive Engine Studios",
            GameType::SIMULATION,
            GameDifficulty::HARD,
            45056,  // 44KB memory requirement
            false,
            { "input_manager", "accelerometer" },
            3,      // Medium priority
            true,
            "/games/tiltmaze",
            "builtin"
        }
    };

    for (const auto& game : builtInGames) {
        if (validateGame(game)) {
            gameRegistry.push_back(game);
            totalGames++;
            Serial.printf("   ✅ Found built-in game: %s\n", game.name.c_str());
        }
    }
}

void AutoDiscoveryGameRegistry::scanFileSystemGames() {
    Serial.println("💾 Scanning filesystem for games...");

    // Check if filesystem is available
    if (!SPIFFS.begin(true)) {
        Serial.println("⚠️ Filesystem not available, skipping filesystem scan");
        return;
    }

    // Look for game manifests
    File root = SPIFFS.open("/games", "r");
    if (!root || !root.isDirectory()) {
        Serial.println("ℹ️ No /games directory found");
        return;
    }

    File file = root.openNextFile();
    while (file && totalGames < MAX_GAMES) {
        if (file.isDirectory()) {
            String gamePath = String(file.path());

            // Look for game manifest file
            String manifestPath = gamePath + "/manifest.json";
            if (SPIFFS.exists(manifestPath)) {
                GameDescriptor game = parseGameManifest(manifestPath);
                if (validateGame(game)) {
                    gameRegistry.push_back(game);
                    totalGames++;
                    Serial.printf("   ✅ Found filesystem game: %s\n", game.name.c_str());
                }
            }
        }
        file = root.openNextFile();
    }
}

void AutoDiscoveryGameRegistry::scanDynamicGames() {
    Serial.println("🔧 Scanning for dynamically registered games...");

    // Check for runtime-registered games
    // This would be used by plugins or external modules
    // Implementation depends on specific requirements

    // Placeholder for future dynamic game registration
    // For now, we'll add a demo dynamic game if enabled
    #ifdef ENABLE_DEMO_DYNAMIC_GAME
    GameDescriptor demoGame = {
        "demo-dynamic",
        "Demo Dynamic Game",
        "Demonstration of dynamic game registration",
        "0.1.0",
        "Demo System",
        GameType::DEMO,
        GameDifficulty::EASY,
        16384,  // 16KB
        false,
        { "basic_engine" },
        1,      // Low priority
        false,  // Not enabled by default
        "/games/demo",
        "dynamic"
    };

    if (validateGame(demoGame)) {
        gameRegistry.push_back(demoGame);
        totalGames++;
        Serial.println("   ✅ Found demo dynamic game");
    }
    #endif
}

GameDescriptor AutoDiscoveryGameRegistry::parseGameManifest(const String& manifestPath) {
    GameDescriptor game;

    // Initialize with default values
    game.id = "";
    game.name = "Unknown Game";
    game.description = "No description available";
    game.version = "1.0.0";
    game.author = "Unknown";
    game.type = GameType::UNKNOWN;
    game.difficulty = GameDifficulty::MEDIUM;
    game.memoryRequirement = 32768;
    game.requiresNetwork = false;
    game.priority = 1;
    game.enabled = true;
    game.path = "";
    game.source = "filesystem";

    // Parse manifest file
    File manifestFile = SPIFFS.open(manifestPath, "r");
    if (!manifestFile) {
        Serial.printf("⚠️ Could not open manifest: %s\n", manifestPath.c_str());
        return game;
    }

    // Simple JSON parsing (Arduino-compatible)
    String content = manifestFile.readString();
    manifestFile.close();

    // Parse basic fields (simplified JSON parsing)
    game.id = extractJsonField(content, "id");
    game.name = extractJsonField(content, "name");
    game.description = extractJsonField(content, "description");
    game.version = extractJsonField(content, "version");
    game.author = extractJsonField(content, "author");
    game.path = extractJsonField(content, "path");

    // Parse type
    String typeStr = extractJsonField(content, "type");
    if (typeStr == "puzzle") game.type = GameType::PUZZLE;
    else if (typeStr == "arcade") game.type = GameType::ARCADE;
    else if (typeStr == "simulation") game.type = GameType::SIMULATION;
    else if (typeStr == "action") game.type = GameType::ACTION;
    else if (typeStr == "strategy") game.type = GameType::STRATEGY;

    // Parse difficulty
    String diffStr = extractJsonField(content, "difficulty");
    if (diffStr == "easy") game.difficulty = GameDifficulty::EASY;
    else if (diffStr == "medium") game.difficulty = GameDifficulty::MEDIUM;
    else if (diffStr == "hard") game.difficulty = GameDifficulty::HARD;
    else if (diffStr == "expert") game.difficulty = GameDifficulty::EXPERT;

    // Parse numeric values
    game.memoryRequirement = extractJsonIntField(content, "memoryRequirement");
    game.priority = extractJsonIntField(content, "priority");
    game.requiresNetwork = extractJsonBoolField(content, "requiresNetwork");
    game.enabled = extractJsonBoolField(content, "enabled");

    // Parse dependencies
    String depsStr = extractJsonField(content, "dependencies");
    parseDependencies(depsStr, game.dependencies);

    return game;
}

String AutoDiscoveryGameRegistry::extractJsonField(const String& json, const String& fieldName) {
    String searchPattern = "\"" + fieldName + "\":\"";
    int startIndex = json.indexOf(searchPattern);
    if (startIndex == -1) return "";

    startIndex += searchPattern.length();
    int endIndex = json.indexOf("\"", startIndex);
    if (endIndex == -1) return "";

    return json.substring(startIndex, endIndex);
}

int AutoDiscoveryGameRegistry::extractJsonIntField(const String& json, const String& fieldName) {
    String searchPattern = "\"" + fieldName + "\":";
    int startIndex = json.indexOf(searchPattern);
    if (startIndex == -1) return 0;

    startIndex += searchPattern.length();
    int endIndex = json.indexOf(",", startIndex);
    if (endIndex == -1) endIndex = json.indexOf("}", startIndex);
    if (endIndex == -1) return 0;

    String numStr = json.substring(startIndex, endIndex);
    numStr.trim();
    return numStr.toInt();
}

bool AutoDiscoveryGameRegistry::extractJsonBoolField(const String& json, const String& fieldName) {
    String searchPattern = "\"" + fieldName + "\":";
    int startIndex = json.indexOf(searchPattern);
    if (startIndex == -1) return false;

    startIndex += searchPattern.length();
    int endIndex = json.indexOf(",", startIndex);
    if (endIndex == -1) endIndex = json.indexOf("}", startIndex);
    if (endIndex == -1) return false;

    String boolStr = json.substring(startIndex, endIndex);
    boolStr.trim();
    boolStr.toLowerCase();
    return boolStr == "true";
}

void AutoDiscoveryGameRegistry::parseDependencies(const String& depsStr, std::vector<String>& dependencies) {
    // Simple CSV parsing for dependencies
    if (depsStr.length() == 0) return;

    int start = 0;
    int end = depsStr.indexOf(",");

    while (end != -1) {
        String dep = depsStr.substring(start, end);
        dep.trim();
        if (dep.length() > 0) {
            dependencies.push_back(dep);
        }
        start = end + 1;
        end = depsStr.indexOf(",", start);
    }

    // Add the last dependency
    String lastDep = depsStr.substring(start);
    lastDep.trim();
    if (lastDep.length() > 0) {
        dependencies.push_back(lastDep);
    }
}

bool AutoDiscoveryGameRegistry::validateGame(const GameDescriptor& game) {
    // Check required fields
    if (game.id.empty() || game.name.empty()) {
        Serial.printf("⚠️ Game validation failed: Missing ID or name\n");
        return false;
    }

    // Check if ID is unique
    for (const auto& existingGame : gameRegistry) {
        if (existingGame.id == game.id) {
            Serial.printf("⚠️ Game validation failed: Duplicate ID: %s\n", game.id.c_str());
            return false;
        }
    }

    // Check memory requirements
    if (game.memoryRequirement > MAX_GAME_MEMORY) {
        Serial.printf("⚠️ Game validation failed: Memory requirement too high: %d bytes\n",
                     game.memoryRequirement);
        return false;
    }

    // Check dependencies (basic check)
    for (const auto& dep : game.dependencies) {
        if (!isDependencyAvailable(dep)) {
            Serial.printf("⚠️ Game validation failed: Missing dependency: %s\n", dep.c_str());
            return false;
        }
    }

    return true;
}

bool AutoDiscoveryGameRegistry::isDependencyAvailable(const String& dependency) {
    // Check if required dependency is available
    // This would be expanded based on actual system dependencies

    if (dependency == "theme_manager" ||
        dependency == "particle_system" ||
        dependency == "input_manager" ||
        dependency == "audio_system" ||
        dependency == "animation_framework" ||
        dependency == "basic_engine" ||
        dependency == "accelerometer") {
        return true;
    }

    return false;
}

void AutoDiscoveryGameRegistry::sortGames() {
    // Sort games by priority (descending), then by name
    std::sort(gameRegistry.begin(), gameRegistry.end(),
              [](const GameDescriptor& a, const GameDescriptor& b) {
                  if (a.priority != b.priority) {
                      return a.priority > b.priority; // Higher priority first
                  }
                  return a.name < b.name; // Then alphabetical
              });
}

void AutoDiscoveryGameRegistry::loadGameConfigurations() {
    Serial.println("📂 Loading game configurations...");

    for (auto& game : gameRegistry) {
        // Load saved configuration if available
        String configKey = "game_config_" + game.id;
        String configValue = preferences->getString(configKey.c_str(), "");

        if (configValue.length() > 0) {
            // Parse configuration (simplified)
            parseGameConfiguration(game, configValue);
            Serial.printf("   ✅ Loaded config for: %s\n", game.name.c_str());
        }
    }
}

void AutoDiscoveryGameRegistry::parseGameConfiguration(GameDescriptor& game, const String& config) {
    // Simple configuration parsing
    // Format: enabled=true;priority=5;etc.

    int start = 0;
    int end = config.indexOf(";");

    while (end != -1) {
        String setting = config.substring(start, end);
        setting.trim();

        int equalPos = setting.indexOf("=");
        if (equalPos != -1) {
            String key = setting.substring(0, equalPos);
            String value = setting.substring(equalPos + 1);
            key.trim();
            value.trim();

            if (key == "enabled") {
                game.enabled = (value == "true");
            } else if (key == "priority") {
                game.priority = value.toInt();
            }
        }

        start = end + 1;
        end = config.indexOf(";", start);
    }
}

bool AutoDiscoveryGameRegistry::registerDiscoveredGames() {
    Serial.println("📝 Registering discovered games with GameManager...");

    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();

    int registeredCount = 0;

    for (const auto& game : gameRegistry) {
        if (!game.enabled) {
            Serial.printf("   ⏭️  Skipping disabled game: %s\n", game.name.c_str());
            continue;
        }

        if (registerSingleGame(game, gameManager)) {
            registeredCount++;
            Serial.printf("   ✅ Registered: %s\n", game.name.c_str());
        } else {
            Serial.printf("   ❌ Failed to register: %s\n", game.name.c_str());
        }
    }

    Serial.printf("📊 Successfully registered %d/%d games\n", registeredCount, totalGames);
    return registeredCount > 0;
}

bool AutoDiscoveryGameRegistry::registerSingleGame(const GameDescriptor& game,
                                                  HiveEngine::GameManager& gameManager) {
    try {
        // Create game metadata
        HiveEngine::GameMetadata metadata;
        metadata.id = game.id;
        metadata.name = game.name;
        metadata.description = game.description;
        metadata.version = game.version;
        metadata.author = game.author;
        metadata.memoryRequirement = game.memoryRequirement;
        metadata.requiresNetwork = game.requiresNetwork;

        // Convert dependencies
        for (const auto& dep : game.dependencies) {
            metadata.dependencies.push_back(dep);
        }

        // Create game factory based on game ID
        std::function<std::unique_ptr<HiveEngine::IGame>()> gameFactory;

        if (game.id == "tictactoe-aaa") {
            gameFactory = []() { return std::make_unique<TicTacToeGame>(); };
        } else if (game.id == "snake-game") {
            gameFactory = []() { return std::make_unique<SnakeGame>(); };
        } else if (game.id == "tetris-game") {
            gameFactory = []() { return std::make_unique<TetrisGame>(); };
        } else if (game.id == "tilt-maze") {
            gameFactory = []() { return std::make_unique<TiltMazeGame>(); };
        } else {
            // For dynamically loaded games, we'd need a generic factory
            // This is a placeholder for future implementation
            Serial.printf("⚠️ No factory available for game: %s\n", game.id.c_str());
            return false;
        }

        // Register the game
        bool registered = gameManager.registerGame(metadata, gameFactory);

        if (registered) {
            // Create and save game configuration
            HiveEngine::GameConfig config;
            config.gameId = game.id;
            config.soundEnabled = true;
            config.brightness = 128;
            config.autoSave = true;
            config.transitionSpeed = 500;

            // Save the configuration
            gameManager.saveGameConfig(game.id, config);
        }

        return registered;

    } catch (const std::exception& e) {
        Serial.printf("❌ Exception during game registration: %s\n", e.what());
        return false;
    }
}

std::vector<GameDescriptor> AutoDiscoveryGameRegistry::getAvailableGames() const {
    std::vector<GameDescriptor> available;

    for (const auto& game : gameRegistry) {
        if (game.enabled) {
            available.push_back(game);
        }
    }

    return available;
}

GameDescriptor AutoDiscoveryGameRegistry::getGameDescriptor(const String& gameId) const {
    for (const auto& game : gameRegistry) {
        if (game.id == gameId) {
            return game;
        }
    }

    // Return empty descriptor if not found
    return GameDescriptor();
}

bool AutoDiscoveryGameRegistry::enableGame(const String& gameId, bool enabled) {
    for (auto& game : gameRegistry) {
        if (game.id == gameId) {
            game.enabled = enabled;
            saveGameConfiguration(game);

            Serial.printf("📝 Game %s %s\n", gameId.c_str(),
                         enabled ? "enabled" : "disabled");
            return true;
        }
    }

    return false;
}

bool AutoDiscoveryGameRegistry::setGamePriority(const String& gameId, int priority) {
    for (auto& game : gameRegistry) {
        if (game.id == gameId) {
            game.priority = priority;
            saveGameConfiguration(game);

            // Re-sort games
            sortGames();

            Serial.printf("📝 Game %s priority set to %d\n", gameId.c_str(), priority);
            return true;
        }
    }

    return false;
}

void AutoDiscoveryGameRegistry::saveGameConfiguration(const GameDescriptor& game) {
    if (!preferences) return;

    // Create configuration string
    String config = "enabled=" + String(game.enabled ? "true" : "false") +
                   ";priority=" + String(game.priority) + ";";

    String configKey = "game_config_" + game.id;
    preferences->putString(configKey.c_str(), config);
}

void AutoDiscoveryGameRegistry::refreshRegistry() {
    Serial.println("🔄 Refreshing game registry...");

    // Clear current registry
    gameRegistry.clear();
    totalGames = 0;

    // Rescan for games
    scanForGames();
    loadGameConfigurations();

    // Re-register with GameManager
    registerDiscoveredGames();

    Serial.printf("🔄 Registry refreshed with %d games\n", totalGames);
}

void AutoDiscoveryGameRegistry::printRegistryInfo() const {
    Serial.println("📋 Game Registry Information:");
    Serial.printf("   Total Games: %d\n", totalGames);

    int enabledCount = 0;
    for (const auto& game : gameRegistry) {
        if (game.enabled) enabledCount++;
    }

    Serial.printf("   Enabled Games: %d\n", enabledCount);
    Serial.printf("   Disabled Games: %d\n", totalGames - enabledCount);

    Serial.println("\n🎮 Available Games:");
    for (const auto& game : gameRegistry) {
        Serial.printf("   %c %s (%s) - %s\n",
                     game.enabled ? '✅' : '❌',
                     game.name.c_str(),
                     game.id.c_str(),
                     game.description.c_str());
    }
}

void AutoDiscoveryGameRegistry::shutdown() {
    if (!initialized) return;

    Serial.println("🔄 Shutting down Auto-Discovery Registry...");

    // Save configurations
    if (preferences) {
        preferences->end();
        delete preferences;
        preferences = nullptr;
    }

    // Clear registry
    gameRegistry.clear();
    totalGames = 0;

    initialized = false;

    Serial.println("✅ Auto-Discovery Registry shutdown complete");
}

// ╔═══════════════════════════════════════════════════════════════════════════╗
// ║                    GLOBAL INSTANCE MANAGEMENT                            ║
// ╚═══════════════════════════════════════════════════════════════════════════╝

AutoDiscoveryGameRegistry& AutoDiscoveryGameRegistry::getInstance() {
    static AutoDiscoveryGameRegistry instance;
    return instance;
}

// ╔═══════════════════════════════════════════════════════════════════════════╗
// ║                    C API FOR EXTERNAL INTEGRATION                        ║
// ╚═══════════════════════════════════════════════════════════════════════════╝

extern "C" {

bool InitializeAutoDiscoveryRegistry() {
    return AutoDiscoveryGameRegistry::getInstance().initialize();
}

void RefreshGameRegistry() {
    AutoDiscoveryGameRegistry::getInstance().refreshRegistry();
}

int GetAvailableGameCount() {
    return AutoDiscoveryGameRegistry::getInstance().getAvailableGames().size();
}

bool EnableGame(const char* gameId, bool enabled) {
    return AutoDiscoveryGameRegistry::getInstance().enableGame(String(gameId), enabled);
}

void PrintGameRegistry() {
    AutoDiscoveryGameRegistry::getInstance().printRegistryInfo();
}

} // extern "C"