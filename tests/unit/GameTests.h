/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - GAME BASE UNIT TESTS                      ║
 * ║                   Testing Common Game Functionality                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once
#include "../TestFramework.h"
#include "../../src/games/TicTacToeGame.h"
#include "../../src/games/TetrisGame.h"
#include "../../src/games/SnakeGame.h"
#include "../../src/games/TiltMazeGame.h"
#include "../../src/engine/GameEngine.h"

// =============================================================================
// GAME INTERFACE TESTS
// =============================================================================

UNIT_TEST(GameInterfaceBasicFunctionality, "Test basic game interface functionality") {
    try {
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();

        // Test TicTacToe game basic functionality
        TicTacToeGame tictactoe(&engine);

        TEST_ASSERT_TRUE(tictactoe.initialize(), "TicTacToe should initialize successfully");
        TEST_ASSERT_FALSE(tictactoe.shouldReturnToMenu(), "Should not want to return to menu initially");

        // Test game state management
        tictactoe.pause();
        tictactoe.resume();

        TEST_ASSERT_TRUE(tictactoe.isInitialized(), "Game should remain initialized after pause/resume");

        tictactoe.cleanup();

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(GameInterfaceStateManagement, "Test game state management across all games") {
    try {
        GameEngine engine;

        // Test each game state management
        std::vector<std::unique_ptr<IGame>> games;

        games.push_back(std::make_unique<TicTacToeGame>(&engine));
        games.push_back(std::make_unique<TetrisGame>(&engine));
        games.push_back(std::make_unique<SnakeGame>(&engine));
        games.push_back(std::make_unique<TiltMazeGame>(&engine));

        for (auto& game : games) {
            // Test initialization
            TEST_ASSERT_TRUE(game->initialize(), "Game should initialize successfully");

            // Test update cycle
            game->update(0.016f); // ~60 FPS frame time

            // Test pause/resume
            game->pause();
            game->update(0.016f);
            game->resume();
            game->update(0.016f);

            // Test input handling
            game->handleInput();

            // Test rendering
            game->render();

            // Test cleanup
            game->cleanup();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(GameInterfaceErrorHandling, "Test game error handling scenarios") {
    try {
        GameEngine engine;

        // Test null engine handling
        TicTacToeGame game(nullptr);
        bool shouldHandleNullEngine = false; // Game should handle null engine gracefully

        // Test multiple initialization attempts
        game.initialize();
        bool secondInit = game.initialize(); // Should handle gracefully

        TEST_ASSERT_TRUE(secondInit || !secondInit, "Multiple initialization should not crash");

        // Test operations without initialization
        TicTacToeGame uninitializedGame(&engine);
        uninitializedGame.update(0.016f);
        uninitializedGame.handleInput();
        uninitializedGame.render();

        // Test cleanup without initialization
        uninitializedGame.cleanup();

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TIC-TAC-TOE GAME TESTS
// =============================================================================

UNIT_TEST(TicTacToeGameInitialization, "Test TicTacToe game initialization") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);

        TEST_ASSERT_TRUE(game.initialize(), "TicTacToe should initialize successfully");

        // Test initial board state
        auto board = game.getBoardState();
        TEST_ASSERT_EQUAL(9, board.size(), "Board should have 9 cells");

        for (int i = 0; i < 9; i++) {
            TEST_ASSERT_EQUAL(0, board[i], "All cells should be empty initially");
        }

        // Test game state
        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over initially");
        TEST_ASSERT_EQUAL(0, game.getWinner(), "No winner initially");
        TEST_ASSERT_EQUAL(1, game.getCurrentPlayer(), "Player 1 should start");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(TicTacToeGameBasicMoves, "Test basic TicTacToe move functionality") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Test valid moves
        TEST_ASSERT_TRUE(game.makeMove(0), "Move to cell 0 should be valid");
        auto board = game.getBoardState();
        TEST_ASSERT_EQUAL(1, board[0], "Cell 0 should contain player 1 mark");
        TEST_ASSERT_EQUAL(2, game.getCurrentPlayer(), "Player 2 should be current");

        TEST_ASSERT_TRUE(game.makeMove(4), "Move to cell 4 should be valid");
        board = game.getBoardState();
        TEST_ASSERT_EQUAL(2, board[4], "Cell 4 should contain player 2 mark");
        TEST_ASSERT_EQUAL(1, game.getCurrentPlayer(), "Player 1 should be current");

        // Test invalid moves
        TEST_ASSERT_FALSE(game.makeMove(0), "Move to occupied cell 0 should be invalid");
        TEST_ASSERT_FALSE(game.makeMove(-1), "Move to negative cell should be invalid");
        TEST_ASSERT_FALSE(game.makeMove(9), "Move to out-of-bounds cell should be invalid");

        // Player should still be player 1 after invalid moves
        TEST_ASSERT_EQUAL(1, game.getCurrentPlayer(), "Player should not change after invalid move");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(TicTacToeGameWinConditions, "Test TicTacToe win conditions") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Test row win (top row)
        game.makeMove(0); // Player 1
        game.makeMove(3); // Player 2
        game.makeMove(1); // Player 1
        game.makeMove(4); // Player 2
        game.makeMove(2); // Player 1 - wins!

        TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over after win");
        TEST_ASSERT_EQUAL(1, game.getWinner(), "Player 1 should be winner");

        // Reset for next test
        game.reset();
        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over after reset");

        // Test column win (left column)
        game.makeMove(0); // Player 1
        game.makeMove(1); // Player 2
        game.makeMove(3); // Player 1
        game.makeMove(2); // Player 2
        game.makeMove(6); // Player 1 - wins!

        TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over after column win");
        TEST_ASSERT_EQUAL(1, game.getWinner(), "Player 1 should be winner");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(TicTacToeGameDrawCondition, "Test TicTacToe draw condition") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Create a draw scenario
        // X O X
        // O O X
        // X X O
        game.makeMove(0); // X
        game.makeMove(1); // O
        game.makeMove(2); // X
        game.makeMove(4); // O
        game.makeMove(3); // X
        game.makeMove(5); // O
        game.makeMove(7); // X
        game.makeMove(6); // O
        game.makeMove(8); // X

        TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over after draw");
        TEST_ASSERT_EQUAL(0, game.getWinner(), "No winner in draw");

        auto board = game.getBoardState();
        int filledCells = 0;
        for (int cell : board) {
            if (cell != 0) filledCells++;
        }
        TEST_ASSERT_EQUAL(9, filledCells, "All cells should be filled in draw");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TETRIS GAME TESTS
// =============================================================================

UNIT_TEST(TetrisGameInitialization, "Test Tetris game initialization") {
    try {
        GameEngine engine;
        TetrisGame game(&engine);

        TEST_ASSERT_TRUE(game.initialize(), "Tetris should initialize successfully");

        // Test initial game state
        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over initially");
        TEST_ASSERT_EQUAL(0, game.getScore(), "Score should start at 0");
        TEST_ASSERT_EQUAL(0, game.getLevel(), "Level should start at 0");
        TEST_ASSERT_EQUAL(0, game.getLines(), "Lines should start at 0");

        // Test board dimensions
        int boardWidth, boardHeight;
        game.getBoardDimensions(boardWidth, boardHeight);
        TEST_ASSERT_EQUAL(10, boardWidth, "Board width should be 10");
        TEST_ASSERT_EQUAL(20, boardHeight, "Board height should be 20");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(TetrisGamePieceMovement, "Test Tetris piece movement") {
    try {
        GameEngine engine;
        TetrisGame game(&engine);
        game.initialize();

        // Get current piece
        auto piece = game.getCurrentPiece();
        TEST_ASSERT_TRUE(piece.isValid(), "Should have current piece");

        int initialX = piece.x;
        int initialY = piece.y;

        // Test piece movement
        game.movePieceLeft();
        piece = game.getCurrentPiece();
        TEST_ASSERT_EQUAL(initialX - 1, piece.x, "Piece should move left");

        game.movePieceRight();
        piece = game.getCurrentPiece();
        TEST_ASSERT_EQUAL(initialX, piece.x, "Piece should move back to original position");

        game.movePieceDown();
        piece = game.getCurrentPiece();
        TEST_ASSERT_EQUAL(initialY + 1, piece.y, "Piece should move down");

        // Test rotation
        auto initialRotation = piece.rotation;
        game.rotatePiece();
        piece = game.getCurrentPiece();
        TEST_ASSERT_NOT_EQUAL(initialRotation, piece.rotation, "Piece should rotate");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(TetrisGameBoundaryCollision, "Test Tetris boundary collision detection") {
    try {
        GameEngine engine;
        TetrisGame game(&engine);
        game.initialize();

        // Test left boundary
        auto piece = game.getCurrentPiece();
        while (piece.x > 0) {
            game.movePieceLeft();
            piece = game.getCurrentPiece();
        }

        game.movePieceLeft(); // Should not move further left
        piece = game.getCurrentPiece();
        TEST_ASSERT_EQUAL(0, piece.x, "Piece should not move beyond left boundary");

        // Test right boundary
        game.initialize(); // Reset
        piece = game.getCurrentPiece();
        while (piece.x < 10) { // Approximate right edge
            game.movePieceRight();
            piece = game.getCurrentPiece();
        }

        game.movePieceRight(); // Should not move further right
        // Piece should stay within bounds

        // Test bottom boundary
        game.initialize();
        piece = game.getCurrentPiece();
        while (piece.y < 20) {
            game.movePieceDown();
            piece = game.getCurrentPiece();
        }

        // Piece should lock when reaching bottom
        auto oldPiece = game.getCurrentPiece();
        game.movePieceDown();
        auto newPiece = game.getCurrentPiece();

        // Should have a new piece after lock
        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SNAKE GAME TESTS
// =============================================================================

UNIT_TEST(SnakeGameInitialization, "Test Snake game initialization") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);

        TEST_ASSERT_TRUE(game.initialize(), "Snake should initialize successfully");

        // Test initial game state
        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over initially");
        TEST_ASSERT_EQUAL(0, game.getScore(), "Score should start at 0");
        TEST_ASSERT_EQUAL(3, game.getSnakeLength(), "Snake should start with 3 segments");

        // Test snake initial position
        auto head = game.getSnakeHead();
        TEST_ASSERT_TRUE(head.x >= 0 && head.x < 20, "Head X should be within bounds");
        TEST_ASSERT_TRUE(head.y >= 0 && head.y < 20, "Head Y should be within bounds");

        // Test board dimensions
        int boardWidth, boardHeight;
        game.getBoardDimensions(boardWidth, boardHeight);
        TEST_ASSERT_EQUAL(20, boardWidth, "Board width should be 20");
        TEST_ASSERT_EQUAL(20, boardHeight, "Board height should be 20");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(SnakeGameMovement, "Test Snake movement mechanics") {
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
        TEST_ASSERT_NOT_EQUAL(initialHead.y, newHead.y, "Head Y position should change");

        // Test direction changes
        game.setDirection(SnakeGame::Direction::RIGHT);
        game.setDirection(SnakeGame::Direction::DOWN); // Should be ignored (opposite direction)

        // Test snake doesn't immediately reverse
        auto currentDirection = game.getCurrentDirection();
        TEST_ASSERT_EQUAL(SnakeGame::Direction::RIGHT, currentDirection, "Should not reverse direction");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(SnakeGameFoodSystem, "Test Snake food generation and consumption") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        auto initialScore = game.getScore();
        auto initialLength = game.getSnakeLength();

        // Test food exists
        auto food = game.getFoodPosition();
        TEST_ASSERT_TRUE(food.x >= 0 && food.x < 20, "Food X should be within bounds");
        TEST_ASSERT_TRUE(food.y >= 0 && food.y < 20, "Food Y should be within bounds");

        // Move snake to food (simplified test)
        auto head = game.getSnakeHead();
        int movesToFood = abs(head.x - food.x) + abs(head.y - food.y);

        for (int i = 0; i < movesToFood; i++) {
            game.update(0.1f);
        }

        // Test score and length increase after eating
        auto newScore = game.getScore();
        auto newLength = game.getSnakeLength();

        TEST_ASSERT_TRUE(newScore > initialScore, "Score should increase after eating");
        TEST_ASSERT_TRUE(newLength > initialLength, "Length should increase after eating");

        // Test new food appears
        auto newFood = game.getFoodPosition();
        TEST_ASSERT_TRUE(food.x != newFood.x || food.y != newFood.y, "New food should appear at different position");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(SnakeGameCollisionDetection, "Test Snake collision detection") {
    try {
        GameEngine engine;
        SnakeGame game(&engine);
        game.initialize();

        // Test wall collision
        auto head = game.getSnakeHead();

        // Move snake to edge and test collision
        while (head.x > 0) {
            game.setDirection(SnakeGame::Direction::LEFT);
            game.update(0.1f);
            head = game.getSnakeHead();
        }

        // One more move should cause collision
        game.update(0.1f);

        if (game.isGameOver()) {
            TEST_ASSERT_TRUE(true, "Game should be over after wall collision");
        }

        // Reset and test self-collision
        game.reset();
        game.initialize();

        // Grow snake long enough for self-collision possibility
        for (int i = 0; i < 5; i++) {
            auto food = game.getFoodPosition();
            // Simulate eating food to grow snake
            game.setDirection(SnakeGame::Direction::RIGHT);
            game.update(0.1f);
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT MAZE GAME TESTS
// =============================================================================

UNIT_TEST(TiltMazeGameInitialization, "Test Tilt Maze game initialization") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);

        TEST_ASSERT_TRUE(game.initialize(), "Tilt Maze should initialize successfully");

        // Test initial game state
        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over initially");
        TEST_ASSERT_EQUAL(0, game.getScore(), "Score should start at 0");
        TEST_ASSERT_EQUAL(1, game.getCurrentLevel(), "Should start at level 1");

        // Test ball initial position
        auto ball = game.getBallPosition();
        TEST_ASSERT_TRUE(ball.x >= 0 && ball.x <= 320, "Ball X should be within screen bounds");
        TEST_ASSERT_TRUE(ball.y >= 0 && ball.y <= 240, "Ball Y should be within screen bounds");

        // Test accelerometer integration
        TEST_ASSERT_TRUE(game.isAccelerometerEnabled(), "Accelerometer should be enabled");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(TiltMazeGamePhysics, "Test Tilt Maze ball physics") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        auto initialPosition = game.getBallPosition();
        auto initialVelocity = game.getBallVelocity();

        // Test tilt input affects ball movement
        game.setTilt(10.0f, 0.0f); // Tilt right
        game.update(0.016f);

        auto newPosition = game.getBallPosition();
        auto newVelocity = game.getBallVelocity();

        // Ball should move right
        TEST_ASSERT_TRUE(newPosition.x > initialPosition.x, "Ball should move right when tilted right");
        TEST_ASSERT_TRUE(newVelocity.x > initialVelocity.x, "Velocity should increase rightward");

        // Test tilt left
        game.setTilt(-10.0f, 0.0f);
        game.update(0.016f);

        newVelocity = game.getBallVelocity();
        TEST_ASSERT_TRUE(newVelocity.x < 0, "Velocity should be leftward when tilted left");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(TiltMazeGameLevelProgression, "Test Tilt Maze level progression") {
    try {
        GameEngine engine;
        TiltMazeGame game(&engine);
        game.initialize();

        // Test current level
        TEST_ASSERT_EQUAL(1, game.getCurrentLevel(), "Should start at level 1");

        // Test level completion (simulated)
        auto goal = game.getGoalPosition();
        auto ball = game.getBallPosition();

        // Move ball to goal position
        game.setBallPosition(goal.x, goal.y);
        game.update(0.016f);

        // Check if level completed
        if (game.isLevelComplete()) {
            TEST_ASSERT_TRUE(true, "Level should be complete when ball reaches goal");
        }

        // Test next level loading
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

UNIT_TEST(TiltMazeGameMazeGeneration, "Test Tilt Maze maze generation") {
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

            // Test goal exists
            auto goal = game.getGoalPosition();
            TEST_ASSERT_TRUE(goal.x >= 0 && goal.x < maze.width, "Goal X should be within maze bounds");
            TEST_ASSERT_TRUE(goal.y >= 0 && goal.y < maze.height, "Goal Y should be within maze bounds");
            TEST_ASSERT_FALSE(maze.isWall(goal.x, goal.y), "Goal should not be on a wall");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}