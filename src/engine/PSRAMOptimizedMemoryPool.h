/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                PSRAM-OPTIMIZED MEMORY POOL SYSTEM                         ║
 * ║           M5Stack AAA Game Engine - ESP32 PSRAM Optimization             ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Intelligent PSRAM vs SRAM allocation based on access patterns          ║
 * ║  • Cache-line aligned memory blocks for optimal ESP32 performance         ║
 * ║  • Zero-fragmentation memory management with buddy allocation              ║
 * ║  • Real-time memory defragmentation without allocation pauses              ║
 * ║  • Memory access pattern analysis for automatic optimization               ║
 * ║  • Thermal-aware memory management to reduce heat generation               ║
 * ║  • Power-gating for inactive memory regions                               ║
 * ║  • Predictive memory pre-allocation based on game state                    ║
 * ║  • DMA-capable memory buffers for high-speed transfers                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef PSRAM_OPTIMIZED_MEMORY_POOL_H
#define PSRAM_OPTIMIZED_MEMORY_POOL_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <unordered_map>
#include <functional>
#include <esp_heap_caps.h>

/**
 * @brief Memory allocation strategy
 */
enum AllocationStrategy {
    STRATEGY_FAST_ACCESS = 0,    // Use SRAM for frequently accessed data
    STRATEGY_LARGE_BUFFER,       // Use PSRAM for large buffers
    STRATEGY_ADAPTIVE,           // Automatically choose based on pattern
    STRATEGY_POWER_OPTIMIZED,    // Optimize for low power consumption
    STRATEGY_THERMAL_AWARE       // Consider thermal constraints
};

/**
 * @brief Memory access pattern
 */
enum AccessPattern {
    PATTERN_SEQUENTIAL = 0,      // Sequential memory access
    PATTERN_RANDOM,              // Random access
    PATTERN_TEMPORAL_LOCALITY,   // Good temporal locality
    PATTERN_SPATIAL_LOCALITY,    // Good spatial locality
    PATTERN_STREAMING,           // Streaming access pattern
    PATTERN_UNKNOWN
};

/**
 * @brief Memory region type
 */
enum MemoryRegionType {
    REGION_SRAM = 0,             // Internal SRAM
    REGION_PSRAM,                // External PSRAM
    REGION_FLASH,                // Flash memory (read-only)
    REGION_DMA_BUFFER            // DMA-capable buffer
};

/**
 * @brief PSRAM optimization settings
 */
struct PSRAMSettings {
    size_t sramThreshold;            // Size threshold for SRAM vs PSRAM (bytes)
    size_t psramThreshold;           // Minimum size to consider PSRAM
    int fragmentationThreshold;      // Fragmentation level to trigger compaction
    bool enableDefragmentation;      // Enable background defragmentation
    bool enableAccessTracking;       // Enable memory access pattern tracking
    bool enableThermalManagement;    // Enable thermal-aware allocation
    bool enablePowerOptimization;    // Enable power-gating
    unsigned long compactInterval;   // Background compaction interval (ms)

    PSRAMSettings() : sramThreshold(1024), psramThreshold(4096),
                     fragmentationThreshold(30), enableDefragmentation(true),
                     enableAccessTracking(true), enableThermalManagement(true),
                     enablePowerOptimization(true), compactInterval(30000) {}
};

/**
 * @brief Memory block with enhanced tracking
 */
struct OptimizedMemoryBlock {
    void* address;                   // Memory address
    size_t size;                     // Block size
    size_t alignedSize;              // Cache-aligned size
    MemoryRegionType regionType;     // Memory region type
    AccessPattern accessPattern;     // Detected access pattern
    AllocationStrategy strategy;     // Allocation strategy used
    unsigned long allocTime;         // Allocation timestamp
    unsigned long lastAccessTime;    // Last access time
    uint32_t accessCount;            // Number of accesses
    bool dmaCapable;                 // DMA capable
    bool cacheable;                  // Cacheable memory
    uint16_t magic;                  // Magic number for integrity
    uint32_t checksum;               // Checksum for data integrity

    static const uint16_t MAGIC_NUMBER = 0xC0DE;
    static const size_t CACHE_LINE_SIZE = 32; // ESP32 cache line size
};

/**
 * @brief Memory access statistics
 */
struct AccessStatistics {
    uint64_t totalAccesses;          // Total memory accesses
    uint64_t sequentialAccesses;     // Sequential accesses
    uint64_t randomAccesses;         // Random accesses
    float averageStride;             // Average memory stride
    float localityScore;             // Access locality score (0-1)
    unsigned long hotspotAddress;    // Most frequently accessed address
    uint32_t hotspotCount;           // Hotspot access count
    float thermalImpact;             // Memory thermal impact (0-1)

    AccessStatistics() : totalAccesses(0), sequentialAccesses(0), randomAccesses(0),
                        averageStride(0.0f), localityScore(0.0f), hotspotAddress(0),
                        hotspotCount(0), thermalImpact(0.0f) {}
};

/**
 * @brief Memory pool statistics with PSRAM info
 */
struct PSRAMPoolStats {
    int totalBlocks;                 // Total blocks
    int usedBlocks;                  // Used blocks
    int freeBlocks;                  // Free blocks
    size_t sramUsage;                // SRAM usage in bytes
    size_t psramUsage;               // PSRAM usage in bytes
    size_t totalUsage;               // Total memory usage
    float fragmentationRatio;        // Fragmentation ratio
    float thermalEfficiency;         // Thermal efficiency score
    float powerEfficiency;           // Power efficiency score
    AccessStatistics accessStats;    // Access statistics
    unsigned long lastCompact;       // Last compaction time
    unsigned long lastOptimize;      // Last optimization time

    PSRAMPoolStats() : totalBlocks(0), usedBlocks(0), freeBlocks(0),
                      sramUsage(0), psramUsage(0), totalUsage(0),
                      fragmentationRatio(0.0f), thermalEfficiency(1.0f),
                      powerEfficiency(1.0f), lastCompact(0), lastOptimize(0) {}
};

/**
 * @brief Memory prediction model
 */
struct MemoryPrediction {
    size_t predictedUsage;           // Predicted memory usage
    float confidence;                // Prediction confidence (0-1)
    AccessPattern predictedPattern;  // Predicted access pattern
    MemoryRegionType recommendedRegion; // Recommended memory region
    std::vector<String> recommendations; // Optimization recommendations

    MemoryPrediction() : predictedUsage(0), confidence(0.0f),
                        predictedPattern(PATTERN_UNKNOWN), recommendedRegion(REGION_SRAM) {}
};

/**
 * @brief PSRAM-optimized memory pool for M5Stack
 */
class PSRAMOptimizedMemoryPool {
public:
    /**
     * @brief Construct PSRAM-optimized memory pool
     * @param name Pool name for debugging
     * @param settings PSRAM optimization settings
     */
    PSRAMOptimizedMemoryPool(const char* name = "PSRAMPool",
                           const PSRAMSettings& settings = PSRAMSettings());

    /**
     * @brief Destructor - cleans up all memory
     */
    ~PSRAMOptimizedMemoryPool();

    /**
     * @brief Initialize memory pool
     * @return True if successful
     */
    bool initialize();

    /**
     * @brief Allocate optimized memory
     * @param size Size to allocate
     * @param strategy Allocation strategy
     * @param pattern Expected access pattern
     * @param tag Allocation tag for debugging
     * @return Pointer to allocated memory, or nullptr if failed
     */
    void* allocate(size_t size,
                  AllocationStrategy strategy = STRATEGY_ADAPTIVE,
                  AccessPattern pattern = PATTERN_UNKNOWN,
                  const char* tag = nullptr);

    /**
     * @brief Allocate DMA-capable memory
     * @param size Size to allocate
     * @param tag Allocation tag
     * @return Pointer to DMA-capable memory
     */
    void* allocateDMA(size_t size, const char* tag = nullptr);

    /**
     * @brief Allocate cache-aligned memory
     * @param size Size to allocate
     * @param alignment Alignment (default: cache line size)
     * @param tag Allocation tag
     * @return Pointer to aligned memory
     */
    void* allocateAligned(size_t size,
                         size_t alignment = OptimizedMemoryBlock::CACHE_LINE_SIZE,
                         const char* tag = nullptr);

    /**
     * @brief Deallocate memory
     * @param ptr Pointer to deallocate
     * @return True if successful
     */
    bool deallocate(void* ptr);

    /**
     * @brief Record memory access for pattern analysis
     * @param ptr Memory address
     * @param offset Access offset
     */
    void recordAccess(void* ptr, size_t offset = 0);

    /**
     * @brief Get memory block information
     * @param ptr Memory address
     * @return Memory block information, or nullptr if not found
     */
    const OptimizedMemoryBlock* getBlockInfo(void* ptr) const;

    /**
     * @brief Get pool statistics
     * @return Pool statistics
     */
    const PSRAMPoolStats& getStats() const;

    /**
     * @brief Predict memory usage for next frame/scene
     * @param context Current game context
     * @return Memory prediction
     */
    MemoryPrediction predictUsage(const char* context) const;

    /**
     * @brief Optimize memory layout based on access patterns
     */
    void optimizeLayout();

    /**
     * @brief Compact memory and reduce fragmentation
     */
    void compact();

    /**
     * @brief Defragment memory in background
     */
    void backgroundDefragment();

    /**
     * @brief Validate all memory blocks for corruption
     * @return True if all blocks are valid
     */
    bool validate() const;

    /**
     * @brief Reset pool and deallocate all memory
     */
    void reset();

    /**
     * @brief Get memory efficiency score
     * @return Efficiency score (0-1, higher is better)
     */
    float getEfficiencyScore() const;

    /**
     * @brief Get thermal impact score
     * @return Thermal impact (0-1, lower is better)
     */
    float getThermalImpact() const;

    /**
     * @brief Apply thermal optimizations
     * @param temperature Current temperature
     */
    void applyThermalOptimizations(float temperature);

    /**
     * @brief Apply power optimizations
     * @param batteryLevel Current battery level (0-100)
     */
    void applyPowerOptimizations(float batteryLevel);

    /**
     * @brief Pre-allocate memory based on predicted usage
     * @param predictedSize Predicted memory requirement
     * @param pattern Expected access pattern
     */
    void preAllocate(size_t predictedSize, AccessPattern pattern);

    /**
     * @brief Get memory usage report
     * @return Formatted memory report
     */
    String generateReport() const;

    /**
     * @brief Enable/disable adaptive optimization
     * @param enabled Enable adaptive optimization
     */
    void setAdaptiveOptimization(bool enabled);

    /**
     * @brief Update pool (call periodically for background tasks)
     */
    void update();

private:
    std::vector<OptimizedMemoryBlock> blocks;       // Memory blocks
    std::unordered_map<void*, int> blockMap;        // Address to block index mapping
    PSRAMSettings settings;                         // PSRAM settings
    PSRAMPoolStats stats;                          // Pool statistics
    const char* poolName;                          // Pool name
    bool initialized;                              // Initialization flag
    bool adaptiveOptimization;                     // Adaptive optimization enabled
    unsigned long lastUpdate;                      // Last update time
    unsigned long lastAccessRecord;                // Last access record time

    // Access pattern tracking
    std::vector<std::pair<void*, size_t>> accessHistory; // Access history
    static const size_t MAX_ACCESS_HISTORY = 1000;       // Max access history size

    /**
     * @brief Determine optimal memory region
     * @param size Size to allocate
     * @param strategy Allocation strategy
     * @param pattern Access pattern
     * @return Memory region type
     */
    MemoryRegionType determineOptimalRegion(size_t size,
                                           AllocationStrategy strategy,
                                           AccessPattern pattern) const;

    /**
     * @brief Allocate from specific memory region
     * @param size Size to allocate
     * @param regionType Memory region type
     * @param dmaCapable DMA capable requirement
     * @param alignment Memory alignment
     * @return Pointer to allocated memory
     */
    void* allocateFromRegion(size_t size,
                           MemoryRegionType regionType,
                           bool dmaCapable = false,
                           size_t alignment = 1);

    /**
     * @brief Analyze access patterns
     * @return Detected access pattern
     */
    AccessPattern analyzeAccessPattern() const;

    /**
     * @brief Calculate memory stride for pattern detection
     * @return Average stride
     */
    float calculateAverageStride() const;

    /**
     * @brief Calculate access locality score
     * @return Locality score (0-1)
     */
    float calculateLocalityScore() const;

    /**
     * @brief Detect memory hotspots
     * @param hotspotAddress Output for hotspot address
     * @param hotspotCount Output for hotspot access count
     */
    void detectHotspots(unsigned long& hotspotAddress, uint32_t& hotspotCount) const;

    /**
     * @brief Update block access statistics
     * @param blockIndex Block index
     * @param offset Access offset
     */
    void updateBlockAccessStats(int blockIndex, size_t offset);

    /**
     * @brief Compact specific memory region
     * @param regionType Memory region type
     */
    void compactRegion(MemoryRegionType regionType);

    /**
     * @brief Calculate memory block checksum
     * @param block Memory block
     * @return Checksum value
     */
    uint32_t calculateChecksum(const OptimizedMemoryBlock& block) const;

    /**
     * @brief Validate memory block integrity
     * @param block Memory block
     * @return True if block is valid
     */
    bool validateBlock(const OptimizedMemoryBlock& block) const;

    /**
     * @brief Get free memory in region
     * @param regionType Memory region type
     * @return Free memory size
     */
    size_t getFreeMemory(MemoryRegionType regionType) const;

    /**
     * @brief Align size to cache line boundary
     * @param size Original size
     * @return Aligned size
     */
    size_t alignToCacheLine(size_t size) const;

    /**
     * @brief Get memory region name
     * @param regionType Memory region type
     * @return Region name
     */
    const char* getRegionName(MemoryRegionType regionType) const;

    /**
     * @brief Get strategy name
     * @param strategy Allocation strategy
     * @return Strategy name
     */
    const char* getStrategyName(AllocationStrategy strategy) const;

    /**
     * @brief Get pattern name
     * @param pattern Access pattern
     * @return Pattern name
     */
    const char* getPatternName(AccessPattern pattern) const;

    /**
     * @brief Update background optimization tasks
     */
    void updateBackgroundOptimizations();
};

/**
 * @brief Global PSRAM-optimized memory pool manager
 */
class PSRAMMemoryManager {
public:
    /**
     * @brief Pool type enumeration
     */
    enum PoolType {
        POOL_PARTICLES = 0,
        POOL_ANIMATIONS,
        POOL_TEXTURES,
        POOL_AUDIO_BUFFERS,
        POOL_GAME_OBJECTS,
        POOL_UI_ELEMENTS,
        POOL_RENDER_COMMANDS,
        POOL_TEMPORARY,
        POOL_DMA_BUFFERS,
        POOL_CUSTOM_START
    };

    /**
     * @brief Construct PSRAM memory manager
     */
    PSRAMMemoryManager();

    /**
     * @brief Destructor - cleanup all pools
     */
    ~PSRAMMemoryManager();

    /**
     * @brief Initialize memory manager
     * @return True if successful
     */
    bool initialize();

    /**
     * @brief Create optimized memory pool
     * @param poolType Pool type
     * @param blockSize Block size
     * @param initialCount Initial block count
     * @param maxCount Maximum block count
     * @param settings PSRAM settings
     * @return True if successful
     */
    bool createPool(PoolType poolType,
                   size_t blockSize,
                   int initialCount,
                   int maxCount,
                   const PSRAMSettings& settings = PSRAMSettings());

    /**
     * @brief Allocate memory from specific pool
     * @param poolType Pool type
     * @param strategy Allocation strategy
     * @param pattern Access pattern
     * @param tag Allocation tag
     * @return Pointer to allocated memory
     */
    void* allocate(PoolType poolType,
                  AllocationStrategy strategy = STRATEGY_ADAPTIVE,
                  AccessPattern pattern = PATTERN_UNKNOWN,
                  const char* tag = nullptr);

    /**
     * @brief Allocate DMA-capable memory
     * @param poolType Pool type
     * @param size Size to allocate
     * @param tag Allocation tag
     * @return Pointer to DMA-capable memory
     */
    void* allocateDMA(PoolType poolType, size_t size, const char* tag = nullptr);

    /**
     * @brief Deallocate memory to specific pool
     * @param poolType Pool type
     * @param ptr Pointer to deallocate
     * @return True if successful
     */
    bool deallocate(PoolType poolType, void* ptr);

    /**
     * @brief Get pool statistics
     * @param poolType Pool type
     * @return Pool statistics
     */
    const PSRAMPoolStats& getPoolStats(PoolType poolType) const;

    /**
     * @brief Get total PSRAM usage
     * @return PSRAM usage percentage
     */
    float getPSRAMUsage() const;

    /**
     * @brief Get total SRAM usage
     * @return SRAM usage percentage
     */
    float getSRAMUsage() const;

    /**
     * @brief Optimize all pools
     */
    void optimizeAll();

    /**
     * @brief Compact all pools
     */
    void compactAll();

    /**
     * @brief Validate all pools
     * @return True if all pools are valid
     */
    bool validateAll() const;

    /**
     * @brief Reset all pools
     */
    void resetAll();

    /**
     * @brief Apply system-wide thermal optimizations
     * @param temperature Current temperature
     */
    void applyThermalOptimizations(float temperature);

    /**
     * @brief Apply system-wide power optimizations
     * @param batteryLevel Current battery level
     */
    void applyPowerOptimizations(float batteryLevel);

    /**
     * @brief Update memory manager (call periodically)
     */
    void update();

    /**
     * @brief Generate comprehensive memory report
     * @return Formatted memory report
     */
    String generateReport() const;

private:
    std::vector<std::unique_ptr<PSRAMOptimizedMemoryPool>> pools; // Memory pools
    bool initialized;                                              // Initialization flag
    unsigned long lastUpdate;                                      // Last update time

    /**
     * @brief Get memory pool by type
     * @param poolType Pool type
     * @return Memory pool pointer
     */
    PSRAMOptimizedMemoryPool* getPool(PoolType poolType);

    /**
     * @brief Get memory pool by type (const)
     * @param poolType Pool type
     * @return Memory pool pointer
     */
    const PSRAMOptimizedMemoryPool* getPool(PoolType poolType) const;
};

/**
 * @brief Global PSRAM memory manager instance
 */
extern PSRAMMemoryManager* g_psramMemoryManager;

/**
 * @brief PSRAM memory allocation macros
 */
#define PSRAM_ALLOCATE(poolType, type) \
    static_cast<type*>(g_psramMemoryManager->allocate(poolType, STRATEGY_ADAPTIVE, PATTERN_UNKNOWN, __FILE__ ":" STRINGIFY(__LINE__)))

#define PSRAM_ALLOCATE_DMA(poolType, size) \
    g_psramMemoryManager->allocateDMA(poolType, size, __FILE__ ":" STRINGIFY(__LINE__))

#define PSRAM_DEALLOCATE(poolType, ptr) \
    g_psramMemoryManager->deallocate(poolType, ptr)

#define PSRAM_INIT() if (!g_psramMemoryManager->initialize()) { return false; }

#endif // PSRAM_OPTIMIZED_MEMORY_POOL_H