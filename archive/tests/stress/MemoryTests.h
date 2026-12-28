/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - MEMORY LEAK DETECTION                       ║
 * ║                     Stress Testing and Memory Analysis                       ║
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

// Memory monitoring constants
constexpr size_t LEAK_DETECTION_THRESHOLD = 1024; // 1KB
constexpr size_t CRITICAL_MEMORY_THRESHOLD = 30000; // 30KB
constexpr int STRESS_TEST_ITERATIONS = 1000;
constexpr int MEMORY_TEST_CYCLES = 100;

// =============================================================================
// BASIC MEMORY LEAK DETECTION
// =============================================================================

STRESS_TEST(EngineMemoryLeaks, "Test engine for memory leaks") {
    try {
        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Multiple engine create/destroy cycles
        for (int cycle = 0; cycle < MEMORY_TEST_CYCLES; cycle++) {
            GameEngine engine;
            EngineConfig config = GameEngine::getDefaultConfig();
            config.targetFPS = 40;

            TEST_ASSERT_TRUE(engine.initialize(config), "Engine should initialize");

            // Run engine for a few frames
            for (int frame = 0; frame < 20; frame++) {
                engine.update(0.025f);
            }

            // Explicit cleanup
            engine.shutdown();

            // Check memory after each cycle
            size_t currentMemory = TestFramework::getInstance().getCurrentMemoryUsage();
            size_t memoryDelta = currentMemory - initialMemory;

            TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD, memoryDelta, "Memory growth should be minimal per cycle");
        }

        // Final memory check
        size_t finalMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t totalLeak = finalMemory - initialMemory;

        TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD * 2, totalLeak, "Total memory leak should be minimal");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

STRESS_TEST(GameMemoryLeaks, "Test games for memory leaks") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Test each game for memory leaks
        std::vector<std::function<std::unique_ptr<IGame>(GameEngine*)>> gameFactories = {
            [](GameEngine* e) { return std::make_unique<TicTacToeGame>(e); },
            [](GameEngine* e) { return std::make_unique<TetrisGame>(e); },
            [](GameEngine* e) { return std::make_unique<SnakeGame>(e); },
            [](GameEngine* e) { return std::make_unique<TiltMazeGame>(e); }
        };

        for (const auto& factory : gameFactories) {
            size_t gameInitialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

            // Multiple create/play/destroy cycles
            for (int cycle = 0; cycle < MEMORY_TEST_CYCLES; cycle++) {
                auto game = factory(&engine);

                TEST_ASSERT_TRUE(game->initialize(), "Game should initialize");

                // Simulate gameplay
                for (int frame = 0; frame < 30; frame++) {
                    game->update(0.016f);
                    game->handleInput();
                    game->render();
                }

                // Explicit cleanup
                game->cleanup();
                game.reset();

                size_t currentMemory = TestFramework::getInstance().getCurrentMemoryUsage();
                size_t cycleDelta = currentMemory - gameInitialMemory;

                TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD, cycleDelta, "Game should not leak memory per cycle");
            }
        }

        size_t finalMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t totalLeak = finalMemory - initialMemory;

        TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD * 4, totalLeak, "All games should not leak memory");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

STRESS_TEST(MenuMemoryLeaks, "Test menu system for memory leaks") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        for (int cycle = 0; cycle < MEMORY_TEST_CYCLES; cycle++) {
            MenuManager menuManager(&engine);

            TEST_ASSERT_TRUE(menuManager.initialize(), "Menu should initialize");

            // Register multiple games
            for (int i = 0; i < 10; i++) {
                GameInfo gameInfo = {
                    "game" + std::to_string(i),
                    "Game " + std::to_string(i),
                    "Test game " + std::to_string(i),
                    "1.0",
                    rand() % 65536,
                    rand() % 65536,
                    1,
                    true,
                    "Test",
                    1,
                    true,
                    4.0f
                };
                menuManager.registerGame(gameInfo);
            }

            // Simulate menu usage
            for (int operation = 0; operation < 50; operation++) {
                menuManager.selectNext();
                menuManager.update(0.016f);
                menuManager.render();

                if (operation % 10 == 0) {
                    menuManager.selectPrevious();
                }
            }

            // Explicit cleanup
            menuManager.cleanup();

            size_t currentMemory = TestFramework::getInstance().getCurrentMemoryUsage();
            size_t cycleDelta = currentMemory - initialMemory;

            TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD, cycleDelta, "Menu should not leak memory per cycle");
        }

        size_t finalMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t totalLeak = finalMemory - initialMemory;

        TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD, totalLeak, "Menu system should not leak memory");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// STRESS TESTING
// =============================================================================

STRESS_TEST(RapidObjectCreation, "Test rapid object creation and destruction") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Rapid game creation/destruction
        for (int i = 0; i < STRESS_TEST_ITERATIONS; i++) {
            std::vector<std::unique_ptr<IGame>> games;

            // Create multiple games simultaneously
            for (int j = 0; j < 4; j++) {
                switch (i % 4) {
                    case 0: games.push_back(std::make_unique<TicTacToeGame>(&engine)); break;
                    case 1: games.push_back(std::make_unique<TetrisGame>(&engine)); break;
                    case 2: games.push_back(std::make_unique<SnakeGame>(&engine)); break;
                    case 3: games.push_back(std::make_unique<TiltMazeGame>(&engine)); break;
                }
            }

            // Initialize and run briefly
            for (auto& game : games) {
                game->initialize();
                game->update(0.016f);
                game->render();
                game->cleanup();
            }

            // Automatic destruction via unique_ptr
        }

        size_t finalMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t memoryDelta = finalMemory - initialMemory;

        TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD * 5, memoryDelta, "Rapid creation should not cause memory leaks");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

STRESS_TEST(MemoryFragmentation, "Test memory fragmentation resistance") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Create objects of varying sizes to test fragmentation
        std::vector<std::unique_ptr<IGame>> games;

        // Create and destroy objects of different sizes repeatedly
        for (int cycle = 0; cycle < 50; cycle++) {
            // Create many small objects
            for (int i = 0; i < 10; i++) {
                games.push_back(std::make_unique<TicTacToeGame>(&engine));
                games.back()->initialize();
            }

            // Create some large objects
            games.push_back(std::make_unique<TetrisGame>(&engine));
            games.back()->initialize();
            games.push_back(std::make_unique<SnakeGame>(&engine));
            games.back()->initialize();

            // Use objects briefly
            for (auto& game : games) {
                game->update(0.016f);
                game->render();
            }

            // Remove objects in non-LIFO order to fragment memory
            if (games.size() > 5) {
                // Remove middle elements
                games.erase(games.begin() + games.size() / 2);
                games.erase(games.begin() + games.size() / 3);
            }

            // Clear remaining objects
            for (auto& game : games) {
                game->cleanup();
            }
            games.clear();
        }

        size_t finalMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t memoryDelta = finalMemory - initialMemory;

        TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD * 10, memoryDelta, "Fragmentation should not cause excessive memory usage");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

STRESS_TEST(ConcurrentMemoryPressure, "Test system under concurrent memory pressure") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        config.enableParticles = true;
        config.maxParticles = 200; // Increase particle count for stress
        engine.initialize(config);

        MenuManager menuManager(&engine);
        menuManager.initialize();

        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Simulate memory pressure from multiple sources
        for (int frame = 0; frame < 2000; frame++) {
            // Engine updates
            engine.update(0.025f);

            // Menu operations
            menuManager.update(0.025f);
            menuManager.render();

            // Theme switching (can be memory intensive)
            if (frame % 100 == 0) {
                auto themeManager = engine.getThemeManager();
                if (themeManager) {
                    std::vector<std::string> themes = {"default", "dark", "light", "neon", "retro", "forest", "ocean", "sunset"};
                    themeManager->loadTheme(themes[frame / 100 % themes.size()]);
                }
            }

            // Audio haptic effects
            if (frame % 50 == 0) {
                auto audioHaptic = engine.getAudioHapticSystem();
                if (audioHaptic) {
                    audioHaptic->playSoundEffect("click");
                    audioHaptic->playHapticEffect("light");
                }
            }

            // Particle effects
            if (auto renderingUtils = engine.getRenderingUtils()) {
                for (int i = 0; i < 10; i++) {
                    renderingUtils->drawPixel(rand() % 320, rand() % 240, rand() % 65536);
                }
            }

            // Memory monitoring
            if (frame % 200 == 0) {
                size_t currentMemory = TestFramework::getInstance().getCurrentMemoryUsage();
                size_t memoryDelta = currentMemory - initialMemory;

                TEST_ASSERT_LESS(CRITICAL_MEMORY_THRESHOLD, memoryDelta, "Memory should not exceed critical threshold under pressure");
            }
        }

        size_t finalMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t memoryDelta = finalMemory - initialMemory;

        TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD * 15, memoryDelta, "System should not leak under concurrent pressure");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// MEMORY USAGE ANALYSIS
// =============================================================================

STRESS_TEST(MemoryUsagePatterns, "Analyze memory usage patterns across operations") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        std::vector<std::pair<std::string, size_t>> memorySnapshots;
        size_t baselineMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Baseline
        memorySnapshots.push_back({"Baseline", baselineMemory});

        // Menu creation
        MenuManager menuManager(&engine);
        menuManager.initialize();
        memorySnapshots.push_back({"Menu Initialized", TestFramework::getInstance().getCurrentMemoryUsage()});

        // Game registration
        for (int i = 0; i < 8; i++) {
            GameInfo gameInfo = {"game" + std::to_string(i), "Game " + std::to_string(i), "Test", "1.0",
                                0x07FF, 0xF81F, 1, true, "Test", 1, true, 4.0f};
            menuManager.registerGame(gameInfo);
        }
        memorySnapshots.push_back({"Games Registered", TestFramework::getInstance().getCurrentMemoryUsage()});

        // Game creation
        auto tictactoe = std::make_unique<TicTacToeGame>(&engine);
        tictactoe->initialize();
        memorySnapshots.push_back({"TicTacToe Created", TestFramework::getInstance().getCurrentMemoryUsage()});

        auto tetris = std::make_unique<TetrisGame>(&engine);
        tetris->initialize();
        memorySnapshots.push_back({"Tetris Created", TestFramework::getInstance().getCurrentMemoryUsage()});

        // Theme loading
        auto themeManager = engine.getThemeManager();
        if (themeManager) {
            themeManager->loadTheme("dark");
            memorySnapshots.push_back({"Dark Theme", TestFramework::getInstance().getCurrentMemoryUsage()});

            themeManager->loadTheme("neon");
            memorySnapshots.push_back({"Neon Theme", TestFramework::getInstance().getCurrentMemoryUsage()});
        }

        // Intensive operations
        for (int i = 0; i < 100; i++) {
            engine.update(0.025f);
            menuManager.update(0.025f);
            menuManager.render();

            if (i % 20 == 0) {
                tictactoe->update(0.025f);
                tetris->update(0.025f);
            }
        }
        memorySnapshots.push_back({"After Operations", TestFramework::getInstance().getCurrentMemoryUsage()});

        // Cleanup
        tictactoe->cleanup();
        tetris->cleanup();
        menuManager.cleanup();
        memorySnapshots.push_back({"After Cleanup", TestFramework::getInstance().getCurrentMemoryUsage()});

        // Analyze memory patterns
        for (size_t i = 1; i < memorySnapshots.size(); i++) {
            size_t delta = memorySnapshots[i].second - memorySnapshots[i-1].second;

            TEST_ASSERT_LESS(5000, delta, "Memory jumps should be reasonable for " + memorySnapshots[i].first);
        }

        size_t finalDelta = memorySnapshots.back().second - baselineMemory;
        TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD * 5, finalDelta, "Final memory should be close to baseline");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

STRESS_TEST(HeapStressTest, "Test heap allocation and deallocation stress") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Simulate heavy heap usage patterns
        for (int iteration = 0; iteration < STRESS_TEST_ITERATIONS / 10; iteration++) {
            std::vector<std::unique_ptr<IGame>> gamePool;

            // Create pool of games
            for (int i = 0; i < 20; i++) {
                switch (i % 4) {
                    case 0: gamePool.push_back(std::make_unique<TicTacToeGame>(&engine)); break;
                    case 1: gamePool.push_back(std::make_unique<TetrisGame>(&engine)); break;
                    case 2: gamePool.push_back(std::make_unique<SnakeGame>(&engine)); break;
                    case 3: gamePool.push_back(std::make_unique<TiltMazeGame>(&engine)); break;
                }

                if (gamePool.back()) {
                    gamePool.back()->initialize();
                }
            }

            // Randomly use and destroy games
            while (!gamePool.empty()) {
                // Use random game
                int index = rand() % gamePool.size();
                gamePool[index]->update(0.016f);
                gamePool[index]->render();

                // Randomly destroy some games
                if (rand() % 3 == 0 && gamePool.size() > 1) {
                    gamePool[index]->cleanup();
                    gamePool.erase(gamePool.begin() + index);
                }

                // Engine update
                engine.update(0.016f);
            }
        }

        // Force garbage collection if available
        // (In embedded systems, this might not be available)

        size_t finalMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t memoryDelta = finalMemory - initialMemory;

        TEST_ASSERT_LESS(LEAK_DETECTION_THRESHOLD * 20, memoryDelta, "Heap stress should not cause memory leaks");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

STRESS_TEST(ResourceExhaustionTest, "Test system behavior under resource exhaustion") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        config.maxParticles = 500; // High particle count
        engine.initialize(config);

        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Attempt to exhaust resources
        std::vector<std::unique_ptr<IGame>> games;
        std::vector<std::unique_ptr<MenuManager>> menus;

        // Create many objects
        try {
            for (int i = 0; i < 50; i++) {
                games.push_back(std::make_unique<TetrisGame>(&engine));
                if (games.back()) {
                    games.back()->initialize();
                }

                menus.push_back(std::make_unique<MenuManager>(&engine));
                if (menus.back()) {
                    menus.back()->initialize();
                }

                // Intensive usage
                for (int frame = 0; frame < 10; frame++) {
                    engine.update(0.025f);

                    if (games.back()) games.back()->update(0.025f);
                    if (menus.back()) menus.back()->update(0.025f);
                }

                // Check memory usage
                size_t currentMemory = TestFramework::getInstance().getCurrentMemoryUsage();
                size_t memoryDelta = currentMemory - initialMemory;

                // If memory gets too high, stop creating objects
                if (memoryDelta > CRITICAL_MEMORY_THRESHOLD) {
                    break;
                }
            }
        } catch (...) {
            // Expected under resource exhaustion
        }

        // System should still be functional
        bool engineStillWorking = true;
        try {
            engine.update(0.025f);

            // Test with minimal objects
            auto simpleGame = std::make_unique<TicTacToeGame>(&engine);
            engineStillWorking = simpleGame->initialize();

            if (simpleGame) {
                simpleGame->update(0.025f);
                simpleGame->cleanup();
            }
        } catch (...) {
            engineStillWorking = false;
        }

        TEST_ASSERT_TRUE(engineStillWorking, "System should remain functional even under resource pressure");

        // Cleanup
        for (auto& game : games) {
            if (game) game->cleanup();
        }
        for (auto& menu : menus) {
            if (menu) menu->cleanup();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// MEMORY MONITORING TESTS
// =============================================================================

STRESS_TEST(MemoryMonitoringAccuracy, "Test memory monitoring accuracy") {
    try {
        // Baseline memory reading
        size_t baseline1 = TestFramework::getInstance().getCurrentMemoryUsage();
        delay(10);
        size_t baseline2 = TestFramework::getInstance().getCurrentMemoryUsage();
        delay(10);
        size_t baseline3 = TestFramework::getInstance().getCurrentMemoryUsage();

        // Baseline should be relatively stable
        size_t maxBaseline = std::max({baseline1, baseline2, baseline3});
        size_t minBaseline = std::min({baseline1, baseline2, baseline3});
        size_t baselineVariation = maxBaseline - minBaseline;

        TEST_ASSERT_LESS(1000, baselineVariation, "Baseline memory should be stable");

        // Create objects and test detection
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        size_t afterEngine = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t engineDelta = afterEngine - baseline2;

        TEST_ASSERT_GREATER(1000, engineDelta, "Should detect engine memory usage");

        // Create game and test detection
        auto game = std::make_unique<TicTacToeGame>(&engine);
        game->initialize();

        size_t afterGame = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t gameDelta = afterGame - afterEngine;

        TEST_ASSERT_GREATER(500, gameDelta, "Should detect game memory usage");

        // Cleanup and test detection
        game->cleanup();
        game.reset();

        size_t afterCleanup = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t cleanupDelta = afterGame - afterCleanup;

        TEST_ASSERT_GREATER(400, cleanupDelta, "Should detect memory cleanup");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}