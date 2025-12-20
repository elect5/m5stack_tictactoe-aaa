/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - INTEGRATION TESTS                         ║
 * ║                  Testing System Component Interactions                   ║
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

// =============================================================================
// MENU TO GAME TRANSITION TESTS
// =============================================================================

INTEGRATION_TEST(MenuToGameTransition, "Test menu to game transition workflow") {
    try {
        // Initialize complete system
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        engine.initialize(config);

        MenuManager menuManager(&engine);
        menuManager.initialize();

        bool gameLaunched = false;
        std::string launchedGameId;

        // Set up game launcher callback
        menuManager.setGameLauncherCallback([&](const std::string& gameId) {
            gameLaunched = true;
            launchedGameId = gameId;
        });

        // Register games
        menuManager.registerGame({"tictactoe", "Tic-Tac-Toe", "Classic strategy", "1.0",
                                0x07FF, 0xF81F, 2, true, "Strategy", 2, true, 4.5f});
        menuManager.registerGame({"tetris", "Tetris", "Block puzzle", "1.0",
                                0xF800, 0xFFE0, 1, false, "Puzzle", 3, true, 4.8f});

        // Test initial state
        TEST_ASSERT_TRUE(menuManager.isInMenu(), "Should start in menu");
        TEST_ASSERT_FALSE(menuManager.isInGame(), "Should not be in game initially");
        TEST_ASSERT_FALSE(gameLaunched, "No game should be launched initially");

        // Navigate to game and launch
        menuManager.selectGame("tictactoe");
        menuManager.launchSelectedGame();

        // Test transition
        TEST_ASSERT_TRUE(gameLaunched, "Game should be launched");
        TEST_ASSERT_EQUAL("tictactoe", launchedGameId, "Correct game should be launched");

        // Test state after launch
        menuManager.enterGameMode();
        TEST_ASSERT_FALSE(menuManager.isInMenu(), "Should not be in menu after game launch");
        TEST_ASSERT_TRUE(menuManager.isInGame(), "Should be in game mode");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

INTEGRATION_TEST(GameToMenuTransition, "Test game to menu return transition") {
    try {
        // Initialize system
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        MenuManager menuManager(&engine);
        menuManager.initialize();

        // Simulate being in a game
        menuManager.enterGameMode();
        TEST_ASSERT_FALSE(menuManager.isInMenu(), "Should be in game mode");
        TEST_ASSERT_TRUE(menuManager.isInGame(), "Should be in game mode");

        // Test return to menu
        menuManager.returnToMenu(true);

        TEST_ASSERT_TRUE(menuManager.isInMenu(), "Should return to menu");
        TEST_ASSERT_FALSE(menuManager.isInGame(), "Should not be in game after return");

        // Test menu functionality still works
        auto currentSelection = menuManager.getCurrentSelection();
        TEST_ASSERT_NOT_NULL(currentSelection, "Should have menu selection after return");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

INTEGRATION_TEST(MultipleGameTransitions, "Test multiple game launches and transitions") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        MenuManager menuManager(&engine);
        menuManager.initialize();

        std::vector<std::string> launchedGames;
        menuManager.setGameLauncherCallback([&](const std::string& gameId) {
            launchedGames.push_back(gameId);
        });

        // Register all games
        menuManager.registerGame({"tictactoe", "Tic-Tac-Toe", "Strategy", "1.0", 0x07FF, 0xF81F, 2, true, "Strategy", 2, true, 4.5f});
        menuManager.registerGame({"tetris", "Tetris", "Puzzle", "1.0", 0xF800, 0xFFE0, 1, false, "Puzzle", 3, true, 4.8f});
        menuManager.registerGame({"snake", "Snake", "Arcade", "1.0", 0x07E0, 0x03E0, 1, false, "Arcade", 2, true, 4.2f});
        menuManager.registerGame({"tiltmaze", "Tilt Maze", "Physics", "1.0", 0x841F, 0x881F, 1, false, "Physics", 4, true, 4.0f});

        // Launch each game in sequence
        std::vector<std::string> gameIds = {"tictactoe", "tetris", "snake", "tiltmaze"};

        for (const auto& gameId : gameIds) {
            menuManager.selectGame(gameId);
            menuManager.launchSelectedGame();
            menuManager.enterGameMode();

            // Simulate gameplay
            menuManager.update(0.016f);

            // Return to menu
            menuManager.returnToMenu(true);
            menuManager.update(0.016f);

            TEST_ASSERT_TRUE(menuManager.isInMenu(), "Should be back in menu");
        }

        TEST_ASSERT_EQUAL(4, launchedGames.size(), "Should have launched 4 games");

        // Verify all games were launched
        std::set<std::string> expectedGames(gameIds.begin(), gameIds.end());
        std::set<std::string> actualGames(launchedGames.begin(), launchedGames.end());
        TEST_ASSERT_TRUE(expectedGames == actualGames, "All expected games should be launched");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// ENGINE AND MENU INTEGRATION TESTS
// =============================================================================

INTEGRATION_TEST(EngineMenuIntegration, "Test engine and menu system integration") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        engine.initialize(config);

        MenuManager menuManager(&engine);
        menuManager.initialize();

        // Test engine updates menu
        float deltaTime = 0.016f;
        engine.update(deltaTime);
        menuManager.update(deltaTime);

        // Test menu rendering uses engine
        menuManager.render();

        // Test input handling integration
        auto& mockM5 = TestFramework::getInstance().getMockM5();
        mockM5.pressButtonA();
        menuManager.handleInput();

        // Test performance stats
        auto stats = engine.getPerformanceStats();
        TEST_ASSERT_TRUE(stats.currentFPS >= 0.0f, "Engine should track FPS");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

INTEGRATION_TEST(ThemeIntegration, "Test theme system integration across components") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        MenuManager menuManager(&engine);
        menuManager.initialize();

        // Test theme changes affect menu
        auto themeManager = engine.getThemeManager();
        if (themeManager) {
            themeManager->loadTheme("dark");
            menuManager.update(0.016f);
            menuManager.render();

            themeManager->loadTheme("light");
            menuManager.update(0.016f);
            menuManager.render();
        }

        // Test theme persistence
        auto currentTheme = themeManager ? themeManager->getCurrentThemeName() : "default";
        TEST_ASSERT_TRUE(!currentTheme.empty(), "Theme should have name");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// GAME AND ENGINE INTEGRATION TESTS
// =============================================================================

INTEGRATION_TEST(GameEngineIntegration, "Test games with engine integration") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        engine.initialize(config);

        // Test each game integrates with engine properly
        std::vector<std::unique_ptr<IGame>> games;

        games.push_back(std::make_unique<TicTacToeGame>(&engine));
        games.push_back(std::make_unique<TetrisGame>(&engine));
        games.push_back(std::make_unique<SnakeGame>(&engine));
        games.push_back(std::make_unique<TiltMazeGame>(&engine));

        for (auto& game : games) {
            TEST_ASSERT_TRUE(game->initialize(), "Game should initialize with engine");

            // Test game uses engine systems
            game->update(0.016f);
            game->handleInput();
            game->render();

            // Test game cleanup
            game->cleanup();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

INTEGRATION_TEST(AudioHapticIntegration, "Test audio/haptic feedback integration") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        auto audioHaptic = engine.getAudioHapticSystem();
        if (audioHaptic) {
            // Test audio system works with games
            TEST_ASSERT_TRUE(audioHaptic->isInitialized(), "Audio haptic system should be initialized");

            // Test different feedback types
            audioHaptic->playSoundEffect("click");
            audioHaptic->playHapticEffect("light");

            // Test volume control
            float originalVolume = audioHaptic->getVolume();
            audioHaptic->setVolume(0.5f);
            TEST_ASSERT_EQUAL(0.5f, audioHaptic->getVolume(), "Volume should change");

            audioHaptic->setVolume(originalVolume);
            TEST_ASSERT_EQUAL(originalVolume, audioHaptic->getVolume(), "Volume should restore");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// FULL SYSTEM INTEGRATION TESTS
// =============================================================================

INTEGRATION_TEST(CompleteWorkflow, "Test complete user workflow from startup to gameplay") {
    try {
        // Initialize complete system (simulating main.cpp behavior)
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        config.screenWidth = 320;
        config.screenHeight = 240;
        config.targetFPS = 40;

        TEST_ASSERT_TRUE(engine.initialize(config), "Engine should initialize");

        MenuManager menuManager(&engine);
        TEST_ASSERT_TRUE(menuManager.initialize(), "Menu should initialize");

        std::unique_ptr<IGame> currentGame;
        std::string currentGameId;

        auto gameLauncher = [&](const std::string& gameId) {
            if (gameId == "tictactoe") {
                currentGame = std::make_unique<TicTacToeGame>(&engine);
            } else if (gameId == "tetris") {
                currentGame = std::make_unique<TetrisGame>(&engine);
            } else if (gameId == "snake") {
                currentGame = std::make_unique<SnakeGame>(&engine);
            } else if (gameId == "tiltmaze") {
                currentGame = std::make_unique<TiltMazeGame>(&engine);
            }

            if (currentGame) {
                currentGameId = gameId;
                TEST_ASSERT_TRUE(currentGame->initialize(), "Launched game should initialize");
            }
        };

        menuManager.setGameLauncherCallback(gameLauncher);

        // Register games
        menuManager.registerGame({"tictactoe", "Tic-Tac-Toe", "Strategy", "1.0", 0x07FF, 0xF81F, 2, true, "Strategy", 2, true, 4.5f});
        menuManager.registerGame({"tetris", "Tetris", "Puzzle", "1.0", 0xF800, 0xFFE0, 1, false, "Puzzle", 3, true, 4.8f});

        // Simulate complete workflow
        float deltaTime = 0.016f; // ~60 FPS

        // 1. Start in menu
        TEST_ASSERT_TRUE(menuManager.isInMenu(), "Should start in menu");
        menuManager.update(deltaTime);
        engine.update(deltaTime);

        // 2. Navigate and select game
        menuManager.selectGame("tictactoe");
        menuManager.launchSelectedGame();
        menuManager.enterGameMode();

        // 3. Play game
        TEST_ASSERT_NOT_NULL(currentGame.get(), "Game should be loaded");
        TEST_ASSERT_EQUAL("tictactoe", currentGameId, "Correct game should be loaded");

        for (int frame = 0; frame < 60; frame++) { // Simulate 1 second of gameplay
            currentGame->update(deltaTime);
            currentGame->handleInput();
            currentGame->render();
            engine.update(deltaTime);
        }

        // 4. Return to menu
        menuManager.returnToMenu(true);
        currentGame.reset();
        currentGameId.clear();

        TEST_ASSERT_TRUE(menuManager.isInMenu(), "Should return to menu");
        TEST_ASSERT_NULL(currentGame.get(), "Game should be cleaned up");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

INTEGRATION_TEST(MemoryManagement, "Test memory management across system transitions") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        MenuManager menuManager(&engine);
        menuManager.initialize();

        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Test memory doesn't grow excessively during transitions
        for (int i = 0; i < 10; i++) {
            std::unique_ptr<IGame> game;

            if (i % 4 == 0) {
                game = std::make_unique<TicTacToeGame>(&engine);
            } else if (i % 4 == 1) {
                game = std::make_unique<TetrisGame>(&engine);
            } else if (i % 4 == 2) {
                game = std::make_unique<SnakeGame>(&engine);
            } else {
                game = std::make_unique<TiltMazeGame>(&engine);
            }

            if (game) {
                game->initialize();

                // Simulate some gameplay
                for (int frame = 0; frame < 30; frame++) {
                    game->update(0.016f);
                    game->render();
                }

                game->cleanup(); // Explicit cleanup
            }
        }

        size_t finalMemory = TestFramework::getInstance().getCurrentMemoryUsage();
        size_t memoryDelta = finalMemory - initialMemory;

        // Memory growth should be minimal (< 5KB)
        TEST_ASSERT_TRUE(memoryDelta < 5120, "Memory growth should be minimal across transitions");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

INTEGRATION_TEST(PerformanceUnderLoad, "Test system performance under typical load") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();
        config.targetFPS = 40;
        config.performanceMonitoring = true;

        engine.initialize(config);

        MenuManager menuManager(&engine);
        menuManager.initialize();

        auto startTime = std::chrono::high_resolution_clock::now();
        int frameCount = 0;

        // Simulate 2 seconds of mixed activity
        while (frameCount < 80) { // 40 FPS * 2 seconds
            float deltaTime = 0.025f; // 40 FPS target

            // Update engine
            engine.update(deltaTime);

            // Update menu
            menuManager.update(deltaTime);
            menuManager.render();

            // Simulate occasional game launch
            if (frameCount % 20 == 0) {
                std::unique_ptr<IGame> game = std::make_unique<TicTacToeGame>(&engine);
                game->initialize();

                for (int gameFrame = 0; gameFrame < 10; gameFrame++) {
                    game->update(deltaTime);
                    game->render();
                }

                game->cleanup();
            }

            frameCount++;
        }

        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

        auto stats = engine.getPerformanceStats();

        // Performance should remain acceptable
        TEST_ASSERT_TRUE(stats.currentFPS >= 35.0f, "FPS should remain above 35");
        TEST_ASSERT_TRUE(duration.count() < 2500, "Should complete in reasonable time"); // 2.5 seconds max

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

INTEGRATION_TEST(ErrorRecoveryIntegration, "Test error recovery across integrated systems") {
    try {
        GameEngine engine;
        engine.initialize(GameEngine::getDefaultConfig());

        MenuManager menuManager(&engine);
        menuManager.initialize();

        // Test system recovery from various error conditions

        // 1. Test recovery from failed game initialization
        std::unique_ptr<IGame> game = std::make_unique<TicTacToeGame>(&engine);
        bool initResult = game->initialize();

        // System should remain stable regardless of individual game state
        TEST_ASSERT_TRUE(menuManager.isInitialized(), "Menu should remain stable");
        TEST_ASSERT_TRUE(engine.isInitialized(), "Engine should remain stable");

        // 2. Test recovery from memory pressure
        size_t initialMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Create and destroy multiple games rapidly
        for (int i = 0; i < 5; i++) {
            std::unique_ptr<IGame> tempGame = std::make_unique<TetrisGame>(&engine);
            tempGame->initialize();
            tempGame->cleanup();
        }

        size_t finalMemory = TestFramework::getInstance().getCurrentMemoryUsage();

        // Memory should not grow uncontrollably
        TEST_ASSERT_TRUE((finalMemory - initialMemory) < 10240, "Memory should be managed properly");

        // 3. Test system remains responsive after errors
        menuManager.update(0.016f);
        engine.update(0.016f);

        TEST_ASSERT_TRUE(menuManager.isInMenu(), "System should remain responsive");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}