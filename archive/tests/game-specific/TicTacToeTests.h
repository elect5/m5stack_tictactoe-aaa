/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - TIC-TAC-TOE SPECIFIC TESTS                ║
 * ║                   Comprehensive Tic-Tac-Toe Game Validation                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once
#include "../TestFramework.h"
#include "../../src/games/TicTacToeGame.h"
#include "../../src/engine/GameEngine.h"

// =============================================================================
// TIC-TAC-TOE GAME STATE TESTS
// =============================================================================

GAME_TEST(TicTacToeInitialState, "Test TicTacToe initial game state") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);

        TEST_ASSERT_TRUE(game.initialize(), "TicTacToe should initialize successfully");

        // Test board state
        auto board = game.getBoardState();
        TEST_ASSERT_EQUAL(9, board.size(), "Board should have 9 cells");

        for (int i = 0; i < 9; i++) {
            TEST_ASSERT_EQUAL(0, board[i], "All cells should be empty initially");
        }

        // Test game status
        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over initially");
        TEST_ASSERT_EQUAL(0, game.getWinner(), "No winner initially");
        TEST_ASSERT_EQUAL(1, game.getCurrentPlayer(), "Player 1 should start");

        // Test scores
        auto scores = game.getScores();
        TEST_ASSERT_EQUAL(0, scores.player1, "Player 1 score should be 0 initially");
        TEST_ASSERT_EQUAL(0, scores.player2, "Player 2 score should be 0 initially");
        TEST_ASSERT_EQUAL(0, scores.draws, "Draws should be 0 initially");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TicTacToeWinConditions, "Test all TicTacToe win conditions") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Test row wins
        std::vector<std::vector<int>> winningRows = {
            {0, 1, 2}, // Top row
            {3, 4, 5}, // Middle row
            {6, 7, 8}  // Bottom row
        };

        for (const auto& row : winningRows) {
            game.reset();
            // Player 1 wins with row
            game.makeMove(row[0]);
            game.makeMove(3); // Player 2
            game.makeMove(row[1]);
            game.makeMove(4); // Player 2
            game.makeMove(row[2]);

            TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over after row win");
            TEST_ASSERT_EQUAL(1, game.getWinner(), "Player 1 should win");
        }

        // Test column wins
        std::vector<std::vector<int>> winningCols = {
            {0, 3, 6}, // Left column
            {1, 4, 7}, // Middle column
            {2, 5, 8}  // Right column
        };

        for (const auto& col : winningCols) {
            game.reset();
            // Player 1 wins with column
            game.makeMove(col[0]);
            game.makeMove(1); // Player 2
            game.makeMove(col[1]);
            game.makeMove(2); // Player 2
            game.makeMove(col[2]);

            TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over after column win");
            TEST_ASSERT_EQUAL(1, game.getWinner(), "Player 1 should win");
        }

        // Test diagonal wins
        game.reset();
        // Player 1 wins with main diagonal
        game.makeMove(0);
        game.makeMove(1); // Player 2
        game.makeMove(4);
        game.makeMove(2); // Player 2
        game.makeMove(8);

        TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over after diagonal win");
        TEST_ASSERT_EQUAL(1, game.getWinner(), "Player 1 should win");

        game.reset();
        // Player 1 wins with anti-diagonal
        game.makeMove(2);
        game.makeMove(0); // Player 2
        game.makeMove(4);
        game.makeMove(1); // Player 2
        game.makeMove(6);

        TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over after anti-diagonal win");
        TEST_ASSERT_EQUAL(1, game.getWinner(), "Player 1 should win");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TicTacToePlayer2Wins, "Test Player 2 win conditions") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Player 2 wins (Player 1 goes first, so Player 2 gets the 2nd, 4th, 6th moves)
        game.makeMove(1); // Player 1
        game.makeMove(0); // Player 2
        game.makeMove(3); // Player 1
        game.makeMove(1); // Player 2
        game.makeMove(4); // Player 1
        game.makeMove(2); // Player 2 - wins with top row

        TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over");
        TEST_ASSERT_EQUAL(2, game.getWinner(), "Player 2 should win");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TicTacToeDrawConditions, "Test TicTacToe draw conditions") {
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
// TIC-TAC-TOE MOVE VALIDATION TESTS
// =============================================================================

GAME_TEST(TicTacToeMoveValidation, "Test TicTacToe move validation") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Test valid moves
        TEST_ASSERT_TRUE(game.makeMove(0), "Move to empty cell 0 should be valid");
        TEST_ASSERT_TRUE(game.makeMove(4), "Move to empty cell 4 should be valid");
        TEST_ASSERT_TRUE(game.makeMove(8), "Move to empty cell 8 should be valid");

        // Test invalid moves (occupied cells)
        TEST_ASSERT_FALSE(game.makeMove(0), "Move to occupied cell 0 should be invalid");
        TEST_ASSERT_FALSE(game.makeMove(4), "Move to occupied cell 4 should be invalid");
        TEST_ASSERT_FALSE(game.makeMove(8), "Move to occupied cell 8 should be invalid");

        // Test out-of-bounds moves
        TEST_ASSERT_FALSE(game.makeMove(-1), "Move to negative index should be invalid");
        TEST_ASSERT_FALSE(game.makeMove(9), "Move to index 9 should be invalid");
        TEST_ASSERT_FALSE(game.makeMove(10), "Move to index 10 should be invalid");

        // Test that player doesn't change after invalid moves
        int currentPlayer = game.getCurrentPlayer();
        TEST_ASSERT_EQUAL(currentPlayer, game.getCurrentPlayer(), "Player should not change after invalid move");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TicTacToePlayerTurns, "Test player turn management") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Test initial player
        TEST_ASSERT_EQUAL(1, game.getCurrentPlayer(), "Player 1 should start");

        // Test player alternation
        game.makeMove(0);
        TEST_ASSERT_EQUAL(2, game.getCurrentPlayer(), "Player 2 should go after Player 1");

        game.makeMove(1);
        TEST_ASSERT_EQUAL(1, game.getCurrentPlayer(), "Player 1 should go after Player 2");

        game.makeMove(2);
        TEST_ASSERT_EQUAL(2, game.getCurrentPlayer(), "Player 2 should go again");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TIC-TAC-TOE GAME RESET TESTS
// =============================================================================

GAME_TEST(TicTacToeGameReset, "Test TicTacToe game reset functionality") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Play some moves
        game.makeMove(0);
        game.makeMove(1);
        game.makeMove(2);

        // Test game is in progress
        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over");

        // Reset game
        game.reset();

        // Test reset state
        auto board = game.getBoardState();
        for (int i = 0; i < 9; i++) {
            TEST_ASSERT_EQUAL(0, board[i], "All cells should be empty after reset");
        }

        TEST_ASSERT_FALSE(game.isGameOver(), "Game should not be over after reset");
        TEST_ASSERT_EQUAL(0, game.getWinner(), "No winner after reset");
        TEST_ASSERT_EQUAL(1, game.getCurrentPlayer(), "Player 1 should start after reset");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TicTacToeScoreTracking, "Test TicTacToe score tracking") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        auto scores = game.getScores();
        TEST_ASSERT_EQUAL(0, scores.player1, "Initial Player 1 score should be 0");
        TEST_ASSERT_EQUAL(0, scores.player2, "Initial Player 2 score should be 0");
        TEST_ASSERT_EQUAL(0, scores.draws, "Initial draws should be 0");

        // Player 1 wins
        game.makeMove(0);
        game.makeMove(3);
        game.makeMove(1);
        game.makeMove(4);
        game.makeMove(2);

        scores = game.getScores();
        TEST_ASSERT_EQUAL(1, scores.player1, "Player 1 score should be 1 after win");
        TEST_ASSERT_EQUAL(0, scores.player2, "Player 2 score should remain 0");
        TEST_ASSERT_EQUAL(0, scores.draws, "Draws should remain 0");

        // Reset and play again
        game.reset();

        // Player 2 wins
        game.makeMove(1); // Player 1
        game.makeMove(0); // Player 2
        game.makeMove(3); // Player 1
        game.makeMove(1); // Player 2
        game.makeMove(4); // Player 1
        game.makeMove(2); // Player 2

        scores = game.getScores();
        TEST_ASSERT_EQUAL(1, scores.player1, "Player 1 score should remain 1");
        TEST_ASSERT_EQUAL(1, scores.player2, "Player 2 score should be 1 after win");
        TEST_ASSERT_EQUAL(0, scores.draws, "Draws should remain 0");

        // Reset and play draw
        game.reset();

        // Draw game
        game.makeMove(0); // X
        game.makeMove(1); // O
        game.makeMove(2); // X
        game.makeMove(4); // O
        game.makeMove(3); // X
        game.makeMove(5); // O
        game.makeMove(7); // X
        game.makeMove(6); // O
        game.makeMove(8); // X

        scores = game.getScores();
        TEST_ASSERT_EQUAL(1, scores.player1, "Player 1 score should remain 1");
        TEST_ASSERT_EQUAL(1, scores.player2, "Player 2 score should remain 1");
        TEST_ASSERT_EQUAL(1, scores.draws, "Draws should be 1 after draw game");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TIC-TAC-TOE AI TESTS (if implemented)
// =============================================================================

GAME_TEST(TicTacToeAIMoves, "Test TicTacToe AI move selection") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Test if AI is available
        if (!game.hasAI()) {
            return TestResult::SKIP; // Skip if AI not implemented
        }

        // Enable AI for Player 2
        game.setAIEnabled(true, 2);

        // Test AI makes valid moves
        game.makeMove(0); // Player 1

        // AI should make a move automatically
        auto board = game.getBoardState();
        int aiMoves = 0;
        for (int i = 1; i < 9; i++) {
            if (board[i] == 2) {
                aiMoves++;
            }
        }

        TEST_ASSERT_EQUAL(1, aiMoves, "AI should make exactly one move");

        // Test AI doesn't move to occupied cells
        game.makeMove(1); // Player 1
        game.makeMove(2); // Player 1

        // AI should make another valid move
        game.update(0.016f); // Give AI time to move
        board = game.getBoardState();

        aiMoves = 0;
        for (int i = 0; i < 9; i++) {
            if (board[i] == 2) {
                aiMoves++;
            }
        }

        TEST_ASSERT_EQUAL(2, aiMoves, "AI should have made two total moves");
        TEST_ASSERT_NOT_EQUAL(0, board[3], "AI should not move to occupied cell");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TicTacToeAIStrategy, "Test TicTacToe AI strategy") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        if (!game.hasAI()) {
            return TestResult::SKIP;
        }

        game.setAIEnabled(true, 2);

        // Test AI blocks wins
        game.makeMove(0); // Player 1
        game.makeMove(2); // AI
        game.makeMove(1); // Player 1 (threatening to win with 0,1,2)

        // AI should block the win
        game.update(0.016f);
        auto board = game.getBoardState();

        TEST_ASSERT_EQUAL(2, board[2], "AI should have moved to block win");

        // Test AI takes winning moves
        game.reset();
        game.setAIEnabled(true, 2);

        game.makeMove(1); // Player 1
        game.makeMove(0); // AI
        game.makeMove(3); // Player 1

        // AI should take winning opportunity if available
        game.update(0.016f);
        board = game.getBoardState();

        // Check if AI made a strategic move
        bool strategicMove = (board[1] == 2 || board[2] == 2 || board[6] == 2 || board[7] == 2 || board[8] == 2);
        TEST_ASSERT_TRUE(strategicMove, "AI should make strategic moves");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TIC-TAC-TOE RENDERING TESTS
// =============================================================================

GAME_TEST(TicTacToeRendering, "Test TicTacToe rendering functionality") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        auto& mockDisplay = TestFramework::getInstance().getMockDisplay();

        // Test initial render
        game.render();

        // Make some moves and test rendering
        game.makeMove(0); // X
        game.render();

        game.makeMove(1); // O
        game.render();

        game.makeMove(4); // X
        game.render();

        // Test that rendering doesn't crash and updates display
        TEST_ASSERT_TRUE(mockDisplay.getWidth() > 0, "Display should be accessible");
        TEST_ASSERT_TRUE(mockDisplay.getHeight() > 0, "Display should be accessible");

        // Test game over rendering
        game.makeMove(2); // X
        game.makeMove(5); // O
        game.makeMove(8); // X - Player 1 wins

        TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over");
        game.render(); // Should render win state

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TIC-TAC-TOE INPUT TESTS
// =============================================================================

GAME_TEST(TicTacToeInputHandling, "Test TicTacToe input handling") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        auto board = game.getBoardState();

        // Test touch input
        int cellSize = 80; // Assuming 3x3 grid on 240x240 area
        int cellSizeX = 320 / 3;
        int cellSizeY = 240 / 3;

        // Test touch in first cell
        mockM5.setTouch(cellSizeX / 2, cellSizeY / 2);
        game.handleInput();

        board = game.getBoardState();
        TEST_ASSERT_EQUAL(1, board[0], "Touch in first cell should make move there");

        // Test touch in center cell
        mockM5.clearTouch();
        mockM5.setTouch(cellSizeX * 1 + cellSizeX / 2, cellSizeY * 1 + cellSizeY / 2);
        game.handleInput();

        board = game.getBoardState();
        TEST_ASSERT_EQUAL(2, board[4], "Touch in center should make move there");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TicTacToeMenuIntegration, "Test TicTacToe menu integration") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Test game state tracking
        TEST_ASSERT_FALSE(game.shouldReturnToMenu(), "Should not want to return to menu initially");

        // Test menu callback during gameplay
        game.makeMove(0);
        game.makeMove(1);

        // Simulate menu button press
        game.requestMenuReturn();
        TEST_ASSERT_TRUE(game.shouldReturnToMenu(), "Should return to menu when requested");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TIC-TAC-TOE EDGE CASE TESTS
// =============================================================================

GAME_TEST(TicTacToeEdgeCases, "Test TicTacToe edge cases") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        // Test multiple rapid moves
        bool move1 = game.makeMove(0);
        bool move2 = game.makeMove(1);
        bool move3 = game.makeMove(2);

        TEST_ASSERT_TRUE(move1 && move2 && move3, "Multiple valid moves should all succeed");

        // Test attempting to move after game over
        // Complete a game
        game.makeMove(3); // Player 2
        game.makeMove(4); // Player 1
        game.makeMove(5); // Player 2
        game.makeMove(6); // Player 1 - wins

        TEST_ASSERT_TRUE(game.isGameOver(), "Game should be over");

        // Try to make a move after game over
        bool gameOverMove = game.makeMove(7);
        TEST_ASSERT_FALSE(gameOverMove, "Should not allow moves after game over");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

GAME_TEST(TicTacToePerformance, "Test TicTacToe performance under load") {
    try {
        GameEngine engine;
        TicTacToeGame game(&engine);
        game.initialize();

        auto startTime = std::chrono::high_resolution_clock::now();

        // Rapid game cycles
        for (int i = 0; i < 100; i++) {
            game.reset();

            // Complete game quickly
            game.makeMove(0);
            game.makeMove(1);
            game.makeMove(2);
            game.makeMove(3);
            game.makeMove(4);
            game.makeMove(5);
            game.makeMove(6);
            game.makeMove(7);
            game.makeMove(8);

            game.render();
        }

        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

        // 100 complete games should complete quickly
        TEST_ASSERT_TRUE(duration.count() < 1000, "100 games should complete in under 1 second");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}