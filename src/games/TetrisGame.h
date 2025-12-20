/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           TETRIS GAME HEADER                                ║
 * ║              Complete Tetris Implementation with Engine Integration           ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Classic Tetris gameplay with all 7 tetromino pieces                      ║
 * ║  • Touch controls (tap/drag to move, swipe to rotate, long-press hard drop)║
 * ║  • Button controls for precise input                                       ║
 * ║  • Particle effects for line clears using ParticleSystem                   ║
 * ║  • Smooth piece movement using AnimationFramework                         ║
 * ║  • Multiple themes using ThemeManager                                      ║
 * ║  • Score tracking and level progression                                    ║
 * ║  • Ghost piece preview                                                     ║
 * ║  • Next piece display                                                      ║
 * ║  • Pause/resume functionality                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef TETRIS_GAME_H
#define TETRIS_GAME_H

#include "../include/engine/GameManager.h"
#include "../engine/InputManager.h"
#include "../engine/AudioHapticSystem.h"
#include "../engine/ParticleSystem.h"
#include "../engine/ThemeManager.h"
#include "../engine/AnimationFramework.h"
#include <vector>
#include <array>
#include <memory>
#include <random>

namespace HiveGames {

/**
 * @brief Tetromino piece types
 */
enum class TetrominoType {
    I,  // Line piece
    O,  // Square piece
    T,  // T-shaped piece
    S,  // S-shaped piece
    Z,  // Z-shaped piece
    J,  // J-shaped piece
    L,  // L-shaped piece
    NONE
};

/**
 * @brief Tetris game states
 */
enum class TetrisGameState {
    MENU,           // Main menu
    PLAYING,        // Active gameplay
    PAUSED,         // Game paused
    GAME_OVER,      // Game over screen
    LINE_CLEAR,     // Line clear animation
    LEVEL_UP        // Level up celebration
};

/**
 * @brief Control scheme types
 */
enum class TetrisControlScheme {
    TOUCH_PRIMARY,      // Touch controls as primary
    BUTTONS_PRIMARY,    // Button controls as primary
    HYBRID,             // Both available
    GESTURE_HEAVY       // Heavy gesture usage
};

/**
 * @brief Tetris visual themes
 */
enum class TetrisTheme {
    CLASSIC,        // Traditional Tetris colors
    NEON,           // Cyberpunk neon style
    PASTEL,         // Soft pastel colors
    MONOCHROME,     // Black and white
    RETRO,          // 8-bit retro style
    OCEAN,          // Ocean blues and greens
    FIRE,           // Fire themed colors
    GALAXY          // Space themed colors
};

/**
 * @brief Position structure
 */
struct Position {
    int x;
    int y;

    Position(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};

/**
 * @brief Smooth animated position for pieces
 */
struct SmoothPosition {
    Position gridPos;        // Grid position
    float displayX;          // Display X (interpolated)
    float displayY;          // Display Y (interpolated)
    float targetX;           // Target X
    float targetY;           // Target Y
    float interpolationSpeed; // Movement speed
    bool isAnimating;        // Currently animating

    SmoothPosition() : gridPos(0, 0), displayX(0), displayY(0),
                      targetX(0), targetY(0), interpolationSpeed(12.0f),
                      isAnimating(false) {}

    void setGridPosition(const Position& pos, float cellSize);
    void update(float deltaTime);
    void snapToTarget();
};

/**
 * @brief Tetromino piece data
 */
struct Tetromino {
    TetrominoType type;
    std::array<std::array<int, 4>, 4> shape;
    Position position;
    int rotation;
    uint16_t color;

    Tetromino() : type(TetrominoType::NONE), position(0, 0), rotation(0), color(0) {
        shape.fill({});
    }

    void rotate();
    std::array<std::array<int, 4>, 4> getRotatedShape() const;
    bool isValidPosition(int boardX, int boardY, int rotation) const;
};

/**
 * @brief Line clear animation data
 */
struct LineClearAnimation {
    std::vector<int> lines;
    float progress;
    float duration;
    std::vector<Position> particles;

    LineClearAnimation() : progress(0.0f), duration(0.5f) {}

    bool isComplete() const { return progress >= 1.0f; }
    void update(float deltaTime);
};

/**
 * @brief Score and level tracking
 */
struct ScoreData {
    int score;
    int level;
    int lines;
    int singles;
    int doubles;
    int triples;
    int tetris;      // 4-line clears

    // Level progression
    int linesPerLevel;
    float dropSpeed;
    float speedIncrement;

    ScoreData() : score(0), level(1), lines(0), singles(0), doubles(0),
                  triples(0), tetris(0), linesPerLevel(10), dropSpeed(1.0f),
                  speedIncrement(0.1f) {}

    void addLines(int lineCount);
    void updateLevel();
    float getCurrentDropSpeed() const;
};

/**
 * @brief Game configuration
 */
struct TetrisGameConfig {
    // Board dimensions
    int boardWidth;
    int boardHeight;
    float cellSize;

    // Game settings
    TetrisControlScheme controlScheme;
    TetrisTheme theme;
    bool ghostPieceEnabled;
    bool nextPieceEnabled;
    bool holdEnabled;
    bool particlesEnabled;
    bool soundEnabled;
    bool hapticEnabled;
    bool animationsEnabled;

    // Controls
    float swipeSensitivity;
    float longPressThreshold;
    bool tapToMove;
    bool dragToMove;
    bool swipeToRotate;

    // Performance
    bool showFPS;
    int targetFPS;

    TetrisGameConfig() : boardWidth(10), boardHeight(20), cellSize(12.0f),
                        controlScheme(TetrisControlScheme::TOUCH_PRIMARY),
                        theme(TetrisTheme::CLASSIC), ghostPieceEnabled(true),
                        nextPieceEnabled(true), holdEnabled(true),
                        particlesEnabled(true), soundEnabled(true),
                        hapticEnabled(true), animationsEnabled(true),
                        swipeSensitivity(0.8f), longPressThreshold(0.5f),
                        tapToMove(true), dragToMove(true), swipeToRotate(true),
                        showFPS(false), targetFPS(60) {}
};

/**
 * @brief Theme color definitions
 */
struct ThemeColors {
    uint16_t background;
    uint16_t grid;
    uint16_t border;
    uint16_t text;
    uint16_t ghost;

    // Tetromino colors
    uint16_t pieceI;
    uint16_t pieceO;
    uint16_t pieceT;
    uint16_t pieceS;
    uint16_t pieceZ;
    uint16_t pieceJ;
    uint16_t pieceL;

    // UI colors
    uint16_t uiBackground;
    uint16_t uiBorder;
    uint16_t scoreText;
    uint16_t levelText;

    // Particle colors
    uint16_t lineClearParticle;
    uint16_t levelUpParticle;
};

/**
 * @brief Complete Tetris game implementation
 *
 * Features full Tetris gameplay with:
 * - All 7 classic tetromino pieces
 * - Touch and button controls
 * - Particle effects for line clears
 * - Smooth animations
 * - Multiple themes
 * - Score tracking and level progression
 * - Ghost piece preview
 * - Next piece display
 * - Pause/resume functionality
 */
class TetrisGame : public HiveEngine::IGame {
private:
    // Core game state
    TetrisGameState gameState;
    TetrisGameConfig config;
    HiveEngine::GameConfig engineConfig;

    // Board and pieces
    std::array<std::array<int, 10>, 20> board;
    Tetromino currentPiece;
    Tetromino nextPiece;
    Tetromino heldPiece;
    SmoothPosition currentPiecePos;
    bool hasHeldPiece;
    bool canHoldThisTurn;

    // Game mechanics
    float dropTimer;
    float currentDropSpeed;
    ScoreData scoreData;
    bool gameOver;

    // Animation system
    LineClearAnimation lineClearAnim;
    float levelUpAnimation;
    bool isAnimating;

    // Visual positioning
    float boardOffsetX;
    float boardOffsetY;
    float cellSize;

    // Engine components
    std::unique_ptr<InputManager> inputManager;
    std::unique_ptr<AudioHapticSystem> audioHaptic;
    std::unique_ptr<ParticleSystem> particleSystem;
    std::unique_ptr<ThemeManager> themeManager;
    std::unique_ptr<AnimationFramework> animationFramework;

    // Input handling
    InputEvent lastInputEvent;
    bool inputProcessed;
    unsigned long lastInputTime;
    float touchStartX;
    float touchStartY;
    unsigned long touchStartTime;
    bool isDragging;
    float dragThreshold;

    // Random number generation
    std::random_device rd;
    std::mt19937 rng;
    std::uniform_int_distribution<int> pieceDist;

    // Performance tracking
    float fpsTimer;
    int frameCount;
    float currentFPS;
    unsigned long gameStartTime;

    // Theme data
    ThemeColors themeColors;

    // Tetromino shape definitions (static)
    static const std::array<std::array<int, 4>, 4> SHAPES[7];
    static const uint16_t DEFAULT_COLORS[7];

    // ========================================================================
    // INITIALIZATION METHODS
    // ========================================================================

    void initializeGame();
    void initializeColors();
    void initializeInputHandlers();
    void resetGame();
    void spawnNewPiece();

    // ========================================================================
    // CORE GAME MECHANICS
    // ========================================================================

    void updateGameplay(float deltaTime);
    void updateDropTimer(float deltaTime);
    void movePiece(int deltaX, int deltaY);
    void rotatePiece(bool clockwise);
    void hardDrop();
    void holdPiece();
    bool isValidMove(const Tetromino& piece, const Position& pos);
    bool isValidMove(const Tetromino& piece, int rotation, const Position& pos);
    void lockPiece();
    void clearLines();
    std::vector<int> getCompletedLines();
    void applyLineClear(const std::vector<int>& lines);
    void updateLevel();
    void updateDropSpeed();

    // ========================================================================
    // INPUT HANDLING
    // ========================================================================

    void handleTouchInput();
    void handleButtonInput();
    void processTouchDown(const InputEvent& event);
    void processTouchUp(const InputEvent& event);
    void processTouchMove(const InputEvent& event);
    void processButtonPress(const InputEvent& event);
    void processSwipeGesture(const InputEvent& event);
    void processLongPress(const InputEvent& event);
    void processDrag(const InputEvent& event);

    // ========================================================================
    // ANIMATION SYSTEM
    // ========================================================================

    void updateAnimations(float deltaTime);
    void startLineClearAnimation(const std::vector<int>& lines);
    void startLevelUpAnimation();
    void createLineClearParticles(const std::vector<int>& lines);
    void createLevelUpParticles();
    void updatePieceAnimation(float deltaTime);

    // ========================================================================
    // VISUAL RENDERING
    // ========================================================================

    void renderGame();
    void renderBoard();
    void renderCurrentPiece();
    void renderGhostPiece();
    void renderNextPiece();
    void renderHeldPiece();
    void renderUI();
    void renderParticles();
    void renderAnimations();
    void renderGrid();

    // Utility rendering methods
    void drawCell(int x, int y, uint16_t color, bool filled = true);
    void drawPiece(const Tetromino& piece, float offsetX, float offsetY,
                   uint16_t color, float alpha = 1.0f);
    void drawGhostPiece(const Tetromino& piece, float offsetX, float offsetY);

    // ========================================================================
    // AUDIO AND HAPTIC FEEDBACK
    // ========================================================================

    void playMoveSound();
    void playRotateSound();
    void playLandSound();
    void playLineClearSound(int lineCount);
    void playGameOverSound();
    void playLevelUpSound();

    void triggerMoveHaptic();
    void triggerRotateHaptic();
    void triggerLandHaptic();
    void triggerLineClearHaptic(int lineCount);
    void triggerGameOverHaptic();

    // ========================================================================
    // THEME MANAGEMENT
    // ========================================================================

    void applyTheme(TetrisTheme theme);
    void loadThemeColors();
    ThemeColors getThemeColors(TetrisTheme theme) const;

    // ========================================================================
    // UTILITY METHODS
    // ========================================================================

    TetrominoType getRandomPieceType();
    Tetromino createPiece(TetrominoType type);
    Position getGhostPiecePosition() const;
    bool canRotate(const Tetromino& piece, bool clockwise);
    void updateScore(int linesCleared);
    int calculateScore(int linesCleared, int level);
    void saveHighScore();
    int getHighScore() const;
    bool isNewHighScore() const;

    float lerp(float start, float end, float t);
    uint16_t interpolateColor(uint16_t color1, uint16_t color2, float t);
    Position screenToGrid(int screenX, int screenY) const;
    void gridToScreen(int gridX, int gridY, int& screenX, int& screenY) const;

public:
    /**
     * @brief Construct Tetris Game
     */
    TetrisGame();

    /**
     * @brief Destructor
     */
    virtual ~TetrisGame();

    // ========================================================================
    // IGame INTERFACE IMPLEMENTATION
    // ========================================================================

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
     * @brief Clean up resources
     */
    void cleanup() override;

    /**
     * @brief Get game metadata
     * @return Game metadata structure
     */
    HiveEngine::GameMetadata getMetadata() const override;

    /**
     * @brief Get memory usage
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

    // ========================================================================
    // TETRIS-SPECIFIC METHODS
    // ========================================================================

    /**
     * @brief Set control scheme
     * @param scheme Control scheme type
     */
    void setControlScheme(TetrisControlScheme scheme);

    /**
     * @brief Set visual theme
     * @param theme Visual theme
     */
    void setTheme(TetrisTheme theme);

    /**
     * @brief Reset the game
     */
    void resetGame();

    /**
     * @brief Toggle pause state
     */
    void togglePause();

    /**
     * @brief Start new game
     */
    void startNewGame();

    /**
     * @brief Get current game state
     * @return Current game state
     */
    TetrisGameState getCurrentState() const { return gameState; }

    /**
     * @brief Get current score
     * @return Current score
     */
    int getScore() const { return scoreData.score; }

    /**
     * @brief Get current level
     * @return Current level
     */
    int getLevel() const { return scoreData.level; }

    /**
     * @brief Get lines cleared
     * @return Total lines cleared
     */
    int getLines() const { return scoreData.lines; }

    /**
     * @brief Get high score
     * @return High score
     */
    int getHighScore() const;

    /**
     * @brief Get game configuration
     * @return Game configuration
     */
    const TetrisGameConfig& getGameConfig() const { return config; }

    /**
     * @brief Check if game is over
     * @return True if game over
     */
    bool isGameOver() const { return gameOver; }

    /**
     * @brief Get available themes
     * @return Vector of available themes
     */
    std::vector<TetrisTheme> getAvailableThemes() const;

    /**
     * @brief Get theme name
     * @param theme Theme type
     * @return Theme name string
     */
    std::string getThemeName(TetrisTheme theme) const;

    /**
     * @brief Get available control schemes
     * @return Vector of available control schemes
     */
    std::vector<TetrisControlScheme> getAvailableControlSchemes() const;

    /**
     * @brief Get control scheme name
     * @param scheme Control scheme type
     * @return Control scheme name string
     */
    std::string getControlSchemeName(TetrisControlScheme scheme) const;

    /**
     * @brief Get performance metrics
     * @return Performance information string
     */
    std::string getPerformanceInfo() const;

    /**
     * @brief Get current FPS
     * @return Current FPS
     */
    float getCurrentFPS() const { return currentFPS; }

    /**
     * @brief Enable/disable debug information
     * @param enabled Enable debug mode
     */
    void setDebugEnabled(bool enabled);

private:
    // Debug mode
    bool debugEnabled;

    // High score persistence
    static const char* HIGH_SCORE_KEY;
    static const char* CONFIG_KEY;
};

} // namespace HiveGames

#endif // TETRIS_GAME_H