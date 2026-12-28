/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - SNAKE SPECIFIC TESTS                        ║
 * ║                     Comprehensive Snake Game Validation                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once
#include "../TestFramework.h"
#include "../../src/games/SnakeGame.h"
#include "../../src/engine/GameEngine.h"

// =============================================================================
// SNAKE GAME STATE TESTS
// =============================================================================

GAME_TEST(SnakeInitialState, "Test Snake initial game state") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);

        TEST_ASSERT_TRUE(game.initialize(), "Snake should initialize successfully");

        // Test game status
        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over initially");
        TEST_ASSERT_EQUAL(0, game.getScore(), "Score should start at 0");
        TEST_ASSERT_EQUAL(3, game.getSnakeLength(), "Snake should start with 3 segments");

        // Test board dimensions
        int boardWidth, boardHeight;
        game.getBoardDimensions(boardWidth, boardHeight);
        TEST_ASSERT_EQUAL(20, boardWidth, "Board width should be 20");
        TEST_ASSERT_EQUAL(20, boardHeight, "Board height should be 20");

        // Test snake initial position
        auto head = game.getSnakeHead();
        TEST_ASSERT_TRUE(head.x >= 5 && head.x < 15, "Head X should be in reasonable range");
        TEST_ASSERT_TRUE(head.y >= 5 && head.y < 15, "Head Y should be in reasonable range");

        // Test food
        auto food = game.getFoodPosition();
        TEST_ASSERT_TRUE(food.x >= 0 && food.x < boardWidth, "Food X should be within bounds");
        TEST_ASSERT_TRUE(food.y >= 0 && food.y < boardHeight, "Food Y should be within bounds");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE MOVEMENT TESTS
// =============================================================================

GAME_TEST(SnakeBasicMovement, "Test Snake basic movement") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        auto initialHead = game.getSnakeHead();
        auto initialLength = game.getSnakeLength();

        // Test upward movement
        game.setDirection(SnakeGame::Direction::UP);
        game.update(0.1f); // Move snake

        auto newHead = game.getSnakeHead();
        TEST_ASSERT_EQUAL(initialLength, game.getSnakeLength(), "Length should stay same without food");
        TEST_ASSERT_TRUE(newHead.y != initialHead.y, "Head should move");

        // Test direction changes
        game.setDirection(SnakeGame::Direction::RIGHT);
        auto oldDirection = game.getCurrentDirection();
        game.setDirection(SnakeGame::Direction::DOWN); // Should be ignored (opposite)
        auto newDirection = game.getCurrentDirection();

        TEST_ASSERT_EQUAL(SnakeGame::Direction::RIGHT, newDirection, "Should not reverse direction");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(SnakeDirectionValidation, "Test Snake direction validation") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        // Set initial direction
        game.setDirection(SnakeGame::Direction::RIGHT);
        game.update(0.1f);

        // Test opposite direction is ignored
        game.setDirection(SnakeGame::Direction::LEFT);
        auto direction = game.getCurrentDirection();
        TEST_ASSERT_EQUAL(SnakeGame::Direction::RIGHT, direction, "Should not allow reverse");

        // Test perpendicular directions work
        game.setDirection(SnakeGame::Direction::UP);
        direction = game.getCurrentDirection();
        TEST_ASSERT_EQUAL(SnakeGame::Direction::UP, direction, "Should allow perpendicular turn");

        game.setDirection(SnakeGame::Direction::DOWN);
        direction = game.getCurrentDirection();
        TEST_ASSERT_EQUAL(SnakeGame::Direction::UP, direction, "Should not allow reverse from UP");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE FOOD SYSTEM TESTS
// =============================================================================

GAME_TEST(SnakeFoodGeneration, "Test Snake food generation") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        auto food = game.getFoodPosition();
        auto board = game.getBoard();

        // Food should not be on snake body
        bool foodOnSnake = false;
        for (int i = 0; i < game.getSnakeLength(); i++) {
            auto segment = game.getSnakeSegment(i);
            if (segment.x == food.x && segment.y == food.y) {
                foodOnSnake = true;
                break;
            }
        }

        TEST_ASSERT_FALSE(foodOnSnake, "Food should not spawn on snake body");

        // Food should be within bounds
        int width, height;
        game.getBoardDimensions(width, height);
        TEST_ASSERT_TRUE(food.x >= 0 && food.x < width, "Food X should be within bounds");
        TEST_ASSERT_TRUE(food.y >= 0 && food.y < height, "Food Y should be within bounds");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(SnakeFoodConsumption, "Test Snake food consumption and growth") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        auto initialScore = game.getScore();
        auto initialLength = game.getSnakeLength();

        // Move snake to food (simplified)
        auto food = game.getFoodPosition();
        auto head = game.getSnakeHead();

        // Simulate moving snake to food
        while (abs(head.x - food.x) > 0 || abs(head.y - food.y) > 0) {
            if (head.x < food.x) game.setDirection(SnakeGame::Direction::RIGHT);
            else if (head.x > food.x) game.setDirection(SnakeGame::Direction::LEFT);
            else if (head.y < food.y) game.setDirection(SnakeGame::Direction::DOWN);
            else if (head.y > food.y) game.setDirection(SnakeGame::Direction::UP);

            game.update(0.1f);
            head = game.getSnakeHead();

            if (head.x == food.x && head.y == food.y) {
                break; // Reached food
            }
        }

        auto newScore = game.getScore();
        auto newLength = game.getSnakeLength();

        TEST_ASSERT_TRUE(newScore > initialScore, "Score should increase after eating");
        TEST_ASSERT_TRUE(newLength > initialLength, "Length should increase after eating");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(SnakeFoodRespawn, "Test Snake food respawn after consumption") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        auto initialFood = game.getFoodPosition();

        // Force food consumption (simplified test)
        game.simulateFoodConsumption();

        auto newFood = game.getFoodPosition();
        TEST_ASSERT_TRUE(newFood.x != initialFood.x || newFood.y != initialFood.y, "New food should appear at different position");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE COLLISION TESTS
// =============================================================================

GAME_TEST(SnakeWallCollision, "Test Snake wall collision detection") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        // Test collision detection exists
        bool hasWallCollision = game.hasWallCollision();
        TEST_ASSERT_TRUE(hasWallCollision, "Should have wall collision detection");

        // Simulate wall collision
        game.simulateWallCollision();
        TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over after wall collision");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(SnakeSelfCollision, "Test Snake self-collision detection") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        // Grow snake long enough for self-collision
        for (int i = 0; i < 5; i++) {
            game.simulateFoodConsumption();
        }

        // Test self-collision detection
        bool hasSelfCollision = game.hasSelfCollision();
        TEST_ASSERT_TRUE(hasSelfCollision, "Should have self-collision detection");

        // Simulate self-collision
        game.simulateSelfCollision();
        TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over after self-collision");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(SnakeMovementBoundary, "Test Snake movement at boundaries") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        int width, height;
        game.getBoardDimensions(width, height);

        // Test movement doesn't exceed boundaries
        // Move snake to edge
        auto head = game.getSnakeHead();

        // Test each boundary
        game.reset();
        game.setDirection(SnakeGame::Direction::UP);
        while (head.y > 0 && !game.isGameOver()) {
            game.update(0.1f);
            head = game.getSnakeHead();
        }

        // Should either stop at boundary or trigger game over
        TEST_ASSERT_TRUE(head.y >= 0 || game.isGameOver(), "Y should remain non-negative or game over");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE GROWTH TESTS
// =============================================================================

GAME_TEST(SnakeGrowthMechanics, "Test Snake growth mechanics") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        auto initialLength = game.getSnakeLength();

        // Test growth per food
        for (int i = 0; i < 5; i++) {
            game.simulateFoodConsumption();
            auto currentLength = game.getSnakeLength();
            TEST_ASSERT_EQUAL(initialLength + i + 1, currentLength, "Snake should grow by 1 per food");
        }

        // Test tail follows head
        auto head = game.getSnakeHead();
        auto tail = game.getSnakeTail();

        TEST_ASSERT_NOT_EQUAL(head.x, tail.x, "Head and tail should be different");
        TEST_ASSERT_NOT_EQUAL(head.y, tail.y, "Head and tail should be different");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(SnakeSegmentTracking, "Test Snake segment tracking") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        int length = game.getSnakeLength();

        // Test segment access
        for (int i = 0; i < length; i++) {
            auto segment = game.getSnakeSegment(i);
            TEST_ASSERT_TRUE(segment.x >= 0 && segment.x < 20, "Segment X should be within bounds");
            TEST_ASSERT_TRUE(segment.y >= 0 && segment.y < 20, "Segment Y should be within bounds");
        }

        // Test segments are connected
        bool segmentsConnected = true;
        for (int i = 0; i < length - 1; i++) {
            auto current = game.getSnakeSegment(i);
            auto next = game.getSnakeSegment(i + 1);

            int distance = abs(current.x - next.x) + abs(current.y - next.y);
            if (distance > 1) {
                segmentsConnected = false;
                break;
            }
        }

        TEST_ASSERT_TRUE(segmentsConnected, "Snake segments should be connected");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE GAME STATE TESTS
// =============================================================================

GAME_TEST(SnakeGameReset, "Test Snake game reset functionality") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        // Play a bit to change state
        game.simulateFoodConsumption();
        game.setDirection(SnakeGame::Direction::RIGHT);
        game.update(0.1f);

        // Reset game
        game.reset();

        // Test reset state
        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over after reset");
        TEST_ASSERT_EQUAL(0, game.getScore(), "Score should be 0 after reset");
        TEST_ASSERT_EQUAL(3, game.getSnakeLength(), "Length should be 3 after reset");

        auto head = game.getSnakeHead();
        TEST_ASSERT_TRUE(head.x >= 5 && head.x < 15, "Head should be reset to reasonable position");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(SnakeScoreSystem, "Test Snake score system") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        auto initialScore = game.getScore();
        TEST_ASSERT_EQUAL(0, initialScore, "Initial score should be 0");

        // Test score increases with food
        int pointsPerFood = game.getPointsPerFood();
        TEST_ASSERT_TRUE(pointsPerFood > 0, "Should have positive points per food");

        for (int i = 0; i < 5; i++) {
            game.simulateFoodConsumption();
            auto expectedScore = initialScore + (i + 1) * pointsPerFood;
            auto actualScore = game.getScore();
            TEST_ASSERT_EQUAL(expectedScore, actualScore, "Score should increase correctly");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE DIFFICULTY TESTS
// =============================================================================

GAME_TEST(SnakeSpeedIncrease, "Test Snake speed increase with score") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        float initialSpeed = game.getSnakeSpeed();
        TEST_ASSERT_TRUE(initialSpeed > 0, "Should have positive initial speed");

        // Test speed increases with score
        bool hasSpeedScaling = game.hasSpeedScaling();
        TEST_ASSERT_TRUE(hasSpeedScaling, "Should have speed scaling");

        // Increase score and check speed
        for (int i = 0; i < 10; i++) {
            game.simulateFoodConsumption();
        }

        float newSpeed = game.getSnakeSpeed();
        TEST_ASSERT_TRUE(newSpeed >= initialSpeed, "Speed should increase or stay same");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE INPUT TESTS
// =============================================================================

GAME_TEST(SnakeInputHandling, "Test Snake input handling") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        auto initialDirection = game.getCurrentDirection();

        // Test button input for direction changes
        mockM5.pressButtonA(); // Assume A is left
        game.handleInput();

        mockM5.pressButtonB(); // Assume B is up
        game.handleInput();

        mockM5.pressButtonC(); // Assume C is right
        game.handleInput();

        // Touch input for direction
        mockM5.clearTouch();
        mockM5.setTouch(50, 120); // Left side for left
        game.handleInput();

        mockM5.setTouch(270, 120); // Right side for right
        game.handleInput();

        mockM5.setTouch(160, 50); // Top for up
        game.handleInput();

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE RENDERING TESTS
// =============================================================================

GAME_TEST(SnakeRendering, "Test Snake rendering functionality") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        auto& mockDisplay = TestFramework::getInstance().getMockDisplay();

        // Test initial render
        game.render();

        // Test rendering during movement
        game.setDirection(SnakeGame::Direction::RIGHT);
        game.update(0.1f);
        game.render();

        // Test rendering after food consumption
        game.simulateFoodConsumption();
        game.render();

        // Test rendering after growth
        for (int i = 0; i < 3; i++) {
            game.simulateFoodConsumption();
            game.render();
        }

        TEST_ASSERT_TRUE(mockDisplay.getWidth() > 0, "Display should be accessible");
        TEST_ASSERT_TRUE(mockDisplay.getHeight() > 0, "Display should be accessible");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(SnakeUIElements, "Test Snake UI elements") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        // Test UI elements exist
        bool hasScoreDisplay = game.hasScoreDisplay();
        bool hasHighScoreDisplay = game.hasHighScoreDisplay();
        bool hasLengthDisplay = game.hasLengthDisplay();

        TEST_ASSERT_TRUE(hasScoreDisplay, "Should have score display");
        TEST_ASSERT_TRUE(hasHighScoreDisplay, "Should have high score display");
        TEST_ASSERT_TRUE(hasLengthDisplay, "Should have length display");

        // Test high score system
        int highScore = game.getHighScore();
        TEST_ASSERT_TRUE(highScore >= 0, "High score should be non-negative");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE PERFORMANCE TESTS
// =============================================================================

GAME_TEST(SnakePerformance, "Test Snake performance under load") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        auto startTime = std::chrono::high_resolution_clock::now();

        // Grow snake to large size for performance testing
        for (int i = 0; i < 50; i++) {
            game.simulateFoodConsumption();
        }

        // Rapid movement and rendering
        for (int frame = 0; frame < 1000; frame++) {
            game.update(0.016f);

            // Change direction frequently
            if (frame % 10 == 0) {
                switch (frame / 10 % 4) {
                    case 0: game.setDirection(SnakeGame::Direction::UP); break;
                    case 1: game.setDirection(SnakeGame::Direction::RIGHT); break;
                    case 2: game.setDirection(SnakeGame::Direction::DOWN); break;
                    case 3: game.setDirection(SnakeGame::Direction::LEFT); break;
                }
            }

            game.render();
        }

        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

        // Should handle large snake efficiently
        TEST_ASSERT_TRUE(duration.count() < 3000, "1000 frames with large snake should complete in under 3 seconds");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE EDGE CASE TESTS
// =============================================================================

GAME_TEST(SnakeEdgeCases, "Test Snake edge cases") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        // Test rapid direction changes
        game.setDirection(SnakeGame::Direction::RIGHT);
        game.setDirection(SnakeGame::Direction::DOWN);
        game.setDirection(SnakeGame::Direction::LEFT);
        game.setDirection(SnakeGame::Direction::UP);

        auto direction = game.getCurrentDirection();
        TEST_ASSERT_TRUE(direction >= SnakeGame::Direction::UP && direction <= SnakeGame::Direction::LEFT, "Direction should remain valid");

        // Test reset during movement
        game.setDirection(SnakeGame::Direction::RIGHT);
        game.update(0.1f);
        game.reset();

        auto head = game.getSnakeHead();
        TEST_ASSERT_TRUE(head.x >= 5 && head.x < 15, "Reset should work during movement");

        // Test maximum length
        for (int i = 0; i < 100; i++) {
            game.simulateFoodConsumption();
        }

        int length = game.getSnakeLength();
        TEST_ASSERT_TRUE(length > 50, "Snake should grow to significant length");
        TEST_ASSERT_TRUE(length < 400, "Snake length should be reasonable");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}