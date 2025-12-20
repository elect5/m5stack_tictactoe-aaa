/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE MULTI-GAME PLATFORM - MAIN                       ║
 * ║                 Unified M5Stack Gaming System v2.0                        ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  This file ties together all games and engine systems into a single,     ║
 * ║  cohesive M5Stack multi-game platform with unified management.           ║
 * ║                                                                          ║
 * ║  Features:                                                               ║
 * ║  • Unified game engine initialization                                     ║
 * ║  • Auto-discovery game registration system                               ║
 * ║  • Dynamic memory management and resource allocation                     ║
 * ║  • Centralized configuration management                                  ║
 * ║  • Performance monitoring and statistics                                 ║
 * ║  • Error handling and recovery systems                                   ║
 * ║  • Unified asset management                                              ║
 * ║  • Integrated menu system with game selection                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include <Arduino.h>
#include <M5Core2.h>
#include <WiFi.h>
#include <Preferences.h>
#include <vector>
#include <memory>
#include <functional>

// Engine Headers
#include "GameEngine.h"
#include "GameManager.h"
#include "../include/games/GameRegistry.h"

// Game Headers
#include "../include/games/TicTacToeGame.h"
#include "../src/games/SnakeGame.h"
#include "../src/games/TetrisGame.h"
#include "../src/games/TiltMazeGame.h"

// Menu System
#include "../src/menu/GameMenuSystem.h"
#include "../src/menu/MenuManager.h"

// ================================================================================
// CONFIGURATION CONSTANTS
// ================================================================================

#define HIVE_PLATFORM_VERSION "2.0.0"
#define HIVE_BUILD_NUMBER "2024.12.20"
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define TARGET_FPS 60
#define MAX_GAMES 10
#define MEMORY_POOL_SIZE (512 * 1024) // 512KB for games
#define CONFIG_NAMESPACE "hive_config"
#define PERFORMANCE_SAMPLE_RATE 1000 // ms

// Game Configuration Flags
#define ENABLE_SPLASH_SCREEN true
#define ENABLE_PERFORMANCE_MONITORING true
#define ENABLE_AUTO_SAVE true
#define ENABLE_GESTURE_CONTROLS true
#define ENABLE_HAPTIC_FEEDBACK true
#define DEBUG_MODE false

// ================================================================================
// SYSTEM STATISTICS
// ================================================================================

struct SystemStats {
    uint32_t totalGames;
    uint32_t activeGames;
    uint32_t totalPlayTime;
    uint32_t sessionStartTime;
    float averageFPS;
    uint32_t memoryUsage;
    uint32_t errorsEncountered;
    char lastGamePlayed[32];
    uint8_t batteryLevel;
    float temperature;
};

// ================================================================================
// ERROR HANDLING SYSTEM
// ================================================================================

enum ErrorCode {
    ERROR_NONE = 0,
    ERROR_ENGINE_INIT_FAILED = 1,
    ERROR_GAME_LOAD_FAILED = 2,
    ERROR_MEMORY_ALLOCATION_FAILED = 3,
    ERROR_SD_CARD_FAILED = 4,
    ERROR_CONFIG_CORRUPT = 5,
    ERROR_HARDWARE_MALFUNCTION = 6,
    ERROR_SYSTEM_CRASH = 7
};

struct ErrorInfo {
    ErrorCode code;
    uint32_t timestamp;
    char description[128];
    uint8_t severity; // 1=Critical, 2=High, 3=Medium, 4=Low
    bool recovered;
};

class ErrorManager {
private:
    std::vector<ErrorInfo> errorLog;
    uint32_t maxErrors;
    Preferences preferences;

public:
    ErrorManager() : maxErrors(50) {}

    void logError(ErrorCode code, const char* description, uint8_t severity) {
        ErrorInfo error;
        error.code = code;
        error.timestamp = millis();
        strncpy(error.description, description, sizeof(error.description) - 1);
        error.description[sizeof(error.description) - 1] = '\0';
        error.severity = severity;
        error.recovered = false;

        errorLog.push_back(error);

        // Keep only recent errors
        if (errorLog.size() > maxErrors) {
            errorLog.erase(errorLog.begin());
        }

        // Save critical errors to preferences
        if (severity <= 2) {
            preferences.begin(CONFIG_NAMESPACE, false);
            preferences.putString("last_error", description);
            preferences.putUInt("last_error_time", error.timestamp);
            preferences.end();
        }

        // Handle critical errors immediately
        if (severity == 1) {
            handleCriticalError(error);
        }
    }

    bool hasUnrecoverableErrors() {
        for (const auto& error : errorLog) {
            if (error.code == ERROR_SYSTEM_CRASH ||
                error.code == ERROR_HARDWARE_MALFUNCTION) {
                return true;
            }
        }
        return false;
    }

    std::vector<ErrorInfo> getRecentErrors(uint32_t count = 10) {
        std::vector<ErrorInfo> recent;
        size_t start = (errorLog.size() > count) ? errorLog.size() - count : 0;
        for (size_t i = start; i < errorLog.size(); i++) {
            recent.push_back(errorLog[i]);
        }
        return recent;
    }

private:
    void handleCriticalError(const ErrorInfo& error) {
        // Display error on screen
        M5.Lcd.clear(TFT_BLACK);
        M5.Lcd.setTextColor(TFT_RED);
        M5.Lcd.setTextSize(2);
        M5.Lcd.setCursor(10, 10);
        M5.Lcd.println("CRITICAL ERROR");
        M5.Lcd.setTextSize(1);
        M5.Lcd.println(error.description);

        // Attempt recovery or safe shutdown
        delay(3000);
        ESP.restart();
    }
};

// ================================================================================
// PERFORMANCE MONITORING SYSTEM
// ================================================================================

class PerformanceMonitor {
private:
    uint32_t lastSampleTime;
    std::vector<float> fpsHistory;
    std::vector<uint32_t> memoryHistory;
    size_t maxSamples;

public:
    PerformanceMonitor() : lastSampleTime(0), maxSamples(100) {}

    void update(float currentFPS, uint32_t memoryUsage) {
        uint32_t currentTime = millis();

        if (currentTime - lastSampleTime >= PERFORMANCE_SAMPLE_RATE) {
            fpsHistory.push_back(currentFPS);
            memoryHistory.push_back(memoryUsage);

            // Keep only recent samples
            if (fpsHistory.size() > maxSamples) {
                fpsHistory.erase(fpsHistory.begin());
                memoryHistory.erase(memoryHistory.begin());
            }

            lastSampleTime = currentTime;
        }
    }

    float getAverageFPS() {
        if (fpsHistory.empty()) return 0.0f;

        float sum = 0.0f;
        for (float fps : fpsHistory) {
            sum += fps;
        }
        return sum / fpsHistory.size();
    }

    uint32_t getAverageMemoryUsage() {
        if (memoryHistory.empty()) return 0;

        uint32_t sum = 0;
        for (uint32_t mem : memoryHistory) {
            sum += mem;
        }
        return sum / memoryHistory.size();
    }

    bool isPerformanceGood() {
        return getAverageFPS() >= (TARGET_FPS * 0.8f) &&
               getAverageMemoryUsage() < (MEMORY_POOL_SIZE * 0.9);
    }
};

// ================================================================================
// UNIFIED GAME PLATFORM CLASS
// ================================================================================

class HiveGamePlatform {
private:
    // Core Systems
    std::unique_ptr<GameEngine> engine;
    HiveEngine::GameManager* gameManager;
    std::unique_ptr<GameMenuSystem> menuSystem;
    std::unique_ptr<ErrorManager> errorManager;
    std::unique_ptr<PerformanceMonitor> perfMonitor;

    // State Management
    bool initialized;
    bool inMenu;
    char currentGameId[32];
    SystemStats stats;
    Preferences preferences;

    // Memory Management
    uint8_t* memoryPool;
    size_t memoryUsed;

public:
    HiveGamePlatform() :
        engine(nullptr),
        gameManager(nullptr),
        menuSystem(nullptr),
        errorManager(nullptr),
        perfMonitor(nullptr),
        initialized(false),
        inMenu(true),
        memoryPool(nullptr),
        memoryUsed(0) {
        strcpy(currentGameId, "");
    }

    ~HiveGamePlatform() {
        shutdown();
    }

    // ================================================================================
    // INITIALIZATION
    // ================================================================================

    bool initialize() {
        Serial.begin(115200);
        Serial.println("╔══════════════════════════════════════════════════════════════╗");
        Serial.println("║         HIVE MULTI-GAME PLATFORM v2.0 STARTING           ║");
        Serial.println("╚══════════════════════════════════════════════════════════════╝");

        // Initialize hardware
        if (!initializeHardware()) {
            if (errorManager) {
                errorManager->logError(ERROR_HARDWARE_MALFUNCTION,
                                     "Failed to initialize M5Stack hardware", 1);
            }
            return false;
        }

        // Initialize error manager first
        errorManager = std::make_unique<ErrorManager>();
        perfMonitor = std::make_unique<PerformanceMonitor>();

        // Initialize memory pool
        if (!initializeMemoryPool()) {
            errorManager->logError(ERROR_MEMORY_ALLOCATION_FAILED,
                                 "Failed to allocate memory pool", 1);
            return false;
        }

        // Initialize game engine
        if (!initializeGameEngine()) {
            errorManager->logError(ERROR_ENGINE_INIT_FAILED,
                                 "Failed to initialize game engine", 1);
            return false;
        }

        // Register all games
        if (!registerAllGames()) {
            errorManager->logError(ERROR_GAME_LOAD_FAILED,
                                 "Failed to register games", 2);
            return false;
        }

        // Initialize menu system
        if (!initializeMenuSystem()) {
            errorManager->logError(ERROR_ENGINE_INIT_FAILED,
                                 "Failed to initialize menu system", 2);
            return false;
        }

        // Load configuration
        loadConfiguration();

        // Initialize system statistics
        initializeStats();

        initialized = true;

        Serial.println("✅ Platform initialization complete");
        displaySplashScreen();

        return true;
    }

    // ================================================================================
    // MAIN GAME LOOP
    // ================================================================================

    void run() {
        if (!initialized) {
            Serial.println("❌ Platform not initialized!");
            return;
        }

        Serial.println("🎮 Starting main game loop...");

        while (true) {
            M5.update();

            float deltaTime = engine->getDeltaTime();

            // Update performance monitoring
            if (perfMonitor) {
                uint32_t freeHeap = ESP.getFreeHeap();
                perfMonitor->update(engine->getCurrentFPS(), MEMORY_POOL_SIZE - freeHeap);
            }

            // Handle input
            handleGlobalInput();

            if (inMenu) {
                // Update menu system
                menuSystem->update(deltaTime);
                menuSystem->render();
            } else {
                // Update game engine
                engine->update(deltaTime);
                engine->render();
            }

            // Update system statistics
            updateStats();

            // Check for performance issues
            checkPerformanceIssues();

            // Handle auto-save
            handleAutoSave();

            delay(16); // Target ~60 FPS
        }
    }

    // ================================================================================
    // GAME MANAGEMENT
    // ================================================================================

    bool launchGame(const char* gameId) {
        if (!gameManager) {
            Serial.println("❌ Game manager not available");
            return false;
        }

        Serial.printf("🎮 Launching game: %s\n", gameId);

        // Validate game exists
        if (!gameManager->isGameRegistered(gameId)) {
            Serial.printf("❌ Game not found: %s\n", gameId);
            return false;
        }

        // Check memory requirements
        auto metadata = gameManager->getGameMetadata(gameId);
        if (metadata.memoryRequirement > getAvailableMemory()) {
            Serial.printf("❌ Insufficient memory for game: %s\n", gameId);
            return false;
        }

        // Save current game ID
        strcpy(currentGameId, gameId);
        strncpy(stats.lastGamePlayed, gameId, sizeof(stats.lastGamePlayed) - 1);
        stats.lastGamePlayed[sizeof(stats.lastGamePlayed) - 1] = '\0';

        // Stop menu system
        menuSystem->pause();
        inMenu = false;

        // Start the game through game manager
        if (gameManager->launchGame(gameId)) {
            Serial.printf("✅ Game launched successfully: %s\n", gameId);
            return true;
        } else {
            Serial.printf("❌ Failed to launch game: %s\n", gameId);
            returnToMenu();
            return false;
        }
    }

    void returnToMenu() {
        Serial.println("🏠 Returning to menu");

        // Stop current game
        if (gameManager && strlen(currentGameId) > 0) {
            gameManager->stopGame(currentGameId);
            strcpy(currentGameId, "");
        }

        // Resume menu system
        inMenu = true;
        menuSystem->resume();
    }

    // ================================================================================
    // SHUTDOWN
    // ================================================================================

    void shutdown() {
        Serial.println("🔄 Shutting down platform...");

        // Save configuration
        saveConfiguration();

        // Stop current game
        if (gameManager && strlen(currentGameId) > 0) {
            gameManager->stopGame(currentGameId);
        }

        // Shutdown engine
        if (engine) {
            engine->shutdown();
            engine.reset();
        }

        // Cleanup memory
        if (memoryPool) {
            free(memoryPool);
            memoryPool = nullptr;
        }

        initialized = false;
        Serial.println("✅ Platform shutdown complete");
    }

private:
    // ================================================================================
    // PRIVATE INITIALIZATION METHODS
    // ================================================================================

    bool initializeHardware() {
        M5.begin(true, true, true, true, kMBusModeInput);

        // Configure screen
        M5.Lcd.setRotation(1);
        M5.Lcd.setBrightness(128);
        M5.Lcd.fillScreen(TFT_BLACK);

        // Configure touch
        M5.Touch.begin();

        // Configure buttons
        M5.Axp.SetLcdVoltage(3300);

        // Check battery
        float battery = M5.Axp.GetBatVoltage();
        Serial.printf("🔋 Battery voltage: %.2fV\n", battery);

        if (battery < 3.2f) {
            Serial.println("⚠️ Low battery warning");
            M5.Lcd.setTextColor(TFT_YELLOW);
            M5.Lcd.setTextSize(2);
            M5.Lcd.setCursor(10, 200);
            M5.Lcd.println("⚠️ LOW BATTERY");
            delay(2000);
        }

        return true;
    }

    bool initializeMemoryPool() {
        memoryPool = (uint8_t*)malloc(MEMORY_POOL_SIZE);
        if (!memoryPool) {
            Serial.println("❌ Failed to allocate memory pool");
            return false;
        }

        memoryUsed = 0;
        Serial.printf("💾 Memory pool allocated: %d bytes\n", MEMORY_POOL_SIZE);
        return true;
    }

    bool initializeGameEngine() {
        engine = std::make_unique<GameEngine>();

        EngineConfig config = GameEngine::getDefaultConfig();
        config.screenWidth = SCREEN_WIDTH;
        config.screenHeight = SCREEN_HEIGHT;
        config.targetFPS = TARGET_FPS;
        config.enableParticles = true;
        config.enableThemes = true;
        config.enableAnimations = true;
        config.enableAudio = true;
        config.enableHaptics = ENABLE_HAPTIC_FEEDBACK;
        config.enableGestures = ENABLE_GESTURE_CONTROLS;
        config.performanceMonitoring = ENABLE_PERFORMANCE_MONITORING;

        if (!engine->initialize(config)) {
            Serial.println("❌ Failed to initialize game engine");
            return false;
        }

        // Get game manager instance
        gameManager = &HiveEngine::GameManager::getInstance();

        Serial.println("✅ Game engine initialized");
        return true;
    }

    bool registerAllGames() {
        Serial.println("📋 Registering games...");

        // Register games through the unified registry
        if (!RegisterHiveGames()) {
            Serial.println("❌ Failed to register games");
            return false;
        }

        // Manually register additional games if needed
        if (!registerGame("snake-game", "Snake Game", "Classic snake with modern controls")) {
            Serial.println("❌ Failed to register Snake game");
        }

        if (!registerGame("tetris-game", "Tetris", "Classic falling blocks puzzle")) {
            Serial.println("❌ Failed to register Tetris game");
        }

        if (!registerGame("tilt-maze", "Tilt Maze", "Navigate maze using device tilt")) {
            Serial.println("❌ Failed to register Tilt Maze game");
        }

        stats.totalGames = gameManager->getRegisteredGameCount();
        Serial.printf("✅ Total games registered: %d\n", stats.totalGames);
        return true;
    }

    bool registerGame(const char* id, const char* name, const char* description) {
        // This would typically create and register the game
        // Implementation depends on specific game classes
        return true;
    }

    bool initializeMenuSystem() {
        menuSystem = std::make_unique<GameMenuSystem>();

        if (!menuSystem->initialize(engine.get())) {
            Serial.println("❌ Failed to initialize menu system");
            return false;
        }

        // Add menu items for all registered games
        auto gameList = gameManager->getRegisteredGames();
        for (const auto& gameId : gameList) {
            auto metadata = gameManager->getGameMetadata(gameId);
            menuSystem->addGameEntry(gameId.c_str(), metadata.name.c_str());
        }

        Serial.println("✅ Menu system initialized");
        return true;
    }

    void displaySplashScreen() {
        if (!ENABLE_SPLASH_SCREEN) return;

        M5.Lcd.fillScreen(TFT_BLACK);

        // Draw logo/text
        M5.Lcd.setTextColor(TFT_WHITE);
        M5.Lcd.setTextSize(3);
        M5.Lcd.setCursor(50, 60);
        M5.Lcd.println("HIVE PLATFORM");

        M5.Lcd.setTextSize(2);
        M5.Lcd.setTextColor(TFT_CYAN);
        M5.Lcd.setCursor(80, 100);
        M5.Lcd.println("Multi-Game");
        M5.Lcd.setCursor(80, 120);
        M5.Lcd.println("System v2.0");

        M5.Lcd.setTextSize(1);
        M5.Lcd.setTextColor(TFT_GREEN);
        M5.Lcd.setCursor(10, 180);
        M5.Lcd.printf("Games: %d | Memory: %dKB", stats.totalGames, MEMORY_POOL_SIZE / 1024);

        M5.Lcd.setCursor(10, 200);
        M5.Lcd.printf("Build: %s", HIVE_BUILD_NUMBER);

        delay(3000);
    }

    // ================================================================================
    // CONFIGURATION MANAGEMENT
    // ================================================================================

    void loadConfiguration() {
        preferences.begin(CONFIG_NAMESPACE, true);

        stats.totalPlayTime = preferences.getUInt("total_play_time", 0);
        stats.errorsEncountered = preferences.getUInt("errors_encountered", 0);

        preferences.end();
        Serial.println("📂 Configuration loaded");
    }

    void saveConfiguration() {
        preferences.begin(CONFIG_NAMESPACE, false);

        preferences.putUInt("total_play_time", stats.totalPlayTime);
        preferences.putUInt("errors_encountered", stats.errorsEncountered);
        preferences.putString("last_game", stats.lastGamePlayed);

        preferences.end();
        Serial.println("💾 Configuration saved");
    }

    // ================================================================================
    // SYSTEM MANAGEMENT
    // ================================================================================

    void initializeStats() {
        stats.totalGames = gameManager ? gameManager->getRegisteredGameCount() : 0;
        stats.activeGames = 0;
        stats.sessionStartTime = millis();
        stats.averageFPS = 0.0f;
        stats.memoryUsage = 0;
        stats.errorsEncountered = 0;
        strcpy(stats.lastGamePlayed, "");
        stats.batteryLevel = getBatteryLevel();
        stats.temperature = M5.Axp.GetTempInAXP192();
    }

    void updateStats() {
        static uint32_t lastUpdate = 0;

        if (millis() - lastUpdate >= 5000) { // Update every 5 seconds
            stats.memoryUsage = MEMORY_POOL_SIZE - ESP.getFreeHeap();
            stats.batteryLevel = getBatteryLevel();
            stats.temperature = M5.Axp.GetTempInAXP192();

            if (perfMonitor) {
                stats.averageFPS = perfMonitor->getAverageFPS();
            }

            if (initialized) {
                stats.totalPlayTime += 5; // Add 5 seconds
            }

            lastUpdate = millis();
        }
    }

    void checkPerformanceIssues() {
        if (!perfMonitor) return;

        if (!perfMonitor->isPerformanceGood()) {
            static uint32_t lastWarning = 0;

            if (millis() - lastWarning > 10000) { // Warn every 10 seconds
                Serial.println("⚠️ Performance issues detected");
                lastWarning = millis();

                if (errorManager) {
                    errorManager->logError(ERROR_SYSTEM_CRASH,
                                         "Performance degradation detected", 3);
                }
            }
        }
    }

    void handleAutoSave() {
        static uint32_t lastSave = 0;

        if (ENABLE_AUTO_SAVE && millis() - lastSave > 60000) { // Auto-save every minute
            saveConfiguration();
            lastSave = millis();
        }
    }

    void handleGlobalInput() {
        // Handle global shortcuts regardless of current state
        if (M5.BtnC.wasPressed()) {
            // Emergency return to menu
            if (!inMenu) {
                returnToMenu();
            }
        }

        if (M5.BtnA.pressedFor(3000)) {
            // Long press for system menu
            showSystemMenu();
        }
    }

    void showSystemMenu() {
        // Display system information menu
        M5.Lcd.fillScreen(TFT_BLACK);
        M5.Lcd.setTextColor(TFT_WHITE);
        M5.Lcd.setTextSize(2);
        M5.Lcd.setCursor(10, 10);
        M5.Lcd.println("SYSTEM MENU");

        M5.Lcd.setTextSize(1);
        M5.Lcd.setCursor(10, 40);
        M5.Lcd.printf("FPS: %.1f", stats.averageFPS);
        M5.Lcd.setCursor(10, 55);
        M5.Lcd.printf("Memory: %dKB", stats.memoryUsage / 1024);
        M5.Lcd.setCursor(10, 70);
        M5.Lcd.printf("Battery: %d%%", stats.batteryLevel);
        M5.Lcd.setCursor(10, 85);
        M5.Lcd.printf("Temp: %.1f°C", stats.temperature);
        M5.Lcd.setCursor(10, 100);
        M5.Lcd.printf("Play Time: %ds", stats.totalPlayTime);

        M5.Lcd.setCursor(10, 130);
        M5.Lcd.println("Press any button to exit");

        while (true) {
            M5.update();
            if (M5.BtnA.wasPressed() || M5.BtnB.wasPressed() || M5.BtnC.wasPressed()) {
                break;
            }
            delay(50);
        }

        // Clear screen and return to previous state
        M5.Lcd.fillScreen(TFT_BLACK);
    }

    // ================================================================================
    // UTILITY METHODS
    // ================================================================================

    uint8_t getBatteryLevel() {
        float voltage = M5.Axp.GetBatVoltage();

        if (voltage >= 4.2f) return 100;
        if (voltage >= 4.1f) return 90;
        if (voltage >= 4.0f) return 80;
        if (voltage >= 3.9f) return 70;
        if (voltage >= 3.8f) return 60;
        if (voltage >= 3.7f) return 50;
        if (voltage >= 3.6f) return 40;
        if (voltage >= 3.5f) return 30;
        if (voltage >= 3.4f) return 20;
        if (voltage >= 3.3f) return 10;
        return 5;
    }

    size_t getAvailableMemory() {
        return MEMORY_POOL_SIZE - memoryUsed;
    }
};

// ================================================================================
// GLOBAL PLATFORM INSTANCE
// ================================================================================

std::unique_ptr<HiveGamePlatform> platform;

// ================================================================================
// ARDUINO MAIN FUNCTIONS
// ================================================================================

void setup() {
    // Initialize platform
    platform = std::make_unique<HiveGamePlatform>();

    if (!platform->initialize()) {
        // Critical failure - display error and halt
        M5.Lcd.clear(TFT_RED);
        M5.Lcd.setTextColor(TFT_WHITE);
        M5.Lcd.setTextSize(2);
        M5.Lcd.setCursor(10, 100);
        M5.Lcd.println("INITIALIZATION");
        M5.Lcd.setCursor(10, 130);
        M5.Lcd.println("FAILED");

        while (true) {
            delay(1000);
        }
    }
}

void loop() {
    if (platform) {
        platform->run();
    } else {
        delay(1000);
    }
}

// ================================================================================
// ERROR HANDLING AND RECOVERY
// ================================================================================

extern "C" void app_main() {
    // ESP-IDF entry point
    setup();
    loop();
}

// Crash handler
void crashHandler() {
    M5.Lcd.fillScreen(TFT_RED);
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(10, 100);
    M5.Lcd.println("SYSTEM CRASH");
    M5.Lcd.setCursor(10, 130);
    M5.Lcd.println("Restarting...");

    delay(3000);
    ESP.restart();
}

// Register crash handler
bool registerCrashHandler() {
    esp_register_freertos_tick_hook_for_cpu([](void* arg) {
        // Handle system tick errors
    }, nullptr, 0);

    return true;
}