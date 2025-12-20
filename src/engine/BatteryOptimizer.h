/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    ADVANCED BATTERY OPTIMIZATION SYSTEM                     ║
 * ║                     M5Stack AAA Game Engine                                ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Dynamic power management based on battery level                         ║
 * ║  • Intelligent performance scaling for extended battery life               ║
 * ║  • Battery health monitoring and degradation tracking                      ║
 * ║  • Adaptive refresh rates and CPU frequency scaling                       ║
 * ║  • Background task optimization and scheduling                            ║
 * ║  • Component power state management (WiFi, Bluetooth, sensors)            ║
 * ║  • Battery usage prediction and remaining time estimation                ║
 * ║  • User-configurable power profiles                                       ║
 * ║  • Emergency power saving modes                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef BATTERY_OPTIMIZER_H
#define BATTERY_OPTIMIZER_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <functional>

/**
 * @brief Battery health status
 */
struct BatteryHealth {
    float currentCapacity;      // Current battery capacity in mAh
    float designCapacity;       // Design capacity in mAh
    float healthPercentage;     // Health as percentage of design capacity
    int cycleCount;             // Estimated charge cycles
    float internalResistance;   // Internal resistance in mΩ
    float temperature;          // Battery temperature in Celsius
    unsigned long lastCalibration; // Last calibration timestamp

    BatteryHealth() : currentCapacity(200.0f), designCapacity(200.0f), healthPercentage(100.0f),
                     cycleCount(0), internalResistance(50.0f), temperature(25.0f), lastCalibration(0) {}
};

/**
 * @brief Power consumption profile
 */
struct PowerProfile {
    String name;                // Profile name
    int cpuFrequency;           // CPU frequency in MHz
    int refreshRate;            // Screen refresh rate in Hz
    int brightness;             // Screen brightness (0-255)
    bool wifiEnabled;           // WiFi enabled
    bool bluetoothEnabled;      // Bluetooth enabled
    bool hapticEnabled;         // Haptic feedback enabled
    bool audioEnabled;          // Audio enabled
    int maxParticles;           // Maximum particles
    int effectQuality;          // Visual effects quality (1-10)
    float powerBudget;          // Power budget in mA

    PowerProfile() : name("Default"), cpuFrequency(240), refreshRate(40), brightness(200),
                    wifiEnabled(false), bluetoothEnabled(false), hapticEnabled(true),
                    audioEnabled(true), maxParticles(50), effectQuality(7), powerBudget(150.0f) {}
};

/**
 * @brief Battery usage statistics
 */
struct BatteryStats {
    float currentLevel;         // Current battery level (0-100%)
    float voltage;              // Battery voltage in volts
    float currentDraw;          // Current draw in mA
    float powerConsumption;     // Power consumption in mW
    float temperature;          // Battery temperature
    unsigned long uptime;       // System uptime in seconds
    float estimatedRuntime;     // Estimated remaining runtime in hours
    float averageDrain;         // Average drain rate in %/hour
    int chargingState;          // Charging state (0=not charging, 1=charging, 2=full)
    unsigned long lastUpdate;   // Last update timestamp

    BatteryStats() : currentLevel(100.0f), voltage(4.2f), currentDraw(100.0f),
                    powerConsumption(420.0f), temperature(25.0f), uptime(0),
                    estimatedRuntime(4.0f), averageDrain(25.0f), chargingState(0), lastUpdate(0) {}
};

/**
 * @brief Battery optimization mode
 */
enum BatteryMode {
    MODE_PERFORMANCE = 0,       // Maximum performance, higher power consumption
    MODE_BALANCED,              // Balance between performance and battery life
    MODE_POWER_SAVING,          // Optimized for battery life
    MODE_ULTRA_SAVING,          // Maximum battery saving, reduced functionality
    MODE_EMERGENCY              // Emergency mode, minimal functionality
};

/**
 * @brief Battery alert configuration
 */
struct BatteryAlert {
    float threshold;            // Battery level threshold
    bool enabled;               // Alert enabled
    String message;             // Alert message
    bool triggered;             // Alert triggered
    unsigned long lastTriggered; // Last triggered timestamp

    BatteryAlert() : threshold(20.0f), enabled(true), message("Low battery"), triggered(false), lastTriggered(0) {}
};

/**
 * @brief Advanced battery optimization system
 */
class BatteryOptimizer {
public:
    /**
     * @brief Construct battery optimizer
     */
    BatteryOptimizer();

    /**
     * @brief Initialize battery optimizer
     * @return True if successful
     */
    bool initialize();

    /**
     * @brief Update battery optimizer (call once per frame)
     */
    void update();

    /**
     * @brief Get current battery statistics
     * @return Battery statistics
     */
    const BatteryStats& getBatteryStats() const;

    /**
     * @brief Get battery health information
     * @return Battery health
     */
    const BatteryHealth& getBatteryHealth() const;

    /**
     * @brief Set battery optimization mode
     * @param mode Optimization mode
     */
    void setBatteryMode(BatteryMode mode);

    /**
     * @brief Get current battery mode
     * @return Current mode
     */
    BatteryMode getBatteryMode() const;

    /**
     * @brief Apply power profile
     * @param profile Power profile to apply
     * @return True if successful
     */
    bool applyPowerProfile(const PowerProfile& profile);

    /**
     * @brief Get current power profile
     * @return Current power profile
     */
    const PowerProfile& getCurrentProfile() const;

    /**
     * @brief Add custom power profile
     * @param profile Power profile
     * @return True if added successfully
     */
    bool addPowerProfile(const PowerProfile& profile);

    /**
     * @brief Get power profile by name
     * @param name Profile name
     * @return Power profile pointer, or nullptr if not found
     */
    const PowerProfile* getPowerProfile(const String& name) const;

    /**
     * @brief Estimate remaining battery time
     * @return Estimated remaining time in hours
     */
    float estimateRemainingTime() const;

    /**
     * @brief Get recommended battery mode based on current level
     * @return Recommended mode
     */
    BatteryMode getRecommendedMode() const;

    /**
     * @brief Enable/disable WiFi
     * @param enabled WiFi enabled
     */
    void setWiFiEnabled(bool enabled);

    /**
     * @brief Enable/disable Bluetooth
     * @param enabled Bluetooth enabled
     */
    void setBluetoothEnabled(bool enabled);

    /**
     * @brief Set screen brightness
     * @param brightness Brightness level (0-255)
     */
    void setBrightness(int brightness);

    /**
     * @brief Set CPU frequency
     * @param frequencyMHz CPU frequency in MHz
     * @return True if successful
     */
    bool setCPUFrequency(int frequencyMHz);

    /**
     * @brief Add battery alert
     * @param alert Battery alert configuration
     */
    void addBatteryAlert(const BatteryAlert& alert);

    /**
     * @brief Get triggered alerts
     * @return Vector of triggered alerts
     */
    std::vector<BatteryAlert> getTriggeredAlerts() const;

    /**
     * @brief Calibrate battery
     * @param fullCapacity Full capacity in mAh
     */
    void calibrateBattery(float fullCapacity);

    /**
     * @brief Enable automatic power saving
     * @param enabled Enable automatic power saving
     */
    void setAutomaticPowerSaving(bool enabled);

    /**
     * @brief Get power consumption breakdown
     * @return Vector of component power usage
     */
    std::vector<std::pair<String, float>> getPowerBreakdown() const;

    /**
     * @brief Optimize system for maximum battery life
     */
    void optimizeForBatteryLife();

    /**
     * @brief Optimize system for maximum performance
     */
    void optimizeForPerformance();

    /**
     * @brief Check if battery is charging
     * @return True if charging
     */
    bool isCharging() const;

    /**
     * @brief Get battery temperature
     * @return Temperature in Celsius
     */
    float getBatteryTemperature() const;

    /**
     * @brief Enable thermal throttling
     * @param enabled Enable thermal throttling
     */
    void setThermalThrottling(bool enabled);

    /**
     * @brief Generate battery report
     * @return Formatted battery report
     */
    String generateBatteryReport() const;

private:
    BatteryStats stats;
    BatteryHealth health;
    BatteryMode currentMode;
    PowerProfile currentProfile;
    std::vector<PowerProfile> powerProfiles;
    std::vector<BatteryAlert> alerts;

    bool initialized;
    bool automaticPowerSaving;
    bool thermalThrottlingEnabled;
    unsigned long lastUpdateTime;
    unsigned long lastCalibrationTime;

    // Historical data for prediction
    std::vector<float> batteryHistory;
    std::vector<unsigned long> timeHistory;
    static const int MAX_HISTORY_SIZE = 1440; // 24 hours at 1-minute intervals

    /**
     * @brief Update battery statistics
     */
    void updateBatteryStats();

    /**
     * @brief Update battery health estimation
     */
    void updateBatteryHealth();

    /**
     * @brief Apply optimizations for current mode
     */
    void applyModeOptimizations();

    /**
     * @brief Check battery alerts
     */
    void checkBatteryAlerts();

    /**
     * @brief Apply thermal throttling if needed
     */
    void applyThermalThrottling();

    /**
     * @brief Predict battery drain rate
     * @return Drain rate in %/hour
     */
    float predictDrainRate() const;

    /**
     * @brief Get default power profiles
     */
    void initializeDefaultProfiles();

    /**
     * @brief Estimate battery temperature
     * @return Estimated temperature
     */
    float estimateBatteryTemperature() const;

    /**
     * @brief Measure current power consumption
     * @return Power consumption in mW
     */
    float measurePowerConsumption() const;

    /**
     * @brief Optimize power profile for given constraints
     * @param targetPower Target power consumption in mW
     * @return Optimized power profile
     */
    PowerProfile optimizeProfileForPower(float targetPower) const;
};

/**
 * @brief Smart battery manager with automatic optimization
 */
class SmartBatteryManager {
public:
    SmartBatteryManager(BatteryOptimizer& optimizer) : optimizer(optimizer) {}

    /**
     * @brief Begin smart battery management
     */
    void begin();

    /**
     * @brief Update smart battery management
     */
    void update();

    /**
     * @brief Set user preferences
     * @param prioritizeBatteryLife True to prioritize battery life
     */
    void setUserPreferences(bool prioritizeBatteryLife);

private:
    BatteryOptimizer& optimizer;
    bool prioritizeBatteryLife;
    unsigned long lastOptimizationTime;

    /**
     * @brief Auto-adjust settings based on usage patterns
     */
    void autoAdjustSettings();

    /**
     * @brief Learn user usage patterns
     */
    void learnUsagePatterns();
};

#endif // BATTERY_OPTIMIZER_H