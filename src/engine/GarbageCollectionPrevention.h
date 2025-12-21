/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                GARBAGE COLLECTION PREVENTION SYSTEM                         ║
 * ║          M5Stack AAA Game Engine - Zero-Garbage Memory Management          ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Object pooling with automatic lifecycle management                       ║
 * ║  • Memory reuse patterns to eliminate allocations                          ║
 * ║  • Reference counting with automatic cleanup                              ║
 * ║  • Generational garbage collection with minimal overhead                   ║
 * ║  • Real-time memory leak detection and prevention                         ║
 * ║  • Smart allocation strategies based on usage patterns                     ║
 * ║  • Background garbage collection with zero frame impact                    ║
 * ║  • Memory pressure monitoring and adaptive allocation                    ║
 * ║  • Automatic defragmentation without pause times                           ║
 * ║  • Predictive memory pre-allocation for game systems                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef GARBAGE_COLLECTION_PREVENTION_H
#define GARBAGE_COLLECTION_PREVENTION_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <unordered_map>
#include <memory>
#include <functional>
#include <esp_heap_caps.h>

/**
 * @brief Object lifecycle states
 */
enum ObjectState {
    STATE_UNINITIALIZED = 0,       // Object not initialized
    STATE_ACTIVE,                  // Object actively used
    STATE_IDLE,                    // Object idle but available
    STATE_MARKED_FOR_DELETE,       // Object marked for deletion
    STATE_DELETING,                // Object being deleted
    STATE_DELETED                  // Object deleted
};

/**
 * @brief Memory allocation strategy
 */
enum AllocationStrategy {
    STRATEGY_POOL = 0,             // Use object pool
    STRATEGY_ARENA,                // Use arena allocator
    STRATEGY_STACK,                // Use stack allocator
    STRATEGY BuddyAllocator,       // Use buddy allocator
    STRATEGY_ADAPTIVE              // Adaptive strategy selection
};

/**
 * @brief GC collection type
 */
enum CollectionType {
    COLLECT_INCREMENTAL = 0,       // Incremental collection
    COLLECT_GENERATIONAL,         // Generational collection
    COLLECT_CONCURRENT,           // Concurrent collection
    COLLECT_EMERGENCY             // Emergency collection
};

/**
 * @brief Memory pressure levels
 */
enum MemoryPressure {
    PRESSURE_LOW = 0,              // Low memory pressure
    PRESSURE_MEDIUM,               // Medium memory pressure
    PRESSURE_HIGH,                 // High memory pressure
    PRESSURE_CRITICAL              // Critical memory pressure
};

/**
 * @brief GC statistics
 */
struct GCStats {
    uint32_t totalCollections;           // Total collections performed
    uint32_t incrementalCollections;    // Incremental collections
    uint32_t generationalCollections;   // Generational collections
    uint32_t emergencyCollections;      // Emergency collections
    uint32_t objectsReused;             // Objects reused from pool
    uint32_t allocationsPrevented;      // Allocations prevented
    uint32_t leaksDetected;             // Memory leaks detected
    uint32_t memoryFreed;               // Memory freed (bytes)
    float averageCollectionTime;        // Average collection time (ms)
    float memoryEfficiency;             // Memory efficiency ratio
    uint32_t peakMemoryUsage;           // Peak memory usage
    float fragmentationRatio;           // Memory fragmentation ratio
    unsigned long lastCollectionTime;   // Last collection timestamp

    GCStats() : totalCollections(0), incrementalCollections(0), generationalCollections(0),
                emergencyCollections(0), objectsReused(0), allocationsPrevented(0),
                leaksDetected(0), memoryFreed(0), averageCollectionTime(0.0f),
                memoryEfficiency(1.0f), peakMemoryUsage(0), fragmentationRatio(0.0f),
                lastCollectionTime(0) {}
};

/**
 * @brief Pooled object metadata
 */
struct PooledObject {
    void* object;                     // Object pointer
    size_t size;                      // Object size
    ObjectState state;                // Current state
    AllocationStrategy strategy;      // Allocation strategy
    uint32_t referenceCount;          // Reference count
    unsigned long creationTime;       // Creation timestamp
    unsigned long lastAccessTime;     // Last access timestamp
    uint32_t accessCount;             // Access count
    bool pinned;                      // Is object pinned
    const char* typeName;             // Object type name
    uint8_t generation;               // GC generation
    bool marked;                      // Marked for collection

    PooledObject() : object(nullptr), size(0), state(STATE_UNINITIALIZED),
                    strategy(STRATEGY_ADAPTIVE), referenceCount(0), creationTime(0),
                    lastAccessTime(0), accessCount(0), pinned(false), typeName("Unknown"),
                    generation(0), marked(false) {}
};

/**
 * @brief Memory pool configuration
 */
struct PoolConfig {
    size_t objectSize;                // Size of each object
    int initialCount;                 // Initial object count
    int maxCount;                     // Maximum object count
    int growthFactor;                 // Growth factor when expanding
    bool autoExpand;                  // Auto-expand pool when full
    bool enableGenerational;          // Enable generational GC
    int maxGenerations;               // Maximum generations
    const char* typeName;             // Object type name

    PoolConfig() : objectSize(0), initialCount(10), maxCount(100),
                   growthFactor(2), autoExpand(true), enableGenerational(true),
                   maxGenerations(3), typeName("Unknown") {}
};

/**
 * @brief Arena allocator for temporary allocations
 */
class ArenaAllocator {
public:
    /**
     * @brief Construct arena allocator
     * @param size Arena size in bytes
     */
    ArenaAllocator(size_t size);

    /**
     * @brief Destructor
     */
    ~ArenaAllocator();

    /**
     * @brief Allocate memory from arena
     * @param size Size to allocate
     * @return Pointer to allocated memory
     */
    void* allocate(size_t size);

    /**
     * @brief Reset arena (clear all allocations)
     */
    void reset();

    /**
     * @brief Get arena usage
     * @return Used memory in bytes
     */
    size_t getUsage() const;

    /**
     * @brief Get arena size
     * @return Total arena size in bytes
     */
    size_t getSize() const;

    /**
     * @brief Get remaining space
     * @return Remaining space in bytes
     */
    size_t getRemaining() const;

private:
    uint8_t* buffer;                  // Arena buffer
    size_t bufferSize;                // Buffer size
    size_t currentOffset;              // Current allocation offset
    std::vector<void*> allocations;   // Allocation tracking
};

/**
 * @brief Stack allocator for LIFO allocations
 */
class StackAllocator {
public:
    /**
     * @brief Construct stack allocator
     * @param size Stack size in bytes
     */
    StackAllocator(size_t size);

    /**
     * @brief Destructor
     */
    ~StackAllocator();

    /**
     * @brief Allocate memory from stack
     * @param size Size to allocate
     * @return Pointer to allocated memory
     */
    void* allocate(size_t size);

    /**
     * @brief Deallocate last allocation (LIFO)
     * @param ptr Pointer to deallocate
     */
    void deallocate(void* ptr);

    /**
     * @brief Set stack marker
     * @return Stack marker
     */
    size_t setMarker();

    /**
     * @brief Free to marker
     * @param marker Stack marker
     */
    void freeToMarker(size_t marker);

private:
    uint8_t* buffer;                  // Stack buffer
    size_t bufferSize;                // Buffer size
    size_t currentTop;                 // Current stack top
    std::vector<std::pair<void*, size_t>> allocations; // Allocation tracking
};

/**
 * @brief Garbage collection prevention system
 */
class GarbageCollectionPrevention {
public:
    /**
     * @brief Construct GC prevention system
     */
    GarbageCollectionPrevention();

    /**
     * @brief Destructor - cleanup resources
     */
    ~GarbageCollectionPrevention();

    /**
     * @brief Initialize GC prevention system
     * @return True if successful
     */
    bool initialize();

    /**
     * @brief Create object pool
     * @param config Pool configuration
     * @return Pool ID
     */
    int createPool(const PoolConfig& config);

    /**
     * @brief Allocate object from pool
     * @param poolId Pool ID
     * @param constructor Object constructor function
     * @return Pointer to allocated object
     */
    template<typename T>
    T* allocate(int poolId, std::function<void(T*)> constructor = nullptr) {
        void* ptr = allocateFromPool(poolId);
        if (ptr) {
            T* obj = static_cast<T*>(ptr);
            if (constructor) {
                constructor(obj);
            }
            return obj;
        }
        return nullptr;
    }

    /**
     * @brief Deallocate object to pool
     * @param poolId Pool ID
     * @param obj Object to deallocate
     * @return True if successful
     */
    template<typename T>
    bool deallocate(int poolId, T* obj) {
        return deallocateToPool(poolId, static_cast<void*>(obj));
    }

    /**
     * @brief Allocate temporary memory (arena)
     * @param size Size to allocate
     * @return Pointer to allocated memory
     */
    void* allocateTemp(size_t size);

    /**
     * @brief Allocate stack memory
     * @param size Size to allocate
     * @return Pointer to allocated memory
     */
    void* allocateStack(size_t size);

    /**
     * @brief Deallocate stack memory (LIFO)
     * @param ptr Pointer to deallocate
     */
    void deallocateStack(void* ptr);

    /**
     * @brief Add reference to object
     * @param obj Object to reference
     */
    template<typename T>
    void addReference(T* obj) {
        addReferenceInternal(static_cast<void*>(obj));
    }

    /**
     * @brief Remove reference from object
     * @param obj Object to unreference
     */
    template<typename T>
    void removeReference(T* obj) {
        removeReferenceInternal(static_cast<void*>(obj));
    }

    /**
     * @brief Pin object (prevent GC)
     * @param obj Object to pin
     */
    template<typename T>
    void pinObject(T* obj) {
        pinObjectInternal(static_cast<void*>(obj));
    }

    /**
     * @brief Unpin object
     * @param obj Object to unpin
     */
    template<typename T>
    void unpinObject(T* obj) {
        unpinObjectInternal(static_cast<void*>(obj));
    }

    /**
     * @brief Reset temporary arena
     */
    void resetTempArena();

    /**
     * @brief Set stack allocator marker
     * @return Stack marker
     */
    size_t setStackMarker();

    /**
     * @brief Free to stack marker
     * @param marker Stack marker
     */
    void freeToStackMarker(size_t marker);

    /**
     * @brief Perform incremental garbage collection
     * @return Number of objects collected
     */
    int collectIncremental();

    /**
     * @brief Perform generational garbage collection
     * @return Number of objects collected
     */
    int collectGenerational();

    /**
     * @brief Perform emergency garbage collection
     * @return Number of objects collected
     */
    int collectEmergency();

    /**
     * @brief Get memory pressure level
     * @return Memory pressure level
     */
    MemoryPressure getMemoryPressure() const;

    /**
     * @brief Get GC statistics
     * @return GC statistics
     */
    const GCStats& getStats() const;

    /**
     * @brief Get pool statistics
     * @param poolId Pool ID
     * @return Pool statistics
     */
    GCStats getPoolStats(int poolId) const;

    /**
     * @brief Detect memory leaks
     * @return Number of leaks detected
     */
    int detectLeaks();

    /**
     * @brief Enable/disable automatic GC
     * @param enabled Enable automatic GC
     */
    void setAutomaticGC(bool enabled);

    /**
     * @brief Set GC interval
     * @param intervalMs GC interval in milliseconds
     */
    void setGCInterval(unsigned long intervalMs);

    /**
     * @brief Enable/disable generational GC
     * @param enabled Enable generational GC
     */
    void setGenerationalGC(bool enabled);

    /**
     * @brief Pre-allocate objects for upcoming load
     * @param poolId Pool ID
     * @param count Number of objects to pre-allocate
     */
    void preAllocate(int poolId, int count);

    /**
     * @brief Optimize memory layout
     */
    void optimizeMemoryLayout();

    /**
     * @brief Defragment memory
     * @return Number of bytes defragmented
     */
    size_t defragment();

    /**
     * @brief Get memory efficiency score
     * @return Efficiency score (0-1, higher is better)
     */
    float getMemoryEfficiency() const;

    /**
     * @brief Generate GC report
     * @return Formatted GC report
     */
    String generateReport() const;

    /**
     * @brief Reset GC statistics
     */
    void resetStats();

    /**
     * @brief Update GC system (call periodically)
     */
    void update();

    /**
     * @brief Enable/disable leak detection
     * @param enabled Enable leak detection
     */
    void setLeakDetection(bool enabled);

    /**
     * @brief Set memory pressure threshold
     * @param threshold Memory pressure threshold (0.0-1.0)
     */
    void setMemoryPressureThreshold(float threshold);

private:
    struct ObjectPool {
        std::vector<PooledObject> objects;    // Pooled objects
        PoolConfig config;                    // Pool configuration
        int freeListHead;                     // Free list head index
        GCStats stats;                        // Pool statistics
        std::vector<void*> generations[3];    // Generational buckets

        ObjectPool() : freeListHead(-1) {}
    };

    std::vector<ObjectPool> pools;           // Object pools
    std::unique_ptr<ArenaAllocator> tempArena; // Temporary arena allocator
    std::unique_ptr<StackAllocator> stackAllocator; // Stack allocator
    GCStats globalStats;                     // Global GC statistics
    bool automaticGCEnabled;                 // Automatic GC enabled
    bool generationalGCEnabled;              // Generational GC enabled
    bool leakDetectionEnabled;               // Leak detection enabled
    unsigned long gcInterval;                // GC interval
    unsigned long lastGC;                    // Last GC time
    float memoryPressureThreshold;           // Memory pressure threshold
    MemoryPressure currentPressure;          // Current memory pressure
    bool initialized;                        // Initialization flag
    unsigned long lastUpdate;                // Last update time

    /**
     * @brief Allocate object from pool
     * @param poolId Pool ID
     * @return Pointer to allocated object
     */
    void* allocateFromPool(int poolId);

    /**
     * @brief Deallocate object to pool
     * @param poolId Pool ID
     * @param obj Object to deallocate
     * @return True if successful
     */
    bool deallocateToPool(int poolId, void* obj);

    /**
     * @brief Add reference to object (internal)
     * @param obj Object to reference
     */
    void addReferenceInternal(void* obj);

    /**
     * @brief Remove reference from object (internal)
     * @param obj Object to unreference
     */
    void removeReferenceInternal(void* obj);

    /**
     * @brief Pin object (internal)
     * @param obj Object to pin
     */
    void pinObjectInternal(void* obj);

    /**
     * @brief Unpin object (internal)
     * @param obj Object to unpin
     */
    void unpinObjectInternal(void* obj);

    /**
     * @brief Find pooled object by pointer
     * @param obj Object pointer
     * @return Pool ID and object index
     */
    std::pair<int, int> findPooledObject(void* obj) const;

    /**
     * @brief Mark objects for collection
     * @param poolId Pool ID
     */
    void markObjects(int poolId);

    /**
     * @brief Sweep marked objects
     * @param poolId Pool ID
     * @return Number of objects collected
     */
    int sweepObjects(int poolId);

    /**
     * @brief Promote objects to next generation
     * @param poolId Pool ID
     */
    void promoteObjects(int poolId);

    /**
     * @brief Update memory pressure
     */
    void updateMemoryPressure();

    /**
     * @brief Perform automatic GC if needed
     */
    void performAutomaticGC();

    /**
     * @brief Get pool by ID
     * @param poolId Pool ID
     * @return Pool pointer
     */
    ObjectPool* getPool(int poolId);

    /**
     * @brief Get pool by ID (const)
     * @param poolId Pool ID
     * @return Pool pointer
     */
    const ObjectPool* getPool(int poolId) const;

    /**
     * @brief Calculate memory efficiency
     * @return Efficiency score (0-1)
     */
    float calculateMemoryEfficiency() const;

    /**
     * @brief Detect memory leaks in pool
     * @param poolId Pool ID
     * @return Number of leaks detected
     */
    int detectLeaksInPool(int poolId);

    /**
     * @brief Optimize pool layout
     * @param poolId Pool ID
     */
    void optimizePoolLayout(int poolId);

    /**
     * @brief Expand pool if needed
     * @param poolId Pool ID
     * @return True if pool was expanded
     */
    bool expandPool(int poolId);
};

/**
 * @brief Global GC prevention instance
 */
extern GarbageCollectionPrevention* g_gcPrevention;

/**
 * @brief Smart pointer with GC integration
 */
template<typename T>
class GCSmartPtr {
public:
    GCSmartPtr() : ptr(nullptr) {}

    GCSmartPtr(T* p) : ptr(p) {
        if (ptr && g_gcPrevention) {
            g_gcPrevention->addReference(ptr);
        }
    }

    GCSmartPtr(const GCSmartPtr& other) : ptr(other.ptr) {
        if (ptr && g_gcPrevention) {
            g_gcPrevention->addReference(ptr);
        }
    }

    GCSmartPtr(GCSmartPtr&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }

    ~GCSmartPtr() {
        if (ptr && g_gcPrevention) {
            g_gcPrevention->removeReference(ptr);
        }
    }

    GCSmartPtr& operator=(const GCSmartPtr& other) {
        if (this != &other) {
            if (ptr && g_gcPrevention) {
                g_gcPrevention->removeReference(ptr);
            }
            ptr = other.ptr;
            if (ptr && g_gcPrevention) {
                g_gcPrevention->addReference(ptr);
            }
        }
        return *this;
    }

    GCSmartPtr& operator=(GCSmartPtr&& other) noexcept {
        if (this != &other) {
            if (ptr && g_gcPrevention) {
                g_gcPrevention->removeReference(ptr);
            }
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }

    T* get() const { return ptr; }
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    explicit operator bool() const { return ptr != nullptr; }

    void reset() {
        if (ptr && g_gcPrevention) {
            g_gcPrevention->removeReference(ptr);
        }
        ptr = nullptr;
    }

    void pin() {
        if (ptr && g_gcPrevention) {
            g_gcPrevention->pinObject(ptr);
        }
    }

    void unpin() {
        if (ptr && g_gcPrevention) {
            g_gcPrevention->unpinObject(ptr);
        }
    }

private:
    T* ptr;
};

/**
 * @brief GC prevention macros
 */
#define GC_INIT() if (!g_gcPrevention->initialize()) { return false; }

#define GC_CREATE_POOL(config) g_gcPrevention->createPool(config)

#define GC_ALLOCATE(poolId, type) g_gcPrevention->allocate<type>(poolId)

#define GC_DEALLOCATE(poolId, obj) g_gcPrevention->deallocate(poolId, obj)

#define GC_ALLOCATE_TEMP(size) g_gcPrevention->allocateTemp(size)

#define GC_ALLOCATE_STACK(size) g_gcPrevention->allocateStack(size)

#define GC_RESET_TEMP() g_gcPrevention->resetTempArena()

#define GC_SET_STACK_MARKER() g_gcPrevention->setStackMarker()

#define GC_FREE_TO_STACK_MARKER(marker) g_gcPrevention->freeToStackMarker(marker)

#define GC_COLLECT_INCREMENTAL() g_gcPrevention->collectIncremental()

#define GC_COLLECT_GENERATIONAL() g_gcPrevention->collectGenerational()

#define GC_COLLECT_EMERGENCY() g_gcPrevention->collectEmergency()

#endif // GARBAGE_COLLECTION_PREVENTION_H