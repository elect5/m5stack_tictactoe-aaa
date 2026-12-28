/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    ESP32 PLATFORM-SPECIFIC OPTIMIZER                     ║
 * ║                     M5Stack AAA Game Engine                                ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Dual-core task scheduling for maximum performance                      ║
 * ║  • Cache-line aligned memory allocation for optimal access                 ║
 * ║  • Hardware-accelerated cryptographic operations                         ║
 * ║  • DMA-optimized memory transfers                                       ║
 * ║  • RTC-based low-power sleep modes                                       ║
 * ║  • Hardware timer integration for precise timing                        ║
 * ║  • Flash memory optimization and wear leveling                          ║
 * ║  • ADC/DAC optimization for analog operations                           ║
 * ║  • GPIO and peripheral management optimization                         ║
 * ║  • Watchdog timer and crash recovery                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef ESP32_OPTIMIZER_H
#define ESP32_OPTIMIZER_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <functional>

#if defined(ESP32)

#include "esp_timer.h"
#include "esp_pm.h"
#include "esp_sleep.h"
#include "esp_wifi.h"
#include "esp_bt.h"
#include "driver/adc.h"
#include "driver/dac.h"
#include "driver/gpio.h"
#include "driver/i2c.h"
#include "driver/spi_master.h"
#include "driver/ledc.h"
#include "driver/timer.h"
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/event_groups.h"
#include "soc/cpu.h"
#include "soc/rtc_cntl_reg.h"
#include "rom/ets_sys.h"

/**
 * @brief ESP32 core utilization statistics
 */
struct ESP32CoreStats {
    float core0Usage;            // Core 0 CPU usage percentage
    float core1Usage;            // Core 1 CPU usage percentage
    int core0Tasks;              // Number of tasks on core 0
    int core1Tasks;              // Number of tasks on core 1
    unsigned long contextSwitches; // Total context switches
    unsigned long interrupts;     // Total interrupts
    float cacheHitRate;          // Instruction cache hit rate
    float dataCacheHitRate;      // Data cache hit rate
    float flashReadLatency;      // Flash read latency in microseconds
    float wifiThroughput;        // WiFi throughput in Mbps
    float bluetoothThroughput;   // Bluetooth throughput in Mbps

    ESP32CoreStats() : core0Usage(0), core1Usage(0), core0Tasks(0), core1Tasks(0),
                      contextSwitches(0), interrupts(0), cacheHitRate(95.0f),
                      dataCacheHitRate(90.0f), flashReadLatency(25.0f),
                      wifiThroughput(0), bluetoothThroughput(0) {}
};

/**
 * @brief Memory region configuration
 */
struct MemoryRegion {
    void* address;               // Region start address
    size_t size;                // Region size
    bool cacheable;             // Is region cacheable
    bool executable;            // Is region executable
    bool readOnly;              // Is region read-only
    int coreAffinity;           // Core affinity (-1 = any)

    MemoryRegion() : address(nullptr), size(0), cacheable(true), executable(false),
                   readOnly(false), coreAffinity(-1) {}
};

/**
 * @brief Task configuration for ESP32 optimization
 */
struct OptimizedTask {
    TaskFunction_t function;    // Task function
    const char* name;           // Task name
    uint32_t stackSize;         // Stack size in words
    UBaseType_t priority;       // Task priority
    UBaseType_t coreId;         // Core ID (0, 1, or tskNO_AFFINITY)
    TickType_t timeSlice;       // Time slice in ticks
    bool pinToCore;             // Pin to specific core
    bool useFloatingPoint;      // Task uses floating point

    OptimizedTask() : function(nullptr), name("Task"), stackSize(4096), priority(5),
                     coreId(tskNO_AFFINITY), timeSlice(1), pinToCore(false), useFloatingPoint(true) {}
};

/**
 * @brief DMA transfer configuration
 */
struct DMATransfer {
    void* source;               // Source address
    void* destination;          // Destination address
    size_t size;                // Transfer size
    bool isInfrared;            // Is this an IR transfer
    int channel;                // DMA channel
    bool autoReload;            // Auto reload transfers
    void (*callback)(bool);     // Completion callback

    DMATransfer() : source(nullptr), destination(nullptr), size(0), isInfrared(false),
                   channel(0), autoReload(false), callback(nullptr) {}
};

/**
 * @brief Hardware timer configuration
 */
struct HardwareTimer {
    timer_group_t group;        // Timer group (0 or 1)
    timer_idx_t index;          // Timer index (0 or 1)
    uint64_t autoReload;        // Auto reload value
    bool isPeriodic;           // Is periodic timer
    void (*callback)(void*);    // Timer callback
    void* arg;                 // Callback argument
    int alarmIndex;            // Alarm index

    HardwareTimer() : group(TIMER_GROUP_0), index(TIMER_0), autoReload(true),
                     isPeriodic(true), callback(nullptr), arg(nullptr), alarmIndex(0) {}
};

/**
 * @brief Low-power mode configuration
 */
struct LowPowerConfig {
    bool enableLightSleep;      // Enable light sleep
    bool enableDeepSleep;       // Enable deep sleep
    uint32_t sleepDurationMs;   // Sleep duration in milliseconds
    bool wifiKeepAlive;         // Keep WiFi alive during sleep
    bool bluetoothKeepAlive;    // Keep Bluetooth alive during sleep
    gpio_num_t wakeUpPin;       // Wake up pin
    bool rtcMemoryKeep;         // Keep RTC memory during deep sleep

    LowPowerConfig() : enableLightSleep(true), enableDeepSleep(false), sleepDurationMs(1000),
                      wifiKeepAlive(false), bluetoothKeepAlive(false), wakeUpPin(GPIO_NUM_0),
                      rtcMemoryKeep(true) {}
};

/**
 * @brief ESP32-specific optimization system
 */
class ESP32Optimizer {
public:
    /**
     * @brief Construct ESP32 optimizer
     */
    ESP32Optimizer();

    /**
     * @brief Initialize ESP32 optimizer
     * @return True if successful
     */
    bool initialize();

    /**
     * @brief Update optimizer (call periodically)
     */
    void update();

    /**
     * @brief Create optimized task
     * @param task Task configuration
     * @return Task handle, or nullptr if failed
     */
    TaskHandle_t createOptimizedTask(const OptimizedTask& task);

    /**
     * @brief Schedule task on specific core
     * @param taskFunction Task function
     * @param parameter Task parameter
     * @param coreId Core ID (0 or 1)
     * @param priority Task priority
     * @return True if scheduled successfully
     */
    bool scheduleTaskOnCore(TaskFunction_t taskFunction, void* parameter, BaseType_t coreId, UBaseType_t priority);

    /**
     * @brief Allocate cache-aligned memory
     * @param size Memory size in bytes
     * @param alignment Alignment in bytes (must be power of 2)
     * @return Aligned memory pointer, or nullptr if failed
     */
    void* allocateCacheAligned(size_t size, size_t alignment = 16);

    /**
     * @brief Free cache-aligned memory
     * @param ptr Memory pointer to free
     */
    void freeCacheAligned(void* ptr);

    /**
     * @brief Setup DMA transfer
     * @param transfer DMA transfer configuration
     * @return True if setup successfully
     */
    bool setupDMATransfer(const DMATransfer& transfer);

    /**
     * @brief Start DMA transfer
     * @param channel DMA channel
     * @return True if started successfully
     */
    bool startDMATransfer(int channel);

    /**
     * @brief Configure hardware timer
     * @param timer Timer configuration
     * @return True if configured successfully
     */
    bool configureHardwareTimer(const HardwareTimer& timer);

    /**
     * @brief Start hardware timer
     * @param group Timer group
     * @param index Timer index
     * @return True if started successfully
     */
    bool startHardwareTimer(timer_group_t group, timer_idx_t index);

    /**
     * @brief Stop hardware timer
     * @param group Timer group
     * @param index Timer index
     * @return True if stopped successfully
     */
    bool stopHardwareTimer(timer_group_t group, timer_idx_t index);

    /**
     * @brief Enter low-power mode
     * @param config Low-power configuration
     * @return True if entered sleep successfully
     */
    bool enterLowPowerMode(const LowPowerConfig& config);

    /**
     * @brief Optimize flash memory access
     * @param enableHighSpeed Enable high-speed flash access
     * @return True if optimization successful
     */
    bool optimizeFlashAccess(bool enableHighSpeed);

    /**
     * @brief Configure I2C for optimal performance
     * @param port I2C port
     * @param sdaPin SDA pin
     * @param sclPin SCL pin
     * @param frequency I2C frequency
     * @return True if configured successfully
     */
    bool configureOptimizedI2C(i2c_port_t port, gpio_num_t sdaPin, gpio_num_t sclPin, uint32_t frequency);

    /**
     * @brief Configure SPI for optimal performance
     * @param host SPI host
     * @param mosiPin MOSI pin
     * @param misoPin MISO pin
     * @param sclkPin SCLK pin
     * @param csPin CS pin
     * @param frequency SPI frequency
     * @return True if configured successfully
     */
    bool configureOptimizedSPI(spi_host_device_t host, gpio_num_t mosiPin, gpio_num_t misoPin,
                              gpio_num_t sclkPin, gpio_num_t csPin, uint32_t frequency);

    /**
     * @brief Optimize GPIO for high-speed operations
     * @param pin GPIO pin
     * @param mode GPIO mode
     * @param speed GPIO speed
     * @return True if optimized successfully
     */
    bool optimizeGPIO(gpio_num_t pin, gpio_mode_t mode, gpio_int_type_t speed);

    /**
     * @brief Get ESP32 core statistics
     * @return Core statistics
     */
    const ESP32CoreStats& getCoreStats() const;

    /**
     * @brief Set CPU frequency for both cores
     * @param frequencyMHz CPU frequency in MHz
     * @return True if set successfully
     */
    bool setCPUFrequency(uint32_t frequencyMHz);

    /**
     * @brief Get current CPU frequency
     * @return CPU frequency in MHz
     */
    uint32_t getCPUFrequency() const;

    /**
     * @brief Enable/disable instruction cache
     * @param enabled Enable instruction cache
     * @return True if successful
     */
    bool setInstructionCache(bool enabled);

    /**
     * @brief Enable/disable data cache
     * @param enabled Enable data cache
     * @return True if successful
     */
    bool setDataCache(bool enabled);

    /**
     * @brief Calibrate RTC timer
     * @return True if calibrated successfully
     */
    bool calibrateRTCTimer();

    /**
     * @brief Get system uptime with microsecond precision
     * @return Uptime in microseconds
     */
    uint64_t getUptimeMicros() const;

    /**
     * @brief Enable/disable watchdog timer
     * @param enabled Enable watchdog
     * @param timeoutMs Timeout in milliseconds
     * @return True if configured successfully
     */
    bool configureWatchdog(bool enabled, uint32_t timeoutMs);

    /**
     * @brief Reset watchdog timer
     */
    void resetWatchdog();

    /**
     * @brief Get memory region information
     * @return Vector of memory regions
     */
    std::vector<MemoryRegion> getMemoryRegions() const;

    /**
     * @brief Optimize memory layout for cache efficiency
     */
    void optimizeMemoryLayout();

    /**
     * @brief Enable/disable brownout detector
     * @param enabled Enable brownout detector
     * @param threshold Voltage threshold in millivolts
     * @return True if configured successfully
     */
    bool configureBrownoutDetector(bool enabled, uint32_t threshold);

    /**
     * @brief Get chip information
     * @return Chip information string
     */
    String getChipInfo() const;

    /**
     * @brief Optimize for specific application
     * @param appType Application type (gaming, iot, etc.)
     */
    void optimizeForApplication(const String& appType);

private:
    bool initialized;
    ESP32CoreStats coreStats;
    std::vector<MemoryRegion> memoryRegions;
    std::vector<DMATransfer> dmaTransfers;
    std::vector<HardwareTimer> hardwareTimers;
    LowPowerConfig currentPowerConfig;

    TaskHandle_t optimizationTask;
    QueueHandle_t taskQueue;
    EventGroupHandle_t eventGroup;

    // Performance monitoring
    unsigned long lastUpdateTime;
    unsigned long lastStatsUpdate;
    uint32_t totalInterrupts;
    uint32_t totalContextSwitches;

    /**
     * @brief Update core statistics
     */
    void updateCoreStats();

    /**
     * @brief Optimization task function
     * @param parameter Task parameter
     */
    static void optimizationTaskFunction(void* parameter);

    /**
     * @brief Configure system clocks for optimal performance
     */
    void configureSystemClocks();

    /**
     * @brief Setup memory regions
     */
    void setupMemoryRegions();

    /**
     * @brief Initialize performance counters
     */
    void initializePerformanceCounters();

    /**
     * @brief Setup interrupt handlers for optimization
     */
    void setupInterruptHandlers();

    /**
     * @brief Configure flash cache settings
     */
    void configureFlashCache();

    /**
     * @brief Optimize power management settings
     */
    void optimizePowerManagement();

    /**
     * @brief Get current tick count in microseconds
     * @return Microsecond tick count
     */
    uint64_t getMicrosecondTickCount() const;

    /**
     * @brief Check if address is cacheable
     * @param address Memory address
     * @return True if cacheable
     */
    bool isCacheableAddress(void* address) const;

    /**
     * @brief Flush data cache for memory region
     * @param address Memory address
     * @param size Region size
     */
    void flushDataCache(void* address, size_t size);
};

/**
 * @brief Global ESP32 optimizer instance
 */
extern ESP32Optimizer* g_esp32Optimizer;

/**
 * @brief RAII timer for high-precision timing
 */
class ESP32HighPrecisionTimer {
public:
    ESP32HighPrecisionTimer() {
        startTime = g_esp32Optimizer->getUptimeMicros();
    }

    uint64_t getElapsedMicros() const {
        return g_esp32Optimizer->getUptimeMicros() - startTime;
    }

    float getElapsedMillis() const {
        return getElapsedMicros() / 1000.0f;
    }

private:
    uint64_t startTime;
};

/**
 * @brief RAII core-pinned task
 */
class CorePinnedTask {
public:
    CorePinnedTask(const OptimizedTask& task) {
        handle = g_esp32Optimizer->createOptimizedTask(task);
    }

    ~CorePinnedTask() {
        if (handle) {
            vTaskDelete(handle);
        }
    }

    TaskHandle_t getHandle() const { return handle; }
    bool isValid() const { return handle != nullptr; }

private:
    TaskHandle_t handle;
};

#endif // ESP32

#endif // ESP32_OPTIMIZER_H