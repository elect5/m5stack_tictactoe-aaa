/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              OPTIMIZED 60 FPS HIVE GAMES - INTEGRATED SYSTEM                ║
 * ║           M5Stack Core2 with Complete Performance Optimization Suite        ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Consistent 60 FPS gameplay with adaptive quality scaling                 ║
 * ║  • Zero-allocation object pooling and memory management                     ║
 * ║  • PSRAM-optimized memory with intelligent allocation                        ║
 * ║  • CPU cache optimization with access pattern analysis                      ║
 * ║  • Battery-aware performance scaling with power profiles                    ║
 * ║  • Real-time performance monitoring and profiling                           ║
 * ║  • Hardware-accelerated DMA rendering with batch optimization               ║
 * ║  • Automatic thermal throttling and performance recovery                     ║
 * ║  • Complete game menu system with smooth transitions                       ║
 * ║  • Multiple games: Tic-Tac-Toe, Tetris, Snake, Tilt Maze                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include <M5Core2.h>
#include <memory>
#include <string>

// Performance optimization systems
#include "src/engine/OptimizedGameEngineIntegration.h"
#include "src/engine/PerformanceManager.h"
#include "src/engine/PSRAMOptimizedMemoryPool.h"
#include "src/engine/OptimizedRenderingPipeline.h"
#include "src/engine/CPUCacheOptimizer.h"
#include "src/engine/BatteryAwarePerformanceScaling.h"
#include "src/engine/GarbageCollectionPrevention.h"
#include "src/engine/PerformanceProfiler.h"

// Original engine includes (for backward compatibility)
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

// Performance optimization systems
OptimizedGameEngine* g_optimizedEngine = nullptr;
PerformanceManager* g_performanceManager = nullptr;
PSRAMMemoryManager* g_psramMemoryManager = nullptr;
OptimizedRenderingPipeline* g_renderingPipeline = nullptr;
CPUCacheOptimizer* g_cpuCacheOptimizer = nullptr;
BatteryAwarePerformanceScaling* g_batteryPerformanceScaling = nullptr;
GarbageCollectionPrevention* g_gcPrevention = nullptr;
PerformanceProfiler* g_performanceProfiler = nullptr;

// Original systems (for backward compatibility)
std::unique_ptr<GameEngine> gameEngine;
std::unique_ptr<MenuManager> menuManager;

// Current game instance
std::unique_ptr<IGame> currentGame;
std::string currentGameId;

// Application state
bool applicationRunning = true;
unsigned long lastFrameTime = 0;
float deltaTime = 0.0f;

// Performance monitoring
bool showPerformanceOverlay = false;
unsigned long lastPerformanceReport = 0;
const unsigned long PERFORMANCE_REPORT_INTERVAL = 5000; // 5 seconds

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
    Serial.println("Initializing Optimized HIVE Games...");

    // Initialize M5Stack
    M5.begin();

    // Initialize optimized performance systems first
    g_optimizedEngine = new OptimizedGameEngine(M5.Lcd);
    if (!g_optimizedEngine) {
        Serial.println("Failed to create optimized engine");
        return false;
    }

    // Configure for maximum performance with battery awareness
    OptimizedEngineConfig config;
    config.targetFPS = 60;
    config.powerProfile = PROFILE_BALANCED;
    config.renderQuality = QUALITY_HIGH;
    config.enablePerformanceManager = true;
    config.enablePSRAMOptimization = true;
    config.enableCPUOptimization = true;
    config.enableBatteryScaling = true;
    config.enableGCPrevention = true;
    config.enableProfiling = DEBUG_MODE; // Enable only in debug builds

    EngineResult result = g_optimizedEngine->initialize(config);
    if (result != ENGINE_SUCCESS) {
        Serial.printf("Failed to initialize optimized engine: %d\n", result);
        return false;
    }

    // Get subsystem pointers for convenience
    g_performanceManager = g_optimizedEngine->getPerformanceManager();
    g_psramMemoryManager = g_optimizedEngine->getMemoryManager();
    g_renderingPipeline = g_optimizedEngine->getRenderingPipeline();
    g_cpuCacheOptimizer = g_optimizedEngine->getBatteryScaling();
    g_batteryPerformanceScaling = g_optimizedEngine->getBatteryScaling();
    g_gcPrevention = g_optimizedEngine->getGCPrevention();
    g_performanceProfiler = g_optimizedEngine->getPerformanceProfiler();

    // Create original game engine for compatibility
    gameEngine = std::make_unique<GameEngine>();
    if (!gameEngine) {
        Serial.println("Failed to create legacy game engine");
        return false;
    }

    // Initialize game engine
    EngineConfig legacyConfig = GameEngine::getDefaultConfig();
    legacyConfig.screenWidth = 320;
    legacyConfig.screenHeight = 240;
    legacyConfig.targetFPS = 60; // Increased to match optimized system
    legacyConfig.performanceMonitoring = true;

    if (!gameEngine->initialize(legacyConfig)) {
        Serial.println("Failed to initialize legacy game engine");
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

    // Pre-allocate memory pools for better performance
    if (g_gcPrevention) {
        g_gcPrevention->createPool({sizeof(Particle), 50, 200, true, 2, "Particles"});
        g_gcPrevention->createPool({sizeof(Animation), 20, 100, true, 1.5f, "Animations"});
        g_gcPrevention->createPool({sizeof(UIElement), 30, 150, true, 2, "UI Elements"});
        Serial.println("Object pools created successfully");
    }

    // Warm up CPU cache with frequently accessed data
    if (g_cpuCacheOptimizer) {
        // Pre-warm game engine data
        g_cpuCacheOptimizer->prefetchMemory(&gameEngine, sizeof(GameEngine));
    }

    // Start the application with menu
    menuManager->start();

    // Enable performance overlay in debug mode
    #ifdef DEBUG_MODE
    showPerformanceOverlay = true;
    g_optimizedEngine->setPerformanceOverlay(true, true);
    #endif

    Serial.println("Optimized HIVE Games initialized successfully");

    // Print initial performance summary
    auto summary = g_optimizedEngine->getPerformanceSummary();
    Serial.printf("Initial Performance: %.1f FPS target, %.1f MB memory available\n",
                 summary.targetFPS, (ESP.getHeapSize() - summary.memoryUsage) / (1024.0f * 1024.0f));

    return true;
}

void updateApplication() {
    // Begin optimized frame timing
    SYSTEM_BEGIN_FRAME();

    // Calculate delta time
    unsigned long currentTime = millis();
    deltaTime = (currentTime - lastFrameTime) / 1000.0f;
    lastFrameTime = currentTime;

    // Cap delta time to prevent huge jumps
    if (deltaTime > 0.1f) {
        deltaTime = 0.1f;
    }

    // Update optimized engine systems
    SYSTEM_UPDATE(deltaTime);

    // Update based on current state with performance monitoring
    if (menuManager->isInMenu()) {
        PROFILE_FUNCTION_ZONE(ZONE_UI);
        // Update menu system
        menuManager->update(deltaTime);
    } else if (menuManager->isInGame() && currentGame) {
        PROFILE_FUNCTION_ZONE(ZONE_GAME_LOOP);
        // Update current game
        currentGame->update(deltaTime);

        // Check if game wants to return to menu
        if (currentGame->shouldReturnToMenu()) {
            menuManager->returnToMenu(true);
            cleanupCurrentGame();
        }
    }

    // Update legacy engine systems
    if (gameEngine) {
        PROFILE_FUNCTION();
        gameEngine->update(deltaTime);
    }

    // Check for performance regressions and optimize
    if (g_optimizedEngine) {
        static unsigned long lastOptimizationCheck = 0;
        if (currentTime - lastOptimizationCheck > 10000) { // Check every 10 seconds
            if (g_optimizedEngine->detectRegressions()) {
                Serial.println("Performance regression detected - applying optimizations");
                g_optimizedEngine->optimize();
            }
            lastOptimizationCheck = currentTime;
        }
    }

    // Periodic performance reporting
    if (currentTime - lastPerformanceReport > PERFORMANCE_REPORT_INTERVAL) {
        if (g_optimizedEngine) {
            auto summary = g_optimizedEngine->getPerformanceSummary();
            Serial.printf("Performance: %.1f FPS, %.1fms frame, %d KB memory, %.1f%% battery\n",
                         summary.currentFPS, summary.frameTime,
                         summary.memoryUsage / 1024, summary.batteryLevel);

            // Check for performance issues
            if (!g_optimizedEngine->isMeetingTargets()) {
                auto recommendations = g_optimizedEngine->getOptimizationRecommendations();
                for (const auto& rec : recommendations) {
                    Serial.printf("Recommendation: %s\n", rec.c_str());
                }
            }
        }
        lastPerformanceReport = currentTime;
    }

    // End optimized frame timing
    SYSTEM_END_FRAME();
}

void renderApplication() {
    // Begin optimized rendering
    SYSTEM_RENDER();

    // Clear screen with optimized pipeline
    SYSTEM_CLEAR_SCREEN(0x0000);

    // Render based on current state with performance monitoring
    if (menuManager->isInMenu()) {
        PROFILE_FUNCTION_ZONE(ZONE_UI);
        // Render menu system using optimized rendering
        menuManager->render();
    } else if (menuManager->isInGame() && currentGame) {
        PROFILE_FUNCTION_ZONE(ZONE_RENDERING);
        // Render current game
        currentGame->render();

        // Render menu overlay if visible
        if (menuManager->isMenuVisible()) {
            menuManager->render();
        }
    }

    // Render performance overlay if enabled
    if (showPerformanceOverlay && g_optimizedEngine) {
        // The overlay is handled by the optimized engine
    }

    // Legacy performance warning (for backward compatibility)
    if (gameEngine && gameEngine->getPerformanceStats().dropFrames) {
        auto& stats = gameEngine->getPerformanceStats();

        // Performance warning indicator using optimized rendering
        int screenWidth, screenHeight;
        gameEngine->getScreenDimensions(screenWidth, screenHeight);

        if (g_renderingPipeline) {
            // Use optimized rendering for warning
            g_renderingPipeline->drawText("⚠ LOW FPS", screenWidth - 80, screenHeight - 20,
                                         nullptr, 0xF800, 1);
        }
    }
}

void handleInput() {
    // Begin input handling with performance monitoring
    SYSTEM_HANDLE_INPUT();

    // Update M5Stack input
    M5.update();

    // Handle input based on current state
    if (menuManager->isInMenu() || menuManager->isMenuVisible()) {
        PROFILE_FUNCTION_ZONE(ZONE_INPUT);
        // Let menu manager handle input
        menuManager->handleInput();
    } else if (menuManager->isInGame() && currentGame) {
        PROFILE_FUNCTION_ZONE(ZONE_INPUT);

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

        // Check for performance overlay toggle (debug mode only)
        #ifdef DEBUG_MODE
        if (M5.BtnC.wasPressed()) {
            showPerformanceOverlay = !showPerformanceOverlay;
            if (g_optimizedEngine) {
                g_optimizedEngine->setPerformanceOverlay(showPerformanceOverlay, true);
            }
        }
        #endif

        // Let game handle input
        currentGame->handleInput();
    }

    // Handle legacy engine input
    if (gameEngine) {
        PROFILE_FUNCTION();
        gameEngine->handleInput();
    }
}

void cleanupApplication() {
    Serial.println("Cleaning up Optimized HIVE Games...");

    // Generate final performance report
    if (g_optimizedEngine) {
        String report = g_optimizedEngine->generateComprehensiveReport();
        Serial.println("=== FINAL PERFORMANCE REPORT ===");
        Serial.println(report);
    }

    // Cleanup current game
    cleanupCurrentGame();

    // Cleanup menu manager
    menuManager.reset();

    // Cleanup optimized engine systems first
    if (g_optimizedEngine) {
        g_optimizedEngine->shutdown();
        delete g_optimizedEngine;
        g_optimizedEngine = nullptr;
    }

    // Clear global pointers
    g_performanceManager = nullptr;
    g_psramMemoryManager = nullptr;
    g_renderingPipeline = nullptr;
    g_cpuCacheOptimizer = nullptr;
    g_batteryPerformanceScaling = nullptr;
    g_gcPrevention = nullptr;
    g_performanceProfiler = nullptr;

    // Cleanup legacy game engine
    if (gameEngine) {
        gameEngine->shutdown();
        gameEngine.reset();
    }

    Serial.println("Optimized HIVE Games cleaned up successfully");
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
        // Update application logic with optimized timing
        updateApplication();

        // Render frame with optimized pipeline
        renderApplication();

        // Handle input with optimized processing
        handleInput();

        // Battery-aware frame timing for optimal 60 FPS
        if (g_batteryPerformanceScaling) {
            auto batteryLevel = SYSTEM_GET_BATTERY_LEVEL();

            // Adaptive delay based on battery level and performance
            if (batteryLevel < 20.0f) {
                // Power saving mode - longer delay
                delay(33); // ~30 FPS
            } else if (batteryLevel < 50.0f) {
                // Balanced mode
                delay(20); // ~50 FPS
            } else {
                // Performance mode - target 60 FPS
                delay(16); // ~60 FPS
            }
        } else {
            // Fallback to original timing
            delay(16); // ~60 FPS
        }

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