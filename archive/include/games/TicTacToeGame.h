/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    TIC TAC TOE GAME - ENGINE INTEGRATION                  ║
 * ║                     IGame-Compliant Implementation                         ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Implements HiveEngine::IGame interface                                ║
 * ║  • Uses unified engine components (particles, themes, animations)       ║
 * ║  • AI with multiple difficulty levels                                    ║
 * ║  • Score tracking and game state management                             ║
 * ║  • Visual effects and haptic feedback                                   ║
 * ║  • Theme cycling support                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef TICTACTOE_GAME_H
#define TICTACTOE_GAME_H

#include <Arduino.h>
#include <M5Core2.h>
#include "../engine/GameManager.h"
#include "../engine/ParticleSystem.h"
#include "../engine/ThemeManager.h"
#include "../engine/AnimationFramework.h"

/**
 * @brief Tic-Tac-Toe game implementation using unified engine architecture
 */
class TicTacToeGame : public HiveEngine::IGame {
public:
    /**
     * @brief Game cell states
     */
    enum CellState {
        EMPTY = 0,
        PLAYER_X = 1,
        PLAYER_O = 2
    };

    /**
     * @brief Game states for internal state machine
     */
    enum TicTacToeState {
        STATE_SPLASH,
        STATE_MENU,
        STATE_PLAYING,
        STATE_WIN,
        STATE_DRAW
    };

    /**
     * @brief AI difficulty levels
     */
    enum Difficulty {
        AI_OFF = 0,
        AI_EASY = 1,
        AI_MEDIUM = 2,
        AI_HARD = 3
    };

    /**
     * @brief Display configuration constants
     */
    struct DisplayConfig {
        static constexpr int SCREEN_WIDTH = 320;
        static constexpr int SCREEN_HEIGHT = 240;
        static constexpr int STATUS_HEIGHT = 35;
        static constexpr int FOOTER_HEIGHT = 25;
        static constexpr int GRID_SIZE = 180;
        static constexpr int CELL_SIZE = GRID_SIZE / 3;
        static constexpr int GRID_OFFSET_X = (SCREEN_WIDTH - GRID_SIZE) / 2;
        static constexpr int GRID_OFFSET_Y = STATUS_HEIGHT + 5;
    };

    /**
     * @brief Game statistics
     */
    struct GameStats {
        int scoreX;
        int scoreO;
        int draws;
        int gamesPlayed;

        GameStats() : scoreX(0), scoreO(0), draws(0), gamesPlayed(0) {}
    };

private:
    // Core engine components
    std::unique_ptr<ParticleSystem> particleSystem;
    std::unique_ptr<ThemeManager> themeManager;
    std::unique_ptr<AnimationFramework> animationFramework;
    std::unique_ptr<TFT_eSprite> renderBuffer;

    // Game state
    CellState board[3][3];
    CellState currentPlayer;
    TicTacToeState gameState;
    Difficulty difficulty;
    int winLine[3][2];      // Winning line coordinates [row, col]
    GameStats stats;

    // Animation and timing
    float splashTimer;
    float gridPulse;
    float celebrationTimer;
    unsigned long lastFrameTime;
    float deltaTime;

    // Animation IDs from engine framework
    int pieceAnimations[9];     // Animation IDs for each cell
    int winAnimationId;         // Current win animation ID
    int splashAnimations[2];    // Splash screen X and O animations

    // Configuration
    bool soundEnabled;
    bool hapticEnabled;
    HiveEngine::GameConfig gameConfig;

    // Internal methods
    void initializeEngineComponents();
    void resetBoard();
    bool makeMove(int row, int col);
    int checkWinner();
    bool isBoardFull();

    // Rendering methods
    void renderFrame();
    void drawBackground();
    void drawGrid();
    void drawPieces();
    void drawUI();
    void drawSplash();
    void drawCelebration();
    void drawGlowX(int cx, int cy, int size, uint16_t color, uint16_t glow, float intensity);
    void drawGlowO(int cx, int cy, int size, uint16_t color, uint16_t glow, float intensity);

    // Input handling
    void handleInput();
    void handleTouchInput();
    void handleButtonInput();

    // AI methods
    void aiMove();
    void aiMoveEasy();
    void aiMoveMedium();
    void aiMoveHard();
    int minimax(bool isMaximizing, int depth);

    // Effects and feedback
    void playPlaceSound();
    void playWinSound();
    void playClickSound();
    void hapticBump();
    void hapticWin();
    void spawnMoveEffect(int row, int col);
    void spawnWinEffect();

    // Animation setup
    void startPieceAnimation(int row, int col, CellState type);
    void startWinAnimation();
    void startSplashAnimations();
    void stopAllAnimations();

    // Utility methods
    uint16_t blendColors(uint16_t c1, uint16_t c2, float t);
    float easeOutBack(float t);
    float easeOutElastic(float t);
    void updateDelta();

    // Theme integration
    void applyCurrentTheme();
    void cycleTheme();
    const ThemePalette& getCurrentTheme() const;

public:
    /**
     * @brief Constructor
     */
    TicTacToeGame();

    /**
     * @brief Destructor
     */
    virtual ~TicTacToeGame();

    // ============================================================================
    // IGame INTERFACE IMPLEMENTATION
    // ============================================================================

    /**
     * @brief Initialize the game
     * @return True if initialization successful
     */
    bool initialize() override;

    /**
     * @brief Update game logic
     * @param deltaTime Time since last frame in seconds
     */
    void update(float deltaTime) override;

    /**
     * @brief Render the game
     */
    void render() override;

    /**
     * @brief Handle input events
     */
    void handleInput() override;

    /**
     * @brief Pause the game
     */
    void pause() override;

    /**
     * @brief Resume the game
     */
    void resume() override;

    /**
     * @brief Cleanup resources
     */
    void cleanup() override;

    /**
     * @brief Get game metadata
     * @return Game metadata structure
     */
    HiveEngine::GameMetadata getMetadata() const override;

    /**
     * @brief Get current memory usage
     * @return Memory usage in bytes
     */
    uint32_t getMemoryUsage() const override;

    /**
     * @brief Apply configuration
     * @param config Game configuration
     */
    void applyConfig(const HiveEngine::GameConfig& config) override;

    /**
     * @brief Get current configuration
     * @return Current game configuration
     */
    HiveEngine::GameConfig getConfig() const override;

    // ============================================================================
    // ADDITIONAL PUBLIC METHODS
    // ============================================================================

    /**
     * @brief Get current game state
     * @return Current TicTacToeState
     */
    TicTacToeState getGameState() const { return gameState; }

    /**
     * @brief Get current player
     * @return Current CellState
     */
    CellState getCurrentPlayer() const { return currentPlayer; }

    /**
     * @brief Get difficulty level
     * @return Current Difficulty
     */
    Difficulty getDifficulty() const { return difficulty; }

    /**
     * @brief Set difficulty level
     * @param diff New difficulty
     */
    void setDifficulty(Difficulty diff) { difficulty = diff; }

    /**
     * @brief Get game statistics
     * @return GameStats reference
     */
    const GameStats& getStats() const { return stats; }

    /**
     * @brief Reset game statistics
     */
    void resetStats() { stats = GameStats(); }

    /**
     * @brief Check if AI is enabled
     * @return True if AI difficulty > AI_OFF
     */
    bool isAIEnabled() const { return difficulty > AI_OFF; }

    /**
     * @brief Get engine component access (for advanced usage)
     */
    ParticleSystem* getParticleSystem() const { return particleSystem.get(); }
    ThemeManager* getThemeManager() const { return themeManager.get(); }
    AnimationFramework* getAnimationFramework() const { return animationFramework.get(); }
};

#endif // TICTACTOE_GAME_H