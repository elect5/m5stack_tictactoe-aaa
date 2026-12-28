/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                MEMORY LEAK DETECTION AND PREVENTION SYSTEM                  ║
 * ║                   AAA Quality Memory Management Framework                    ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Comprehensive memory monitoring, leak detection, and prevention for ESP32 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once

#include <Arduino.h>
#include <vector>
#include <map>
#include <chrono>
#include <functional>
#include <algorithm>
#include "TestFramework.h"

// =============================================================================
// MEMORY TRACKING CONFIGURATION
// =============================================================================

/**
 * @brief Memory allocation tracking configuration
 */
struct MemoryTrackingConfig {
    bool enableHeapTracking = true;
    bool enablePSRAMTracking = true;
    bool enableStackTracking = true;
    bool enableAllocationLogging = false;
    bool enableLeakDetection = true;
    bool enableFragmentationAnalysis = true;

    size_t maxTrackedAllocations = 10000;
    size_t allocationHistorySize = 1000;
    float memoryGrowthThreshold = 50.0f; // 50% growth triggers warning
    size_t fragmentationThreshold = 1024; // Minimum fragmentation to track

    // Stack monitoring
    size_t stackGuardSize = 32; // Stack guard bytes
    int maxStackDepth = 50; // Maximum call stack depth to track
};

/**
 * @brief Memory allocation record
 */
struct AllocationRecord {
    void* address;
    size_t size;
    const char* file;
    int line;
    const char* function;
    std::chrono::milliseconds timestamp;
    uint32_t allocationId;
    bool isPSRAM;
    uint8_t stackDepth;
    void* callStack[10];
};

/**
 * @brief Memory leak information
 */
struct MemoryLeak {
    void* address;
    size_t size;
    const char* file;
    int line;
    const char* function;
    std::chrono::milliseconds allocationTime;
    uint32_t allocationId;
    bool isPSRAM;
    uint8_t stackDepth;
    void* callStack[10];
};

/**
 * @brief Memory fragmentation analysis
 */
struct FragmentationAnalysis {
    size_t totalAllocations = 0;
    size_t totalMemory = 0;
    size_t freeMemory = 0;
    size_t fragmentedBlocks = 0;
    size_t largestFreeBlock = 0;
    float fragmentationRatio = 0.0f; // 0-1, higher = more fragmented
    size_t averageBlockSize = 0;
    size_t medianBlockSize = 0;
    std::vector<size_t> blockSizes;
    std::map<size_t, int> blockSizeDistribution;
};

/**
 * @brief Memory performance metrics
 */
struct MemoryMetrics {
    // Heap metrics
    size_t heapTotal = 0;
    size_t heapUsed = 0;
    size_t heapFree = 0;
    size_t heapPeak = 0;
    size_t heapMinFree = SIZE_MAX;

    // PSRAM metrics
    size_t psramTotal = 0;
    size_t psramUsed = 0;
    size_t psramFree = 0;
    size_t psramPeak = 0;
    size_t psramMinFree = SIZE_MAX;

    // Allocation metrics
    uint32_t totalAllocations = 0;
    uint32_t totalDeallocations = 0;
    uint32_t currentAllocations = 0;
    uint32_t peakAllocations = 0;
    size_t totalAllocatedBytes = 0;
    size_t totalDeallocatedBytes = 0;

    // Leak metrics
    uint32_t detectedLeaks = 0;
    size_t totalLeakedBytes = 0;
    uint32_t criticalLeaks = 0; // Leaks > 1KB

    // Performance metrics
    float allocationRate = 0.0f; // allocations per second
    float deallocationRate = 0.0f;
    float memoryGrowthRate = 0.0f; // bytes per second
    float fragmentationLevel = 0.0f;

    // Stack metrics
    size_t stackUsed = 0;
    size_t stackPeak = 0;
    size_t stackAvailable = 0;
    bool stackOverflowDetected = false;

    // Timing
    std::chrono::milliseconds startTime;
    std::chrono::milliseconds lastUpdateTime;
    std::chrono::milliseconds trackingDuration;
};

// =============================================================================
// MEMORY LEAK DETECTION FRAMEWORK
// =============================================================================

class MemoryLeakDetector {
private:
    MemoryTrackingConfig config;
    MemoryMetrics metrics;
    std::vector<AllocationRecord> activeAllocations;
    std::vector<AllocationRecord> allocationHistory;
    std::vector<MemoryLeak> detectedLeaks;
    std::vector<FragmentationAnalysis> fragmentationHistory;

    // Tracking state
    bool isTracking = false;
    uint32_t nextAllocationId = 1;
    size_t baselineHeapUsed = 0;
    size_t baselinePSRAMUsed = 0;

    // Stack monitoring
    uint8_t* stackGuard = nullptr;
    size_t stackSize = 0;

    // Performance tracking
    std::chrono::milliseconds lastFragmentationCheck;
    int fragmentationCheckInterval = 5000; // Check every 5 seconds

public:
    MemoryLeakDetector();

    // =============================================================================
    // INITIALIZATION AND CONFIGURATION
    // =============================================================================

    /**
     * @brief Initialize memory leak detector
     * @param config Tracking configuration
     * @return True if initialization successful
     */
    bool initialize(const MemoryTrackingConfig& config = MemoryTrackingConfig{});

    /**
     * @brief Start memory tracking
     */
    void startTracking();

    /**
     * @brief Stop memory tracking
     */
    void stopTracking();

    /**
     * @brief Reset tracking state
     */
    void resetTracking();

    /**
     * @brief Set memory baseline for comparison
     */
    void setBaseline();

    // =============================================================================
    // MEMORY ALLOCATION TRACKING
    // =============================================================================

    /**
     * @brief Record memory allocation
     * @param address Allocation address
     * @param size Allocation size
     * @param file Source file
     * @param line Source line
     * @param function Source function
     * @param isPSRAM True if allocated from PSRAM
     */
    void recordAllocation(void* address, size_t size, const char* file,
                         int line, const char* function, bool isPSRAM = false);

    /**
     * @brief Record memory deallocation
     * @param address Deallocation address
     */
    void recordDeallocation(void* address);

    /**
     * @brief Check if address is tracked allocation
     * @param address Address to check
     * @return True if tracked
     */
    bool isTrackedAllocation(void* address);

    /**
     * @brief Get allocation record
     * @param address Allocation address
     * @return Allocation record or nullptr
     */
    const AllocationRecord* getAllocationRecord(void* address);

    // =============================================================================
    // LEAK DETECTION
    // =============================================================================

    /**
     * @brief Detect memory leaks
     * @return Number of leaks detected
     */
    int detectMemoryLeaks();

    /**
     * @brief Get detected leaks
     * @return Vector of detected leaks
     */
    const std::vector<MemoryLeak>& getDetectedLeaks() const { return detectedLeaks; }

    /**
     * @brief Clear detected leaks
     */
    void clearDetectedLeaks();

    /**
     * @brief Check for critical leaks
     * @return Number of critical leaks detected
     */
    int detectCriticalLeaks();

    /**
     * @brief Analyze leak patterns
     * @return Leak analysis report
     */
    std::string analyzeLeakPatterns();

    // =============================================================================
    // FRAGMENTATION ANALYSIS
    // =============================================================================

    /**
     * @brief Analyze memory fragmentation
     * @return Current fragmentation analysis
     */
    FragmentationAnalysis analyzeFragmentation();

    /**
     * @brief Check fragmentation level
     * @return True if fragmentation is high
     */
    bool isFragmentationHigh();

    /**
     * @brief Get fragmentation history
     * @return Vector of historical analyses
     */
    const std::vector<FragmentationAnalysis>& getFragmentationHistory() const {
        return fragmentationHistory;
    }

    /**
     * @brief Suggest defragmentation
     * @return True if defragmentation recommended
     */
    bool recommendDefragmentation();

    // =============================================================================
    // STACK MONITORING
    // =============================================================================

    /**
     * @brief Initialize stack monitoring
     * @param stackSize Stack size to monitor
     * @return True if initialization successful
     */
    bool initializeStackMonitoring(size_t stackSize);

    /**
     * @brief Check for stack overflow
     * @return True if stack overflow detected
     */
    bool checkStackOverflow();

    /**
     * @brief Get current stack usage
     * @return Stack usage in bytes
     */
    size_t getCurrentStackUsage();

    /**
     * @brief Get peak stack usage
     * @return Peak stack usage in bytes
     */
    size_t getPeakStackUsage();

    // =============================================================================
    // MEMORY METRICS
    // =============================================================================

    /**
     * @brief Update memory metrics
     */
    void updateMetrics();

    /**
     * @brief Get current memory metrics
     * @return Current metrics
     */
    const MemoryMetrics& getMetrics() const { return metrics; }

    /**
     * @brief Get memory usage by type
     * @param type Memory type (heap/psram)
     * @return Memory usage information
     */
    std::map<std::string, size_t> getMemoryUsageByType(const std::string& type);

    /**
     * @brief Get allocation statistics
     * @return Allocation statistics
     */
    std::map<std::string, float> getAllocationStatistics();

    // =============================================================================
    // VALIDATION AND TESTING
    // =============================================================================

    /**
     * @brief Validate memory integrity
     * @return True if memory is consistent
     */
    bool validateMemoryIntegrity();

    /**
     * @brief Check for memory corruption
     * @return True if corruption detected
     */
    bool checkMemoryCorruption();

    /**
     * @brief Validate PSRAM usage
     * @return True if PSRAM usage is valid
     */
    bool validatePSRAMUsage();

    /**
     * @brief Check heap health
     * @return Heap health score (0-100)
     */
    float getHeapHealthScore();

    // =============================================================================
    // TESTING AND STRESS
    // =============================================================================

    /**
     * @brief Run memory stress test
     * @param duration Duration in seconds
     * @param allocationSize Average allocation size
     * @return Stress test results
     */
    TestResult runMemoryStressTest(int duration, size_t allocationSize = 1024);

    /**
     * @brief Run allocation pattern test
     * @param iterations Number of allocations
     * @param pattern Allocation pattern to test
     * @return Test results
     */
    TestResult runAllocationPatternTest(int iterations, const std::string& pattern);

    /**
     * @brief Test memory exhaustion handling
     * @return Test results
     */
    TestResult testMemoryExhaustionHandling();

    /**
     * @brief Test PSRAM fallback
     * @return Test results
     */
    TestResult testPSRAMFallback();

    // =============================================================================
    // REPORTING AND ANALYSIS
    // =============================================================================

    /**
     * @brief Generate memory report
     * @return Formatted memory report
     */
    std::string generateMemoryReport();

    /**
     * @brief Generate leak report
     * @return Formatted leak report
     */
    std::string generateLeakReport();

    /**
     * @brief Generate fragmentation report
     * @return Formatted fragmentation report
     */
    std::string generateFragmentationReport();

    /**
     * @brief Get memory recommendations
     * @return List of recommendations
     */
    std::vector<std::string> getMemoryRecommendations();

    /**
     * @brief Check if memory usage is within acceptable limits
     * @return True if memory usage is acceptable
     */
    bool isMemoryUsageAcceptable();

    // =============================================================================
    // UTILITY METHODS
    // =============================================================================

    /**
     * @brief Get memory tracking configuration
     * @return Current configuration
     */
    const MemoryTrackingConfig& getConfig() const { return config; }

    /**
     * @brief Enable/disable detailed logging
     * @param enabled Enable logging
     */
    void setDetailedLogging(bool enabled) { config.enableAllocationLogging = enabled; }

    /**
     * @brief Force garbage collection
     */
    void forceGarbageCollection();

    /**
     * @brief Compact memory if possible
     * @return True if compaction was performed
     */
    bool compactMemory();

private:
    // =============================================================================
    // INTERNAL METHODS
    // =============================================================================

    void updateHeapMetrics();
    void updatePSRAMMetrics();
    void updateAllocationMetrics();
    void updateStackMetrics();

    bool initializeHeapTracking();
    bool initializePSRAMTracking();
    void updateFragmentationHistory();

    void logAllocation(const AllocationRecord& record);
    void logDeallocation(void* address);
    void logLeak(const MemoryLeak& leak);

    std::vector<size_t> getFreeBlocks();
    std::vector<size_t> getAllocatedBlocks();

    void captureCallStack(void** callStack, uint8_t& depth);
    std::string formatCallStack(void** callStack, uint8_t depth);

    bool validateAllocationRecord(const AllocationRecord& record);
    bool validateMemoryRange(void* address, size_t size);
};

// =============================================================================
// MEMORY TRACKING MACROS
// =============================================================================

#ifdef MEMORY_TRACKING_ENABLED
    #define TRACKED_MALLOC(size) \
        MemoryLeakDetector::getInstance().recordAllocation(malloc(size), size, __FILE__, __LINE__, __FUNCTION__)

    #define TRACKED_FREE(ptr) \
        do { \
            MemoryLeakDetector::getInstance().recordDeallocation(ptr); \
            free(ptr); \
        } while(0)

    #define TRACKED_NEW new(MemoryLeakDetector::getInstance().recordAllocation(malloc(size), size, __FILE__, __LINE__, __FUNCTION__))

    #define TRACKED_DELETE(ptr) \
        do { \
            MemoryLeakDetector::getInstance().recordDeallocation(ptr); \
            delete ptr; \
        } while(0)
#else
    #define TRACKED_MALLOC(size) malloc(size)
    #define TRACKED_FREE(ptr) free(ptr)
    #define TRACKED_NEW new
    #define TRACKED_DELETE(ptr) delete ptr
#endif

// =============================================================================
// MEMORY TESTING MACROS
// =============================================================================

#define MEMORY_LEAK_TEST(name, description) \
    STRESS_TEST(name, description, []() -> TestResult { \
        MemoryLeakDetector detector; \
        detector.initialize(); \
        detector.startTracking(); \
        detector.setBaseline(); \
        /* Run test logic here */ \
        int leaks = detector.detectMemoryLeaks(); \
        detector.stopTracking(); \
        return TEST_ASSERT_EQUAL(0, leaks, "No memory leaks should be detected"); \
    })

#define FRAGMENTATION_TEST(name, description) \
    PERFORMANCE_TEST(name, description, []() -> TestResult { \
        MemoryLeakDetector detector; \
        detector.initialize(); \
        FragmentationAnalysis analysis = detector.analyzeFragmentation(); \
        return TEST_ASSERT_LESS(0.3f, analysis.fragmentationRatio, "Fragmentation should be below 30%"); \
    })

#define STACK_OVERFLOW_TEST(name, description) \
    STRESS_TEST(name, description, []() -> TestResult { \
        MemoryLeakDetector detector; \
        detector.initializeStackMonitoring(8192); \
        bool overflow = detector.checkStackOverflow(); \
        return TEST_ASSERT_FALSE(overflow, "Stack overflow should not be detected"); \
    })

// =============================================================================
// TEST REGISTRATION
// =============================================================================

// Memory leak detection tests
MEMORY_LEAK_TEST(Basic_Leak_Detection, "Test basic memory leak detection")
MEMORY_LEAK_TEST(Game_Leak_Detection, "Test memory leak detection in game loops")
MEMORY_LEAK_TEST(Engine_Leak_Detection, "Test memory leak detection in engine systems")
MEMORY_LEAK_TEST(Menu_Leak_Detection, "Test memory leak detection in menu navigation")

// Fragmentation tests
FRAGMENTATION_TEST(Memory_Fragmentation_Analysis, "Analyze memory fragmentation patterns")
FRAGMENTATION_TEST(PSRAM_Fragmentation_Test, "Test PSRAM fragmentation handling")
FRAGMENTATION_TEST(Defragmentation_Effectiveness, "Test memory defragmentation effectiveness")

// Stack monitoring tests
STACK_OVERFLOW_TEST(Stack_Overflow_Detection, "Test stack overflow detection")
STACK_OVERFLOW_TEST(Stack_Usage_Monitoring, "Test stack usage monitoring accuracy")
STRESS_TEST(Call_Stack_Tracking, "Test call stack tracking functionality")

// Memory stress tests
STRESS_TEST(Memory_Exhaustion_Handling, "Test behavior when memory is exhausted")
STRESS_TEST(PSRAM_Fallback_Test, "Test fallback to PSRAM when heap is full")
STRESS_TEST(Rapid_Allocation_Test, "Test rapid memory allocation/deallocation")
STRESS_TEST(Large_Allocation_Test, "Test large memory allocation handling")

// Memory validation tests
STRESS_TEST(Memory_Corruption_Detection, "Test memory corruption detection")
STRESS_TEST(Heap_Health_Monitoring, "Test heap health monitoring")
STRESS_TEST(PSRAM_Health_Validation, "Test PSRAM health validation")

// Performance tests
PERFORMANCE_TEST(Allocation_Overhead_Test, "Test memory allocation overhead")
PERFORMANCE_TEST(Tracking_Performance_Impact, "Test performance impact of memory tracking")
PERFORMANCE_TEST(Garbage_Collection_Test, "Test garbage collection performance")

// Integration tests
INTEGRATION_TEST(Game_Memory_Profile, "Test memory usage patterns during gameplay")
INTEGRATION_TEST(Menu_Memory_Profile, "Test memory usage patterns in menu system")
INTEGRATION_TEST(Transition_Memory_Test, "Test memory usage during game transitions")
INTEGRATION_TEST(Resource_Cleanup_Test, "Test proper resource cleanup")

#endif // MEMORY_LEAK_DETECTION_TESTS_H