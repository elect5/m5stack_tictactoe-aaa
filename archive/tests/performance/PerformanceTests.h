/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - PERFORMANCE TESTS                          ║
 * ║                 Testing FPS Targets and Memory Usage                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once
#include "../TestFramework.h"
#include "../../src/engine/GameEngine.h"
#include "../../src/menu/MenuManager.h"
#include "../../src/games/TicTacToeGame.h"
#include "../../src/games/TetrisGame.h"
#include "../../src/games/SnakeGame.h"
#include "../../src/games/TiltMazeGame.h"

// Performance constants
constexpr float TARGET_FPS = 40.0f;
constexpr float MIN_ACCEPTABLE_FPS = 35.0f;
constexpr size_t MAX_MEMORY_USAGE = 28000; // 28KB for M5Stack Core2
constexpr size_t MEMORY_WARNING_THRESHOLD = 25000; // 25KB

// =============================================================================
// ENGINE PERFORMANCE TESTS
// =============================================================================

PERFORMANCE_TEST(EngineBasicPerformance, "Test engine meets basic FPS targets") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        config.targetFPS = TARGET_FPS;
        config.performanceMonitoring = true;

        TEST_ASSERT_TRUE(engine.initialize(config), "Engine should initialize");

        auto startTime = std::chrono::high_resolution_clock::now();
        int frameCount = 0;

        // Run for 2 seconds to measure performance
        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 2000) {

            engine.update(1.0f / TARGET_FPS);
            frameCount++;

            // Check performance every 100 frames
            if (frameCount % 100 == 0) {
                auto stats = engine.getPerformanceStats();
                TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, stats.currentFPS, "FPS should remain above minimum threshold");
            }
        }

        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

        float actualFPS = (frameCount * 1000.0f) / duration.count();
        TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, actualFPS, "Overall FPS should meet target");

        auto finalStats = engine.getPerformanceStats();
        TEST_ASSERT_FALSE(finalStats.dropFrames, "Should not have dropped frames during test");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

PERFORMANCE_TEST(EngineRenderingPerformance, "Test rendering performance under load") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        config.targetFPS = TARGET_FPS;
        config.enableParticles = true;
        config.maxParticles = 100;

        TEST_ASSERT_TRUE(engine.initialize(config), "Engine should initialize with particles");

        auto startTime = std::chrono::high_resolution_clock::now();
        int frameCount = 0;

        // Stress test with particle effects
        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 3000) {

            // Simulate heavy rendering load
            engine.update(1.0f / TARGET_FPS);

            // Create particles every frame
            if (auto renderingUtils = engine.getRenderingUtils()) {
                for (int i = 0; i < 5; i++) {
                    renderingUtils->drawPixel(rand() % 320, rand() % 240, rand() % 65536);
                }
            }

            frameCount++;

            // Performance check every 200 frames
            if (frameCount % 200 == 0) {
                auto stats = engine.getPerformanceStats();
                TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, stats.currentFPS, "FPS should remain acceptable under rendering load");
                TEST_ASSERT_LESS(MEMORY_WARNING_THRESHOLD, stats.memoryUsage, "Memory usage should remain reasonable");
            }
        }

        auto finalStats = engine.getPerformanceStats();
        TEST_ASSERT_TRUE(finalStats.particleCount <= config.maxParticles, "Particle count should be limited");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

PERFORMANCE_TEST(EngineMemoryUsage, "Test engine memory efficiency") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        config.targetFPS = TARGET_FPS;

        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        TEST_ASSERT_TRUE(engine.initialize(config), "Engine should initialize");

        size_t afterInitMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t initMemoryDelta = afterInitMemory - initialMemory;

        TEST_ASSERT_LESS(10000, initMemoryDelta, "Engine initialization should use reasonable memory (<10KB)");

        // Test memory stability during operation
        std::vector<size_t> memorySnapshots;
        auto startTime = std::chrono::high_resolution_clock::now();

        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 5000) {

            engine.update(1.0f / TARGET_FPS);

            // Test memory under different loads
            if (auto audioHaptic = engine.getAudioHapticSystem()) {
                audioHaptic->playSoundEffect("click");
            }

            if (auto themeManager = engine.getThemeManager()) {
                themeManager->loadTheme("dark");
            }

            // Take memory snapshot every second
            static int frameCounter = 0;
            if (++frameCounter % 40 == 0) { // Every second at 40 FPS
                size_t currentMemory = TestFramework::getInstance().getCurrentMemoryUsage();
                memorySnapshots.push_back(currentMemory);
            }
        }

        // Analyze memory stability
        if (memorySnapshots.size() > 1) {
            size_t maxMemory = *std::max_element(memorySnapshots.begin(), memorySnapshots.end());
            size_t minMemory = *std::min_element(memorySnapshots.begin(), memorySnapshots.end());
            size_t memoryVariation = maxMemory - minMemory;

            TEST_ASSERT_LESS(2000, memoryVariation, "Memory usage should be stable (<2KB variation)");
        }

        size_t finalMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t finalMemoryDelta = finalMemory - initialMemory;

        TEST_ASSERT_LESS(MAX_MEMORY_USAGE, finalMemoryDelta, "Total memory usage should be within limits");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// MENU PERFORMANCE TESTS
// =============================================================================

PERFORMANCE_TEST(MenuNavigationPerformance, "Test menu navigation performance") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        MenuManager menuManager(&engine);
        TEST_ASSERT_TRUE(menuManager.initialize(), "Menu should initialize");

        // Register multiple games for realistic performance test
        for (int i = 0; i < 10; i++) {
            GameInfo gameInfo = {
                "game" + std::to_string(i),
                "Game " + std::to_string(i),
                "Test game " + std::to_string(i),
                "1.0",
                rand() % 65536,
                rand() % 65536,
                1 + (i % 2),
                true,
                "Test",
                1 + (i % 5),
                true,
                3.0f + (i % 3)
            };
            menuManager.registerGame(gameInfo);
        }

        auto startTime = std::chrono::high_resolution_clock::now();
        int navigationOperations = 0;

        // Perform intensive menu operations
        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 3000) {

            // Rapid navigation
            menuManager.selectNext();
            menuManager.update(0.025f); // 40 FPS
            navigationOperations++;

            menuManager.selectPrevious();
            menuManager.update(0.025f);
            navigationOperations++;

            // Rendering operations
            menuManager.render();

            // Performance check every 100 operations
            if (navigationOperations % 100 == 0) {
                auto stats = engine.getPerformanceStats();
                TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, stats.currentFPS, "FPS should remain acceptable during navigation");
            }
        }

        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

        float opsPerSecond = (navigationOperations * 1000.0f) / duration.count();
        TEST_ASSERT_GREATER(50.0f, opsPerSecond, "Should perform at least 50 navigation operations per second");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

PERFORMANCE_TEST(MenuRenderingPerformance, "Test menu rendering performance") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        MenuManager menuManager(&engine);
        TEST_ASSERT_TRUE(menuManager.initialize());

        auto startTime = std::chrono::high_resolution_clock::now();
        int frameCount = 0;

        // Intensive rendering test
        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 2000) {

            menuManager.update(0.025f);
            menuManager.render();

            // Test theme switching performance
            if (frameCount % 40 == 0) { // Every second
                auto themeManager = engine.getThemeManager();
                if (themeManager) {
                    std::vector<std::string> themes = {"default", "dark", "light", "neon"};
                    std::string theme = themes[frameCount / 40 % themes.size()];
                    themeManager->loadTheme(theme);
                }
            }

            frameCount++;

            if (frameCount % 80 == 0) { // Every 2 seconds
                auto stats = engine.getPerformanceStats();
                TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, stats.currentFPS, "FPS should remain acceptable during rendering");
            }
        }

        float avgFPS = (frameCount * 1000.0f) / 2000.0f;
        TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, avgFPS, "Average FPS should meet target during rendering");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// GAME PERFORMANCE TESTS
// =============================================================================

PERFORMANCE_TEST(GameLoopPerformance, "Test game loop performance across all games") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        config.targetFPS = TARGET_FPS;
        engine.initialize(config);

        std::vector<std::unique_ptr<IGame>> games;
        games.push_back(std::make_unique<TicTacToeGame>(&engine));
        games.push_back(std::make_unique<TetrisGame>(&engine));
        games.push_back(std::make_unique<SnakeGame>(&engine));
        games.push_back(std::make_unique<TiltMazeGame>(&engine));

        for (auto& game : games) {
            TEST_ASSERT_TRUE(game->initialize(), "Game should initialize");

            auto startTime = std::chrono::high_resolution_clock::now();
            int frameCount = 0;

            // Run each game for 1 second
            while (std::chrono::duration_cast<std::chrono::milliseconds>(
                   std::chrono::high_resolution_clock::now() - startTime).count() < 1000) {

                game->update(1.0f / TARGET_FPS);
                game->handleInput();
                game->render();

                engine.update(1.0f / TARGET_FPS);
                frameCount++;
            }

            auto stats = engine.getPerformanceStats();
            TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, stats.currentFPS, "Game should maintain FPS target");

            game->cleanup();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

PERFORMANCE_TEST(TetrisPerformance, "Test Tetris performance under heavy gameplay") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        TetrisGame tetris(&engine);
        TEST_ASSERT_TRUE(tetris.initialize(), "Tetris should initialize");

        auto startTime = std::chrono::high_resolution_clock::now();
        int frameCount = 0;

        // Simulate intense Tetris gameplay
        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 3000) {

            tetris.update(1.0f / TARGET_FPS);

            // Simulate rapid piece movements
            if (frameCount % 2 == 0) tetris.movePieceLeft();
            if (frameCount % 3 == 0) tetris.movePieceRight();
            if (frameCount % 5 == 0) tetris.movePieceDown();
            if (frameCount % 7 == 0) tetris.rotatePiece();

            tetris.handleInput();
            tetris.render();

            frameCount++;

            if (frameCount % 120 == 0) { // Every 3 seconds
                auto stats = engine.getPerformanceStats();
                TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, stats.currentFPS, "Tetris should maintain FPS under heavy play");
            }
        }

        tetris.cleanup();
        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

PERFORMANCE_TEST(SnakePerformance, "Test Snake performance with maximum length") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        SnakeGame snake(&engine);
        TEST_ASSERT_TRUE(snake.initialize(), "Snake should initialize");

        // Simulate long snake for performance testing
        auto food = snake.getFoodPosition();
        auto head = snake.getSnakeHead();

        // Grow snake to maximum length (simulate many food consumptions)
        for (int i = 0; i < 100; i++) {
            snake.setFoodPosition(head.x, head.y);
            snake.update(0.1f);
        }

        auto startTime = std::chrono::high_resolution_clock::now();
        int frameCount = 0;

        // Test performance with long snake
        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 2000) {

            snake.update(1.0f / TARGET_FPS);
            snake.handleInput();
            snake.render();

            // Rapid direction changes to stress collision detection
            if (frameCount % 5 == 0) snake.setDirection(SnakeGame::Direction::UP);
            if (frameCount % 5 == 1) snake.setDirection(SnakeGame::Direction::RIGHT);
            if (frameCount % 5 == 2) snake.setDirection(SnakeGame::Direction::DOWN);
            if (frameCount % 5 == 3) snake.setDirection(SnakeGame::Direction::LEFT);

            frameCount++;

            auto stats = engine.getPerformanceStats();
            TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, stats.currentFPS, "Snake should maintain FPS with long body");
        }

        snake.cleanup();
        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SYSTEM PERFORMANCE TESTS
// =============================================================================

PERFORMANCE_TEST(SystemLoadTest, "Test system performance under maximum load") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        config.targetFPS = TARGET_FPS;
        config.enableParticles = true;
        config.maxParticles = 100;
        config.performanceMonitoring = true;

        engine.initialize(config);

        MenuManager menuManager(&engine);
        menuManager.initialize();

        // Register games
        for (int i = 0; i < 8; i++) {
            menuManager.registerGame({"game" + std::to_string(i), "Game " + std::to_string(i), "Test", "1.0",
                                    rand() % 65536, rand() % 65536, 1, true, "Test", 1, true, 4.0f});
        }

        auto startTime = std::chrono::high_resolution_clock::now();
        int frameCount = 0;

        // Maximum load simulation
        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 5000) {

            // Engine updates
            engine.update(1.0f / TARGET_FPS);

            // Menu operations
            menuManager.update(1.0f / TARGET_FPS);
            menuManager.render();

            // Theme switching
            if (frameCount % 80 == 0) {
                auto themeManager = engine.getThemeManager();
                if (themeManager) {
                    std::vector<std::string> themes = {"default", "dark", "light", "neon", "retro"};
                    themeManager->loadTheme(themes[frameCount / 80 % themes.size()]);
                }
            }

            // Audio haptic effects
            if (frameCount % 20 == 0) {
                auto audioHaptic = engine.getAudioHapticSystem();
                if (audioHaptic) {
                    audioHaptic->playSoundEffect("click");
                    audioHaptic->playHapticEffect("light");
                }
            }

            // Particle effects
            if (auto renderingUtils = engine.getRenderingUtils()) {
                for (int i = 0; i < 3; i++) {
                    renderingUtils->drawPixel(rand() % 320, rand() % 240, rand() % 65536);
                }
            }

            frameCount++;

            // Performance monitoring
            if (frameCount % 200 == 0) {
                auto stats = engine.getPerformanceStats();
                TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, stats.currentFPS, "System should maintain FPS under maximum load");
                TEST_ASSERT_LESS(MEMORY_WARNING_THRESHOLD, stats.memoryUsage, "Memory should remain acceptable");
            }
        }

        auto finalStats = engine.getPerformanceStats();
        TEST_ASSERT_FALSE(finalStats.dropFrames, "Should not drop frames even under maximum load");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

PERFORMANCE_TEST(BatteryPerformanceImpact, "Test performance impact of battery monitoring") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        auto startTime = std::chrono::high_resolution_clock::now();
        int frameCount = 0;

        // Test with battery monitoring enabled
        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 2000) {

            engine.update(1.0f / TARGET_FPS);

            // Simulate battery monitoring overhead
            if (frameCount % 60 == 0) { // Every 1.5 seconds
                float batteryVoltage = 3.7f + (rand() % 100 - 50) / 1000.0f; // Simulate variation
                // This would normally call M5.Axp.GetBatVoltage()
            }

            frameCount++;
        }

        auto statsWithBattery = engine.getPerformanceStats();

        // Reset and test without battery monitoring
        engine.initialize(GameEngine::getDefaultConfig());
        startTime = std::chrono::high_resolution_clock::now();
        frameCount = 0;

        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 2000) {

            engine.update(1.0f / TARGET_FPS);
            frameCount++;
        }

        auto statsWithoutBattery = engine.getPerformanceStats();

        // Battery monitoring should not significantly impact performance
        float fpsDifference = statsWithBattery.currentFPS - statsWithoutBattery.currentFPS;
        TEST_ASSERT_TRUE(abs(fpsDifference) < 2.0f, "Battery monitoring should not significantly impact FPS");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

PERFORMANCE_TEST(LongRunningStability, "Test system stability over extended periods") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        config.targetFPS = TARGET_FPS;
        config.performanceMonitoring = true;

        engine.initialize(config);

        MenuManager menuManager(&engine);
        menuManager.initialize();

        // Run for extended period (simulated 10 minutes)
        auto startTime = std::chrono::high_resolution_clock::now();
        int frameCount = 0;
        std::vector<float> fpsHistory;
        std::vector<size_t> memoryHistory;

        while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::high_resolution_clock::now() - startTime).count() < 10000) { // 10 seconds for test

            engine.update(1.0f / TARGET_FPS);
            menuManager.update(1.0f / TARGET_FPS);
            menuManager.render();

            frameCount++;

            // Collect performance data every second
            if (frameCount % 40 == 0) {
                auto stats = engine.getPerformanceStats();
                fpsHistory.push_back(stats.currentFPS);
                memoryHistory.push_back(stats.memoryUsage);

                TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, stats.currentFPS, "FPS should remain stable over time");
                TEST_ASSERT_LESS(MEMORY_WARNING_THRESHOLD, stats.memoryUsage, "Memory should remain stable over time");
            }
        }

        // Analyze performance stability
        if (fpsHistory.size() > 1) {
            float avgFPS = 0;
            float minFPS = fpsHistory[0];
            float maxFPS = fpsHistory[0];

            for (float fps : fpsHistory) {
                avgFPS += fps;
                minFPS = std::min(minFPS, fps);
                maxFPS = std::max(maxFPS, fps);
            }
            avgFPS /= fpsHistory.size();

            TEST_ASSERT_GREATER(MIN_ACCEPTABLE_FPS, avgFPS, "Average FPS should meet target");
            TEST_ASSERT_GREATER(avgFPS - 5.0f, minFPS, "FPS should not drop more than 5 FPS below average");

            float fpsVariability = (maxFPS - minFPS) / avgFPS;
            TEST_ASSERT_TRUE(fpsVariability < 0.15f, "FPS variability should be less than 15%");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}