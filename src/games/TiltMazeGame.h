/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        TILT MAZE GAME HEADER                                ║
 * ║              Advanced Physics Simulation & Hardware Integration              ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Physics-based ball movement using accelerometer input                   ║
 * ║  • Multiple maze layouts with increasing difficulty                        ║
 * ║  • Realistic physics with gravity, friction, collision response           ║
 * ║  • Goal detection with celebration effects                                ║
 * ║  • Time-based scoring and level progression                               ║
 * ║  • Tilt control calibration for different play styles                     ║
 * ║  • Visual feedback (rolling trails, impact effects)                      ║
 * ║  • Haptic feedback on wall collisions                                     ║
 * ║  • Multiple obstacle types (walls, holes, moving elements)                ║
 * ║  • Level editor capability for custom mazes                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef TILT_MAZE_GAME_H
#define TILT_MAZE_GAME_H

#include "../engine/GameManager.h"
#include "../engine/InputManager.h"
#include "../engine/AudioHapticSystem.h"
#include "../engine/ParticleSystem.h"
#include "../engine/ThemeManager.h"
#include <vector>
#include <deque>
#include <cmath>

namespace HiveGames {

/**
 * @brief Game state enumeration
 */
enum class TiltMazeState {
    MENU,
    CALIBRATING,
    PLAYING,
    PAUSED,
    LEVEL_COMPLETE,
    GAME_OVER,
    LEVEL_EDITOR,
    HIGH_SCORES
};

/**
 * @brief Physics material types
 */
enum class Material {
    NORMAL,     // Standard physics
    ICE,        // Low friction
    RUBBER,     // High friction/bounce
    STICKY,     // Very high friction
    BOUNCY      // High restitution
};

/**
 * @brief Obstacle types
 */
enum class ObstacleType {
    WALL,           // Solid wall
    HOLE,           // Fall through and restart
    SAND,           // Slow zone
    BOOSTER,        // Speed boost zone
    MOVING_WALL,    // Dynamic obstacle
    TRIGGER,        // Activates something
    TELEPORTER      // Teleport to another position
};

/**
 * @brief Visual effect types
 */
enum class VisualEffect {
    NONE,
    ROLLING_TRAIL,  // Ball leaves trail
    IMPACT_SPARK,   // Sparks on collision
    SPEED_LINES,    // Lines when moving fast
    GOAL_GLOW,      // Glowing goal effect
    PARTICLE_BURST  // Particle explosions
};

/**
 * @brief 2D Vector for physics calculations
 */
struct Vector2D {
    float x;
    float y;

    Vector2D(float x_ = 0, float y_ = 0) : x(x_), y(y_) {}

    Vector2D operator+(const Vector2D& other) const {
        return Vector2D(x + other.x, y + other.y);
    }

    Vector2D operator-(const Vector2D& other) const {
        return Vector2D(x - other.x, y - other.y);
    }

    Vector2D operator*(float scalar) const {
        return Vector2D(x * scalar, y * scalar);
    }

    float magnitude() const {
        return sqrt(x * x + y * y);
    }

    Vector2D normalized() const {
        float mag = magnitude();
        return mag > 0 ? Vector2D(x / mag, y / mag) : Vector2D(0, 0);
    }

    float dot(const Vector2D& other) const {
        return x * other.x + y * other.y;
    }
};

/**
 * @brief Position structure
 */
struct Position {
    float x;
    float y;

    Position(float x_ = 0, float y_ = 0) : x(x_), y(y_) {}

    float distanceTo(const Position& other) const {
        return sqrt(pow(x - other.x, 2) + pow(y - other.y, 2));
    }
};

/**
 * @brief Physics properties for materials
 */
struct PhysicsMaterial {
    float friction;        // Friction coefficient (0-1)
    float restitution;     // Bounciness (0-1)
    float density;         // Density for mass calculations
    float damping;         // Air resistance

    PhysicsMaterial(float f = 0.5, float r = 0.5, float d = 1.0, float damp = 0.98)
        : friction(f), restitution(r), density(d), damping(damp) {}
};

/**
 * @brief Ball physics object
 */
struct Ball {
    Position position;           // Current position
    Vector2D velocity;          // Current velocity
    Vector2D acceleration;      // Current acceleration
    float radius;               // Ball radius
    float mass;                 // Ball mass
    Material material;          // Material type
    PhysicsMaterial physics;    // Physics properties

    // Visual effects
    std::deque<Position> trail;     // Position history for trail effect
    float trailAlpha;               // Trail opacity
    VisualEffect currentEffect;     // Active visual effect
    float effectTimer;              // Effect duration timer

    // Collision data
    bool justCollided;          // Collision flag for effects
    Vector2D collisionNormal;   // Surface normal of last collision
    float collisionForce;       // Force of last collision

    Ball() : position(0, 0), velocity(0, 0), acceleration(0, 0),
             radius(8.0f), mass(1.0f), material(Material::NORMAL),
             physics(0.3f, 0.4f, 1.0f, 0.99f), trailAlpha(1.0f),
             currentEffect(VisualEffect::NONE), effectTimer(0),
             justCollided(false), collisionNormal(0, 0), collisionForce(0) {}
};

/**
 * @brief Obstacle structure
 */
struct Obstacle {
    Position position;           // Obstacle position
    Vector2D size;              // Width and height
    ObstacleType type;          // Obstacle type
    Material material;          // Material for physics
    PhysicsMaterial physics;    // Physics properties

    // Dynamic properties
    Vector2D velocity;          // Current velocity (for moving obstacles)
    Vector2D force;             // Applied force
    bool active;                // Active state
    float timer;                // Timer for timed effects

    // Visual properties
    uint16_t color;             // Obstacle color
    float glowIntensity;        // Glow effect intensity
    bool animated;              // Animation enabled

    // Teleporter specific
    Position teleportTarget;    // Teleport destination
    int teleporterPair;         // Paired teleporter ID

    // Trigger specific
    bool triggered;             // Trigger activation state
    std::string triggerAction;  // Action to perform

    Obstacle() : position(0, 0), size(20, 20), type(ObstacleType::WALL),
                 material(Material::NORMAL), physics(0.8f, 0.1f, 2.0f, 1.0f),
                 velocity(0, 0), force(0, 0), active(true), timer(0),
                 color(TFT_WHITE), glowIntensity(0), animated(false),
                 teleportTarget(0, 0), teleporterPair(-1), triggered(false) {}
};

/**
 * @brief Goal structure
 */
struct Goal {
    Position position;           // Goal position
    float radius;               // Goal radius
    bool active;                // Is goal active
    float pulsePhase;           // Pulsing animation phase
    float celebrationTimer;     // Celebration effect timer
    bool reached;               // Goal reached state
    int requiredBalls;          // Number of balls to collect
    int collectedBalls;         // Current collected count

    // Visual effects
    float glowIntensity;        // Glow effect intensity
    float particleBurst;        // Particle burst intensity
    uint16_t color;             // Goal color

    Goal() : position(0, 0), radius(15.0f), active(true), pulsePhase(0),
             celebrationTimer(0), reached(false), requiredBalls(1),
             collectedBalls(0), glowIntensity(0), particleBurst(0),
             color(TFT_GREEN) {}
};

/**
 * @brief Maze level definition
 */
struct MazeLevel {
    int levelNumber;                    // Level number
    std::string levelName;              // Level name
    Position ballStart;                 // Ball starting position
    Position goal;                      // Goal position
    std::vector<Obstacle> obstacles;    // Obstacle list
    float timeLimit;                    // Time limit in seconds
    int parTime;                        // Par time for scoring
    float difficulty;                   // Difficulty multiplier
    std::string hint;                   // Level hint

    // Level editor data
    bool isCustom;                      // Custom created level
    std::string author;                 // Level author
    time_t createdDate;                 // Creation date

    MazeLevel() : levelNumber(1), levelName("Level 1"), ballStart(50, 50),
                  goal(270, 190), timeLimit(60.0f), parTime(30),
                  difficulty(1.0f), hint("Guide the ball to the goal!"),
                  isCustom(false), author("System"), createdDate(0) {}
};

/**
 * @brief Calibration data for tilt controls
 */
struct TiltCalibration {
    Vector2D centerOffset;              // Center position offset
    Vector2D sensitivity;               // Sensitivity multipliers
    float deadZone;                     // Dead zone threshold
    bool invertedX;                     // Invert X axis
    bool invertedY;                     // Invert Y axis
    float smoothingFactor;              // Input smoothing factor
    Vector2D minTilt;                   // Minimum tilt angle
    Vector2D maxTilt;                   // Maximum tilt angle

    TiltCalibration() : centerOffset(0, 0), sensitivity(1.0f, 1.0f),
                       deadZone(0.1f), invertedX(false), invertedY(false),
                       smoothingFactor(0.8f), minTilt(-45, -45), maxTilt(45, 45) {}
};

/**
 * @brief Scoring system
 */
struct ScoreData {
    int levelNumber;                    // Current level
    float levelTime;                    // Time for current level
    int ballCollisions;                 // Collision count
    float totalDistance;                // Total distance traveled
    int bonusPoints;                    // Bonus points
    int totalScore;                     // Total score
    int highScore;                      // High score
    float bestTime;                     // Best time for current level

    ScoreData() : levelNumber(1), levelTime(0), ballCollisions(0),
                  totalDistance(0), bonusPoints(0), totalScore(0),
                  highScore(0), bestTime(999999.0f) {}
};

/**
 * @brief Particle for visual effects
 */
struct EffectParticle {
    Position position;          // Particle position
    Vector2D velocity;          // Particle velocity
    float lifeTime;             // Particle lifetime
    float maxLifeTime;          // Maximum lifetime
    float size;                 // Particle size
    uint16_t color;             // Particle color
    float alpha;                // Particle opacity
    bool active;                // Active state

    EffectParticle() : position(0, 0), velocity(0, 0), lifeTime(1.0f),
                      maxLifeTime(1.0f), size(2.0f), color(TFT_WHITE),
                      alpha(1.0f), active(false) {}
};

/**
 * @brief Game configuration
 */
struct TiltMazeConfig {
    // Physics settings
    float gravityStrength;              // Gravity multiplier
    float maxBallVelocity;              // Maximum ball velocity
    float collisionResponse;            // Collision stiffness
    bool enableRealisticPhysics;        // Enable advanced physics

    // Visual settings
    bool enableTrails;                  // Enable ball trails
    bool enableParticles;               // Enable particle effects
    bool enableGlowEffects;             // Enable glow effects
    int trailLength;                    // Trail point count
    int maxParticles;                   // Maximum particles

    // Control settings
    float tiltSensitivity;              // Base tilt sensitivity
    bool enableCalibration;             // Require calibration
    TiltCalibration calibration;        // Calibration data

    // Audio/haptic settings
    bool enableHaptics;                 // Enable haptic feedback
    bool enableSound;                   // Enable sound effects
    bool enableBackgroundMusic;         // Enable music
    float hapticIntensity;              // Haptic feedback intensity

    // Gameplay settings
    bool showTimer;                     // Show level timer
    bool showFPS;                       // Show FPS counter
    bool showScore;                     // Show score
    bool autoSave;                      // Auto-save progress
    bool enableLevelEditor;             // Enable level editor

    TiltMazeConfig() : gravityStrength(1.0f), maxBallVelocity(150.0f),
                      collisionResponse(0.8f), enableRealisticPhysics(true),
                      enableTrails(true), enableParticles(true), enableGlowEffects(true),
                      trailLength(20), maxParticles(50), tiltSensitivity(1.0f),
                      enableCalibration(true), calibration(), enableHaptics(true),
                      enableSound(true), enableBackgroundMusic(false), hapticIntensity(0.7f),
                      showTimer(true), showFPS(false), showScore(true), autoSave(true),
                      enableLevelEditor(true) {}
};

/**
 * @brief Tilt Maze Game with advanced physics simulation
 *
 * This game demonstrates hardware integration and physics simulation capabilities
 * using the M5Stack's IMU for realistic tilt controls and sophisticated
 * collision detection/response systems.
 */
class TiltMazeGame : public HiveEngine::IGame {
private:
    // Core game state
    TiltMazeState gameState;
    TiltMazeConfig config;
    HiveEngine::GameConfig engineConfig;

    // Physics engine
    Ball ball;                                   // Physics ball object
    Goal goal;                                   // Level goal
    std::vector<Obstacle> obstacles;            // Level obstacles
    Vector2D gravity;                           // Gravity vector
    float physicsTimeStep;                      // Physics update rate

    // Level management
    std::vector<MazeLevel> levels;              // All available levels
    int currentLevelIndex;                      // Current level index
    MazeLevel* currentLevel;                    // Pointer to current level
    bool levelCompleted;                        // Level completion flag

    // Scoring and progress
    ScoreData score;                            // Score tracking
    float levelTimer;                           // Level time tracker
    float gameTimer;                            // Total game time

    // Accelerometer data
    float accelX, accelY, accelZ;               // Raw accelerometer values
    Vector2D tiltVector;                        // Processed tilt input
    Vector2D filteredTilt;                      // Smoothed tilt input
    TiltCalibration calibration;                // Control calibration
    bool accelerometerCalibrated;               // Calibration complete flag

    // Visual effects
    std::vector<EffectParticle> particles;      // Visual effect particles
    std::deque<Position> ballTrail;             // Ball position trail
    float screenShake;                          // Screen shake intensity
    float screenShakeDuration;                  // Screen shake timer
    float celebrationTimer;                     // Level celebration timer

    // Engine components
    std::unique_ptr<InputManager> inputManager;
    std::unique_ptr<AudioHapticSystem> audioHaptic;
    std::unique_ptr<ParticleSystem> particleSystem;
    std::unique_ptr<ThemeManager> themeManager;

    // Performance tracking
    float fpsTimer;                             // FPS calculation timer
    int frameCount;                             // Frame counter
    float currentFPS;                           // Current FPS
    unsigned long lastUpdateTime;               // Last update timestamp
    float physicsTimer;                         // Physics accumulator
    int physicsSteps;                           // Physics step counter

    // Theme data
    struct ThemeColors {
        uint16_t background;
        uint16_t ball;
        uint16_t ballGlow;
        uint16_t wall;
        uint16_t wallGlow;
        uint16_t goal;
        uint16_t goalGlow;
        uint16_t hole;
        uint16_t trail;
        uint16_t particles;
        uint16_t text;
        uint16_t ui;
    } themeColors;

    // Level editor state
    bool editorMode;                            // Editor active flag
    Obstacle* selectedObstacle;                // Selected obstacle for editing
    Position editorCursor;                     // Editor cursor position
    ObstacleType currentObstacleType;          // Current obstacle type to place
    bool editingCustomLevel;                   // Editing custom level flag

    // Calibration state
    bool calibrationMode;                      // Calibration active
    float calibrationTimer;                    // Calibration timer
    Vector2D calibrationMin;                   // Minimum calibration values
    Vector2D calibrationMax;                   // Maximum calibration values
    std::vector<Vector2D> calibrationSamples;  // Calibration sample buffer

    // Initialization methods
    void initializeColors();
    void initializePhysicsEngine();
    void initializeInputHandlers();
    void loadDefaultLevels();

    // Physics engine
    void updatePhysics(float deltaTime);
    void updateBallPhysics(float deltaTime);
    void updateObstacles(float deltaTime);
    void applyForces();
    void integrateMotion(float deltaTime);
    void detectCollisions();
    void resolveCollisions();
    void applyMaterialProperties();

    // Collision detection and response
    bool checkBallWallCollision(const Ball& ball, const Obstacle& obstacle);
    bool checkBallGoalCollision(const Ball& ball, const Goal& goal);
    void resolveBallWallCollision(Ball& ball, const Obstacle& obstacle);
    Vector2D calculateCollisionNormal(const Ball& ball, const Obstacle& obstacle);
    float calculateSeparationDistance(const Ball& ball, const Obstacle& obstacle);

    // Accelerometer and tilt control
    void updateAccelerometer();
    void processTiltInput();
    void calibrateTiltControls();
    void applyTiltForces();
    Vector2D filterAccelerometerData(float rawX, float rawY, float rawZ);
    Vector2D calculateTiltVector(float accelX, float accelY, float accelZ);

    // Visual effects
    void updateVisualEffects(float deltaTime);
    void updateParticles(float deltaTime);
    void updateBallTrail();
    void updateScreenShake(float deltaTime);
    void createImpactEffect(const Position& position, float intensity);
    void createGoalEffect(const Position& position);
    void createBallTrailEffect(const Position& position);
    void spawnParticle(const Position& position, const Vector2D& velocity,
                      float lifeTime, uint16_t color);

    // Audio/haptic feedback
    void playCollisionSound(float intensity);
    void playGoalSound();
    void playLevelCompleteSound();
    void playBackgroundMusic();
    void triggerCollisionHaptic(float intensity);
    void triggerGoalHaptic();
    void triggerCalibrationHaptic();

    // Level management
    void loadLevel(int levelIndex);
    void createCustomLevel();
    void saveCustomLevel(const MazeLevel& level);
    std::vector<MazeLevel> loadCustomLevels();
    void generateLevel(int difficulty);
    void validateLevel(MazeLevel& level);
    void resetBall();

    // Level editor
    void startLevelEditor();
    void updateLevelEditor();
    void renderLevelEditor();
    void placeObstacle(const Position& position, ObstacleType type);
    void removeObstacle(const Position& position);
    void saveLevel();
    void testLevel();

    // Rendering
    void renderGame();
    void renderUI();
    void renderBall();
    void renderGoal();
    void renderObstacles();
    void renderParticles();
    void renderBallTrail();
    void renderEffects();
    void renderLevelEditor();
    void renderCalibration();

    // State management
    void startNewGame();
    void startLevel();
    void completeLevel();
    void gameOver();
    void pauseGame();
    void resumeGame();
    void returnToMenu();
    void calibrateControls();

    // Utility methods
    Vector2D screenToWorld(const Position& screenPos);
    Position worldToScreen(const Vector2D& worldPos);
    bool isPositionInBounds(const Position& position);
    float calculateDifficultyScore(float time, int collisions, float distance);
    int calculateBonusPoints(float timeRemaining, int collisions);
    void applyScreenShake(float intensity, float duration);
    uint16_t interpolateColor(uint16_t color1, uint16_t color2, float t);
    float smoothStep(float edge0, float edge1, float x);

    // File I/O
    void saveProgress();
    void loadProgress();
    void saveHighScores();
    void loadHighScores();
    void exportLevel(const MazeLevel& level, const std::string& filename);
    MazeLevel importLevel(const std::string& filename);

    // Performance optimization
    void optimizePhysics();
    void cullParticles();
    void updatePerformanceMetrics(float deltaTime);
    void garbageCollect();

public:
    /**
     * @brief Construct Tilt Maze Game
     */
    TiltMazeGame();

    /**
     * @brief Destructor
     */
    virtual ~TiltMazeGame();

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

    // Tilt Maze specific methods
    void setPhysicsEnabled(bool enabled);
    void setCalibrationMode(bool enabled);
    void setTiltSensitivity(float sensitivity);
    void resetLevel();
    void skipLevel();
    void toggleLevelEditor();

    // Getters
    TiltMazeState getCurrentState() const { return gameState; }
    int getCurrentLevel() const { return currentLevelIndex + 1; }
    float getLevelTime() const { return levelTimer; }
    int getScore() const { return score.totalScore; }
    int getHighScore() const { return score.highScore; }
    const Ball& getBall() const { return ball; }
    const Goal& getGoal() const { return goal; }
    const TiltMazeConfig& getGameConfig() const { return config; }
    bool isCalibrated() const { return accelerometerCalibrated; }

    // Physics getters
    Vector2D getBallVelocity() const { return ball.velocity; }
    Vector2D getBallPosition() const { return Vector2D(ball.position.x, ball.position.y); }
    float getBallSpeed() const { return ball.velocity.magnitude(); }
    int getCollisionCount() const { return score.ballCollisions; }

    // Performance metrics
    float getCurrentFPS() const { return currentFPS; }
    float getPhysicsSteps() const { return physicsSteps; }
    int getParticleCount() const { return particles.size(); }
    std::string getPerformanceInfo() const;

    // Level editor methods
    void addCustomLevel(const MazeLevel& level);
    void removeCustomLevel(int levelIndex);
    std::vector<MazeLevel> getCustomLevels() const;
    bool exportAllLevels(const std::string& directory);
    bool importLevelPackage(const std::string& packageFile);

    // Calibration methods
    void startCalibration();
    void completeCalibration();
    void resetCalibration();
    TiltCalibration getCalibrationData() const { return calibration; }
    void setCalibrationData(const TiltCalibration& calData);

    // Theme management
    void applyVisualTheme(const std::string& themeName);
    std::vector<std::string> getAvailableThemes() const;
    void setBallColor(uint16_t color);
    void setObstacleColor(ObstacleType type, uint16_t color);

    // Input event handlers
    void onTouchDown(const InputEvent& event);
    void onTouchUp(const InputEvent& event);
    void onButtonPressed(const InputEvent& event);
    void onLongPress(const InputEvent& event);
    void onDoubleTap(const InputEvent& event);
};

} // namespace HiveGames

#endif // TILT_MAZE_GAME_H