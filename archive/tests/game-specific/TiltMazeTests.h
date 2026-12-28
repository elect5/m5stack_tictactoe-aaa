/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - TILT MAZE SPECIFIC TESTS                     ║
 * ║                    Comprehensive Tilt Maze Game Validation                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once
#include "../TestFramework.h"
#include "../../src/games/TiltMazeGame.h"
#include "../../src/engine/GameEngine.h"

// =============================================================================
// TILT MAZE GAME STATE TESTS
// =============================================================================

GAME_TEST(TiltMazeInitialState, "Test Tilt Maze initial game state") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);

        TEST_ASSERT_TRUE(game.initialize(), "Tilt Maze should initialize successfully");

        // Test game status
        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over initially");
        TEST_ASSERT_EQUAL(0, game.getScore(), "Score should start at 0");
        TEST_ASSERT_EQUAL(1, game.getCurrentLevel(), "Should start at level 1");

        // Test ball position
        auto ball = game.getBallPosition();
        TEST_ASSERT_TRUE(ball.x >= 0 && ball.x <= 320, "Ball X should be within screen bounds");
        TEST_ASSERT_TRUE(ball.y >= 0 && ball.y <= 240, "Ball Y should be within screen bounds");

        // Test goal position
        auto goal = game.getGoalPosition();
        TEST_ASSERT_TRUE(goal.x >= 0 && goal.x <= 320, "Goal X should be within screen bounds");
        TEST_ASSERT_TRUE(goal.y >= 0 && goal.y <= 240, "Goal Y should be within screen bounds");

        // Test accelerometer
        TEST_ASSERT_TRUE(game.isAccelerometerEnabled(), "Accelerometer should be enabled");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT MAZE PHYSICS TESTS
// =============================================================================

GAME_TEST(TiltMazeBallPhysics, "Test Tilt Maze ball physics") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        auto initialPosition = game.getBallPosition();
        auto initialVelocity = game.getBallVelocity();

        TEST_ASSERT_EQUAL(0.0f, initialVelocity.x, "Initial X velocity should be 0");
        TEST_ASSERT_EQUAL(0.0f, initialVelocity.y, "Initial Y velocity should be 0");

        // Test tilt affects ball movement
        game.setTilt(10.0f, 0.0f); // Tilt right
        game.update(0.016f);

        auto newPosition = game.getBallPosition();
        auto newVelocity = game.getBallVelocity();

        // Ball should move right when tilted right
        TEST_ASSERT_TRUE(newPosition.x > initialPosition.x, "Ball should move right when tilted right");
        TEST_ASSERT_TRUE(newVelocity.x > initialVelocity.x, "X velocity should increase when tilted right");

        // Test left tilt
        game.setTilt(-10.0f, 0.0f);
        game.update(0.016f);

        newVelocity = game.getBallVelocity();
        TEST_ASSERT_TRUE(newVelocity.x < 0, "X velocity should be leftward when tilted left");

        // Test up/down tilt
        game.setTilt(0.0f, -10.0f); // Tilt up
        game.update(0.016f);

        newVelocity = game.getBallVelocity();
        TEST_ASSERT_TRUE(newVelocity.y < 0, "Y velocity should be upward when tilted up");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TiltMazeGravitySimulation, "Test Tilt Maze gravity simulation") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        // Test gravity strength
        float gravityStrength = game.getGravityStrength();
        TEST_ASSERT_TRUE(gravityStrength > 0, "Gravity strength should be positive");

        // Test gravity affects ball
        game.setTilt(5.0f, 0.0f); // Small tilt
        auto initialVelocity = game.getBallVelocity();

        game.update(0.016f);
        auto afterUpdateVelocity = game.getBallVelocity();

        // Velocity should change based on tilt and gravity
        TEST_ASSERT_TRUE(abs(afterUpdateVelocity.x - initialVelocity.x) > 0, "Gravity should affect velocity");

        // Test tilt magnitude affects acceleration
        game.setTilt(15.0f, 0.0f); // Larger tilt
        auto beforeUpdateVelocity = game.getBallVelocity();

        game.update(0.016f);
        auto afterLargeTiltVelocity = game.getBallVelocity();

        TEST_ASSERT_TRUE(abs(afterLargeTiltVelocity.x - beforeUpdateVelocity.x) > abs(afterUpdateVelocity.x - initialVelocity.x), "Larger tilt should create more acceleration");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TiltMazeBallFriction, "Test Tilt Maze ball friction") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        // Test friction coefficient
        float friction = game.getFrictionCoefficient();
        TEST_ASSERT_TRUE(friction >= 0 && friction <= 1, "Friction should be between 0 and 1");

        // Give ball some velocity
        game.setBallVelocity(5.0f, 0.0f);
        game.setTilt(0.0f, 0.0f); // No tilt

        auto initialVelocity = game.getBallVelocity();

        // Update with friction
        game.update(0.016f);
        auto afterFrictionVelocity = game.getBallVelocity();

        // Velocity should decrease due to friction
        TEST_ASSERT_TRUE(abs(afterFrictionVelocity.x) < abs(initialVelocity.x), "Friction should reduce velocity");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT MAZE MAZE TESTS
// =============================================================================

GAME_TEST(TiltMazeMazeGeneration, "Test Tilt Maze maze generation") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        // Test maze generation for multiple levels
        for (int level = 1; level <= 3; level++) {
            game.loadLevel(level);

            auto maze = game.getMazeLayout();
            TEST_ASSERT_TRUE(maze.width > 0, "Maze width should be positive");
            TEST_ASSERT_TRUE(maze.height > 0, "Maze height should be positive");

            // Test maze has walls
            int wallCount = 0;
            for (int y = 0; y < maze.height; y++) {
                for (int x = 0; x < maze.width; x++) {
                    if (maze.isWall(x, y)) {
                        wallCount++;
                    }
                }
            }

            TEST_ASSERT_TRUE(wallCount > 0, "Maze should have walls");
            TEST_ASSERT_TRUE(wallCount < maze.width * maze.height, "Not all cells should be walls");

            // Test goal exists and is not on wall
            auto goal = game.getGoalPosition();
            TEST_ASSERT_TRUE(goal.x >= 0 && goal.x < maze.width, "Goal X should be within maze bounds");
            TEST_ASSERT_TRUE(goal.y >= 0 && goal.y < maze.height, "Goal Y should be within maze bounds");
            TEST_ASSERT_FALSE(maze.isWall(goal.x, goal.y), "Goal should not be on a wall");

            // Test start position exists and is not on wall
            auto start = game.getStartPosition();
            TEST_ASSERT_TRUE(start.x >= 0 && start.x < maze.width, "Start X should be within maze bounds");
            TEST_ASSERT_TRUE(start.y >= 0 && start.y < maze.height, "Start Y should be within maze bounds");
            TEST_ASSERT_FALSE(maze.isWall(start.x, start.y), "Start should not be on a wall");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TiltMazeWallCollision, "Test Tilt Maze wall collision detection") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        auto maze = game.getMazeLayout();
        auto ball = game.getBallPosition();

        // Find a wall position
        int wallX = -1, wallY = -1;
        for (int y = 0; y < maze.height && wallX == -1; y++) {
            for (int x = 0; x < maze.width && wallX == -1; x++) {
                if (maze.isWall(x, y)) {
                    wallX = x;
                    wallY = y;
                    break;
                }
            }
        }

        TEST_ASSERT_TRUE(wallX >= 0, "Should find a wall in maze");

        // Place ball near wall and test collision
        game.setBallPosition(wallX - 1, wallY);
        game.setBallVelocity(2.0f, 0.0f); // Moving toward wall

        auto beforeCollisionVelocity = game.getBallVelocity();
        game.update(0.016f);

        auto afterCollisionVelocity = game.getBallVelocity();

        // Velocity should change or stop after collision
        bool hasCollisionDetection = game.hasWallCollisionDetection();
        TEST_ASSERT_TRUE(hasCollisionDetection, "Should have wall collision detection");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TiltMazePathfinding, "Test Tilt Maze maze solvability") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        // Test multiple levels for solvability
        for (int level = 1; level <= 3; level++) {
            game.loadLevel(level);

            auto start = game.getStartPosition();
            auto goal = game.getGoalPosition();

            // Test that start and goal are different
            TEST_ASSERT_TRUE(start.x != goal.x || start.y != goal.y, "Start and goal should be different");

            // Test maze solvability (basic check)
            bool isSolvable = game.isMazeSolvable();
            TEST_ASSERT_TRUE(isSolvable, "Maze should be solvable");

            // Test path exists
            bool hasPath = game.pathExists(start, goal);
            TEST_ASSERT_TRUE(hasPath, "Path should exist from start to goal");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT MAZE LEVEL PROGRESSION TESTS
// =============================================================================

GAME_TEST(TiltMazeLevelProgression, "Test Tilt Maze level progression") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        TEST_ASSERT_EQUAL(1, game.getCurrentLevel(), "Should start at level 1");

        // Test level completion
        auto goal = game.getGoalPosition();
        auto ball = game.getBallPosition();

        // Move ball to goal position
        game.setBallPosition(goal.x, goal.y);
        game.update(0.016f);

        // Check if level completed
        bool levelComplete = game.isLevelComplete();
        TEST_ASSERT_TRUE(levelComplete, "Level should be complete when ball reaches goal");

        // Test next level
        game.nextLevel();
        TEST_ASSERT_EQUAL(2, game.getCurrentLevel(), "Should advance to level 2");

        // Test maze regeneration
        auto newGoal = game.getGoalPosition();
        auto newBall = game.getBallPosition();

        // Positions should be different in new level
        TEST_ASSERT_TRUE(newBall.x != ball.x || newBall.y != ball.y, "Ball should reset for new level");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TiltMazeLevelDifficulty, "Test Tilt Maze level difficulty progression") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        std::vector<int> mazeComplexities;
        std::vector<float> difficultyScores;

        // Test difficulty increases with levels
        for (int level = 1; level <= 5; level++) {
            game.loadLevel(level);

            int complexity = game.getMazeComplexity();
            float difficulty = game.getLevelDifficulty();

            mazeComplexities.push_back(complexity);
            difficultyScores.push_back(difficulty);

            TEST_ASSERT_TRUE(complexity > 0, "Maze complexity should be positive");
            TEST_ASSERT_TRUE(difficulty > 0, "Difficulty should be positive");
        }

        // Test difficulty trend (should generally increase)
        bool difficultyIncreases = true;
        for (int i = 1; i < difficultyScores.size(); i++) {
            if (difficultyScores[i] < difficultyScores[i-1] * 0.8f) {
                // Allow some variation but generally increasing
                difficultyIncreases = false;
                break;
            }
        }

        TEST_ASSERT_TRUE(difficultyIncreases, "Difficulty should generally increase with levels");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT MAZE ACCELEROMETER TESTS
// =============================================================================

GAME_TEST(TiltMazeAccelerometerIntegration, "Test Tilt Maze accelerometer integration") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test accelerometer reading
        TEST_ASSERT_TRUE(game.isAccelerometerEnabled(), "Accelerometer should be enabled");

        // Test tilt values from accelerometer
        mockM5.setAccelerometer(0.5f, 0.0f, 0.866f); // 30 degree tilt
        game.update(0.016f);

        auto ballVelocity = game.getBallVelocity();
        TEST_ASSERT_TRUE(ballVelocity.x > 0, "Ball should move right with positive X accelerometer");

        // Test different accelerometer orientations
        mockM5.setAccelerometer(-0.5f, 0.0f, 0.866f); // -30 degree tilt
        game.update(0.016f);

        ballVelocity = game.getBallVelocity();
        TEST_ASSERT_TRUE(ballVelocity.x < 0, "Ball should move left with negative X accelerometer");

        // Test Y axis
        mockM5.setAccelerometer(0.0f, -0.5f, 0.866f); // 30 degree tilt forward
        game.update(0.016f);

        ballVelocity = game.getBallVelocity();
        TEST_ASSERT_TRUE(ballVelocity.y < 0, "Ball should move up with negative Y accelerometer");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TiltMazeTiltCalibration, "Test Tilt Maze tilt calibration") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        // Test calibration
        game.calibrateTilt();

        // Test calibrated tilt reading
        float tiltX, tiltY;
        game.getCurrentTilt(tiltX, tiltY);

        // Should be able to read calibrated tilt
        TEST_ASSERT_TRUE(tiltX >= -90 && tiltX <= 90, "Tilt X should be within reasonable range");
        TEST_ASSERT_TRUE(tiltY >= -90 && tiltY <= 90, "Tilt Y should be within reasonable range");

        // Test calibration persists
        game.setTilt(10.0f, 15.0f);
        game.update(0.016f);

        game.getCurrentTilt(tiltX, tiltY);
        TEST_ASSERT_NOT_EQUAL(0.0f, tiltX, "Calibration should allow tilt changes");
        TEST_ASSERT_NOT_EQUAL(0.0f, tiltY, "Calibration should allow tilt changes");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT MAZE GAME MECHANICS TESTS
// =============================================================================

GAME_TEST(TiltMazeGoalDetection, "Test Tilt Maze goal detection") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        auto goal = game.getGoalPosition();

        // Place ball far from goal
        game.setBallPosition(0, 0);
        game.update(0.016f);

        TEST_ASSERT_FALSE(game.isLevelComplete(), "Level should not be complete when far from goal");

        // Place ball at goal
        game.setBallPosition(goal.x, goal.y);
        game.update(0.016f);

        TEST_ASSERT_TRUE(game.isLevelComplete(), "Level should be complete when ball reaches goal");

        // Test goal radius
        float goalRadius = game.getGoalRadius();
        TEST_ASSERT_TRUE(goalRadius > 0, "Goal radius should be positive");

        // Test detection with ball near goal
        game.setBallPosition(goal.x + goalRadius/2, goal.y);
        game.update(0.016f);

        TEST_ASSERT_TRUE(game.isLevelComplete(), "Level should complete when ball is near goal");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TiltMazeScoreSystem, "Test Tilt Maze score system") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        TEST_ASSERT_EQUAL(0, game.getScore(), "Initial score should be 0");

        // Test score for level completion
        game.completeLevel(true); // Complete with good time
        int scoreAfterCompletion = game.getScore();

        TEST_ASSERT_TRUE(scoreAfterCompletion > 0, "Score should increase after level completion");

        // Test time bonus
        float timeBonus = game.getTimeBonus();
        TEST_ASSERT_TRUE(timeBonus >= 0, "Time bonus should be non-negative");

        // Test level bonus
        int levelBonus = game.getLevelBonus();
        TEST_ASSERT_TRUE(levelBonus > 0, "Level bonus should be positive");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TiltMazeTimer, "Test Tilt Maze timer functionality") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        // Test timer starts at 0
        float elapsedTime = game.getElapsedTime();
        TEST_ASSERT_EQUAL(0.0f, elapsedTime, "Timer should start at 0");

        // Test timer increments
        game.update(0.016f);
        elapsedTime = game.getElapsedTime();
        TEST_ASSERT_TRUE(elapsedTime > 0, "Timer should increment");

        // Test timer continues
        game.update(0.016f);
        float newElapsedTime = game.getElapsedTime();
        TEST_ASSERT_TRUE(newElapsedTime > elapsedTime, "Timer should continue incrementing");

        // Test timer reset
        game.resetLevelTimer();
        elapsedTime = game.getElapsedTime();
        TEST_ASSERT_EQUAL(0.0f, elapsedTime, "Timer should reset to 0");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT MAZE INPUT TESTS
// =============================================================================

GAME_TEST(TiltMazeInputHandling, "Test Tilt Maze input handling") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test accelerometer input
        mockM5.setAccelerometer(0.3f, 0.2f, 0.928f); // Slight tilt
        game.handleInput();
        game.update(0.016f);

        auto ballVelocity = game.getBallVelocity();
        TEST_ASSERT_TRUE(ballVelocity.x > 0 || ballVelocity.y > 0, "Accelerometer input should affect ball");

        // Test button input for calibration
        mockM5.resetButtons();
        mockM5.pressButtonA(); // Assume A is calibration
        game.handleInput();

        // Test button input for reset
        mockM5.pressButtonB(); // Assume B is reset
        game.handleInput();

        // Test touch input for menu
        mockM5.setTouch(10, 10); // Top left corner
        game.handleInput();

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TiltMazeMenuIntegration, "Test Tilt Maze menu integration") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        TEST_ASSERT_FALSE(game.shouldReturnToMenu(), "Should not want to return to menu initially");

        // Test menu request
        game.requestMenuReturn();
        TEST_ASSERT_TRUE(game.shouldReturnToMenu(), "Should return to menu when requested");

        // Test level completion menu option
        game.completeLevel(true);
        bool hasMenuOption = game.hasMenuOption();
        TEST_ASSERT_TRUE(hasMenuOption, "Should have menu option after level completion");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT MAZE RENDERING TESTS
// =============================================================================

GAME_TEST(TiltMazeRendering, "Test Tilt Maze rendering functionality") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        auto& mockDisplay = TestFramework::getInstance().getMockDisplay();

        // Test initial render
        game.render();

        // Test rendering during gameplay
        game.setTilt(5.0f, 3.0f);
        game.update(0.016f);
        game.render();

        // Test rendering at goal
        auto goal = game.getGoalPosition();
        game.setBallPosition(goal.x, goal.y);
        game.render();

        TEST_ASSERT_TRUE(mockDisplay.getWidth() > 0, "Display should be accessible");
        TEST_ASSERT_TRUE(mockDisplay.getHeight() > 0, "Display should be accessible");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TiltMazeVisualFeedback, "Test Tilt Maze visual feedback") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        // Test goal visualization
        bool hasGoalVisual = game.hasGoalVisualization();
        TEST_ASSERT_TRUE(hasGoalVisual, "Should have goal visualization");

        // Test ball trail effect
        bool hasBallTrail = game.hasBallTrailEffect();
        TEST_ASSERT_TRUE(hasBallTrail, "Should have ball trail effect");

        // Test tilt indicator
        bool hasTiltIndicator = game.hasTiltIndicator();
        TEST_ASSERT_TRUE(hasTiltIndicator, "Should have tilt indicator");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT MAZE PERFORMANCE TESTS
// =============================================================================

GAME_TEST(TiltMazePerformance, "Test Tilt Maze performance under load") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        auto startTime = std::chrono::high_resolution_clock::now();

        // Test performance with rapid tilt changes
        for (int frame = 0; frame < 1000; frame++) {
            // Rapid tilt changes
            float tiltX = sin(frame * 0.1f) * 30.0f;
            float tiltY = cos(frame * 0.1f) * 30.0f;

            game.setTilt(tiltX, tiltY);
            game.update(0.016f);

            // Complex mazes
            if (frame % 200 == 0) {
                game.loadLevel((frame / 200) % 5 + 1);
            }

            game.render();
        }

        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

        // Should handle physics calculations efficiently
        TEST_ASSERT_TRUE(duration.count() < 3000, "1000 physics frames should complete in under 3 seconds");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT MAZE EDGE CASE TESTS
// =============================================================================

GAME_TEST(TiltMazeEdgeCases, "Test Tilt Maze edge cases") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        // Test extreme tilt values
        game.setTilt(90.0f, 90.0f);
        game.update(0.016f);

        auto ball = game.getBallPosition();
        TEST_ASSERT_TRUE(ball.x >= 0 && ball.x <= 320, "Ball should remain in bounds with extreme tilt");

        // Test rapid tilt changes
        for (int i = 0; i < 100; i++) {
            game.setTilt((i % 20 - 10) * 3.0f, (i % 20 - 10) * 3.0f);
            game.update(0.016f);
        }

        // System should remain stable
        TEST_ASSERT_TRUE(!game.isGameOver(), "Rapid tilt changes should not crash game");

        // Test level changes during gameplay
        for (int level = 1; level <= 10; level++) {
            game.loadLevel(level);
            game.update(0.016f);

            auto maze = game.getMazeLayout();
            TEST_ASSERT_TRUE(maze.width > 0 && maze.height > 0, "Maze should be valid after level change");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}