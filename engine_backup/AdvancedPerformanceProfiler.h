/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                ADVANCED PERFORMANCE PROFILING SYSTEM                        ║
 * ║                     M5Stack AAA Game Engine                                ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Real-time performance monitoring with microsecond precision            ║
 * ║  • Memory usage tracking and leak detection                               ║
 * ║  • Frame timing analysis and bottleneck identification                    ║
 * ║  • CPU usage estimation and optimization recommendations                   ║
 * ║  • Battery drain monitoring and power optimization                        ║
 * ║  • Cache performance analysis                                            ║
 * ║  • Critical path analysis with timing breakdowns                         ║
 * ║  • Performance regression detection                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef ADVANCED_PERFORMANCE_PROFILER_H
#define ADVANCED_PERFORMANCE_PROFILER_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <functional>

/**
 * @brief Performance metric types
 */
enum MetricType {
    METRIC_FRAME_TIME = 0,
    METRIC_RENDER_TIME,
    METRIC_UPDATE_TIME,
    METRIC_INPUT_TIME,
    METRIC_PARTICLE_TIME,
    METRIC_ANIMATION_TIME,
    METRIC_AUDIO_TIME,
    METRIC_MEMORY_USAGE,
    METRIC_CPU_USAGE,
    METRIC_BATTERY_LEVEL,
    METRIC_BATTERY_DRAIN,
    METRIC_CACHE_HIT_RATE,
    METRIC_COUNT
};

/**
 * @brief Performance zone for critical path analysis
 */
enum PerformanceZone {
    ZONE_GAME_LOOP = 0,
    ZONE_RENDERING,
    ZONE_PARTICLES,
    ZONE_ANIMATIONS,
    ZONE_INPUT,
    ZONE_AUDIO,
    ZONE_MEMORY_ALLOC,
    ZONE_PHYSICS,
    ZONE_UI,
    ZONE_COUNT
};

/**
 * @brief Timing measurement with microsecond precision
 */
struct TimingMeasurement {
    unsigned long startTime;
    unsigned long endTime;
    unsigned long duration;
    PerformanceZone zone;
    const char* name;
    bool active;
};

/**
 * @brief Performance metrics data point
 */
struct MetricData {
    float value;
    unsigned long timestamp;
    MetricType type;

    MetricData() : value(0.0f), timestamp(0), type(METRIC_COUNT) {}
    MetricData(float v, MetricType t) : value(v), timestamp(millis()), type(t) {}
};

/**
 * @brief Performance statistics for a metric
 */
struct MetricStats {
    float current;
    float average;
    float min;
    float max;
    float p95;        // 95th percentile
    float p99;        // 99th percentile
    int sampleCount;
    unsigned long lastUpdate;

    MetricStats() : current(0.0f), average(0.0f), min(999999.0f), max(0.0f),
                   p95(0.0f), p99(0.0f), sampleCount(0), lastUpdate(0) {}
};

/**
 * @brief Memory allocation tracking
 */
struct MemoryAllocation {
    void* ptr;
    size_t size;
    const char* file;
    int line;
    unsigned long timestamp;
    bool active;
};

/**
 * @brief Performance alert configuration
 */
struct PerformanceAlert {
    MetricType metric;
    float threshold;
    bool aboveThreshold;    // true = alert when > threshold, false = alert when < threshold
    const char* message;
    bool triggered;
    unsigned long lastTriggered;
    unsigned long cooldownMs;  // Minimum time between alerts
};

/**
 * @brief Advanced performance profiler for M5Stack gaming
 */
class AdvancedPerformanceProfiler {
public:
    /**
     * @brief Construct performance profiler
     * @param historySize Number of samples to keep in history
     */
    AdvancedPerformanceProfiler(int historySize = 120);  // 2 seconds at 60fps

    /**
     * @brief Initialize profiler
     */
    void begin();

    /**
     * @brief Update profiler (call once per frame)
     */
    void update();

    /**
     * @brief Start timing measurement for performance zone
     * @param zone Performance zone to measure
     * @param name Optional measurement name
     * @return Measurement ID for ending timing
     */
    int startTiming(PerformanceZone zone, const char* name = nullptr);

    /**
     * @brief End timing measurement
     * @param measurementId Measurement ID from startTiming
     */
    void endTiming(int measurementId);

    /**
     * @brief Record metric value
     * @param type Metric type
     * @param value Metric value
     */
    void recordMetric(MetricType type, float value);

    /**
     * @brief Track memory allocation
     * @param ptr Pointer to allocated memory
     * @param size Size in bytes
     * @param file Source file
     * @param line Source line
     */
    void trackAllocation(void* ptr, size_t size, const char* file = nullptr, int line = 0);

    /**
     * @brief Track memory deallocation
     * @param ptr Pointer to deallocated memory
     */
    void trackDeallocation(void* ptr);

    /**
     * @brief Get statistics for metric
     * @param type Metric type
     * @return Metric statistics
     */
    const MetricStats& getMetricStats(MetricType type) const;

    /**
     * @brief Get current frame rate
     * @return Current FPS
     */
    float getCurrentFPS() const;

    /**
     * @brief Get average frame rate
     * @return Average FPS
     */
    float getAverageFPS() const;

    /**
     * @brief Get memory usage in bytes
     * @return Total allocated memory
     */
    size_t getMemoryUsage() const;

    /**
     * @brief Get estimated battery level (0-100)
     * @return Battery percentage
     */
    float getBatteryLevel() const;

    /**
     * @brief Get battery drain rate (percentage per hour)
     * @return Drain rate
     */
    float getBatteryDrainRate() const;

    /**
     * @brief Check if performance target is being met
     * @param targetFPS Target FPS
     * @param targetMemoryMB Target memory in MB
     * @return True if targets are met
     */
    bool isMeetingTargets(float targetFPS, float targetMemoryMB) const;

    /**
     * @brief Get performance recommendations
     * @return Vector of optimization recommendations
     */
    std::vector<String> getRecommendations() const;

    /**
     * @brief Add performance alert
     * @param alert Alert configuration
     */
    void addAlert(const PerformanceAlert& alert);

    /**
     * @brief Get triggered alerts
     * @return Vector of triggered alerts
     */
    std::vector<PerformanceAlert> getTriggeredAlerts() const;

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
     * @brief Reset all metrics
     */
    void reset();

    /**
     * @brief Enable/disable detailed tracking (impacts performance)
     * @param enabled Enable detailed tracking
     */
    void setDetailedTracking(bool enabled);

    /**
     * @brief Get critical path timing breakdown
     * @return Vector of zone timings
     */
    std::vector<std::pair<PerformanceZone, float>> getCriticalPathBreakdown() const;

    /**
     * @brief Detect performance regression
     * @param baselineFPS Expected baseline FPS
     * @return True if performance has regressed
     */
    bool detectRegression(float baselineFPS) const;

    /**
     * @brief Optimize based on current metrics
     * @return Optimization suggestions
     */
    std::vector<String> getOptimizationSuggestions() const;

private:
    std::vector<MetricData> metricHistory[METRIC_COUNT];  // History for each metric
    MetricStats metricStats[METRIC_COUNT];               // Statistics for each metric

    std::vector<TimingMeasurement> activeTimings;         // Currently active timings
    std::vector<std::pair<PerformanceZone, float>> zoneTimings; // Zone timing history

    std::vector<MemoryAllocation> allocations;           // Tracked allocations
    size_t totalAllocatedMemory;                         // Total allocated memory
    size_t peakMemoryUsage;                             // Peak memory usage

    std::vector<PerformanceAlert> alerts;               // Performance alerts

    unsigned long frameStartTime;                       // Frame start time
    unsigned long lastFrameTime;                        // Last frame timestamp
    int historySize;                                    // History size limit
    bool detailedTracking;                              // Detailed tracking enabled

    // Battery tracking
    float lastBatteryLevel;                             // Last battery reading
    unsigned long lastBatteryTime;                      // Last battery check time
    float batteryDrainRate;                            // Current drain rate

    // FPS calculation
    float currentFPS;                                   // Current FPS
    float averageFPS;                                   // Average FPS
    int frameCount;                                     // Frame counter

    static const char* ZONE_NAMES[];                   // Zone names
    static const char* METRIC_NAMES[];                 // Metric names

    /**
     * @brief Update metric statistics
     * @param type Metric type
     * @param value New value
     */
    void updateMetricStats(MetricType type, float value);

    /**
     * @brief Calculate percentiles from metric history
     * @param type Metric type
     */
    void calculatePercentiles(MetricType type);

    /**
     * @brief Update battery measurements
     */
    void updateBatteryMetrics();

    /**
     * @brief Update FPS calculations
     */
    void updateFPSCalculations();

    /**
     * @brief Check performance alerts
     */
    void checkAlerts();

    /**
     * @brief Get zone name
     * @param zone Performance zone
     * @return Zone name
     */
    const char* getZoneName(PerformanceZone zone) const;

    /**
     * @brief Get metric name
     * @param type Metric type
     * @return Metric name
     */
    const char* getMetricName(MetricType type) const;

    /**
     * @brief Format value for display
     * @param value Value to format
     * @param type Metric type
     * @return Formatted string
     */
    String formatValue(float value, MetricType type) const;
};

/**
 * @brief RAII timing helper class
 */
class ScopedTimer {
public:
    ScopedTimer(AdvancedPerformanceProfiler& profiler, PerformanceZone zone, const char* name = nullptr)
        : profiler(profiler), zone(zone) {
        measurementId = profiler.startTiming(zone, name);
    }

    ~ScopedTimer() {
        profiler.endTiming(measurementId);
    }

private:
    AdvancedPerformanceProfiler& profiler;
    PerformanceZone zone;
    int measurementId;
};

// Convenience macros for timing
#define PROFILE_ZONE(profiler, zone) ScopedTimer _timer(profiler, zone, __FUNCTION__)
#define PROFILE_SCOPE(profiler, zone, name) ScopedTimer _timer(profiler, zone, name)

#endif // ADVANCED_PERFORMANCE_PROFILER_H