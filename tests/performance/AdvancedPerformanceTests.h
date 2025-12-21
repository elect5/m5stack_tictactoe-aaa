/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                ADVANCED PERFORMANCE TESTING SUITE                           ║
 * ║                    AAA Quality Benchmarking System                         ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Comprehensive performance monitoring and validation for M5Stack games     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once

#include <Arduino.h>
#include <chrono>
#include <vector>
#include <map>
#include <functional>
#include "TestFramework.h"

// =============================================================================
// PERFORMANCE BENCHMARK STRUCTURES
// =============================================================================

/**
 * @brief Performance benchmark thresholds for AAA quality
 */
struct PerformanceThresholds {
    // Frame rate requirements
    float minFPS = 35.0f;           // Minimum acceptable FPS
    float targetFPS = 60.0f;         // Target FPS for smooth gameplay
    float maxFPSVariance = 5.0f;     // Maximum FPS fluctuation

    // Memory requirements
    size_t maxHeapUsage = 28000;     // Maximum heap usage in bytes
    size_t maxPSRAMUsage = 400000;   // Maximum PSRAM usage in bytes
    float maxMemoryGrowthRate = 100.0f; // Max memory growth per minute

    // Timing requirements
    float maxInputLatency = 16.67f;  // Maximum input latency (1 frame at 60fps)
    float maxRenderTime = 16.67f;    // Maximum render time per frame
    float maxUpdateTime = 8.33f;     // Maximum update time per frame

    // CPU usage
    float maxCPUUsage = 80.0f;       // Maximum CPU usage percentage
    float maxCPUSpikeDuration = 50.0f; // Maximum duration of CPU spikes

    // Battery impact
    float maxBatteryDrainRate = 2.0f; // Maximum battery drain per hour
    float maxPowerConsumption = 500.0f; // Maximum power consumption in mW

    // Temperature
    float maxTemperature = 65.0f;    // Maximum operating temperature
};

/**
 * @brief Real-time performance metrics
 */
struct RealTimeMetrics {
    // Frame metrics
    float currentFPS = 0.0f;
    float averageFPS = 0.0f;
    float minFPS = 999.0f;
    float maxFPS = 0.0f;
    uint32_t frameCount = 0;

    // Memory metrics
    size_t currentHeapUsage = 0;
    size_t peakHeapUsage = 0;
    size_t currentPSRAMUsage = 0;
    size_t peakPSRAMUsage = 0;
    float memoryGrowthRate = 0.0f;

    // Timing metrics
    float averageFrameTime = 0.0f;
    float worstFrameTime = 0.0f;
    float inputLatency = 0.0f;
    float renderTime = 0.0f;
    float updateTime = 0.0f;

    // CPU metrics
    float currentCPUUsage = 0.0f;
    float averageCPUUsage = 0.0f;
    float cpuSpikeCount = 0.0f;
    float cpuSpikeDuration = 0.0f;

    // Power metrics
    float batteryLevel = 100.0f;
    float batteryDrainRate = 0.0f;
    float powerConsumption = 0.0f;
    float temperature = 0.0f;

    // Timestamps
    unsigned long startTime = 0;
    unsigned long lastUpdateTime = 0;
    unsigned long lastSampleTime = 0;
};

/**
 * @brief Performance benchmark configuration
 */
struct BenchmarkConfig {
    std::string benchmarkName;
    int durationSeconds = 60;           // Benchmark duration
    int warmupSeconds = 5;              // Warmup period
    int sampleRate = 100;               // Samples per second
    bool enableStressTest = false;      // Enable stress testing
    bool enableMemoryProfiling = true;  // Enable memory profiling
    bool enableCPUMonitoring = true;    // Enable CPU monitoring
    bool enableBatteryMonitoring = true; // Enable battery monitoring
    std::vector<std::string> testScenarios; // Test scenarios to run
};

/**
 * @brief Benchmark results
 */
struct BenchmarkResults {
    std::string benchmarkName;
    bool passed = false;
    float score = 0.0f;                // Overall performance score (0-100)

    // FPS analysis
    float fpsAverage = 0.0f;
    float fpsMin = 0.0f;
    float fpsMax = 0.0f;
    float fpsStandardDeviation = 0.0f;
    float frameDropRate = 0.0f;         // Percentage of frames below threshold

    // Memory analysis
    size_t memoryPeak = 0;
    size_t memoryAverage = 0;
    size_t memoryLeaked = 0;
    float memoryFragmentation = 0.0f;

    // Performance analysis
    float cpuAverage = 0.0f;
    float cpuPeak = 0.0f;
    float responseTime = 0.0f;
    float throughput = 0.0f;

    // Power analysis
    float batteryDrain = 0.0f;
    float powerEfficiency = 0.0f;
    float thermalPerformance = 0.0f;

    // Quality gates
    bool fpsGatePassed = false;
    bool memoryGatePassed = false;
    bool cpuGatePassed = false;
    bool powerGatePassed = false;

    // Test duration and samples
    unsigned long duration = 0;
    uint32_t totalSamples = 0;
    std::chrono::milliseconds timestamp;
};

// =============================================================================
// ADVANCED PERFORMANCE TESTING FRAMEWORK
// =============================================================================

class AdvancedPerformanceTester {
private:
    PerformanceThresholds thresholds;
    RealTimeMetrics currentMetrics;
    std::map<std::string, BenchmarkResults> results;
    bool isRunning = false;
    unsigned long benchmarkStartTime = 0;

    // Ring buffers for metrics
    static const int METRIC_BUFFER_SIZE = 1000;
    float fpsBuffer[METRIC_BUFFER_SIZE];
    float memoryBuffer[METRIC_BUFFER_SIZE];
    float cpuBuffer[METRIC_BUFFER_SIZE];
    int bufferIndex = 0;

    // Performance counters
    uint32_t totalFrames = 0;
    uint32_t droppedFrames = 0;
    uint32_t memoryAllocations = 0;
    uint32_t memoryDeallocations = 0;

public:
    AdvancedPerformanceTester();

    // =============================================================================
    // BENCHMARK EXECUTION
    // =============================================================================

    /**
     * @brief Run comprehensive performance benchmark
     * @param config Benchmark configuration
     * @return Benchmark results
     */
    BenchmarkResults runBenchmark(const BenchmarkConfig& config);

    /**
     * @brief Run stress test with increased load
     * @param duration Duration in seconds
     * @return Stress test results
     */
    BenchmarkResults runStressTest(int durationSeconds = 120);

    /**
     * @brief Run memory stress test
     * @param iterations Number of allocation/deallocation cycles
     * @return Memory test results
     */
    BenchmarkResults runMemoryStressTest(int iterations = 1000);

    /**
     * @brief Run battery life simulation
     * @param simulatedHours Hours to simulate
     * @return Battery test results
     */
    BenchmarkResults runBatterySimulation(float simulatedHours = 8.0f);

    // =============================================================================
    // REAL-TIME MONITORING
    // =============================================================================

    /**
     * @brief Start real-time performance monitoring
     */
    void startMonitoring();

    /**
     * @brief Stop real-time performance monitoring
     */
    void stopMonitoring();

    /**
     * @brief Update metrics (called every frame)
     */
    void updateMetrics();

    /**
     * @brief Get current real-time metrics
     * @return Current metrics
     */
    const RealTimeMetrics& getCurrentMetrics() const { return currentMetrics; }

    // =============================================================================
    // PERFORMANCE ANALYSIS
    // =============================================================================

    /**
     * @brief Analyze performance bottlenecks
     * @return List of identified bottlenecks
     */
    std::vector<std::string> analyzeBottlenecks();

    /**
     * @brief Generate performance report
     * @return Formatted performance report
     */
    std::string generatePerformanceReport();

    /**
     * @brief Calculate performance score
     * @param results Benchmark results
     * @return Score (0-100)
     */
    float calculatePerformanceScore(const BenchmarkResults& results);

    // =============================================================================
    // VALIDATION METHODS
    // =============================================================================

    /**
     * @brief Validate frame rate requirements
     * @return True if FPS requirements met
     */
    bool validateFrameRate();

    /**
     * @brief Validate memory usage
     * @return True if memory requirements met
     */
    bool validateMemoryUsage();

    /**
     * @brief Validate CPU usage
     * @return True if CPU requirements met
     */
    bool validateCPUUsage();

    /**
     * @brief Validate battery efficiency
     * @return True if battery requirements met
     */
    bool validateBatteryEfficiency();

    /**
     * @brief Validate thermal performance
     * @return True if thermal requirements met
     */
    void validateThermalPerformance();

    // =============================================================================
    // UTILITY METHODS
    // =============================================================================

    /**
     * @brief Reset all metrics
     */
    void resetMetrics();

    /**
     * @brief Get performance thresholds
     * @return Current thresholds
     */
    const PerformanceThresholds& getThresholds() const { return thresholds; }

    /**
     * @brief Set performance thresholds
     * @param newThresholds New thresholds
     */
    void setThresholds(const PerformanceThresholds& newThresholds) { thresholds = newThresholds; }

    /**
     * @brief Get all benchmark results
     * @return Map of results
     */
    const std::map<std::string, BenchmarkResults>& getAllResults() const { return results; }

private:
    // =============================================================================
    // INTERNAL MONITORING
    // =============================================================================

    void updateFrameMetrics();
    void updateMemoryMetrics();
    void updateCPUMetrics();
    void updatePowerMetrics();
    void updateRingBuffers();

    float calculateStandardDeviation(const float* buffer, int size);
    float calculateAverage(const float* buffer, int size);

    size_t getCurrentHeapUsage();
    size_t getCurrentPSRAMUsage();
    float getCurrentCPUUsage();
    float getCurrentTemperature();
    float getCurrentBatteryLevel();

    void logPerformanceMetrics();
    void checkPerformanceWarnings();
};

// =============================================================================
// PERFORMANCE TESTING MACROS
// =============================================================================

#define BENCHMARK_FPS_TEST(name, targetFPS, duration) \
    BENCHMARK_PERFORMANCE_TEST(name, [this]() { \
        return this->benchmarkFPS(targetFPS, duration); \
    })

#define BENCHMARK_MEMORY_TEST(name, maxMemory, iterations) \
    BENCHMARK_PERFORMANCE_TEST(name, [this]() { \
        return this->benchmarkMemory(maxMemory, iterations); \
    })

#define BENCHMARK_CPU_TEST(name, maxCPU, duration) \
    BENCHMARK_PERFORMANCE_TEST(name, [this]() { \
        return this->benchmarkCPU(maxCPU, duration); \
    })

#define BENCHMARK_BATTERY_TEST(name, maxDrain, duration) \
    BENCHMARK_PERFORMANCE_TEST(name, [this]() { \
        return this->benchmarkBattery(maxDrain, duration); \
    })

// =============================================================================
// TEST REGISTRATION
// =============================================================================

// Performance test cases
PERFORMANCE_TEST(FPS_Benchmark, "Test frame rate stability under load")
PERFORMANCE_TEST(Memory_Usage_Benchmark, "Test memory allocation and deallocation")
PERFORMANCE_TEST(CPU_Usage_Benchmark, "Test CPU utilization during gameplay")
PERFORMANCE_TEST(Battery_Life_Simulation, "Test battery consumption patterns")
PERFORMANCE_TEST(Thermal_Performance_Test, "Test performance under thermal stress")
PERFORMANCE_TEST(Input_Latency_Test, "Test input response times")
PERFORMANCE_TEST(Render_Performance_Test, "Test rendering pipeline performance")
PERFORMANCE_TEST(Audio_Haptic_Performance_Test, "Test audio and haptic performance impact")

// Stress test cases
STRESS_TEST(Memory_Stress_Test, "Stress test memory allocation patterns")
STRESS_TEST(CPU_Stress_Test, "Stress test CPU utilization")
STRESS_TEST(Render_Stress_Test, "Stress test rendering with maximum load")
STRESS_TEST(Battery_Stress_Test, "Stress test battery consumption")

#endif // ADVANCED_PERFORMANCE_TESTS_H