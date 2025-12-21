/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              ADVANCED SNAKE GAMEPLAY MECHANICS SYSTEM                     ║
 * ║              Power-ups, Obstacles, Mazes & AI Enemies                     ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • 15+ unique power-ups with special effects                               ║
 * ║  • Dynamic obstacle generation with pathfinding                           ║
 * ║  • Procedural maze generation with difficulty scaling                     ║
 * ║  • AI enemy snakes with different behaviors                               ║
 * ║  • Environmental hazards and power-up interactions                        ║
 * ║  • Multi-snake gameplay modes                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef ADVANCED_SNAKE_MECHANICS_H
#define ADVANCED_SNAKE_MECHANICS_H

#include "SnakeGame.h"
#include <vector>
#include <memory>
#include <random>

namespace HiveGames {

/**
 * @brief Power-up types with unique effects
 */
enum class PowerUpType {
    // Speed & Movement
    SPEED_BOOST,         // Temporary speed increase
    SLOW_MOTION,         // Slow down time
    DASH_ABILITY,        // Quick dash in current direction
    GHOST_MODE,          // Pass through walls briefly
    TELEPORT,            // Teleport to random location

    // Snake Growth & Control
    GROW_INSTANTLY,      // Add 3 segments instantly
    SHRINK_POWERUP,      // Remove 3 segments
    INVINCIBILITY,       // Temporary invincibility
    MAGNET_ATTRACT,      // Attract nearby food
    REVERSE_CONTROLS,    // Reverse snake controls

    // Environmental
    CLEAR_PATH,          // Clear obstacles in radius
    TIME_FREEZE,         // Freeze all movement
    FOOD_RAIN,           // Spawn multiple food items
    SHIELD,              // Protect from one collision
    BOMB_POWERUP,        // Destroy nearby obstacles

    // Special Abilities
    LASER_VISION,        // Shoot lasers to destroy obstacles
    BLACK_HOLE,          // Create gravity well
    MIRROR_MODE,         // Create mirror snake
    QUANTUM_SPLIT,       // Split into two snakes
    PHASE_SHIFT,         // Phase through obstacles
    GRAVITY_WELL         // Pull objects toward snake
};

/**
 * @brief Obstacle types
 */
enum class ObstacleType {
    STATIC_WALL,         // Static wall blocks
    MOVING_SPIKE,        // Moving spike hazards
    ROTATING_BLADE,      // Rotating blade obstacles
    LASER_BEAM,          // Periodic laser beams
    ELECTRIC_FENCE,      // Electric damage walls
    ICE_PATCH,           // Slippery ice areas
    LAVA_POOL,           // Damage-dealing lava
    TELEPORTER,          // Teleportation portals
    SPRING_PAD,          // Bounce pads
    MOVING_PLATFORM,     // Moving platforms
    DISAPPEARING_BLOCK,  // Blocks that appear/disappear
    BOMB_OBSTACLE,       // Explosive obstacles
    BLACK_HOLE_OBSTACLE, // Gravity well obstacles
    TIME_MINE,           // Time-triggered mines
    MAGNETIC_FIELD      // Attracts/repels snake
};

/**
 * @brief AI enemy behavior types
 */
enum class AIBehavior {
    AGGRESSIVE,          // Hunt player snake
    DEFENSIVE,           // Avoid player snake
    PATROLLER,           // Follow set path
    AMBUSH,              // Wait and ambush
    SWARM,               // Work in groups
    GUARDIAN,            // Protect power-ups
    GHOST,               // Phase through walls
    KAMIKAZE,            // Self-destruct on contact
    EVOLVER,             // Adapt to player strategy
    NINJA,               // Quick, elusive movement
    TANK,                // Slow but powerful
    PYROMANIAC,          // Leave fire trails
    FROST,               // Leave ice trails
    SHADOW               // Mimic player movements
};

/**
 * @brief Maze generation algorithms
 */
enum class MazeAlgorithm {
    RECURSIVE_BACKTRACKER, // Classic maze generation
    PRIM_ALGORITHM,        // Minimum spanning tree
    KRUSKAL_ALGORITHM,     // Randomized Kruskal's
    HUNT_AND_KILL,         // Hunt and kill algorithm
    GROWING_TREE,          // Growing tree method
    CELLULAR_AUTOMATA,     // Organic cave-like mazes
    PERLIN_NOISE,          // Noise-based generation
    VORONOI_MAZE,          // Voronoi diagram mazes
    SPIRAL_MAZE,           // Spiral pattern mazes
    CHAOTIC_MAZE          // High-entropy random mazes
};

/**
 * @brief Game mode variations
 */
enum class GameMode {
    CLASSIC,              // Original snake gameplay
    MAZE_RUNNER,          // Navigate through mazes
    BATTLE_ROYALE,        // Last snake standing
    POWER_UP_FRENZY,      // Power-ups spawn frequently
    OBSTACLE_COURSE,      // Navigate obstacle courses
    TIME_ATTACK,          // Beat time challenges
    SURVIVAL,             // Survive as long as possible
    PUZZLE_MODE,          // Solve snake-based puzzles
    ZOMBIE_SURVIVAL,      // Avoid zombie snakes
    BOSS_BATTLE,          // Fight AI boss snakes
    COOPERATIVE,          // Work with other snakes
    COMPETITIVE,          // Race against others
    ENDLESS,              // Infinite gameplay
    CHALLENGE_MODE        // Complete specific challenges
};

/**
 * @brief Power-up data structure
 */
struct PowerUp {
    PowerUpType type;
    Position position;
    float duration;          // Effect duration in seconds
    float intensity;         // Effect strength (0.0-1.0)
    uint16_t color;
    float radius;            // Effect radius
    bool isActive;
    float spawnTime;
    float lifetime;          // How long it stays on field
    int stackCount;          // Can stack multiple times
    std::vector<PowerUpType> synergies; // Compatible power-ups
};

/**
 * @brief Obstacle data structure
 */
struct Obstacle {
    ObstacleType type;
    Position position;
    float damage;            // Damage dealt (0.0-1.0)
    bool isActive;
    float moveSpeed;         // Movement speed
    Position direction;      // Movement direction
    float rotationSpeed;     // For rotating obstacles
    float currentRotation;   // Current rotation angle
    float activationTime;    // When obstacle activates
    float cooldownTime;      // Cooldown between activations
    int hitPoints;           // Obstacle durability
    uint16_t color;
    float radius;            // Effect radius
    std::vector<PowerUpType> interactions; // Power-up interactions
};

/**
 * @brief AI enemy snake structure
 */
struct AIEnemy {
    int id;
    std::deque<Position> body;
    AIBehavior behavior;
    float speed;
    float aggression;        // Aggression level (0.0-1.0)
    float intelligence;      // AI intelligence (0.0-1.0)
    PowerUpType powerUp;     // Current power-up
    float powerUpDuration;   // Remaining power-up time
    Position target;         // Current target position
    std::vector<Position> patrolPath; // Patrol route
    int currentPatrolIndex;
    float health;            // Health points
    bool isActive;
    uint16_t color;
    float detectionRadius;   // Detection range for player
    float reactionTime;      // Response delay
    std::vector<Position> memory; // Remembered positions
};

/**
 * @brief Maze cell structure
 */
struct MazeCell {
    bool walls[4];           // Top, Right, Bottom, Left walls
    bool visited;
    bool hasPowerUp;
    bool hasObstacle;
    PowerUpType powerUpType;
    ObstacleType obstacleType;
    int regionId;            // For maze region identification
};

/**
 * @brief Advanced snake game mechanics system
 */
class AdvancedSnakeMechanics {
private:
    // Core game reference
    SnakeGame* parentGame;

    // Power-up system
    std::vector<PowerUp> activePowerUps;
    std::vector<PowerUpType> collectedPowerUps;
    std::map<PowerUpType, float> activeEffects;
    std::map<PowerUpType, int> powerUpCounts;

    // Obstacle system
    std::vector<Obstacle> obstacles;
    std::vector<ObstacleType> obstacleSpawnPool;
    float obstacleSpawnTimer;
    float obstacleSpawnInterval;

    // AI enemy system
    std::vector<AIEnemy> aiEnemies;
    std::map<AIBehavior, int> behaviorCounts;
    float enemySpawnTimer;
    float enemySpawnInterval;

    // Maze system
    std::vector<std::vector<MazeCell>> mazeGrid;
    int mazeWidth, mazeHeight;
    MazeAlgorithm currentAlgorithm;
    bool mazeGenerated;

    // Game state
    GameMode currentMode;
    float gameTime;
    int scoreMultiplier;
    bool specialEventActive;
    float specialEventTimer;

    // Procedural generation
    std::mt19937 rng;
    float difficultyScaling;
    int currentLevel;

    // Performance tracking
    unsigned long lastUpdateTime;
    int frameCount;
    float averageFrameTime;

public:
    /**
     * @brief Constructor
     */
    AdvancedSnakeMechanics(SnakeGame* game);

    /**
     * @brief Initialize advanced mechanics
     */
    bool initialize();

    /**
     * @brief Update all advanced mechanics
     */
    void update(float deltaTime);

    /**
     * @brief Spawn random power-up
     */
    void spawnPowerUp();

    /**
     * @brief Spawn specific power-up at position
     */
    void spawnPowerUpAt(PowerUpType type, const Position& pos);

    /**
     * @brief Apply power-up effect to player
     */
    void applyPowerUpEffect(PowerUpType type);

    /**
     * @brief Update active power-up effects
     */
    void updatePowerUpEffects(float deltaTime);

    /**
     * @brief Check power-up synergies
     */
    void checkPowerUpSynergies();

    /**
     * @brief Spawn obstacle based on current difficulty
     */
    void spawnObstacle();

    /**
     * @brief Update obstacle behaviors
     */
    void updateObstacles(float deltaTime);

    /**
     * @brief Check collisions with obstacles
     */
    bool checkObstacleCollisions(const Position& pos);

    /**
     * @brief Spawn AI enemy with specified behavior
     */
    void spawnAIEnemy(AIBehavior behavior);

    /**
     * @brief Update AI enemy behaviors
     */
    void updateAIEnemies(float deltaTime);

    /**
     * @brief Calculate AI enemy movement
     */
    Position calculateAIMovement(const AIEnemy& enemy);

    /**
     * @brief Check AI enemy collisions
     */
    bool checkAIEnemyCollisions(const Position& pos);

    /**
     * @brief Generate maze using specified algorithm
     */
    void generateMaze(MazeAlgorithm algorithm);

    /**
     * @brief Update maze elements
     */
    void updateMaze(float deltaTime);

    /**
     * @brief Check maze wall collisions
     */
    bool checkMazeCollisions(const Position& pos);

    /**
     * @brief Handle special game mode mechanics
     */
    void handleGameMode(float deltaTime);

    /**
     * @brief Trigger special event
     */
    void triggerSpecialEvent();

    /**
     * @brief Update difficulty scaling
     */
    void updateDifficulty();

    /**
     * @brief Get current game difficulty
     */
    float getCurrentDifficulty() const;

    /**
     * @brief Set game mode
     */
    void setGameMode(GameMode mode);

    /**
     * @brief Get current game mode
     */
    GameMode getCurrentGameMode() const;

    /**
     * @brief Get active power-ups
     */
    const std::vector<PowerUp>& getActivePowerUps() const;

    /**
     * @brief Get obstacles
     */
    const std::vector<Obstacle>& getObstacles() const;

    /**
     * @brief Get AI enemies
     */
    const std::vector<AIEnemy>& getAIEnemies() const;

    /**
     * @brief Check if position has power-up
     */
    bool hasPowerUpAt(const Position& pos);

    /**
     * @brief Collect power-up at position
     */
    PowerUp collectPowerUpAt(const Position& pos);

    /**
     * @brief Get power-up type name
     */
    static std::string getPowerUpName(PowerUpType type);

    /**
     * @brief Get power-up description
     */
    static std::string getPowerUpDescription(PowerUpType type);

    /**
     * @brief Get obstacle type name
     */
    static std::string getObstacleName(ObstacleType type);

    /**
     * @brief Get AI behavior name
     */
    static std::string getBehaviorName(AIBehavior behavior);

    /**
     * @brief Get game mode name
     */
    static std::string getGameModeName(GameMode mode);

private:
    /**
     * @brief Initialize power-up spawn pool
     */
    void initializePowerUpPool();

    /**
     * @brief Initialize obstacle spawn pool
     */
    void initializeObstaclePool();

    /**
     * @brief Initialize AI behavior pool
     */
    void initializeBehaviorPool();

    /**
     * @brief Generate random position within bounds
     */
    Position getRandomPosition();

    /**
     * @brief Check if position is valid for spawning
     */
    bool isValidSpawnPosition(const Position& pos);

    /**
     * @brief Calculate distance between positions
     */
    float calculateDistance(const Position& pos1, const Position& pos2);

    /**
     * @brief Find path between two positions (A* pathfinding)
     */
    std::vector<Position> findPath(const Position& start, const Position& end);

    /**
     * @line Procedural generation helpers
     */
    void generateRecursiveBacktrackerMaze();
    void generatePrimMaze();
    void generateCellularAutomataMaze();
    void generatePerlinNoiseMaze();

    /**
     * @brief AI behavior implementations
     */
    void updateAggressiveAI(AIEnemy& enemy);
    void updateDefensiveAI(AIEnemy& enemy);
    void updatePatrollerAI(AIEnemy& enemy);
    void updateAmbushAI(AIEnemy& enemy);
    void updateSwarmAI(AIEnemy& enemy);
    void updateGuardianAI(AIEnemy& enemy);
    void updateEvolverAI(AIEnemy& enemy);

    /**
     * @brief Power-up effect implementations
     */
    void applySpeedBoost();
    void applySlowMotion();
    void applyDashAbility();
    void applyGhostMode();
    void applyTeleport();
    void applyInvincibility();
    void applyMagnetAttract();
    void applyTimeFreeze();

    /**
     * @brief Obstacle behavior implementations
     */
    void updateMovingSpike(Obstacle& obstacle);
    void updateRotatingBlade(Obstacle& obstacle);
    void updateLaserBeam(Obstacle& obstacle);
    void updateDisappearingBlock(Obstacle& obstacle);
    void updateMovingPlatform(Obstacle& obstacle);
};

} // namespace HiveGames

#endif // ADVANCED_SNAKE_MECHANICS_H