/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    60 FPS PERFORMANCE MANAGER                               ║
 * ║                 M5Stack AAA Game Engine - Optimized                        ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Real-time 60 FPS monitoring with microsecond precision                 ║
 * ║  • Dynamic performance scaling based on battery level                     ║
 * ║  • CPU cache optimization for ESP32 dual-core architecture               ║
 * ║  • Memory fragmentation prevention with PSRAM optimization                ║
 * ║  • Thermal throttling mitigation and temperature monitoring                ║
 * ║  • Frame pacing and adaptive sync for smooth gameplay                     ║
 * ║  • Resource usage prediction and pre-allocation                           ║
 * ║  • Critical path optimization with bottleneck detection                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef PERFORMANCE_MANAGER_H
#define PERFORMANCE_MANAGER_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <functional>
#include <memory>

/**
 * @brief Performance target levels
 */
enum PerformanceLevel {
    PERF_ULTRA = 0,       // 60 FPS, maximum quality
    PERF_HIGH,            // 55-60 FPS, high quality
    PERF_MEDIUM,          // 45-55 FPS, balanced
    PERF_LOW,             // 30-45 FPS, power saving
    PERF_BATTERY_SAVER,   // 20-30 FPS, maximum battery
    PERF_COUNT
};

/**
 * @brief Resource constraint types
 */
enum ResourceType {
    RESOURCE_CPU = 0,
    RESOURCE_MEMORY,
    RESOURCE_GPU,
    RESOURCE_BATTERY,
    RESOURCE_THERMAL,
    RESOURCE_COUNT
};

/**
 * @brief Frame timing analysis
 */
struct FrameAnalysis {
    unsigned long frameStartTime;      // Frame start timestamp
    unsigned long frameEndTime;        // Frame end timestamp
    unsigned long frameDuration;       // Total frame time in microseconds
    unsigned long updateTime;          // Update phase time
    unsigned long renderTime;          // Render phase time
    unsigned long inputTime;           // Input processing time
    unsigned long waitTime;            // V-sync/wait time
    float cpuUsage;                    // Estimated CPU usage for this frame
    bool dropped;                      // Frame was dropped
    bool stutter;                      // Frame stutter detected

    FrameAnalysis() : frameStartTime(0), frameEndTime(0), frameDuration(0),
                     updateTime(0), renderTime(0), inputTime(0), waitTime(0),
                     cpuUsage(0.0f), dropped(false), stutter(false) {}
};

/**
 * @brief Performance constraint
 */
struct PerformanceConstraint {
    ResourceType type;
    float currentValue;                // Current usage (0-1 or percentage)
    float maxValue;                    // Maximum allowed value
    float warningThreshold;            // Warning threshold
    bool critical;                     // Is this a critical constraint
    const char* name;                  // Constraint name

    PerformanceConstraint() : type(RESOURCE_COUNT), currentValue(0.0f),
                           maxValue(1.0f), warningThreshold(0.8f),
                           critical(false), name("Unknown") {}
};

/**
 * @brief Adaptive performance settings
 */
struct AdaptiveSettings {
    int targetFPS;                     // Target frame rate
    int maxParticles;                  // Maximum particle count
    int maxAnimations;                 // Maximum concurrent animations
    bool enablePostProcessing;         // Enable post-processing effects
    int renderScale;                   // Render scale factor (100 = full, 50 = half)
    bool enableVSync;                  // Enable vertical sync
    int cpuCoreUsage;                  // CPU core usage strategy
    int updateFrequency;               // Update frequency for non-critical systems

    AdaptiveSettings() : targetFPS(60), maxParticles(100), maxAnimations(50),
                        enablePostProcessing(true), renderScale(100), enableVSync(true),
                        cpuCoreUsage(2), updateFrequency(60) {}
};

/**
 * @brief Performance prediction model
 */
struct PerformancePrediction {
    float predictedFPS;                // Predicted frame rate
    float predictedMemory;             // Predicted memory usage
    float predictedBatteryDrain;       // Predicted battery drain
    float confidence;                  // Prediction confidence (0-1)
    std::vector<String> recommendations; // Optimization recommendations

    PerformancePrediction() : predictedFPS(60.0f), predictedMemory(0.0f),
                             predictedBatteryDrain(0.0f), confidence(1.0f) {}
};

/**
 * @brief 60 FPS Performance Manager for M5Stack gaming
 */
class PerformanceManager {
public:
    /**
     * @brief Construct performance manager
     */
    PerformanceManager();

    /**
     * @brief Initialize performance manager
     * @return True if successful
     */
    bool initialize();

    /**
     * @brief Update performance manager (call once per frame)
     */
    void update();

    /**
     * @brief Begin frame timing measurement
     */
    void beginFrame();

    /**
     * @brief End frame timing measurement
     */
    void endFrame();

    /**
     * @brief Begin update phase timing
     */
    void beginUpdatePhase();

    /**
     * @brief End update phase timing
     */
    void endUpdatePhase();

    /**
     * @brief Begin render phase timing
     */
    void beginRenderPhase();

    /**
     * @brief End render phase timing
     */
    void endRenderPhase();

    /**
     * @brief Begin input processing timing
     */
    void beginInputPhase();

    /**
     * @brief End input processing timing
     */
    void endInputPhase();

    /**
     * @brief Get current frame rate
     * @return Current FPS
     */
    float getCurrentFPS() const;

    /**
     * @brief Get average frame rate over time window
     * @param timeWindowMs Time window in milliseconds
     * @return Average FPS
     */
    float getAverageFPS(unsigned long timeWindowMs = 5000) const;

    /**
     * @brief Check if currently maintaining 60 FPS
     * @return True if 60 FPS target is being met
     */
    bool isMaintaining60FPS() const;

    /**
     * @brief Get frame time in milliseconds
     * @return Frame time
     */
    float getFrameTime() const;

    /**
     * @brief Get CPU usage percentage
     * @return CPU usage (0-100)
     */
    float getCPUUsage() const;

    /**
     * @brief Get memory usage in bytes
     * @return Memory usage
     */
    size_t getMemoryUsage() const;

    /**
     * @brief Get battery level (0-100)
     * @return Battery percentage
     */
    float getBatteryLevel() const;

    /**
     * @brief Get device temperature in Celsius
     * @return Temperature
     */
    float getTemperature() const;

    /**
     * @brief Get current performance level
     * @return Performance level
     */
    PerformanceLevel getCurrentPerformanceLevel() const;

    /**
     * @brief Set target performance level
     * @param level Desired performance level
     */
    void setPerformanceLevel(PerformanceLevel level);

    /**
     * @brief Enable adaptive performance scaling
     * @param enabled Enable adaptive scaling
     */
    void setAdaptivePerformance(bool enabled);

    /**
     * @brief Get adaptive performance settings
     * @return Current adaptive settings
     */
    const AdaptiveSettings& getAdaptiveSettings() const;

    /**
     * @brief Apply performance optimizations
     */
    void applyOptimizations();

    /**
     * @brief Add performance constraint
     * @param constraint Performance constraint
     */
    void addConstraint(const PerformanceConstraint& constraint);

    /**
     * @brief Check if constraints are being met
     * @return True if all constraints are satisfied
     */
    bool checkConstraints() const;

    /**
     * @brief Get triggered constraints
     * @return Vector of triggered constraints
     */
    std::vector<PerformanceConstraint> getTriggeredConstraints() const;

    /**
     * @brief Predict performance under different settings
     * @param settings Proposed settings
     * @return Performance prediction
     */
    PerformancePrediction predictPerformance(const AdaptiveSettings& settings) const;

    /**
     * @brief Get performance recommendations
     * @return Vector of recommendations
     */
    std::vector<String> getRecommendations() const;

    /**
     * @brief Optimize for battery life
     * @param aggressive Enable aggressive optimization
     */
    void optimizeForBattery(bool aggressive = false);

    /**
     * @brief Optimize for performance
     */
    void optimizeForPerformance();

    /**
     * @brief Handle thermal throttling
     * @param temperature Current temperature
     */
    void handleThermalThrottling(float temperature);

    /**
     * @brief Enable frame pacing
     * @param enabled Enable frame pacing
     */
    void setFramePacing(bool enabled);

    /**
     * @brief Calculate optimal frame delay
     * @return Delay in milliseconds
     */
    int calculateFrameDelay() const;

    /**
     * @brief Get frame timing analysis
     * @param frameCount Number of recent frames to analyze
     * @return Vector of frame analyses
     */
    std::vector<FrameAnalysis> getFrameAnalysis(int frameCount = 60) const;

    /**
     * @brief Detect performance bottlenecks
     * @return Vector of bottleneck descriptions
     */
    std::vector<String> detectBottlenecks() const;

    /**
     * @brief Render performance debug overlay
     * @param sprite Target sprite
     * @param x X position
     * @param y Y position
     */
    void renderDebugOverlay(TFT_eSprite& sprite, int x = 5, int y = 5);

    /**
     * @brief Generate performance report
     * @return Formatted report string
     */
    String generateReport() const;

    /**
     * @brief Reset performance metrics
     */
    void reset();

    /**
     * @brief Enable/disable detailed profiling
     * @param enabled Enable detailed profiling
     */
    void setDetailedProfiling(bool enabled);

    /**
     * @brief Get PSRAM usage statistics
     * @return PSRAM usage percentage
     */
    float getPSRAMUsage() const;

    /**
     * @brief Optimize memory usage
     */
    void optimizeMemoryUsage();

    /**
     * @brief Pre-allocate resources for upcoming scenes
     * @param predictedLoad Predicted resource load
     */
    void preAllocateResources(float predictedLoad);

private:
    // Frame timing
    std::vector<FrameAnalysis> frameHistory;    // Frame timing history
    FrameAnalysis currentFrame;                 // Current frame analysis
    unsigned long maxFrameHistory;              // Maximum frames to keep
    bool frameStarted;                          // Frame timing started flag

    // Performance metrics
    float currentFPS;                           // Current FPS
    float averageFPS;                           // Average FPS
    float targetFPS;                            // Target FPS
    unsigned long lastFPSUpdateTime;            // Last FPS update time
    int frameCount;                             // Frame counter

    // Performance constraints
    std::vector<PerformanceConstraint> constraints; // Resource constraints
    std::vector<PerformanceConstraint> triggeredConstraints; // Triggered constraints

    // Adaptive settings
    PerformanceLevel currentLevel;              // Current performance level
    AdaptiveSettings adaptiveSettings;          // Current adaptive settings
    bool adaptivePerformanceEnabled;            // Adaptive performance enabled

    // Battery and thermal
    float lastBatteryLevel;                     // Last battery reading
    float currentTemperature;                   // Current temperature
    unsigned long lastBatteryCheck;             // Last battery check time
    unsigned long lastTempCheck;                // Last temperature check time

    // Optimization
    bool framePacingEnabled;                    // Frame pacing enabled
    bool detailedProfilingEnabled;              // Detailed profiling enabled
    unsigned long lastOptimizationTime;         // Last optimization time

    // Prediction model
    std::vector<float> fpsHistory;             // FPS history for prediction
    std::vector<float> memoryHistory;           // Memory usage history
    std::vector<float> batteryHistory;          // Battery drain history

    static const char* PERFORMANCE_LEVEL_NAMES[]; // Performance level names
    static const AdaptiveSettings DEFAULT_SETTINGS[]; // Default settings per level

    /**
     * @brief Update FPS calculations
     */
    void updateFPSCalculations();

    /**
     * @brief Update resource constraints
     */
    void updateConstraints();

    /**
     * @brief Update adaptive performance based on current metrics
     */
    void updateAdaptivePerformance();

    /**
     * @brief Check for performance issues and adjust
     */
    void checkPerformanceIssues();

    /**
     * @brief Get default settings for performance level
     * @param level Performance level
     * @return Default settings
     */
    AdaptiveSettings getDefaultSettings(PerformanceLevel level) const;

    /**
     * @brief Estimate CPU usage
     * @return CPU usage percentage
     */
    float estimateCPUUsage() const;

    /**
     * @brief Read device temperature
     * @return Temperature in Celsius
     */
    float readTemperature() const;

    /**
     * @brief Check battery level and drain rate
     */
    void checkBatteryStatus();

    /**
     * @brief Apply thermal throttling measures
     * @param temperature Current temperature
     */
    void applyThermalThrottling(float temperature);

    /**
     * @brief Optimize CPU core usage
     */
    void optimizeCPUUsage();

    /**
     * @brief Optimize memory allocation patterns
     */
    void optimizeMemoryAllocation();

    /**
     * @brief Get performance level name
     * @param level Performance level
     * @return Level name
     */
    const char* getPerformanceLevelName(PerformanceLevel level) const;

    /**
     * @brief Calculate performance score
     * @return Performance score (0-100)
     */
    float calculatePerformanceScore() const;

    /**
     * @brief Detect frame stutter
     * @param frameDuration Current frame duration
     * @return True if stutter detected
     */
    bool detectStutter(unsigned long frameDuration) const;

    /**
     * @brief Update prediction model
     */
    void updatePredictionModel();
};

/**
 * @brief Global performance manager instance
 */
extern PerformanceManager* g_performanceManager;

/**
 * @brief Performance manager initialization macro
 */
#define INIT_PERFORMANCE_MANAGER() if (!g_performanceManager->initialize()) { return false; }

/**
 * @brief Frame timing macros
 */
#define BEGIN_FRAME() g_performanceManager->beginFrame()
#define END_FRAME() g_performanceManager->endFrame()
#define BEGIN_UPDATE() g_performanceManager->beginUpdatePhase()
#define END_UPDATE() g_performanceManager->endUpdatePhase()
#define BEGIN_RENDER() g_performanceManager->beginRenderPhase()
#define END_RENDER() g_performanceManager->endRenderPhase()
#define BEGIN_INPUT() g_performanceManager->beginInputPhase()
#define END_INPUT() g_performanceManager->endInputPhase()

/**
 * @brief Performance constraint checking macro
 */
#define CHECK_PERFORMANCE() g_performanceManager->checkConstraints()

#endif // PERFORMANCE_MANAGER_H