/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              MULTI-SNAKE PERFORMANCE OPTIMIZATION SYSTEM                   ║
 * ║              Advanced Memory Management & Rendering Optimization            ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Object pooling for snakes, particles, and effects                       ║
 * ║  • Quadtree spatial partitioning for collision detection                  ║
 * ║  • Frame-rate adaptive quality scaling                                     ║
 * ║  • Memory-mapped rendering with dirty region optimization                   ║
 * ║  • Multi-threaded AI pathfinding with job scheduling                       ║
 * ║  • Dynamic LOD system for distant objects                                 ║
 * ║  • Battery-aware performance scaling                                      ║
 * ║  • Real-time performance profiling and optimization                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef MULTI_SNAKE_OPTIMIZER_H
#define MULTI_SNAKE_OPTIMIZER_H

#include "AdvancedSnakeMechanics.h"
#include "EnhancedVisualEffects.h"
#include <vector>
#include <memory>
#include <queue>
#include <thread>
#include <mutex>
#include <atomic>

namespace HiveGames {

/**
 * @brief Performance optimization levels
 */
enum class PerformanceLevel {
    ULTRA_LOW,        // 15 FPS, minimal effects
    LOW,              // 30 FPS, basic effects
    MEDIUM,           // 45 FPS, moderate effects
    HIGH,             // 60 FPS, most effects
    ULTRA_HIGH,       // 75+ FPS, all effects
    ADAPTIVE          // Dynamically adjusts
};

/**
 * @brief Memory pool types
 */
enum class MemoryPoolType {
    SNAKE_SEGMENTS,
    PARTICLES,
    OBSTACLES,
    POWER_UPS,
    AI_ENEMIES,
    VISUAL_EFFECTS,
    PATH_NODES,
    COLLISION_SHAPES,
    LIGHT_SOURCES,
    WEATHER_PARTICLES
};

/**
 * @brief Rendering optimization modes
 */
enum class RenderingMode {
    IMMEDIATE,        // Direct rendering
    DEFERRED,         // Deferred rendering
    TILE_BASED,       // Tile-based rendering
    BATCH_RENDER,     // Batch rendering
    HYBRID            // Adaptive hybrid mode
};

/**
 * @brief AI pathfinding algorithms
 */
enum class PathfindingAlgorithm {
    ASTAR,            // A* pathfinding
    JPS,              // Jump Point Search
    Dijkstra,         // Dijkstra's algorithm
    FLOYD_WARSHALL,   // All-pairs shortest path
    NAVMESH,          // Navigation mesh
    FLOOD_FILL,       // Flood fill for reachable areas
    HIERARCHICAL,     // Hierarchical pathfinding
    DYNAMIC          // Dynamic obstacle avoidance
};

/**
 * @brief Quadtree node for spatial partitioning
 */
struct QuadTreeNode {
    Rectangle bounds;          // Node boundaries
    std::vector<int> snakeSegments; // Snake segment indices
    std::vector<int> obstacles;      // Obstacle indices
    std::vector<int> powerUps;       // Power-up indices
    std::vector<int> aiEnemies;      // AI enemy indices

    std::unique_ptr<QuadTreeNode> children[4]; // Child nodes
    int depth;                // Node depth
    bool isLeaf;              // Leaf node flag
    int objectCount;          // Total objects in node
};

/**
 * @brief Object pool for memory management
 */
template<typename T>
struct ObjectPool {
    std::vector<T> pool;       // Object storage
    std::queue<int> available; // Available indices
    std::vector<bool> used;    // Usage flags
    int nextIndex;             // Next available index
    int poolSize;              // Pool size
    int maxPoolSize;           // Maximum pool size

    ObjectPool(int initialSize, int maxSize = 1000)
        : poolSize(initialSize), maxPoolSize(maxSize), nextIndex(0) {
        pool.resize(initialSize);
        used.resize(initialSize, false);
        for (int i = 0; i < initialSize; ++i) {
            available.push(i);
        }
    }

    int acquire() {
        if (available.empty() && poolSize < maxPoolSize) {
            // Expand pool
            int newIndex = pool.size();
            pool.resize(poolSize + 1);
            used.resize(used.size() + 1, false);
            poolSize++;
            return newIndex;
        }

        if (!available.empty()) {
            int index = available.front();
            available.pop();
            used[index] = true;
            return index;
        }

        return -1; // Pool full
    }

    void release(int index) {
        if (index >= 0 && index < used.size() && used[index]) {
            used[index] = false;
            available.push(index);
        }
    }

    T& get(int index) {
        return pool[index];
    }

    bool isValid(int index) const {
        return index >= 0 && index < used.size() && used[index];
    }
};

/**
 * @brief Dirty region for optimized rendering
 */
struct DirtyRegion {
    Rectangle bounds;        // Dirty rectangle
    bool needsUpdate;        // Update flag
    int priority;            // Render priority
    uint32_t frameNumber;    // Frame when marked dirty
};

/**
 * @brief Performance metrics
 */
struct PerformanceMetrics {
    float frameRate;         // Current FPS
    float averageFrameRate;  // Average FPS
    float frameTime;         // Frame time in ms
    float cpuUsage;          // CPU usage percentage
    int memoryUsage;         // Memory usage in bytes
    int drawCalls;           // Number of draw calls
    int objectCount;         // Active objects
    float batteryLevel;      // Battery percentage
    float temperature;       // Device temperature

    // Component-specific metrics
    int particleCount;       // Active particles
    int snakeCount;          // Active snakes
    int obstacleCount;       // Active obstacles
    int aiEnemyCount;        // Active AI enemies
    int lightCount;          // Active lights
    int effectCount;         // Active effects
};

/**
 * @brief AI job for multi-threaded processing
 */
struct AIJob {
    enum class JobType {
        PATHFINDING,
        BEHAVIOR_UPDATE,
        COLLISION_CHECK,
        TARGET_SELECTION,
        DECISION_MAKING
    };

    JobType type;
    int enemyId;             // AI enemy ID
    int priority;            // Job priority
    std::vector<int> dependencies; // Job dependencies
    std::function<void()> execute;  // Job function
    bool completed;          // Completion flag
};

/**
 * @brief LOD (Level of Detail) settings
 */
struct LODSettings {
    float highDetailDistance;    // Distance for high detail
    float mediumDetailDistance;  // Distance for medium detail
    float lowDetailDistance;     // Distance for low detail

    int maxParticlesHigh;        // Max particles at high detail
    int maxParticlesMedium;      // Max particles at medium detail
    int maxParticlesLow;         // Max particles at low detail

    bool enableAnimations;       // Enable animations
    bool enableParticleEffects;  // Enable particle effects
    bool enableLighting;         // Enable lighting
    bool enableShadows;          // Enable shadows
};

/**
 * @brief Multi-snake performance optimizer
 */
class MultiSnakeOptimizer {
private:
    // Core references
    AdvancedSnakeMechanics* gameMechanics;
    EnhancedVisualEffects* visualEffects;

    // Performance settings
    PerformanceLevel performanceLevel;
    RenderingMode renderingMode;
    bool adaptiveQuality;
    bool batteryOptimization;
    float targetFrameRate;

    // Memory pools
    std::map<MemoryPoolType, std::unique_ptr<void>> objectPools;
    int totalMemoryUsage;
    int maxMemoryUsage;

    // Spatial partitioning
    std::unique_ptr<QuadTreeNode> quadtree;
    Rectangle worldBounds;
    int maxQuadtreeDepth;

    // Rendering optimization
    std::vector<DirtyRegion> dirtyRegions;
    std::vector<uint16_t> renderBuffer;
    std::vector<uint16_t> previousFrame;
    bool useDirtyRegions;
    bool doubleBuffering;

    // Multi-threaded AI
    std::vector<std::thread> workerThreads;
    std::queue<AIJob> jobQueue;
    std::mutex jobQueueMutex;
    std::condition_variable jobCondition;
    std::atomic<bool> workersRunning;
    int threadCount;

    // LOD system
    LODSettings lodSettings;
    float cameraZoom;           // Current zoom level
    Position cameraPosition;    // Camera position

    // Performance monitoring
    PerformanceMetrics currentMetrics;
    PerformanceMetrics targetMetrics;
    std::vector<float> frameRateHistory;
    int maxFrameRateHistory;

    // Battery and thermal management
    float batteryLevel;
    float deviceTemperature;
    bool thermalThrottling;
    bool batterySavingMode;

    // Dynamic quality adjustment
    float qualityAdjustmentTimer;
    float qualityCheckInterval;
    int consecutiveLowFrames;
    int consecutiveHighFrames;

public:
    /**
     * @brief Constructor
     */
    MultiSnakeOptimizer(AdvancedSnakeMechanics* mechanics,
                       EnhancedVisualEffects* effects);

    /**
     * @brief Initialize optimization systems
     */
    bool initialize(int threadCount = 2);

    /**
     * @brief Update optimization systems
     */
    void update(float deltaTime);

    /**
     * @brief Optimize rendering
     */
    void optimizeRendering();

    /**
     * @brief Update spatial partitioning
     */
    void updateSpatialPartitioning();

    /**
     * @brief Get objects in region
     */
    std::vector<int> getObjectsInRegion(const Rectangle& region);

    /**
     * @brief Mark region dirty for re-rendering
     */
    void markRegionDirty(const Rectangle& region, int priority = 0);

    /**
     * @brief Update dirty regions
     */
    void updateDirtyRegions();

    /**
     * @brief Initialize memory pools
     */
    void initializeMemoryPools();

    /**
     * @brief Get object from pool
     */
    template<typename T>
    int acquireFromPool(MemoryPoolType type);

    /**
     * @brief Return object to pool
     */
    template<typename T>
    void returnToPool(MemoryPoolType type, int index);

    /**
     * @brief Initialize worker threads
     */
    void initializeWorkerThreads();

    /**
     * @brief Submit AI job
     */
    void submitAIJob(const AIJob& job);

    /**
     * @brief Process AI jobs
     */
    void processAIJobs();

    /**
     * @brief Worker thread function
     */
    void workerThreadFunction();

    /**
     * @brief Update performance metrics
     */
    void updatePerformanceMetrics(float deltaTime);

    /**
     * @brief Adaptive quality adjustment
     */
    void updateAdaptiveQuality();

    /**
     * @brief Check battery and thermal status
     */
    void updateBatteryAndThermalStatus();

    /**
     * @brief Adjust quality based on performance
     */
    void adjustQuality(float currentFPS);

    /**
     * @brief Calculate LOD level for distance
     */
    int calculateLODLevel(float distance);

    /**
     * @brief Optimize particle count
     */
    int optimizeParticleCount(int desiredCount);

    /**
     * @brief Optimize AI update frequency
     */
    float optimizeAIUpdateFrequency();

    /**
     * @brief Optimize collision detection
     */
    void optimizeCollisionDetection();

    /**
     * @brief Batch render operations
     */
    void batchRenderOperations();

    /**
     * @brief Optimize memory usage
     */
    void optimizeMemoryUsage();

    /**
     * @brief Garbage collect unused objects
     */
    void garbageCollect();

    /**
     * @brief Get performance metrics
     */
    const PerformanceMetrics& getPerformanceMetrics() const;

    /**
     * @brief Set performance level
     */
    void setPerformanceLevel(PerformanceLevel level);

    /**
     * @brief Set rendering mode
     */
    void setRenderingMode(RenderingMode mode);

    /**
     * @brief Enable/disable adaptive quality
     */
    void setAdaptiveQuality(bool enabled);

    /**
     * @brief Enable/disable battery optimization
     */
    void setBatteryOptimization(bool enabled);

    /**
     * @brief Set LOD settings
     */
    void setLODSettings(const LODSettings& settings);

    /**
     * @brief Get memory usage by type
     */
    int getMemoryUsage(MemoryPoolType type) const;

    /**
     * @brief Get optimization report
     */
    std::string getOptimizationReport() const;

private:
    /**
     * @brief Create quadtree node
     */
    std::unique_ptr<QuadTreeNode> createQuadTreeNode(const Rectangle& bounds,
                                                   int depth);

    /**
     * @brief Insert object into quadtree
     */
    void insertIntoQuadtree(QuadTreeNode* node, const Rectangle& bounds, int objectId);

    /**
     * @brief Query quadtree for objects
     */
    void queryQuadtree(QuadTreeNode* node, const Rectangle& bounds,
                      std::vector<int>& results);

    /**
     * @brief Merge dirty regions
     */
    void mergeDirtyRegions();

    /**
     * @brief Calculate frame rate
     */
    float calculateFrameRate() const;

    /**
     * @brief Get battery level
     */
    float getBatteryLevel();

    /**
     * @brief Get device temperature
     */
    float getDeviceTemperature();

    /**
     * @brief Apply thermal throttling
     */
    void applyThermalThrottling();

    /**
     * @brief Apply battery saving mode
     */
    void applyBatterySavingMode();

    /**
     * @brief Optimize for current hardware
     */
    void optimizeForHardware();

    /**
     * @brief Pre-allocate memory pools
     */
    void preallocatePools();

    /**
     * @brief Compact memory pools
     */
    void compactMemoryPools();

    /**
     * @brief Optimize rendering pipeline
     */
    void optimizeRenderingPipeline();

    /**
     * @brief Cache frequently used calculations
     */
    void updateCalculationCache();
};

} // namespace HiveGames

#endif // MULTI_SNAKE_OPTIMIZER_H