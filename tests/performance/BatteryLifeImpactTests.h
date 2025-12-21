/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                BATTERY LIFE IMPACT TESTING FRAMEWORK                        ║
 * ║                   AAA Quality Power Efficiency Validation                    ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Comprehensive battery consumption analysis and optimization testing      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once

#include <Arduino.h>
#include <vector>
#include <string>
#include <chrono>
#include <map>
#include <functional>
#include "TestFramework.h"

// =============================================================================
// BATTERY TESTING CONFIGURATION
// =============================================================================

/**
 * @brief Battery testing configuration
 */
struct BatteryTestConfig {
    // Battery specifications (M5Stack Core2)
    float batteryCapacity = 500.0f;      // mAh
    float nominalVoltage = 3.7f;        // V
    float cutoffVoltage = 3.0f;         // V
    float chargingVoltage = 5.0f;       // V

    // Power consumption thresholds (AAA quality)
    float maxIdleConsumption = 10.0f;   // mA
    float maxMenuConsumption = 50.0f;   // mA
    float maxGameConsumption = 200.0f;  // mA
    float maxStressConsumption = 300.0f; // mA

    // Battery life requirements
    float minIdleBatteryLife = 48.0f;   // hours
    float minMenuBatteryLife = 10.0f;   // hours
    float minGameBatteryLife = 4.0f;    // hours
    float minStandbyBatteryLife = 72.0f; // hours

    // Testing parameters
    int sampleInterval = 1000;          // milliseconds
    int stabilityWindow = 10;           // seconds
    float accuracyThreshold = 5.0f;     // percentage
    bool enableAcceleratedTesting = true;
    float accelerationFactor = 60.0f;    // 60x speed for testing

    // Environmental factors
    float testTemperature = 25.0f;      // °C
    float temperatureTolerance = 5.0f;  // °C
    bool enableTemperatureCompensation = true;
};

/**
 * @brief Power consumption snapshot
 */
struct PowerSnapshot {
    std::chrono::milliseconds timestamp;
    float voltage;                      // V
    float current;                      // mA
    float power;                        // mW
    float temperature;                  // °C
    float batteryPercentage;            // 0-100%
    std::string currentState;            // idle, menu, game, charging
    std::map<std::string, float> componentPower; // per-component power
};

/**
 * @brief Battery discharge profile
 */
struct DischargeProfile {
    std::string testName;
    std::vector<PowerSnapshot> snapshots;
    std::chrono::milliseconds startTime;
    std::chrono::milliseconds endTime;
    float initialVoltage;
    float finalVoltage;
    float averageCurrent;
    float peakCurrent;
    float totalEnergyConsumed;          // mWh
    float estimatedBatteryLife;         // hours
    std::map<std::string, float> componentEnergy;
};

/**
 * @brief Power efficiency metrics
 */
struct PowerEfficiencyMetrics {
    // Battery life estimates
    float idleBatteryLife = 0.0f;       // hours
    float menuBatteryLife = 0.0f;       // hours
    float gameBatteryLife = 0.0f;       // hours
    float standbyBatteryLife = 0.0f;     // hours

    // Power consumption
    float averagePowerConsumption = 0.0f; // mW
    float peakPowerConsumption = 0.0f;    // mW
    float idlePowerConsumption = 0.0f;    // mW
    float activePowerConsumption = 0.0f;  // mW

    // Efficiency ratios
    float displayEfficiency = 0.0f;     // mW per nits
    float cpuEfficiency = 0.0f;         // mW per MHz
    float audioEfficiency = 0.0f;       // mW per dB
    float hapticEfficiency = 0.0f;      // mW per intensity

    // Quality assessment
    float overallEfficiencyScore = 0.0f; // 0-100
    bool meetsAAAStandards = false;
    std::vector<std::string> inefficiencies;
    std::vector<std::string> recommendations;
};

/**
 * @brief Battery stress test results
 */
struct BatteryStressResults {
    std::string testName;
    std::chrono::milliseconds duration;
    float maxTemperature;
    float maxCurrentDraw;
    float voltageDrop;
    bool thermalThrottlingDetected;
    bool lowVoltageShutdown;
    bool batteryProtectionTriggered;
    std::vector<std::string> stressEvents;
    PowerEfficiencyMetrics efficiency;
};

// =============================================================================
// BATTERY LIFE TESTING FRAMEWORK
// =============================================================================

class BatteryLifeImpactTester {
private:
    BatteryTestConfig config;
    std::vector<DischargeProfile> dischargeProfiles;
    std::vector<BatteryStressResults> stressResults;
    PowerEfficiencyMetrics currentMetrics;
    bool isTesting = false;

    // Real-time monitoring
    std::vector<PowerSnapshot> currentSnapshots;
    std::chrono::milliseconds testStartTime;
    std::chrono::milliseconds lastSampleTime;
    float baselineVoltage = 0.0f;
    float baselineCurrent = 0.0f;

    // Component power tracking
    std::map<std::string, float> componentPowerConsumption;
    std::map<std::string, std::chrono::milliseconds> componentActiveTime;

public:
    BatteryLifeImpactTester();

    // =============================================================================
    // INITIALIZATION AND CONFIGURATION
    // =============================================================================

    /**
     * @brief Initialize battery tester
     * @param config Test configuration
     * @return True if initialization successful
     */
    bool initialize(const BatteryTestConfig& config = BatteryTestConfig{});

    /**
     * @brief Calibrate battery measurements
     * @return True if calibration successful
     */
    bool calibrateBattery();

    /**
     * @brief Set test configuration
     * @param newConfig New configuration
     */
    void setConfig(const BatteryTestConfig& newConfig) { config = newConfig; }

    /**
     * @brief Get current configuration
     * @return Current configuration
     */
    const BatteryTestConfig& getConfig() const { return config; }

    // =============================================================================
    // BATTERY MONITORING
    // =============================================================================

    /**
     * @brief Start battery monitoring
     */
    void startMonitoring();

    /**
     * @brief Stop battery monitoring
     */
    void stopMonitoring();

    /**
     * @brief Take power snapshot
     * @return Current power snapshot
     */
    PowerSnapshot takeSnapshot();

    /**
     * @brief Get real-time battery metrics
     * @return Current battery metrics
     */
    std::map<std::string, float> getRealTimeMetrics();

    /**
     * @brief Estimate remaining battery life
     * @return Estimated hours remaining
     */
    float estimateRemainingBatteryLife();

    // =============================================================================
    // DISCHARGE PROFILE TESTING
    // =============================================================================

    /**
     * @brief Run idle discharge test
     * @param duration Test duration in minutes
     * @return Discharge profile
     */
    DischargeProfile runIdleDischargeTest(int durationMinutes = 60);

    /**
     * @brief Run menu navigation discharge test
     * @param duration Test duration in minutes
     * @return Discharge profile
     */
    DischargeProfile runMenuDischargeTest(int durationMinutes = 30);

    /**
     * @brief Run gaming discharge test
     * @param gameName Game to test
     * @param duration Test duration in minutes
     * @return Discharge profile
     */
    DischargeProfile runGamingDischargeTest(const std::string& gameName, int durationMinutes = 30);

    /**
     * @brief Run mixed usage discharge test
     * @param scenario Usage scenario definition
     * @return Discharge profile
     */
    DischargeProfile runMixedUsageTest(const std::map<std::string, int>& scenario);

    /**
     * @brief Run standby discharge test
     * @param duration Test duration in hours
     * @return Discharge profile
     */
    DischargeProfile runStandbyDischargeTest(int durationHours = 8);

    // =============================================================================
    // POWER EFFICIENCY TESTING
    // =============================================================================

    /**
     * @brief Test display power efficiency
     * @return Display efficiency metrics
     */
    PowerEfficiencyMetrics testDisplayEfficiency();

    /**
     * @brief Test CPU power efficiency
     * @return CPU efficiency metrics
     */
    PowerEfficiencyMetrics testCPUEfficiency();

    /**
     * @brief Test audio power efficiency
     * @return Audio efficiency metrics
     */
    PowerEfficiencyMetrics testAudioEfficiency();

    /**
     * @brief Test haptic power efficiency
     * @return Haptic efficiency metrics
     */
    PowerEfficiencyMetrics testHapticEfficiency();

    /**
     * @brief Test wireless module efficiency
     * @return Wireless efficiency metrics
     */
    PowerEfficiencyMetrics testWirelessEfficiency();

    /**
     * @brief Run comprehensive efficiency analysis
     * @return Complete efficiency metrics
     */
    PowerEfficiencyMetrics runEfficiencyAnalysis();

    // =============================================================================
    // BATTERY STRESS TESTING
    // =============================================================================

    /**
     * @brief Run maximum load stress test
     * @param duration Test duration in minutes
     * @return Stress test results
     */
    BatteryStressResults runMaximumLoadTest(int durationMinutes = 30);

    /**
     * @brief Run thermal stress test
     * @param targetTemperature Target temperature in °C
     * @return Stress test results
     */
    BatteryStressResults runThermalStressTest(float targetTemperature = 60.0f);

    /**
     * @brief Run low voltage stress test
     * @param targetVoltage Target voltage in V
     * @return Stress test results
     */
    BatteryStressResults runLowVoltageStressTest(float targetVoltage = 3.2f);

    /**
     * @brief Run rapid charge/discharge cycling test
     * @param cycles Number of cycles
     * @return Stress test results
     */
    BatteryStressResults runCyclingStressTest(int cycles = 100);

    /**
     * @brief Run intermittent load stress test
     * @param pattern Load pattern definition
     * @param duration Test duration in minutes
     * @return Stress test results
     */
    BatteryStressResults runIntermittentLoadTest(const std::vector<std::pair<int, float>>& pattern, int durationMinutes);

    // =============================================================================
    // GAME-SPECIFIC BATTERY TESTING
    // =============================================================================

    /**
     * @brief Test battery impact of all games
     * @return Map of game names to battery impact
     */
    std::map<std::string, DischargeProfile> testAllGamesBatteryImpact();

    /**
     * @brief Compare battery efficiency between games
     * @return Comparison results
     */
    std::map<std::string, float> compareGameBatteryEfficiency();

    /**
     * @brief Identify battery-intensive game features
     * @return List of battery-intensive features
     */
    std::vector<std::string> identifyBatteryIntensiveFeatures();

    // =============================================================================
    // COMPONENT POWER ANALYSIS
    // =============================================================================

    /**
     * @brief Analyze display power consumption
     * @return Display power analysis
     */
    std::map<std::string, float> analyzeDisplayPower();

    /**
     * @brief Analyze processor power consumption
     * @return Processor power analysis
     */
    std::map<std::string, float> analyzeProcessorPower();

    /**
     * @brief Analyze audio system power consumption
     * @return Audio power analysis
     */
    std::map<std::string, float> analyzeAudioPower();

    /**
     * @brief Analyze haptic system power consumption
     * @return Haptic power analysis
     */
    std::map<std::string, float> analyzeHapticPower();

    /**
     * @brief Analyze wireless module power consumption
     * @return Wireless power analysis
     */
    std::map<std::string, float> analyzeWirelessPower();

    // =============================================================================
    // BATTERY OPTIMIZATION TESTING
    // =============================================================================

    /**
     * @brief Test power saving features
     * @return Power saving test results
     */
    bool testPowerSavingFeatures();

    /**
     * @brief Test adaptive brightness impact
     * @return Brightness optimization results
     */
    float testAdaptiveBrightnessImpact();

    /**
     * @brief Test CPU frequency scaling impact
     * @return CPU scaling results
     */
    float testCPUFrequencyScalingImpact();

    /**
     * @brief Test sleep mode effectiveness
     * @return Sleep mode test results
     */
    bool testSleepModeEffectiveness();

    /**
     * @brief Generate battery optimization recommendations
     * @return List of recommendations
     */
    std::vector<std::string> generateOptimizationRecommendations();

    // =============================================================================
    // REPORTING AND ANALYSIS
    // =============================================================================

    /**
     * @brief Generate battery life report
     * @return Formatted battery report
     */
    std::string generateBatteryLifeReport();

    /**
     * @brief Generate power efficiency report
     * @return Formatted efficiency report
     */
    std::string generatePowerEfficiencyReport();

    /**
     * @brief Generate battery stress test report
     * @return Formatted stress test report
     */
    std::string generateStressTestReport();

    /**
     * @brief Calculate battery life projections
     * @param usagePattern User usage pattern
     * @return Projected battery life
     */
    float calculateBatteryLifeProjection(const std::map<std::string, float>& usagePattern);

    /**
     * @brief Check AAA power efficiency standards
     * @return True if standards met
     */
    bool meetsAAAPowerStandards();

    // =============================================================================
    // UTILITY METHODS
    // =============================================================================

    /**
     * @brief Get current battery metrics
     * @return Current metrics
     */
    const PowerEfficiencyMetrics& getCurrentMetrics() const { return currentMetrics; }

    /**
     * @brief Get all discharge profiles
     * @return Vector of profiles
     */
    const std::vector<DischargeProfile>& getDischargeProfiles() const { return dischargeProfiles; }

    /**
     * @brief Get stress test results
     * @return Vector of stress results
     */
    const std::vector<BatteryStressResults>& getStressResults() const { return stressResults; }

    /**
     * @brief Is battery testing active
     * @return True if testing in progress
     */
    bool isTestActive() const { return isTesting; }

private:
    // =============================================================================
    // INTERNAL METHODS
    =============================================================================

    void initializePowerMonitoring();
    void startPowerSampling();
    void stopPowerSampling();
    float measureBatteryVoltage();
    float measureBatteryCurrent();
    float measureBatteryTemperature();
    float calculatePowerConsumption();

    void updateComponentPowerTracking(const std::string& component, float power);
    void recordPowerSnapshot(const std::string& state);
    void applyTemperatureCompensation();

    DischargeProfile createDischargeProfile(const std::string& name, const std::vector<PowerSnapshot>& snapshots);
    PowerEfficiencyMetrics calculateEfficiencyMetrics(const DischargeProfile& profile);

    bool validateBatteryConditions();
    bool checkThermalLimits();
    bool checkVoltageLimits();
};

// =============================================================================
// BATTERY TESTING MACROS
// =============================================================================

#define BATTERY_LIFE_TEST(name, description, duration) \
    PERFORMANCE_TEST(name, description, []() -> TestResult { \
        BatteryLifeImpactTester tester; \
        tester.initialize(); \
        DischargeProfile profile = tester.runIdleDischargeTest(duration); \
        float batteryLife = tester.estimateRemainingBatteryLife(); \
        return TEST_ASSERT_GREATER(4.0f, batteryLife, "Battery life should exceed 4 hours"); \
    })

#define POWER_EFFICIENCY_TEST(name, description, threshold) \
    PERFORMANCE_TEST(name, description, []() -> TestResult { \
        BatteryLifeImpactTester tester; \
        tester.initialize(); \
        PowerEfficiencyMetrics metrics = tester.runEfficiencyAnalysis(); \
        return TEST_ASSERT_GREATER(threshold, metrics.overallEfficiencyScore, "Power efficiency should meet threshold"); \
    })

#define BATTERY_STRESS_TEST(name, description, duration) \
    STRESS_TEST(name, description, []() -> TestResult { \
        BatteryLifeImpactTester tester; \
        tester.initialize(); \
        BatteryStressResults results = tester.runMaximumLoadTest(duration); \
        return TEST_ASSERT_FALSE(results.batteryProtectionTriggered, "Battery protection should not trigger under normal stress"); \
    })

// =============================================================================
// TEST REGISTRATION
// =============================================================================

// Battery life tests
BATTERY_LIFE_TEST(Idle_Battery_Life, "Test battery life during idle state", 60)
BATTERY_LIFE_TEST(Menu_Battery_Life, "Test battery life during menu navigation", 30)
BATTERY_LIFE_TEST(Game_Battery_Life, "Test battery life during gameplay", 30)
BATTERY_LIFE_TEST(Standby_Battery_Life, "Test battery life during standby", 120)

// Power efficiency tests
POWER_EFFICIENCY_TEST(Display_Power_Efficiency, "Test display power efficiency", 80.0f)
POWER_EFFICIENCY_TEST(CPU_Power_Efficiency, "Test CPU power efficiency", 85.0f)
POWER_EFFICIENCY_TEST(Audio_Power_Efficiency, "Test audio system power efficiency", 75.0f)
POWER_EFFICIENCY_TEST(Haptic_Power_Efficiency, "Test haptic system power efficiency", 80.0f)
POWER_EFFICIENCY_TEST(Overall_Power_Efficiency, "Test overall system power efficiency", 85.0f)

// Battery stress tests
BATTERY_STRESS_TEST(Maximum_Load_Stress, "Test battery under maximum load", 30)
BATTERY_STRESS_TEST(Thermal_Stress_Battery, "Test battery under thermal stress", 60)
BATTERY_STRESS_TEST(Low_Voltage_Stress, "Test battery under low voltage conditions", 45)
BATTERY_STRESS_TEST(Rapid_Cycling_Stress, "Test battery rapid charge/discharge cycling", 60)

// Power management tests
INTEGRATION_TEST(Power_Saving_Features, "Test power saving features effectiveness")
INTEGRATION_TEST(Adaptive_Brightness_Test, "Test adaptive brightness power savings")
INTEGRATION_TEST(CPU_Frequency_Scaling, "Test CPU frequency scaling impact on battery")
INTEGRATION_TEST(Sleep_Mode_Effectiveness, "Test sleep mode power savings")
INTEGRATION_TEST(Battery_Calibration, "Test battery calibration accuracy")

// Game-specific battery tests
INTEGRATION_TEST(TicTacToe_Battery_Impact, "Test battery impact of TicTacToe game")
INTEGRATION_TEST(Snake_Battery_Impact, "Test battery impact of Snake game")
INTEGRATION_TEST(Tetris_Battery_Impact, "Test battery impact of Tetris game")
INTEGRATION_TEST(TiltMaze_Battery_Impact, "Test battery impact of TiltMaze game")
INTEGRATION_TEST(Menu_Transition_Battery, "Test battery impact of menu transitions")

// Component power analysis tests
PERFORMANCE_TEST(Display_Power_Analysis, "Analyze display power consumption patterns")
PERFORMANCE_TEST(Processor_Power_Analysis, "Analyze processor power consumption patterns")
PERFORMANCE_TEST(Audio_Power_Analysis, "Analyze audio system power consumption")
PERFORMANCE_TEST(Haptic_Power_Analysis, "Analyze haptic system power consumption")
PERFORMANCE_TEST(Wireless_Power_Analysis, "Analyze wireless module power consumption")

// Battery optimization tests
INTEGRATION_TEST(Battery_Optimization_Recommendations, "Test battery optimization recommendations")
INTEGRATION_TEST(Power_Profile_Optimization, "Test power profile optimization")
INTEGRATION_TEST(Energy_Harvesting_Test, "Test energy harvesting techniques")

#endif // BATTERY_LIFE_IMPACT_TESTS_H