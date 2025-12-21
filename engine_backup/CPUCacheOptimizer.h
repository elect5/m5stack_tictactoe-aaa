/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    CPU CACHE OPTIMIZATION SYSTEM                           ║
 * ║              M5Stack AAA Game Engine - ESP32 Cache Optimization           ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Cache-line aligned data structures for optimal ESP32 performance       ║
 * ║  • Prefetching strategy for predictable memory access patterns            ║
 * ║  • Data locality optimization for game objects and systems                ║
 * ║  • Instruction cache optimization for hot code paths                      ║
 * ║  • Cache profiling with hit/miss ratio monitoring                       ║
 * ║  • Automatic cache-aware memory allocation                               ║
 * ║  • Multi-core cache coherence management                                 ║
 * ║  • Branch prediction optimization for game logic                        ║
 * ║  • Loop unrolling and vectorization hints                               ║
 * ║  • Cache warming for critical game systems                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef CPU_CACHE_OPTIMIZER_H
#define CPU_CACHE_OPTIMIZER_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <unordered_map>
#include <functional>
#include <esp_cache.h>
#include <soc/cache_memory.h>
#include <esp_timer.h>

/**
 * @brief Cache line size for ESP32
 */
#define ESP32_CACHE_LINE_SIZE 32
#define ESP32_ICACHE_SIZE 32768
#define ESP32_DCACHE_SIZE 32768

/**
 * @brief Cache optimization levels
 */
enum CacheOptimizationLevel {
    CACHE_OPT_NONE = 0,           // No cache optimization
    CACHE_OPT_BASIC,              // Basic alignment
    CACHE_OPT_AGGRESSIVE,         // Aggressive optimization
    CACHE_OPT_REALTIME           // Real-time optimization
};

/**
 * @brief Memory access pattern types
 */
enum AccessPattern {
    ACCESS_SEQUENTIAL = 0,       // Sequential access pattern
    ACCESS_RANDOM,               // Random access pattern
    ACCESS_STRIDED,              // Strided access pattern
    ACCESS_CIRCULAR,             // Circular buffer access
    ACCESS_TREE,                 // Tree-like access pattern
    ACCESS_GRAPH                 // Graph-like access pattern
};

/**
 * @brief Cache profiling metrics
 */
struct CacheMetrics {
    uint64_t instructionHits;    // Instruction cache hits
    uint64_t instructionMisses;  // Instruction cache misses
    uint64_t dataHits;           // Data cache hits
    uint64_t dataMisses;         // Data cache misses
    float hitRate;               // Overall cache hit rate
    float iHitRate;              // Instruction cache hit rate
    float dHitRate;              // Data cache hit rate
    uint64_t totalAccesses;      // Total memory accesses
    float averageAccessTime;     // Average access time in nanoseconds
    unsigned long lastUpdate;    // Last update timestamp

    CacheMetrics() : instructionHits(0), instructionMisses(0), dataHits(0),
                    dataMisses(0), hitRate(0.0f), iHitRate(0.0f), dHitRate(0.0f),
                    totalAccesses(0), averageAccessTime(0.0f), lastUpdate(0) {}
};

/**
 * @brief Cache-aware memory block
 */
struct CacheAwareBlock {
    void* address;               // Memory address
    size_t size;                 // Block size
    size_t alignedSize;          // Cache-aligned size
    AccessPattern pattern;       // Access pattern
    bool prefetchEnabled;        // Prefetch enabled
    bool locked;                 // Cache locked
    uint32_t accessFrequency;    // Access frequency
    uint64_t lastAccessTime;     // Last access time
    std::vector<uint32_t> accessHistory; // Access history for pattern detection
    uint8_t priority;            // Cache priority (0-255)
    bool instructionCode;        // Is instruction code

    CacheAwareBlock() : address(nullptr), size(0), alignedSize(0),
                       pattern(ACCESS_RANDOM), prefetchEnabled(false), locked(false),
                       accessFrequency(0), lastAccessTime(0), priority(0), instructionCode(false) {}
};

/**
 * @brief Cache warming configuration
 */
struct CacheWarmConfig {
    std::vector<void*> addresses;  // Addresses to warm
    std::vector<size_t> sizes;     // Sizes to warm
    bool instructionCache;        // Warm instruction cache
    bool dataCache;               // Warm data cache
    bool aggressivePrefetch;      // Aggressive prefetching

    CacheWarmConfig() : instructionCache(true), dataCache(true), aggressivePrefetch(false) {}
};

/**
 * @brief CPU Cache Optimizer for ESP32
 */
class CPUCacheOptimizer {
public:
    /**
     * @brief Construct CPU cache optimizer
     */
    CPUCacheOptimizer();

    /**
     * @brief Destructor - cleanup resources
     */
    ~CPUCacheOptimizer();

    /**
     * @brief Initialize cache optimizer
     * @param optimizationLevel Optimization level
     * @return True if successful
     */
    bool initialize(CacheOptimizationLevel optimizationLevel = CACHE_OPT_AGGRESSIVE);

    /**
     * @brief Allocate cache-aligned memory
     * @param size Size to allocate
     * @param alignment Alignment (default: cache line size)
     * @param accessPattern Expected access pattern
     * @param instructionCode Is this instruction code
     * @return Pointer to allocated memory
     */
    void* allocateCacheAligned(size_t size,
                              size_t alignment = ESP32_CACHE_LINE_SIZE,
                              AccessPattern accessPattern = ACCESS_RANDOM,
                              bool instructionCode = false);

    /**
     * @brief Deallocate cache-aligned memory
     * @param ptr Pointer to deallocate
     * @return True if successful
     */
    bool deallocateCacheAligned(void* ptr);

    /**
     * @brief Record memory access for pattern analysis
     * @param ptr Memory address
     * @param offset Access offset
     * @param isInstruction Is instruction access
     */
    void recordAccess(void* ptr, size_t offset = 0, bool isInstruction = false);

    /**
     * @brief Prefetch memory into cache
     * @param address Memory address to prefetch
     * @param size Size to prefetch
     * @param instructionPrefetch Prefetch to instruction cache
     */
    void prefetchMemory(void* address, size_t size, bool instructionPrefetch = false);

    /**
     * @brief Lock memory in cache
     * @param address Memory address
     * @param size Size to lock
     * @param instructionCache Lock in instruction cache
     * @return True if successful
     */
    bool lockCache(void* address, size_t size, bool instructionCache = false);

    /**
     * @brief Unlock memory from cache
     * @param address Memory address
     * @param size Size to unlock
     * @param instructionCache Unlock from instruction cache
     * @return True if successful
     */
    bool unlockCache(void* address, size_t size, bool instructionCache = false);

    /**
     * @brief Flush cache lines
     * @param address Memory address
     * @param size Size to flush
     */
    void flushCache(void* address, size_t size);

    /**
     * @brief Invalidate cache lines
     * @param address Memory address
     * @param size Size to invalidate
     */
    void invalidateCache(void* address, size_t size);

    /**
     * @brief Warm cache with critical data
     * @param config Cache warming configuration
     */
    void warmCache(const CacheWarmConfig& config);

    /**
     * @brief Optimize data structure layout
     * @param data Data to optimize
     * @param size Data size
     * @param accessPattern Access pattern
     * @return Optimized data pointer
     */
    void* optimizeDataLayout(void* data, size_t size, AccessPattern accessPattern);

    /**
     * @brief Reorganize data for better cache locality
     * @param objects Array of objects
     * @param count Number of objects
     * @param objectSize Size of each object
     */
    void reorganizeForLocality(void** objects, int count, size_t objectSize);

    /**
     * @brief Get cache metrics
     * @return Cache performance metrics
     */
    const CacheMetrics& getMetrics() const;

    /**
     * @brief Get cache hit rate
     * @return Cache hit rate percentage
     */
    float getCacheHitRate() const;

    /**
     * @brief Get instruction cache hit rate
     * @return Instruction cache hit rate percentage
     */
    float getInstructionHitRate() const;

    /**
     * @brief Get data cache hit rate
     * @return Data cache hit rate percentage
     */
    float getDataHitRate() const;

    /**
     * @brief Detect access pattern for memory address
     * @param ptr Memory address
     * @return Detected access pattern
     */
    AccessPattern detectAccessPattern(void* ptr) const;

    /**
     * @brief Optimize loop for cache performance
     * @param loopStart Loop start address
     * @param loopEnd Loop end address
     * @param iterationCount Estimated iteration count
     */
    void optimizeLoop(void* loopStart, void* loopEnd, int iterationCount);

    /**
     * @brief Provide branch prediction hints
     * @param address Branch address
     * @param likelyTaken Is branch likely to be taken
     */
    void provideBranchHint(void* address, bool likelyTaken);

    /**
     * @brief Enable instruction cache optimization
     * @param enabled Enable instruction cache optimization
     */
    void setInstructionCacheOptimization(bool enabled);

    /**
     * @brief Enable data cache optimization
     * @param enabled Enable data cache optimization
     */
    void setDataCacheOptimization(bool enabled);

    /**
     * @brief Enable automatic prefetching
     * @param enabled Enable automatic prefetching
     */
    void setAutomaticPrefetch(bool enabled);

    /**
     * @brief Optimize for multi-core cache coherence
     * @param coreId Target core ID
     */
    void optimizeForMultiCore(int coreId);

    /**
     * @brief Get cache utilization
     * @return Cache utilization percentage
     */
    float getCacheUtilization() const;

    /**
     * @brief Predict memory access
     * @param ptr Memory address
     * @param accessIndex Current access index
     * @return Predicted next access address
     */
    void* predictNextAccess(void* ptr, uint32_t accessIndex) const;

    /**
     * @brief Generate cache optimization report
     * @return Formatted cache report
     */
    String generateReport() const;

    /**
     * @brief Reset cache metrics
     */
    void resetMetrics();

    /**
     * @brief Update cache optimizer (call periodically)
     */
    void update();

    /**
     * @brief Benchmark cache performance
     * @param testSize Test size in bytes
     * @param iterations Number of iterations
     * @return Performance metrics
     */
    CacheMetrics benchmarkCache(size_t testSize = 1024, int iterations = 1000);

private:
    std::vector<CacheAwareBlock> blocks;     // Cache-aware blocks
    std::unordered_map<void*, int> blockMap; // Address to block mapping
    CacheMetrics metrics;                   // Cache performance metrics
    CacheOptimizationLevel optimizationLevel; // Current optimization level
    bool instructionCacheEnabled;           // Instruction cache optimization enabled
    bool dataCacheEnabled;                  // Data cache optimization enabled
    bool automaticPrefetchEnabled;          // Automatic prefetch enabled
    bool initialized;                       // Initialization flag
    unsigned long lastUpdate;               // Last update time
    unsigned long lastMetricsUpdate;        // Last metrics update

    // Cache statistics
    uint64_t lastICacheHits;                // Last instruction cache hits
    uint64_t lastICacheMisses;              // Last instruction cache misses
    uint64_t lastDCacheHits;                // Last data cache hits
    uint64_t lastDCacheMisses;              // Last data cache misses

    /**
     * @brief Get cache block by address
     * @param ptr Memory address
     * @return Cache block pointer
     */
    CacheAwareBlock* getBlock(void* ptr);

    /**
     * @brief Get cache block by address (const)
     * @param ptr Memory address
     * @return Cache block pointer
     */
    const CacheAwareBlock* getBlock(void* ptr) const;

    /**
     * @brief Align address to cache line boundary
     * @param address Original address
     * @return Aligned address
     */
    void* alignToCacheLine(void* address) const;

    /**
     * @brief Align size to cache line boundary
     * @param size Original size
     * @return Aligned size
     */
    size_t alignToCacheLine(size_t size) const;

    /**
     * @brief Update cache metrics from hardware counters
     */
    void updateCacheMetrics();

    /**
     * @brief Analyze access pattern from history
     * @param accessHistory Access history
     * @return Detected access pattern
     */
    AccessPattern analyzeAccessPattern(const std::vector<uint32_t>& accessHistory) const;

    /**
     * @brief Calculate stride from access history
     * @param accessHistory Access history
     * @return Average stride
     */
    uint32_t calculateStride(const std::vector<uint32_t>& accessHistory) const;

    /**
     * @brief Optimize sequential access
     * @param block Cache block to optimize
     */
    void optimizeSequentialAccess(CacheAwareBlock& block);

    /**
     * @brief Optimize random access
     * @param block Cache block to optimize
     */
    void optimizeRandomAccess(CacheAwareBlock& block);

    /**
     * @brief Optimize strided access
     * @param block Cache block to optimize
     */
    void optimizeStridedAccess(CacheAwareBlock& block);

    /**
     * @brief Prefetch for sequential pattern
     * @param address Base address
     * @param stride Access stride
     * @param count Number of elements
     */
    void prefetchSequential(void* address, uint32_t stride, int count);

    /**
     * @brief Prefetch for strided pattern
     * @param address Base address
     * @param stride Access stride
     * @param count Number of elements
     */
    void prefetchStrided(void* address, uint32_t stride, int count);

    /**
     * @brief Get cache line for address
     * @param address Memory address
     * @return Cache line number
     */
    uint32_t getCacheLineNumber(void* address) const;

    /**
     * @brief Check if address is in instruction cache
     * @param address Memory address
     * @return True if in instruction cache
     */
    bool isInInstructionCache(void* address) const;

    /**
     * @brief Check if address is in data cache
     * @param address Memory address
     * @return True if in data cache
     */
    bool isInDataCache(void* address) const;

    /**
     * @brief Perform cache analysis
     */
    void performCacheAnalysis();

    /**
     * @brief Optimize cache allocation strategy
     */
    void optimizeAllocationStrategy();

    /**
     * @brief Get access pattern name
     * @param pattern Access pattern
     * @return Pattern name
     */
    const char* getAccessPatternName(AccessPattern pattern) const;

    /**
     * @brief Update block access statistics
     * @param block Cache block
     * @param offset Access offset
     */
    void updateBlockAccessStats(CacheAwareBlock& block, size_t offset);

    /**
     * @brief Predict next access based on pattern
     * @param block Cache block
     * @param currentAccess Current access index
     * @return Predicted next address
     */
    void* predictNextAccess(const CacheAwareBlock& block, uint32_t currentAccess) const;
};

/**
 * @brief Cache-optimized array container
 */
template<typename T>
class CacheOptimizedArray {
public:
    /**
     * @brief Construct cache-optimized array
     * @param size Array size
     * @param accessPattern Expected access pattern
     */
    CacheOptimizedArray(size_t size, AccessPattern accessPattern = ACCESS_SEQUENTIAL)
        : arraySize(size), accessPattern(accessPattern), data(nullptr) {
        optimizer = new CPUCacheOptimizer();
        optimizer->initialize(CACHE_OPT_AGGRESSIVE);
        allocate();
    }

    /**
     * @brief Destructor
     */
    ~CacheOptimizedArray() {
        if (data && optimizer) {
            optimizer->deallocateCacheAligned(data);
            delete optimizer;
        }
    }

    /**
     * @brief Access element
     * @param index Element index
     * @return Reference to element
     */
    T& operator[](size_t index) {
        if (data && optimizer) {
            optimizer->recordAccess(&data[index]);
        }
        return data[index];
    }

    /**
     * @brief Access element (const)
     * @param index Element index
     * @return Reference to element
     */
    const T& operator[](size_t index) const {
        if (data && optimizer) {
            optimizer->recordAccess(const_cast<T*>(&data[index]));
        }
        return data[index];
    }

    /**
     * @brief Get raw data pointer
     * @return Raw data pointer
     */
    T* getData() { return data; }

    /**
     * @brief Get array size
     * @return Array size
     */
    size_t getSize() const { return arraySize; }

    /**
     * @brief Prefetch entire array
     */
    void prefetchAll() {
        if (data && optimizer) {
            optimizer->prefetchMemory(data, arraySize * sizeof(T));
        }
    }

    /**
     * @brief Optimize for sequential access
     */
    void optimizeForSequential() {
        accessPattern = ACCESS_SEQUENTIAL;
        if (data && optimizer) {
            optimizer->prefetchMemory(data, arraySize * sizeof(T));
        }
    }

private:
    T* data;                           // Array data
    size_t arraySize;                  // Array size
    AccessPattern accessPattern;       // Access pattern
    CPUCacheOptimizer* optimizer;      // Cache optimizer

    void allocate() {
        size_t totalSize = arraySize * sizeof(T);
        data = static_cast<T*>(optimizer->allocateCacheAligned(
            totalSize, ESP32_CACHE_LINE_SIZE, accessPattern));
    }
};

/**
 * @brief Global CPU cache optimizer instance
 */
extern CPUCacheOptimizer* g_cpuCacheOptimizer;

/**
 * @brief Cache optimization macros
 */
#define CACHE_ALLOCATE(type, count) \
    static_cast<type*>(g_cpuCacheOptimizer->allocateCacheAligned(sizeof(type) * count, ESP32_CACHE_LINE_SIZE, ACCESS_SEQUENTIAL))

#define CACHE_ALLOCATE_PATTERN(type, count, pattern) \
    static_cast<type*>(g_cpuCacheOptimizer->allocateCacheAligned(sizeof(type) * count, ESP32_CACHE_LINE_SIZE, pattern))

#define CACHE_DEALLOCATE(ptr) g_cpuCacheOptimizer->deallocateCacheAligned(ptr)

#define CACHE_PREFETCH(ptr, size) g_cpuCacheOptimizer->prefetchMemory(ptr, size)

#define CACHE_RECORD_ACCESS(ptr) g_cpuCacheOptimizer->recordAccess(ptr)

#define CACHE_INIT() if (!g_cpuCacheOptimizer->initialize()) { return false; }

#endif // CPU_CACHE_OPTIMIZER_H