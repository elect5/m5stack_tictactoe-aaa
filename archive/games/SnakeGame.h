/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           SNAKE GAME HEADER                               ║
 * ║              Gesture Recognition & Input Capabilities Showcase              ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Classic Snake gameplay with smooth interpolated movement                ║
 * ║  • Swipe gesture controls using InputManager                              ║
 * ║  • Optional tilt control using accelerometer                               ║
 * ║  • Growing snake with gradient body effects                               ║
 * ║  • Food spawning with particle effects                                    ║
 * ║  • Collision detection for walls and self-collision                      ║
 * ║  • Progressive difficulty with speed increases                            ║
 * ║  • Score tracking and high score persistence                              ║
 * ║  • Visual themes with snake color variations                              ║
 * ║  • Haptic feedback on food consumption                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

#include "../engine/GameManager.h"
#include "../engine/InputManager.h"
#include "../engine/AudioHapticSystem.h"
#include "../engine/ParticleSystem.h"
#include "../engine/ThemeManager.h"
#include <vector>
#include <deque>

namespace HiveGames {

/**
 * @brief Snake movement directions
 */
enum class SnakeDirection {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NONE
};

/**
 * @brief Game state enumeration
 */
enum class SnakeGameState {
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER,
    HIGH_SCORE
};

/**
 * @brief Control scheme types
 */
enum class ControlScheme {
    SWIPE_GESTURES,      // Use swipe gestures for control
    TILT_ACCELEROMETER,  // Use device tilting
    BUTTON_CONTROLS,     // Use physical buttons
    HYBRID               // Combination of multiple schemes
};

/**
 * @brief Snake theme definitions
 */
enum class SnakeTheme {
    CLASSIC,     // Traditional green snake
    NEON,        // Cyberpunk neon colors
    RAINBOW,     // Rainbow gradient
    MONOCHROME,  // Black and white
    FIRE,        // Fire colors
    OCEAN,       // Ocean blues
    NATURE       // Earth tones
};

/**
 * @brief Position structure for game grid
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
 * @brief Interpolated position for smooth movement
 */
struct SmoothPosition {
    Position gridPos;        // Grid position
    float displayX;          // Display X coordinate (interpolated)
    float displayY;          // Display Y coordinate (interpolated)
    float targetX;           // Target X coordinate
    float targetY;           // Target Y coordinate
    float interpolationSpeed; // Movement interpolation speed

    SmoothPosition() : gridPos(0, 0), displayX(0), displayY(0),
                      targetX(0), targetY(0), interpolationSpeed(8.0f) {}

    void setGridPosition(const Position& pos, float cellSize);
    void update(float deltaTime);
    void setInterpolationSpeed(float speed) { interpolationSpeed = speed; }
};

/**
 * @brief Food particle configuration
 */
struct FoodParticle {
    Position position;
    float size;
    float lifetime;
    float velocityX;
    float velocityY;
    uint16_t color;

    FoodParticle() : position(0, 0), size(2.0f), lifetime(1.0f),
                     velocityX(0), velocityY(0), color(0) {}
};

/**
 * @brief Game configuration
 */
struct SnakeGameConfig {
    int gridWidth;                    // Grid width in cells
    int gridHeight;                   // Grid height in cells
    int cellSize;                     // Cell size in pixels
    float initialSpeed;               // Initial snake movement speed
    float speedIncrement;             // Speed increase per food item
    float maxSpeed;                   // Maximum movement speed
    ControlScheme controlScheme;      // Primary control scheme
    SnakeTheme theme;                 // Visual theme
    bool enableParticles;             // Enable particle effects
    bool enableHaptics;               // Enable haptic feedback
    bool enableSound;                 // Enable sound effects
    bool enableGestures;              // Enable gesture recognition
    bool highScorePersistence;        // Save high scores
    bool showFPS;                     // Show FPS counter

    SnakeGameConfig() : gridWidth(20), gridHeight(15), cellSize(12),
                        initialSpeed(2.0f), speedIncrement(0.1f), maxSpeed(8.0f),
                        controlScheme(ControlScheme::SWIPE_GESTURES),
                        theme(SnakeTheme::CLASSIC), enableParticles(true),
                        enableHaptics(true), enableSound(true), enableGestures(true),
                        highScorePersistence(true), showFPS(false) {}
};

/**
 * @brief Snake Game implementation demonstrating gesture recognition
 * and input capabilities of the Hive Engine
 */
class SnakeGame : public HiveEngine::IGame {
private:
    // Core game state
    SnakeGameState gameState;
    SnakeGameConfig config;
    HiveEngine::GameConfig engineConfig;

    // Snake data
    std::deque<SmoothPosition> snakeBody;
    SnakeDirection currentDirection;
    SnakeDirection nextDirection;
    float moveTimer;
    float currentSpeed;
    int snakeLength;
    int score;
    int highScore;
    int foodEaten;

    // Grid and positioning
    Position foodPosition;
    float cellSize;
    float gridOffsetX;
    float gridOffsetY;

    // Visual effects
    std::vector<FoodParticle> particles;
    std::vector<Position> foodEffects;
    float shakeIntensity;
    float shakeDuration;

    // Engine components
    std::unique_ptr<InputManager> inputManager;
    std::unique_ptr<AudioHapticSystem> audioHaptic;
    std::unique_ptr<ParticleSystem> particleSystem;
    std::unique_ptr<ThemeManager> themeManager;

    // Gesture recognition
    InputEvent lastGesture;
    bool gestureProcessed;
    unsigned long lastGestureTime;

    // Accelerometer data (for tilt controls)
    float accelX;
    float accelY;
    float accelZ;
    float accelBaselineX;
    float accelBaselineY;
    bool accelCalibrated;

    // Performance tracking
    float fpsTimer;
    int frameCount;
    float currentFPS;
    unsigned long gameStartTime;
    unsigned long lastUpdateTime;

    // Theme data
    struct ThemeColors {
        uint16_t snakeHead;
        uint16_t snakeBody;
        uint16_t snakeTail;
        uint16_t food;
        uint16_t background;
        uint16_t grid;
        uint16_t text;
        uint16_t particle;
    } themeColors;

    // Initialization methods
    void initializeColors();
    void initializeInputHandlers();
    void calibrateAccelerometer();

    // Core game mechanics
    void updateSnakeMovement(float deltaTime);
    void moveSnake();
    void growSnake();
    void spawnFood();
    void checkCollisions();
    void updateDifficulty();

    // Control schemes
    void handleSwipeControls();
    void handleTiltControls();
    void handleButtonControls();
    void processGestures();
    void updateAccelerometer();

    // Visual effects
    void updateParticles(float deltaTime);
    void createFoodParticles(const Position& pos);
    void createEatEffect(const Position& pos);
    void updateScreenShake(float deltaTime);
    void drawGrid();
    void drawSnake();
    void drawFood();
    void drawParticles();
    void drawUI();

    // Audio/haptic feedback
    void playEatSound();
    void playGameOverSound();
    void playMoveSound();
    void triggerEatHaptic();
    void triggerGameOverHaptic();

    // Utility methods
    Position getRandomEmptyPosition();
    bool isPositionOccupied(const Position& pos);
    bool isPositionInBounds(const Position& pos);
    float lerp(float start, float end, float t);
    Position directionToVector(SnakeDirection dir);
    SnakeDirection vectorToDirection(const Position& vec);
    uint16_t interpolateColor(uint16_t color1, uint16_t color2, float t);

    // High score management
    void loadHighScore();
    void saveHighScore();

    // State transitions
    void startNewGame();
    void pauseGame();
    void resumeGame();
    void gameOver();
    void returnToMenu();

public:
    /**
     * @brief Construct Snake Game
     */
    SnakeGame();

    /**
     * @brief Destructor
     */
    virtual ~SnakeGame();

    // IGame interface implementation
    bool initialize() override;
    void update(float deltaTime) override;
    void render() override;
    void handleInput() override;
    void pause() override;
    void resume() override;
    void cleanup() override;

    // Game information
    HiveEngine::GameMetadata getMetadata() const override;
    uint32_t getMemoryUsage() const override;

    // Configuration
    void applyConfig(const HiveEngine::GameConfig& config) override;
    HiveEngine::GameConfig getConfig() const override;

    // Snake game specific methods
    void setControlScheme(ControlScheme scheme);
    void setTheme(SnakeTheme theme);
    void resetGame();
    void togglePause();

    // Getters
    SnakeGameState getCurrentState() const { return gameState; }
    int getScore() const { return score; }
    int getHighScore() const { return highScore; }
    int getSnakeLength() const { return snakeLength; }
    float getCurrentSpeed() const { return currentSpeed; }
    const SnakeGameConfig& getConfig() const { return config; }

    // Gesture recognition showcase methods
    void enableGestureShowcase(bool enabled);
    void demonstrateGestures();
    InputEvent getLastRecognizedGesture() const { return lastGesture; }

    // Performance metrics
    float getCurrentFPS() const { return currentFPS; }
    unsigned long getGameTime() const;
    std::string getPerformanceInfo() const;

    // Theme management
    void applyTheme(SnakeTheme theme);
    std::vector<SnakeTheme> getAvailableThemes() const;

    // Control scheme info
    std::vector<ControlScheme> getAvailableControlSchemes() const;
    std::string getControlSchemeName(ControlScheme scheme) const;

private:
    // Input event handlers
    void onTouchDown(const InputEvent& event);
    void onTouchUp(const InputEvent& event);
    void onSwipeLeft(const InputEvent& event);
    void onSwipeRight(const InputEvent& event);
    void onSwipeUp(const InputEvent& event);
    void onSwipeDown(const InputEvent& event);
    void onButtonPressed(const InputEvent& event);
    void onLongPress(const InputEvent& event);
};

} // namespace HiveGames

#endif // SNAKE_GAME_H