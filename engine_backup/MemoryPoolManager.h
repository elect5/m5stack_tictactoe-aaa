/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    ADVANCED MEMORY POOL MANAGER                            ║
 * ║                     M5Stack AAA Game Engine                                ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Eliminates memory fragmentation through pre-allocated pools             ║
 * ║  • Zero-allocation gameplay with object reuse                             ║
 * ║  • Cache-friendly memory layout for ESP32 architecture                    ║
 * ║  • Automatic garbage collection and memory defragmentation                 ║
 * ║  • Memory usage tracking and leak detection                              ║
 * ║  • Dynamic pool sizing based on usage patterns                           ║
 * ║  • Thread-safe allocation for multi-core processing                       ║
 * ║  • Memory alignment optimization for vector operations                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef MEMORY_POOL_MANAGER_H
#define MEMORY_POOL_MANAGER_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <functional>

/**
 * @brief Memory pool configuration
 */
struct PoolConfig {
    size_t blockSize;         // Size of each block in bytes
    int initialCount;         // Initial number of blocks
    int maxCount;            // Maximum number of blocks
    bool autoExpand;         // Automatically expand pool when full
    float growthFactor;      // Growth factor for expansion
    const char* name;        // Pool name for debugging

    PoolConfig() : blockSize(64), initialCount(16), maxCount(256),
                   autoExpand(true), growthFactor(1.5f), name("Default") {}
};

/**
 * @brief Memory block header for tracking
 */
struct MemoryBlock {
    void* data;              // Pointer to actual data
    size_t size;             // Block size
    bool inUse;              // Is block currently allocated
    unsigned long allocTime; // Allocation timestamp
    const char* tag;         // Allocation tag for debugging
    uint16_t magic;          // Magic number for corruption detection

    static const uint16_t MAGIC_NUMBER = 0xC0DE;
};

/**
 * @brief Memory allocation statistics
 */
struct PoolStats {
    int totalBlocks;         // Total blocks in pool
    int usedBlocks;          // Currently used blocks
    int freeBlocks;          // Available blocks
    size_t totalMemory;      // Total memory in bytes
    size_t usedMemory;       // Used memory in bytes
    int peakUsage;           // Peak block usage
    int totalAllocations;    // Total allocations performed
    int totalDeallocations;  // Total deallocations performed
    float fragmentationRatio; // Memory fragmentation ratio
    unsigned long lastUpdate; // Last statistics update

    PoolStats() : totalBlocks(0), usedBlocks(0), freeBlocks(0), totalMemory(0),
                  usedMemory(0), peakUsage(0), totalAllocations(0),
                  totalDeallocations(0), fragmentationRatio(0.0f), lastUpdate(0) {}
};

/**
 * @brief Smart pointer wrapper for pool-allocated memory
 */
template<typename T>
class PooledPtr {
public:
    PooledPtr() : ptr(nullptr), pool(nullptr) {}

    PooledPtr(T* p, class MemoryPool* pPool) : ptr(p), pool(pPool) {}

    ~PooledPtr() {
        if (ptr && pool) {
            pool->deallocate(ptr);
        }
    }

    PooledPtr(const PooledPtr&) = delete;
    PooledPtr& operator=(const PooledPtr&) = delete;

    PooledPtr(PooledPtr&& other) noexcept : ptr(other.ptr), pool(other.pool) {
        other.ptr = nullptr;
        other.pool = nullptr;
    }

    PooledPtr& operator=(PooledPtr&& other) noexcept {
        if (this != &other) {
            if (ptr && pool) {
                pool->deallocate(ptr);
            }
            ptr = other.ptr;
            pool = other.pool;
            other.ptr = nullptr;
            other.pool = nullptr;
        }
        return *this;
    }

    T* get() const { return ptr; }
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    explicit operator bool() const { return ptr != nullptr; }

    void reset() {
        if (ptr && pool) {
            pool->deallocate(ptr);
            ptr = nullptr;
        }
    }

private:
    T* ptr;
    class MemoryPool* pool;
};

/**
 * @brief Individual memory pool for fixed-size allocations
 */
class MemoryPool {
public:
    /**
     * @brief Construct memory pool
     * @param config Pool configuration
     */
    MemoryPool(const PoolConfig& config);

    /**
     * @brief Destructor - frees all memory
     */
    ~MemoryPool();

    /**
     * @brief Initialize pool
     * @return True if successful
     */
    bool initialize();

    /**
     * @brief Allocate block from pool
     * @param tag Allocation tag for debugging
     * @return Pointer to allocated memory, or nullptr if full
     */
    void* allocate(const char* tag = nullptr);

    /**
     * @brief Deallocate block back to pool
     * @param ptr Pointer to deallocate
     * @return True if successful
     */
    bool deallocate(void* ptr);

    /**
     * @brief Get pool statistics
     * @return Pool statistics
     */
    const PoolStats& getStats() const;

    /**
     * @brief Check if pointer belongs to this pool
     * @param ptr Pointer to check
     * @return True if pointer belongs to pool
     */
    bool contains(void* ptr) const;

    /**
     * @brief Expand pool capacity
     * @param additionalBlocks Number of additional blocks to allocate
     * @return True if successful
     */
    bool expand(int additionalBlocks);

    /**
     * @brief Compact pool and defragment memory
     */
    void compact();

    /**
     * @brief Validate all blocks for corruption
     * @return True if all blocks are valid
     */
    bool validate() const;

    /**
     * @brief Reset pool (deallocate all blocks)
     */
    void reset();

    /**
     * @brief Get pool name
     * @return Pool name
     */
    const char* getName() const;

private:
    PoolConfig config;
    std::vector<MemoryBlock> blocks;
    PoolStats stats;
    uint8_t* memoryPool;     // Raw memory pool
    int nextFreeIndex;       // Index of next free block (for fast allocation)
    bool initialized;

    /**
     * @brief Find free block index
     * @return Index of free block, or -1 if none available
     */
    int findFreeBlock();

    /**
     * @brief Update statistics
     */
    void updateStats();

    /**
     * @brief Calculate memory block address from index
     * @param index Block index
     * @return Memory address
     */
    void* getBlockAddress(int index) const;

    /**
     * @brief Get block index from memory address
     * @param ptr Memory address
     * @return Block index, or -1 if invalid
     */
    int getBlockIndex(void* ptr) const;
};

/**
 * @brief Advanced memory pool manager for M5Stack games
 */
class MemoryPoolManager {
public:
    /**
     * @brief Pool type enumeration
     */
    enum PoolType {
        POOL_PARTICLES = 0,
        POOL_ANIMATIONS,
        POOL_UI_ELEMENTS,
        POOL_GAME_OBJECTS,
        POOL_TEMPORARY,
        POOL_AUDIO_BUFFERS,
        POOL_RENDER_COMMANDS,
        POOL_CUSTOM_START   // Custom pools start from here
    };

    /**
     * @brief Construct memory pool manager
     */
    MemoryPoolManager();

    /**
     * @brief Destructor - cleans up all pools
     */
    ~MemoryPoolManager();

    /**
     * @brief Initialize memory pool manager
     * @return True if successful
     */
    bool initialize();

    /**
     * @brief Create new memory pool
     * @param poolType Pool type
     * @param config Pool configuration
     * @return True if successful
     */
    bool createPool(PoolType poolType, const PoolConfig& config);

    /**
     * @brief Allocate memory from specific pool
     * @param poolType Pool type
     * @param tag Allocation tag
     * @return Pointer to allocated memory
     */
    void* allocate(PoolType poolType, const char* tag = nullptr);

    /**
     * @brief Deallocate memory to specific pool
     * @param poolType Pool type
     * @param ptr Pointer to deallocate
     * @return True if successful
     */
    bool deallocate(PoolType poolType, void* ptr);

    /**
     * @brief Allocate typed object with smart pointer
     * @param poolType Pool type
     * @param tag Allocation tag
     * @return Smart pointer to allocated object
     */
    template<typename T>
    PooledPtr<T> allocateTyped(PoolType poolType, const char* tag = nullptr) {
        T* ptr = static_cast<T*>(allocate(poolType, tag));
        return PooledPtr<T>(ptr, getPool(poolType));
    }

    /**
     * @brief Get memory pool statistics
     * @param poolType Pool type
     * @return Pool statistics
     */
    PoolStats getPoolStats(PoolType poolType) const;

    /**
     * @brief Get total memory usage across all pools
     * @return Total memory usage in bytes
     */
    size_t getTotalMemoryUsage() const;

    /**
     * @brief Get total allocated memory across all pools
     * @return Total allocated memory in bytes
     */
    size_t getTotalAllocatedMemory() const;

    /**
     * @brief Find pool containing pointer
     * @param ptr Pointer to find
     * @return Pool type, or -1 if not found
     */
    int findPoolContaining(void* ptr) const;

    /**
     * @brief Compact all pools
     */
    void compactAll();

    /**
     * @brief Validate all pools for corruption
     * @return True if all pools are valid
     */
    bool validateAll() const;

    /**
     * @brief Reset all pools
     */
    void resetAll();

    /**
     * @brief Garbage collection - clean up leaked memory
     * @return Number of blocks recovered
     */
    int garbageCollect();

    /**
     * @brief Optimize pool sizes based on usage patterns
     */
    void optimizePoolSizes();

    /**
     * @brief Get memory usage report
     * @return Formatted memory usage report
     */
    String getMemoryReport() const;

    /**
     * @brief Get fragmentation ratio
     * @return Fragmentation ratio (0.0 = perfect, 1.0 = highly fragmented)
     */
    float getFragmentationRatio() const;

    /**
     * @brief Check for memory leaks
     * @return True if leaks detected
     */
    bool detectLeaks() const;

    /**
     * @brief Set automatic garbage collection interval
     * @param intervalMs Interval in milliseconds
     */
    void setGCInterval(unsigned long intervalMs);

    /**
     * @brief Update memory manager (call periodically)
     */
    void update();

private:
    std::vector<MemoryPool*> pools;
    unsigned long lastGCTime;
    unsigned long gcInterval;
    bool initialized;

    /**
     * @brief Get memory pool by type
     * @param poolType Pool type
     * @return Memory pool pointer
     */
    MemoryPool* getPool(PoolType poolType);

    /**
     * @brief Get memory pool by type (const)
     * @param poolType Pool type
     * @return Memory pool pointer
     */
    const MemoryPool* getPool(PoolType poolType) const;

    /**
     * @brief Initialize default pools
     * @return True if successful
     */
    bool initializeDefaultPools();

    /**
     * @brief Get pool configuration for pool type
     * @param poolType Pool type
     * @return Pool configuration
     */
    PoolConfig getDefaultPoolConfig(PoolType poolType) const;
};

/**
 * @brief Global memory pool manager instance
 */
extern MemoryPoolManager* g_memoryPoolManager;

/**
 * @brief RAII memory allocation helper
 */
#define POOL_ALLOCATE(poolType, type) g_memoryPoolManager->allocateTyped<type>(poolType, __FILE__ ":" STRINGIFY(__LINE__))

/**
 * @brief Memory pool initialization macros
 */
#define INIT_MEMORY_POOL() if (!g_memoryPoolManager->initialize()) { return false; }
#define CREATE_POOL(type, config) g_memoryPoolManager->createPool(type, config)

#endif // MEMORY_POOL_MANAGER_H