/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    OPTIMIZED 60 FPS GAME ENGINE                            ║
 * ║          M5Stack AAA Game Engine - Complete Performance Suite              ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Complete integration of all performance optimization systems           ║
 * ║  • Automatic 60 FPS targeting with adaptive quality scaling                 ║
 * ║  • Zero-allocation gameplay with object pooling                           ║
 * ║  • PSRAM-optimized memory management with intelligent allocation          ║
 * ║  • CPU cache optimization with access pattern analysis                    ║
 * ║  • Battery-aware performance scaling with power profiles                  ║
 * ║  • Real-time performance monitoring and profiling                         ║
 * ║  • Automatic performance regression detection and recovery                ║
 * ║  • Developer-friendly debugging and optimization tools                   ║
 * ║  • Seamless integration with existing M5Stack games                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef OPTIMIZED_GAME_ENGINE_INTEGRATION_H
#define OPTIMIZED_GAME_ENGINE_INTEGRATION_H

#include <Arduino.h>
#include <M5Core2.h>
#include <memory>
#include "PerformanceManager.h"
#include "PSRAMOptimizedMemoryPool.h"
#include "OptimizedRenderingPipeline.h"
#include "CPUCacheOptimizer.h"
#include "BatteryAwarePerformanceScaling.h"
#include "GarbageCollectionPrevention.h"
#include "PerformanceProfiler.h"

/**
 * @brief Engine initialization result
 */
enum EngineResult {
    ENGINE_SUCCESS = 0,
    ENGINE_ERROR_INITIALIZATION,
    ENGINE_ERROR_MEMORY,
    ENGINE_ERROR_RENDERING,
    ENGINE_ERROR_PERFORMANCE,
    ENGINE_ERROR_BATTERY
};

/**
 * @brief Engine configuration
 */
struct OptimizedEngineConfig {
    bool enablePerformanceManager;     // Enable performance management
    bool enablePSRAMOptimization;     // Enable PSRAM optimization
    bool enableCPUOptimization;        // Enable CPU cache optimization
    bool enableBatteryScaling;         // Enable battery-aware scaling
    bool enableGCPrevention;           // Enable garbage collection prevention
    bool enableProfiling;              // Enable performance profiling
    int targetFPS;                     // Target frame rate
    PowerProfile powerProfile;         // Power profile
    RenderQuality renderQuality;       // Render quality
    CacheOptimizationLevel cacheLevel; // Cache optimization level
    ProfilingMode profilingMode;       // Profiling mode

    OptimizedEngineConfig() : enablePerformanceManager(true), enablePSRAMOptimization(true),
                            enableCPUOptimization(true), enableBatteryScaling(true),
                            enableGCPrevention(true), enableProfiling(false), targetFPS(60),
                            powerProfile(PROFILE_BALANCED), renderQuality(QUALITY_HIGH),
                            cacheLevel(CACHE_OPT_AGGRESSIVE), profilingMode(MODE_BASIC) {}
};

/**
 * @brief Engine performance summary
 */
struct EnginePerformanceSummary {
    float currentFPS;                 // Current frame rate
    float targetFPS;                   // Target frame rate
    float averageFPS;                  // Average frame rate
    float frameTime;                   // Frame time (ms)
    size_t memoryUsage;                // Memory usage (bytes)
    float psramUsage;                  // PSRAM usage percentage
    float cpuUsage;                    // CPU usage percentage
    float batteryLevel;                // Battery level percentage
    float batteryDrainRate;           // Battery drain rate (%/hour)
    float cacheHitRate;                // Cache hit rate percentage
    int droppedFrames;                 // Dropped frames count
    float performanceScore;            // Overall performance score (0-100)
    bool meetingTargets;               // Meeting performance targets

    EnginePerformanceSummary() : currentFPS(0), targetFPS(60), averageFPS(0), frameTime(0),
                                 memoryUsage(0), psramUsage(0), cpuUsage(0), batteryLevel(100),
                                 batteryDrainRate(0), cacheHitRate(0), droppedFrames(0),
                                 performanceScore(0), meetingTargets(true) {}
};

/**
 * @brief Optimized Game Engine with complete performance suite
 */
class OptimizedGameEngine {
public:
    /**
     * @brief Construct optimized game engine
     * @param tft TFT display reference
     */
    OptimizedGameEngine(TFT_eSPI& tft);

    /**
     * @brief Destructor - cleanup all systems
     */
    ~OptimizedGameEngine();

    /**
     * @brief Initialize optimized engine
     * @param config Engine configuration
     * @return Engine initialization result
     */
    EngineResult initialize(const OptimizedEngineConfig& config = OptimizedEngineConfig());

    /**
     * @brief Begin frame rendering and updates
     */
    void beginFrame();

    /**
     * @brief End frame rendering and updates
     */
    void endFrame();

    /**
     * @brief Update engine systems
     * @param deltaTime Delta time in seconds
     */
    void update(float deltaTime);

    /**
     * @brief Render frame
     */
    void render();

    /**
     * @brief Handle input processing
     */
    void handleInput();

    /**
     * @brief Get current performance summary
     * @return Performance summary
     */
    const EnginePerformanceSummary& getPerformanceSummary() const;

    /**
     * @brief Check if engine is meeting performance targets
     * @return True if targets are being met
     */
    bool isMeetingTargets() const;

    /**
     * @brief Optimize engine for current conditions
     */
    void optimize();

    /**
     * @brief Apply emergency performance measures
     */
    void applyEmergencyOptimizations();

    /**
     * @brief Set power profile
     * @param profile Power profile to use
     */
    void setPowerProfile(PowerProfile profile);

    /**
     * @brief Set render quality
     * @param quality Render quality level
     */
    void setRenderQuality(RenderQuality quality);

    /**
     * @brief Enable/disable adaptive quality
     * @param enabled Enable adaptive quality
     */
    void setAdaptiveQuality(bool enabled);

    /**
     * @brief Get rendering pipeline
     * @return Rendering pipeline pointer
     */
    OptimizedRenderingPipeline* getRenderingPipeline();

    /**
     * @brief Get performance manager
     * @return Performance manager pointer
     */
    PerformanceManager* getPerformanceManager();

    /**
     * @brief Get memory manager
     * @return PSRAM memory manager pointer
     */
    PSRAMMemoryManager* getMemoryManager();

    /**
     * @brief Get battery performance scaling
     * @return Battery performance scaling pointer
     */
    BatteryAwarePerformanceScaling* getBatteryScaling();

    /**
     * @brief Get GC prevention system
     * @return GC prevention pointer
     */
    GarbageCollectionPrevention* getGCPrevention();

    /**
     * @brief Get performance profiler
     * @return Performance profiler pointer
     */
    PerformanceProfiler* getPerformanceProfiler();

    /**
     * @brief Enable/disable performance overlay
     * @param enabled Enable overlay
     * @param detailed Show detailed information
     */
    void setPerformanceOverlay(bool enabled, bool detailed = false);

    /**
     * @brief Generate comprehensive performance report
     * @return Formatted report string
     */
    String generateComprehensiveReport() const;

    /**
     * @brief Get optimization recommendations
     * @return Vector of recommendations
     */
    std::vector<String> getOptimizationRecommendations() const;

    /**
     * @brief Check for performance regressions
     * @return True if regressions detected
     */
    bool detectRegressions() const;

    /**
     * @brief Run performance benchmarks
     * @param detailed Run detailed benchmarks
     * @return Benchmark results
     */
    String runBenchmarks(bool detailed = false);

    /**
     * @brief Save performance configuration
     * @param filename Configuration filename
     * @return True if successful
     */
    bool saveConfiguration(const char* filename = "/engine_config.json");

    /**
     * @brief Load performance configuration
     * @param filename Configuration filename
     * @return True if successful
     */
    bool loadConfiguration(const char* filename = "/engine_config.json");

    /**
     * @brief Reset engine to default settings
     */
    void resetToDefaults();

    /**
     * @brief Shutdown engine and cleanup
     */
    void shutdown();

private:
    TFT_eSPI& tft;                              // TFT display reference
    OptimizedEngineConfig config;              // Engine configuration
    EnginePerformanceSummary performanceSummary; // Performance summary
    bool initialized;                          // Initialization flag
    bool frameStarted;                          // Frame started flag
    bool performanceOverlayEnabled;             // Performance overlay enabled
    bool performanceOverlayDetailed;           // Detailed overlay

    // Performance optimization systems
    std::unique_ptr<PerformanceManager> performanceManager;
    std::unique_ptr<PSRAMMemoryManager> psramMemoryManager;
    std::unique_ptr<OptimizedRenderingPipeline> renderingPipeline;
    std::unique_ptr<CPUCacheOptimizer> cpuCacheOptimizer;
    std::unique_ptr<BatteryAwarePerformanceScaling> batteryScaling;
    std::unique_ptr<GarbageCollectionPrevention> gcPrevention;
    std::unique_ptr<PerformanceProfiler> performanceProfiler;

    // Timing and frame management
    unsigned long frameStartTime;             // Frame start time
    float lastDeltaTime;                      // Last delta time
    uint32_t frameCounter;                    // Frame counter
    unsigned long lastOptimizationTime;       // Last optimization time

    // Performance monitoring
    float baselineFPS;                         // Baseline FPS for regression detection
    std::vector<float> fpsHistory;            // FPS history for analysis
    static const int FPS_HISTORY_SIZE = 300;   // 5 seconds at 60 FPS

    /**
     * @brief Initialize all performance systems
     * @return True if successful
     */
    bool initializePerformanceSystems();

    /**
     * @brief Update performance summary
     */
    void updatePerformanceSummary();

    /**
     * @brief Check and apply automatic optimizations
     */
    void checkAutomaticOptimizations();

    /**
     * @brief Update FPS history
     */
    void updateFPSHistory();

    /**
     * @brief Calculate overall performance score
     * @return Performance score (0-100)
     */
    float calculatePerformanceScore();

    /**
     * @brief Render performance overlay
     */
    void renderPerformanceOverlay();

    /**
     * @brief Apply performance configuration
     * @param newConfig New configuration to apply
     */
    void applyConfiguration(const OptimizedEngineConfig& newConfig);

    /**
     * @brief Validate configuration
     * @param config Configuration to validate
     * @return True if configuration is valid
     */
    bool validateConfiguration(const OptimizedEngineConfig& config) const;

    /**
     * @brief Get configuration as JSON
     * @return JSON configuration string
     */
    String getConfigurationJSON() const;

    /**
     * @brief Set configuration from JSON
     * @param jsonConfig JSON configuration string
     * @return True if successful
     */
    bool setConfigurationFromJSON(const String& jsonConfig);

    /**
     * @brief Log performance event
     * @param event Event description
     * @param severity Event severity (0-1)
     */
    void logPerformanceEvent(const String& event, float severity = 0.5f);

    /**
     * @brief Get memory breakdown by system
     * @return Memory breakdown map
     */
    std::vector<std::pair<String, size_t>> getMemoryBreakdown() const;

    /**
     * @brief Check system health
     * @return Health score (0-100)
     */
    float checkSystemHealth();
};

/**
 * @brief Global optimized engine instance
 */
extern OptimizedGameEngine* g_optimizedEngine;

/**
 * @brief Engine initialization macros
 */
#define OPTIMIZED_ENGINE_INIT(tft) \
    if (!g_optimizedEngine || g_optimizedEngine->initialize() != ENGINE_SUCCESS) { \
        return false; \
    }

#define OPTIMIZED_ENGINE_UPDATE(deltaTime) \
    if (g_optimizedEngine) { \
        g_optimizedEngine->update(deltaTime); \
    }

#define OPTIMIZED_ENGINE_RENDER() \
    if (g_optimizedEngine) { \
        g_optimizedEngine->render(); \
    }

#define OPTIMIZED_ENGINE_BEGIN_FRAME() \
    if (g_optimizedEngine) { \
        g_optimizedEngine->beginFrame(); \
    }

#define OPTIMIZED_ENGINE_END_FRAME() \
    if (g_optimizedEngine) { \
        g_optimizedEngine->endFrame(); \
    }

#define OPTIMIZED_ENGINE_HANDLE_INPUT() \
    if (g_optimizedEngine) { \
        g_optimizedEngine->handleInput(); \
    }

#define OPTIMIZED_ENGINE_GET_PERFORMANCE_SUMMARY() \
    (g_optimizedEngine ? g_optimizedEngine->getPerformanceSummary() : EnginePerformanceSummary())

#define OPTIMIZED_ENGINE_IS_MEETING_TARGETS() \
    (g_optimizedEngine ? g_optimizedEngine->isMeetingTargets() : false)

/**
 * @brief System performance macros for game developers
 */
#define SYSTEM_BEGIN_FRAME() \
    BEGIN_FRAME(); \
    PROFILE_BEGIN_FRAME(); \
    OPTIMIZED_ENGINE_BEGIN_FRAME()

#define SYSTEM_END_FRAME() \
    OPTIMIZED_ENGINE_END_FRAME(); \
    PROFILE_END_FRAME(); \
    END_FRAME()

#define SYSTEM_UPDATE(deltaTime) \
    PROFILE_FUNCTION_ZONE(ZONE_UPDATES); \
    OPTIMIZED_ENGINE_UPDATE(deltaTime)

#define SYSTEM_RENDER() \
    PROFILE_FUNCTION_ZONE(ZONE_RENDERING); \
    OPTIMIZED_ENGINE_RENDER()

#define SYSTEM_HANDLE_INPUT() \
    PROFILE_FUNCTION_ZONE(ZONE_INPUT); \
    OPTIMIZED_ENGINE_HANDLE_INPUT()

#define SYSTEM_ALLOCATE_POOL(poolId, type) \
    GC_ALLOCATE(poolId, type)

#define SYSTEM_DEALLOCATE_POOL(poolId, obj) \
    GC_DEALLOCATE(poolId, obj)

#define SYSTEM_ALLOCATE_TEMP(size) \
    GC_ALLOCATE_TEMP(size)

#define SYSTEM_RESET_TEMP() \
    GC_RESET_TEMP()

#define SYSTEM_DRAW_SPRITE(sprite, x, y) \
    DRAW_SPRITE(sprite, x, y)

#define SYSTEM_CLEAR_SCREEN(color) \
    CLEAR_SCREEN(color)

#define SYSTEM_GET_BATTERY_LEVEL() \
    GET_BATTERY_LEVEL()

#define SYSTEM_IS_BATTERY_LOW() \
    IS_BATTERY_LOW()

#define SYSTEM_SHOULD_POWER_SAVE() \
    SHOULD_POWER_SAVE()

/**
 * @brief Performance optimization macros
 */
#define PERFORMANCE_ZONE_BEGIN(zone) \
    PROFILE_ZONE_BEGIN(zone)

#define PERFORMANCE_ZONE_END(zone) \
    PROFILE_ZONE_END(zone)

#define PERFORMANCE_RECORD_MEMORY() \
    PROFILE_RECORD_METRIC(METRIC_MEMORY_USAGE, g_optimizedEngine ? g_optimizedEngine->getPerformanceSummary().memoryUsage : 0)

#define PERFORMANCE_RECORD_FPS() \
    PROFILE_RECORD_METRIC(METRIC_FRAME_RATE, g_optimizedEngine ? g_optimizedEngine->getPerformanceSummary().currentFPS : 0)

#endif // OPTIMIZED_GAME_ENGINE_INTEGRATION_H