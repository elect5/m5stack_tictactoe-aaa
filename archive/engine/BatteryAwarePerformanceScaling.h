/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                BATTERY-AWARE PERFORMANCE SCALING                           ║
 * ║          M5Stack AAA Game Engine - Intelligent Power Management            ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Intelligent battery monitoring with voltage and current sensing          ║
 * ║  • Predictive battery life estimation based on usage patterns              ║
 * ║  • Dynamic performance scaling to maximize battery life                    ║
 * ║  • Power-aware resource allocation and scheduling                         ║
 * ║  • Battery degradation tracking and health monitoring                      ║
 * ║  • Adaptive charging management and thermal protection                    ║
 * ║  • User-configurable power profiles (Gaming, Balanced, Endurance)         ║
 * ║  • Real-time power consumption monitoring                                ║
 * ║  • Automatic low-battery game state preservation                          ║
 * ║  • Smart background processing to minimize power drain                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef BATTERY_AWARE_PERFORMANCE_SCALING_H
#define BATTERY_AWARE_PERFORMANCE_SCALING_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <functional>
#include <esp_timer.h>
#include <esp_sleep.h>

/**
 * @brief Power profile types
 */
enum PowerProfile {
    PROFILE_PERFORMANCE = 0,        // Maximum performance, higher battery drain
    PROFILE_BALANCED,              // Balanced performance and battery life
    PROFILE_ENDURANCE,             // Extended battery life, reduced performance
    PROFILE_ULTRA_ENDURANCE,       // Maximum battery savings
    PROFILE_CUSTOM                 // User-defined profile
};

/**
 * @brief Battery health status
 */
enum BatteryHealth {
    HEALTH_EXCELLENT = 0,          // Battery in excellent condition
    HEALTH_GOOD,                   // Battery in good condition
    HEALTH_FAIR,                   // Battery in fair condition
    HEALTH_POOR,                   // Battery in poor condition
    HEALTH_CRITICAL                // Battery in critical condition
};

/**
 * @brief Charging status
 */
enum ChargingStatus {
    CHARGING_DISCONNECTED = 0,     // Not charging
    CHARGING_SLOW,                 // Slow charging
    CHARGING_STANDARD,             // Standard charging
    CHARGING_FAST,                 // Fast charging
    CHARGING_COMPLETE              // Charging complete
};

/**
 * @brief Power management strategy
 */
enum PowerStrategy {
    STRATEGY_AGGRESSIVE = 0,       // Aggressive power saving
    STRATEGY_BALANCED,             // Balanced approach
    STRATEGY_PERFORMANCE,          // Performance focused
    STRATEGY_ADAPTIVE              // Adaptive based on usage
};

/**
 * @brief Battery metrics
 */
struct BatteryMetrics {
    float voltage;                  // Battery voltage (V)
    float current;                  // Battery current (A)
    float temperature;              // Battery temperature (°C)
    float percentage;               // Battery percentage (0-100)
    float capacity;                 // Current capacity (mAh)
    float designCapacity;           // Design capacity (mAh)
    BatteryHealth health;           // Battery health status
    ChargingStatus charging;        // Charging status
    int cycleCount;                 // Charge/discharge cycles
    unsigned long lastChargeTime;   // Last full charge time
    float estimatedRuntime;         // Estimated runtime (hours)
    float powerConsumption;         // Current power consumption (W)

    BatteryMetrics() : voltage(0.0f), current(0.0f), temperature(25.0f),
                      percentage(0.0f), capacity(0.0f), designCapacity(0.0f),
                      health(HEALTH_GOOD), charging(CHARGING_DISCONNECTED),
                      cycleCount(0), lastChargeTime(0), estimatedRuntime(0.0f),
                      powerConsumption(0.0f) {}
};

/**
 * @brief Performance scaling settings
 */
struct ScalingSettings {
    int maxFPS;                     // Maximum FPS
    int minFPS;                     // Minimum FPS
    int cpuFrequency;               // CPU frequency (MHz)
    float renderScale;              // Render scale factor (0.1-1.0)
    int maxParticles;               // Maximum particles
    int maxAnimations;              // Maximum animations
    bool enablePostProcessing;      // Enable post-processing effects
    bool enableHighQualityShaders;  // Enable high-quality shaders
    float frameTimeTarget;          // Target frame time (ms)
    int backgroundTaskInterval;     // Background task interval (ms)
    bool enableDynamicScaling;      // Enable dynamic scaling

    ScalingSettings() : maxFPS(60), minFPS(30), cpuFrequency(240), renderScale(1.0f),
                       maxParticles(100), maxAnimations(50), enablePostProcessing(true),
                       enableHighQualityShaders(true), frameTimeTarget(16.67f),
                       backgroundTaskInterval(100), enableDynamicScaling(true) {}
};

/**
 * @brief Power profile definition
 */
struct PowerProfile {
    const char* name;              // Profile name
    ScalingSettings settings;       // Performance settings
    PowerStrategy strategy;         // Power management strategy
    float batteryThreshold;         // Battery percentage threshold
    bool adaptiveEnabled;           // Enable adaptive scaling

    PowerProfile() : name("Default"), strategy(STRATEGY_BALANCED),
                    batteryThreshold(20.0f), adaptiveEnabled(true) {}
};

/**
 * @brief Power consumption statistics
 */
struct PowerStats {
    float averageConsumption;       // Average power consumption (W)
    float peakConsumption;          // Peak power consumption (W)
    float idleConsumption;          // Idle power consumption (W)
    float gamingConsumption;        // Gaming power consumption (W)
    float batteryDrainRate;         // Battery drain rate (%/hour)
    unsigned long uptime;           // System uptime (seconds)
    unsigned long gamingTime;       // Gaming time (seconds)
    unsigned long idleTime;         // Idle time (seconds)
    float efficiency;               // Power efficiency score (0-1)

    PowerStats() : averageConsumption(0.0f), peakConsumption(0.0f), idleConsumption(0.0f),
                   gamingConsumption(0.0f), batteryDrainRate(0.0f), uptime(0), gamingTime(0),
                   idleTime(0), efficiency(1.0f) {}
};

/**
 * @brief Battery-aware performance scaling system
 */
class BatteryAwarePerformanceScaling {
public:
    /**
     * @brief Construct battery-aware performance scaling system
     */
    BatteryAwarePerformanceScaling();

    /**
     * @brief Destructor - cleanup resources
     */
    ~BatteryAwarePerformanceScaling();

    /**
     * @brief Initialize battery-aware performance scaling
     * @return True if successful
     */
    bool initialize();

    /**
     * @brief Update battery metrics and apply scaling
     * @param isGaming Currently gaming (affects scaling)
     */
    void update(bool isGaming = false);

    /**
     * @brief Get current battery metrics
     * @return Battery metrics
     */
    const BatteryMetrics& getBatteryMetrics() const;

    /**
     * @brief Get current power statistics
     * @return Power statistics
     */
    const PowerStats& getPowerStats() const;

    /**
     * @brief Set power profile
     * @param profile Power profile to use
     */
    void setPowerProfile(PowerProfile profile);

    /**
     * @brief Set custom power profile
     * @param profile Custom profile definition
     */
    void setCustomProfile(const PowerProfile& profile);

    /**
     * @brief Get current performance settings
     * @return Current scaling settings
     */
    const ScalingSettings& getCurrentSettings() const;

    /**
     * @brief Get estimated battery runtime
     * @return Estimated runtime in hours
     */
    float getEstimatedRuntime() const;

    /**
     * @brief Get battery health assessment
     * @return Battery health status
     */
    BatteryHealth getBatteryHealth() const;

    /**
     * @brief Check if battery is low
     * @param threshold Low battery threshold percentage
     * @return True if battery is low
     */
    bool isBatteryLow(float threshold = 20.0f) const;

    /**
     * @brief Check if system should enter power saving mode
     * @return True if power saving is recommended
     */
    bool shouldEnablePowerSaving() const;

    /**
     * @brief Enable/disable adaptive scaling
     * @param enabled Enable adaptive scaling
     */
    void setAdaptiveScaling(bool enabled);

    /**
     * @brief Set power management strategy
     * @param strategy Power management strategy
     */
    void setPowerStrategy(PowerStrategy strategy);

    /**
     * @brief Apply emergency power saving measures
     */
    void applyEmergencyPowerSaving();

    /**
     * @brief Apply battery conservation mode
     * @param aggressive Enable aggressive conservation
     */
    void applyBatteryConservation(bool aggressive = false);

    /**
     * @brief Optimize for current battery level
     */
    void optimizeForBatteryLevel();

    /**
     * @brief Optimize for charging state
     * @param isCharging Currently charging
     * @param chargingSpeed Charging speed
     */
    void optimizeForCharging(bool isCharging, int chargingSpeed = 0);

    /**
     * @brief Predict battery usage for next N minutes
     * @param minutes Minutes ahead to predict
     * @return Predicted battery percentage
     */
    float predictBatteryUsage(int minutes) const;

    /**
     * @brief Get power consumption breakdown
     * @return Vector of component consumption percentages
     */
    std::vector<std::pair<String, float>> getConsumptionBreakdown() const;

    /**
     * @brief Add power consumption callback
     * @param callback Function to call on power level changes
     */
    void addPowerCallback(std::function<void(float)> callback);

    /**
     * @brief Add low battery warning callback
     * @param callback Function to call on low battery
     */
    void addLowBatteryCallback(std::function<void(float)> callback);

    /**
     * @brief Add charging status callback
     * @param callback Function to call when charging status changes
     */
    void addChargingCallback(std::function<void(ChargingStatus)> callback);

    /**
     * @brief Calibrate battery capacity
     * @param fullChargeVoltage Voltage when fully charged
     * @param emptyChargeVoltage Voltage when empty
     */
    void calibrateBattery(float fullChargeVoltage, float emptyChargeVoltage);

    /**
     * @brief Reset battery statistics
     */
    void resetStatistics();

    /**
     * @brief Generate battery and power report
     * @return Formatted report string
     */
    String generateReport() const;

    /**
     * @brief Enable/disable power monitoring
     * @param enabled Enable power monitoring
     */
    void setPowerMonitoring(bool enabled);

    /**
     * @brief Get battery temperature
     * @return Battery temperature in Celsius
     */
    float getBatteryTemperature() const;

    /**
     * @brief Check if battery temperature is safe
     * @return True if temperature is safe
     */
    bool isBatteryTemperatureSafe() const;

    /**
     * @brief Enable thermal management
     * @param enabled Enable thermal management
     */
    void setThermalManagement(bool enabled);

    /**
     * @brief Get CPU frequency adjustment based on battery
     * @return Recommended CPU frequency (MHz)
     */
    int getRecommendedCPUFrequency() const;

    /**
     * @brief Get render scale adjustment based on battery
     * @return Recommended render scale (0.1-1.0)
     */
    float getRecommendedRenderScale() const;

private:
    BatteryMetrics batteryMetrics;      // Current battery metrics
    PowerStats powerStats;             // Power consumption statistics
    PowerProfile currentProfile;       // Current power profile
    ScalingSettings currentSettings;   // Current performance settings
    PowerStrategy currentStrategy;     // Current power strategy
    bool adaptiveScalingEnabled;       // Adaptive scaling enabled
    bool powerMonitoringEnabled;       // Power monitoring enabled
    bool thermalManagementEnabled;     // Thermal management enabled
    bool initialized;                  // Initialization flag
    unsigned long lastUpdate;          // Last update time
    unsigned long lastMetricsUpdate;   // Last metrics update
    unsigned long lastCalibration;     // Last calibration time

    // Calibration data
    float fullChargeVoltage;           // Voltage at full charge
    float emptyChargeVoltage;          // Voltage at empty charge
    float designCapacity;              // Design battery capacity

    // Callbacks
    std::vector<std::function<void(float)>> powerCallbacks;
    std::vector<std::function<void(float)>> lowBatteryCallbacks;
    std::vector<std::function<void(ChargingStatus)>> chargingCallbacks;

    // History for prediction
    std::vector<float> batteryHistory;    // Battery percentage history
    std::vector<float> consumptionHistory; // Power consumption history
    std::vector<unsigned long> timestampHistory; // Timestamp history

    static const int HISTORY_SIZE = 300;   // 5 minutes at 1-second intervals

    /**
     * @brief Update battery metrics from hardware
     */
    void updateBatteryMetrics();

    /**
     * @brief Update power consumption statistics
     * @param isGaming Currently gaming
     */
    void updatePowerStats(bool isGaming);

    /**
     * @brief Apply performance scaling based on battery level
     */
    void applyPerformanceScaling();

    /**
     * @brief Calculate battery health
     * @return Battery health status
     */
    BatteryHealth calculateBatteryHealth();

    /**
     * @brief Estimate battery runtime
     * @return Estimated runtime in hours
     */
    float estimateRuntime();

    /**
     * @brief Predict power consumption
     * @param minutes Minutes ahead to predict
     * @return Predicted power consumption
     */
    float predictPowerConsumption(int minutes) const;

    /**
     * @brief Get default power profile
     * @param profileType Profile type
     * @return Default power profile
     */
    PowerProfile getDefaultProfile(PowerProfile profileType) const;

    /**
     * @brief Scale performance settings
     * @param scaleFactor Scale factor (0.0-1.0)
     * @return Scaled settings
     */
    ScalingSettings scalePerformanceSettings(float scaleFactor) const;

    /**
     * @brief Trigger power callbacks
     * @param batteryLevel Current battery level
     */
    void triggerPowerCallbacks(float batteryLevel);

    /**
     * @brief Trigger low battery callbacks
     * @param batteryLevel Current battery level
     */
    void triggerLowBatteryCallbacks(float batteryLevel);

    /**
     * @brief Trigger charging callbacks
     * @param chargingStatus Current charging status
     */
    void triggerChargingCallbacks(ChargingStatus chargingStatus);

    /**
     * @brief Update history for prediction
     * @param batteryLevel Current battery level
     * @param consumption Current power consumption
     */
    void updateHistory(float batteryLevel, float consumption);

    /**
     * @brief Analyze usage patterns
     * @return Usage pattern score (0-1)
     */
    float analyzeUsagePatterns() const;

    /**
     * @brief Apply thermal protection
     * @param temperature Current battery temperature
     */
    void applyThermalProtection(float temperature);

    /**
     * @brief Get optimal scaling factor
     * @param batteryLevel Current battery level
     * @param isCharging Currently charging
     * @return Optimal scaling factor (0.0-1.0)
     */
    float getOptimalScalingFactor(float batteryLevel, bool isCharging) const;

    /**
     * @brief Get profile name
     * @param profile Profile type
     * @return Profile name
     */
    const char* getProfileName(PowerProfile profile) const;

    /**
     * @brief Get strategy name
     * @param strategy Power strategy
     * @return Strategy name
     */
    const char* getStrategyName(PowerStrategy strategy) const;

    /**
     * @brief Measure current power consumption
     * @return Power consumption in watts
     */
    float measurePowerConsumption();
};

/**
 * @brief Global battery-aware performance scaling instance
 */
extern BatteryAwarePerformanceScaling* g_batteryPerformanceScaling;

/**
 * @brief Battery performance scaling macros
 */
#define BATTERY_INIT() if (!g_batteryPerformanceScaling->initialize()) { return false; }

#define BATTERY_UPDATE() g_batteryPerformanceScaling->update()

#define BATTERY_UPDATE_GAMING() g_batteryPerformanceScaling->update(true)

#define GET_BATTERY_LEVEL() g_batteryPerformanceScaling->getBatteryMetrics().percentage

#define IS_BATTERY_LOW() g_batteryPerformanceScaling->isBatteryLow()

#define SHOULD_POWER_SAVE() g_batteryPerformanceScaling->shouldEnablePowerSaving()

#define GET_CURRENT_SETTINGS() g_batteryPerformanceScaling->getCurrentSettings()

#define SET_POWER_PROFILE(profile) g_batteryPerformanceScaling->setPowerProfile(profile)

#endif // BATTERY_AWARE_PERFORMANCE_SCALING_H