/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    DEVELOPER PERFORMANCE PROFILER                           ║
 * ║          M5Stack AAA Game Engine - Real-time Analysis Tools               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Real-time performance profiling with zero overhead in release          ║
 * ║  • Function call tree visualization and hot path analysis                  ║
 * ║  • Memory allocation tracking with leak detection                        ║
 * ║  • Frame-by-frame performance breakdown and bottleneck identification      ║
 * ║  • Resource usage monitoring (CPU, memory, GPU, battery)                ║
 * ║  • Performance regression detection and alerting                          ║
 * ║  • Custom performance counters and metrics                               ║
 * ║  • Export performance data for analysis                                   ║
 * ║  • Automated performance testing and benchmarking                        ║
 * ║  • Performance optimization suggestions                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef PERFORMANCE_PROFILER_H
#define PERFORMANCE_PROFILER_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <unordered_map>
#include <string>
#include <functional>
#include <esp_timer.h>

/**
 * @brief Profiling zone types
 */
enum ProfilingZone {
    ZONE_GAME_LOOP = 0,
    ZONE_RENDERING,
    ZONE_UPDATES,
    ZONE_PHYSICS,
    ZONE_AUDIO,
    ZONE_INPUT,
    ZONE_UI,
    ZONE_PARTICLES,
    ZONE_ANIMATIONS,
    ZONE_LOADING,
    ZONE_CUSTOM_START
};

/**
 * @brief Performance metric types
 */
enum MetricType {
    METRIC_TIME = 0,
    METRIC_CALL_COUNT,
    METRIC_MEMORY_USAGE,
    METRIC_CPU_USAGE,
    METRIC_GPU_USAGE,
    METRIC_BATTERY_DRAIN,
    METRIC_FRAME_RATE,
    METRIC_CUSTOM
};

/**
 * @brief Profiling data collection mode
 */
enum ProfilingMode {
    MODE_DISABLED = 0,
    MODE_BASIC,
    MODE_DETAILED,
    MODE_EXHAUSTIVE
};

/**
 * @brief Function call entry
 */
struct FunctionCall {
    const char* functionName;       // Function name
    const char* fileName;          // Source file name
    int lineNumber;                // Line number
    uint64_t startTime;            // Start timestamp (microseconds)
    uint64_t endTime;              // End timestamp (microseconds)
    uint64_t duration;            // Duration (microseconds)
    int callDepth;                // Call depth
    ProfilingZone zone;           // Profiling zone
    uint32_t callId;              // Unique call ID
    std::vector<uint32_t> childCalls; // Child call IDs

    FunctionCall() : functionName(nullptr), fileName(nullptr), lineNumber(0),
                    startTime(0), endTime(0), duration(0), callDepth(0),
                    zone(ZONE_CUSTOM_START), callId(0) {}
};

/**
 * @brief Performance metrics for a function
 */
struct FunctionMetrics {
    const char* functionName;       // Function name
    uint64_t totalTime;            // Total execution time
    uint64_t maxTime;              // Maximum execution time
    uint64_t minTime;              // Minimum execution time
    uint64_t averageTime;          // Average execution time
    uint32_t callCount;            // Number of calls
    float timePercentage;          // Percentage of total time
    uint64_t memoryAllocated;      // Memory allocated during calls
    int memoryPeak;                // Peak memory usage
    ProfilingZone zone;           // Profiling zone
    bool isHotspot;                // Is this a performance hotspot

    FunctionMetrics() : functionName(nullptr), totalTime(0), maxTime(0), minTime(UINT64_MAX),
                       averageTime(0), callCount(0), timePercentage(0.0f), memoryAllocated(0),
                       memoryPeak(0), zone(ZONE_CUSTOM_START), isHotspot(false) {}
};

/**
 * @brief Frame performance data
 */
struct FrameData {
    uint32_t frameNumber;          // Frame number
    uint64_t frameTime;           // Total frame time (microseconds)
    float fps;                    // Frame rate
    uint64_t updateTime;          // Update phase time
    uint64_t renderTime;          // Render phase time
    uint32_t drawCalls;           // Number of draw calls
    uint32_t triangles;           // Number of triangles rendered
    int memoryUsage;              // Memory usage (bytes)
    float cpuUsage;               // CPU usage percentage
    float gpuUsage;               // GPU usage percentage
    float batteryDrain;           // Battery drain rate
    std::vector<uint32_t> functionCalls; // Function calls in frame

    FrameData() : frameNumber(0), frameTime(0), fps(0.0f), updateTime(0), renderTime(0),
                  drawCalls(0), triangles(0), memoryUsage(0), cpuUsage(0.0f), gpuUsage(0.0f),
                  batteryDrain(0.0f) {}
};

/**
 * @brief Performance alert
 */
struct PerformanceAlert {
    const char* message;          // Alert message
    uint64_t timestamp;           // Alert timestamp
    float severity;                // Alert severity (0.0-1.0)
    MetricType metricType;         // Related metric type
    float threshold;              // Threshold exceeded
    float currentValue;           // Current value
    bool acknowledged;            // Alert acknowledged

    PerformanceAlert() : message(nullptr), timestamp(0), severity(0.0f),
                        metricType(METRIC_CUSTOM), threshold(0.0f), currentValue(0.0f),
                        acknowledged(false) {}
};

/**
 * @brief Performance benchmark
 */
struct PerformanceBenchmark {
    const char* name;             // Benchmark name
    std::vector<float> results;    // Benchmark results
    float average;                 // Average result
    float min;                     // Minimum result
    float max;                     // Maximum result
    float deviation;               // Standard deviation
    uint64_t lastRun;              // Last run timestamp
    uint32_t runCount;             // Number of runs

    PerformanceBenchmark() : name(nullptr), average(0.0f), min(0.0f), max(0.0f),
                           deviation(0.0f), lastRun(0), runCount(0) {}
};

/**
 * @brief Developer performance profiler
 */
class PerformanceProfiler {
public:
    /**
     * @brief Construct performance profiler
     */
    PerformanceProfiler();

    /**
     * @brief Destructor - cleanup resources
     */
    ~PerformanceProfiler();

    /**
     * @brief Initialize profiler
     * @param mode Profiling mode
     * @return True if successful
     */
    bool initialize(ProfilingMode mode = MODE_BASIC);

    /**
     * @brief Begin profiling function
     * @param functionName Function name
     * @param fileName Source file name
     * @param lineNumber Line number
     * @param zone Profiling zone
     * @return Function call ID
     */
    uint32_t beginFunction(const char* functionName, const char* fileName = nullptr,
                          int lineNumber = 0, ProfilingZone zone = ZONE_CUSTOM_START);

    /**
     * @brief End profiling function
     * @param callId Function call ID
     */
    void endFunction(uint32_t callId);

    /**
     * @brief Begin frame profiling
     */
    void beginFrame();

    /**
     * @brief End frame profiling
     */
    void endFrame();

    /**
     * @begin profiling zone
     * @param zone Zone to profile
     * @return Zone start time
     */
    uint64_t beginZone(ProfilingZone zone);

    /**
     * @brief End profiling zone
     * @param zone Zone to end
     * @param startTime Zone start time
     * @return Zone duration
     */
    uint64_t endZone(ProfilingZone zone, uint64_t startTime);

    /**
     * @brief Record custom metric
     * @param metricType Metric type
     * @param value Metric value
     * @param name Metric name
     */
    void recordMetric(MetricType metricType, float value, const char* name = nullptr);

    /**
     * @brief Add performance alert
     * @param message Alert message
     * @param severity Alert severity
     * @param metricType Related metric type
     * @param threshold Threshold exceeded
     * @param currentValue Current value
     */
    void addAlert(const char* message, float severity, MetricType metricType,
                 float threshold, float currentValue);

    /**
     * @brief Get function metrics
     * @param functionName Function name
     * @return Function metrics
     */
    const FunctionMetrics* getFunctionMetrics(const char* functionName) const;

    /**
     * @brief Get all function metrics
     * @return Vector of function metrics
     */
    std::vector<FunctionMetrics> getAllFunctionMetrics() const;

    /**
     * @brief Get performance hotspots
     * @param count Number of hotspots to return
     * @return Vector of hotspot functions
     */
    std::vector<FunctionMetrics> getHotspots(int count = 10) const;

    /**
     * @brief Get frame data
     * @param frameCount Number of recent frames to get
     * @return Vector of frame data
     */
    std::vector<FrameData> getFrameData(int frameCount = 60) const;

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
     * @brief Get frame time for last frame
     * @return Frame time in milliseconds
     */
    float getFrameTime() const;

    /**
     * @brief Get memory usage
     * @return Memory usage in bytes
     */
    size_t getMemoryUsage() const;

    /**
     * @brief Get CPU usage
     * @return CPU usage percentage
     */
    float getCPUUsage() const;

    /**
     * @brief Get triggered alerts
     * @return Vector of triggered alerts
     */
    std::vector<PerformanceAlert> getAlerts() const;

    /**
     * @brief Run performance benchmark
     * @param benchmarkName Benchmark name
     * @param benchmarkFunction Benchmark function
     * @param iterations Number of iterations
     * @return Benchmark result
     */
    float runBenchmark(const char* benchmarkName, std::function<float()> benchmarkFunction,
                      int iterations = 100);

    /**
     * @brief Get benchmark results
     * @param benchmarkName Benchmark name
     * @return Benchmark data
     */
    const PerformanceBenchmark* getBenchmark(const char* benchmarkName) const;

    /**
     * @brief Get all benchmarks
     * @return Vector of benchmarks
     */
    std::vector<PerformanceBenchmark> getAllBenchmarks() const;

    /**
     * @brief Detect performance regression
     * @param baselineFPS Baseline FPS
     * @return True if regression detected
     */
    bool detectRegression(float baselineFPS) const;

    /**
     * @brief Generate performance optimization suggestions
     * @return Vector of suggestions
     */
    std::vector<String> getOptimizationSuggestions() const;

    /**
     * @brief Export performance data
     * @param format Export format ("json", "csv", "txt")
     * @return Exported data string
     */
    String exportData(const char* format = "json") const;

    /**
     * @brief Render performance overlay
     * @param sprite Target sprite
     * @param x X position
     * @param y Y position
     * @param detailed Show detailed information
     */
    void renderOverlay(TFT_eSprite& sprite, int x = 5, int y = 5, bool detailed = false);

    /**
     * @brief Generate performance report
     * @return Formatted report string
     */
    String generateReport() const;

    /**
     * @brief Reset profiling data
     */
    void reset();

    /**
     * @brief Set profiling mode
     * @param mode Profiling mode
     */
    void setProfilingMode(ProfilingMode mode);

    /**
     * @brief Enable/disable profiling
     * @param enabled Enable profiling
     */
    void setProfilingEnabled(bool enabled);

    /**
     * @brief Enable/disable frame profiling
     * @param enabled Enable frame profiling
     */
    void setFrameProfilingEnabled(bool enabled);

    /**
     * @brief Set performance threshold for alerts
     * @param metricType Metric type
     * @param threshold Threshold value
     */
    void setPerformanceThreshold(MetricType metricType, float threshold);

    /**
     * @brief Update profiler (call periodically)
     */
    void update();

    /**
     * @brief Get profiling overhead
     * @return Overhead percentage
     */
    float getProfilingOverhead() const;

private:
    std::vector<FunctionCall> functionCalls; // Active function calls
    std::unordered_map<std::string, FunctionMetrics> functionMetrics; // Function metrics
    std::vector<FrameData> frameHistory;   // Frame history
    std::vector<PerformanceAlert> alerts;   // Performance alerts
    std::unordered_map<std::string, PerformanceBenchmark> benchmarks; // Benchmarks

    ProfilingMode profilingMode;         // Current profiling mode
    bool profilingEnabled;               // Profiling enabled
    bool frameProfilingEnabled;          // Frame profiling enabled

    // Current frame state
    uint32_t currentFrameNumber;         // Current frame number
    uint64_t frameStartTime;             // Frame start time
    uint64_t zoneStartTimes[ZONE_CUSTOM_START + 1]; // Zone start times
    FrameData currentFrame;              // Current frame data

    // Statistics
    float currentFPS;                    // Current FPS
    float averageFPS;                    // Average FPS
    uint64_t totalFrameTime;            // Total frame time
    uint32_t frameCount;                 // Frame count
    unsigned long lastUpdateTime;       // Last update time

    // Performance thresholds
    std::unordered_map<MetricType, float> thresholds; // Performance thresholds

    // Call tracking
    uint32_t nextCallId;                 // Next call ID
    int currentCallDepth;               // Current call depth
    std::vector<uint32_t> callStack;    // Current call stack

    // Overhead measurement
    uint64_t profilingOverhead;          // Profiling overhead time
    uint64_t totalProfilingTime;        // Total profiling time

    static const int MAX_FRAME_HISTORY = 300; // 5 seconds at 60 FPS
    static const int MAX_FUNCTION_CALLS = 1000; // Maximum concurrent function calls

    /**
     * @brief Update function metrics
     * @param call Function call data
     */
    void updateFunctionMetrics(const FunctionCall& call);

    /**
     * @brief Calculate hotspots
     */
    void calculateHotspots();

    /**
     * @brief Check performance thresholds
     */
    void checkThresholds();

    /**
     * @brief Update FPS calculations
     */
    void updateFPSCalculations();

    /**
     * @brief Get zone name
     * @param zone Profiling zone
     * @return Zone name
     */
    const char* getZoneName(ProfilingZone zone) const;

    /**
     * @brief Get metric name
     * @param metricType Metric type
     * @return Metric name
     */
    const char* getMetricName(MetricType metricType) const;

    /**
     * @brief Format time duration
     * @param microseconds Duration in microseconds
     * @return Formatted time string
     */
    String formatTime(uint64_t microseconds) const;

    /**
     * @brief Export data as JSON
     * @return JSON string
     */
    String exportAsJSON() const;

    /**
     * @brief Export data as CSV
     * @return CSV string
     */
    String exportAsCSV() const;

    /**
     * @brief Measure current memory usage
     * @return Memory usage in bytes
     */
    size_t measureMemoryUsage() const;

    /**
     * @brief Estimate CPU usage
     * @return CPU usage percentage
     */
    float estimateCPUUsage() const;

    /**
     * @brief Update profiling overhead
     * @param startTime Start time
     * @param endTime End time
     */
    void updateProfilingOverhead(uint64_t startTime, uint64_t endTime);
};

/**
 * @brief RAII profiling helper class
 */
class ScopedProfiler {
public:
    ScopedProfiler(PerformanceProfiler& profiler, const char* functionName,
                  const char* fileName = nullptr, int lineNumber = 0,
                  ProfilingZone zone = ZONE_CUSTOM_START)
        : profiler(profiler), callId(0) {
        if (profiler.profilingEnabled) {
            callId = profiler.beginFunction(functionName, fileName, lineNumber, zone);
        }
    }

    ~ScopedProfiler() {
        if (callId != 0 && profiler.profilingEnabled) {
            profiler.endFunction(callId);
        }
    }

private:
    PerformanceProfiler& profiler;
    uint32_t callId;
};

/**
 * @brief Global performance profiler instance
 */
extern PerformanceProfiler* g_performanceProfiler;

/**
 * @brief Profiling macros
 */
#define PROFILE_FUNCTION() \
    static ScopedProfiler _profiler(*g_performanceProfiler, __FUNCTION__, __FILE__, __LINE__)

#define PROFILE_FUNCTION_ZONE(zone) \
    static ScopedProfiler _profiler(*g_performanceProfiler, __FUNCTION__, __FILE__, __LINE__, zone)

#define PROFILE_FUNCTION_NAME(name) \
    static ScopedProfiler _profiler(*g_performanceProfiler, name, __FILE__, __LINE__)

#define PROFILE_ZONE(zone) \
    uint64_t _zoneStart = g_performanceProfiler->beginZone(zone)

#define END_PROFILE_ZONE(zone) \
    g_performanceProfiler->endZone(zone, _zoneStart)

#define PROFILE_BEGIN_FRAME() g_performanceProfiler->beginFrame()

#define PROFILE_END_FRAME() g_performanceProfiler->endFrame()

#define PROFILE_RECORD_METRIC(type, value) \
    g_performanceProfiler->recordMetric(type, value)

#define PROFILE_ALERT(message, severity, type, threshold, value) \
    g_performanceProfiler->addAlert(message, severity, type, threshold, value)

#define PROFILE_INIT() \
    if (!g_performanceProfiler->initialize()) { return false; }

#endif // PERFORMANCE_PROFILER_H