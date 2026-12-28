/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                HARDWARE FAULT TOLERANCE AND RECOVERY FRAMEWORK                ║
 * ║                   AAA Quality System Resilience Validation                   ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Comprehensive hardware failure detection, tolerance, and recovery testing   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <string>
#include <chrono>
#include <map>
#include <functional>
#include "TestFramework.h"

// =============================================================================
// FAULT TOLERANCE CONFIGURATION
// =============================================================================

/**
 * @brief Fault tolerance testing configuration
 */
struct FaultToleranceConfig {
    // Recovery time requirements (AAA standards)
    int maxDisplayRecoveryTime = 2000;      // ms
    int maxTouchRecoveryTime = 1000;        // ms
    int maxIMURecoveryTime = 500;           // ms
    int maxAudioRecoveryTime = 1000;        // ms
    int maxPowerRecoveryTime = 3000;        // ms
    int maxSystemRecoveryTime = 5000;       // ms

    // Fault injection parameters
    bool enableFaultInjection = true;
    float faultProbability = 0.01f;         // 1% chance per check
    int maxConcurrentFaults = 3;
    bool enableCascadingFaults = true;

    // Watchdog and monitoring
    bool enableHardwareWatchdog = true;
    int watchdogTimeout = 10000;            // ms
    bool enableHealthMonitoring = true;
    int healthCheckInterval = 1000;         // ms

    // Graceful degradation
    bool enableGracefulDegradation = true;
    int maxDegradedFeatures = 2;
    bool requireUserNotification = true;

    // Recovery strategies
    bool enableAutoRecovery = true;
    int maxRecoveryAttempts = 3;
    int recoveryInterval = 2000;            // ms between attempts
    bool enableSafeMode = true;
};

/**
 * @brief Hardware fault type
 */
enum class FaultType {
    NONE = 0,
    DISPLAY_FAILURE,
    TOUCH_FAILURE,
    IMU_FAILURE,
    AUDIO_FAILURE,
    POWER_FAILURE,
    MEMORY_CORRUPTION,
    CPU_OVERHEAT,
    COMMUNICATION_FAILURE,
    SENSOR_CALIBRATION_LOSS,
    BATTERY_CRITICAL,
    SYSTEM_FREEZE,
    WATCHDOG_TIMEOUT
};

/**
 * @brief Fault severity level
 */
enum class FaultSeverity {
    INFO = 0,      // Informational, no impact
    WARNING,       // Minor degradation
    ERROR,         // Significant impact, partial functionality
    CRITICAL,      // Major impact, core functionality affected
    CATASTROPHIC   // System failure, immediate action required
};

/**
 * @brief Fault event data
 */
struct FaultEvent {
    FaultType type;
    FaultSeverity severity;
    std::chrono::milliseconds timestamp;
    std::string description;
    std::string component;
    std::map<std::string, std::string> parameters;
    bool detected = true;
    bool resolved = false;
    std::chrono::milliseconds detectionTime{0};
    std::chrono::milliseconds recoveryTime{0};
    int recoveryAttempts = 0;
};

/**
 * @brief Recovery action
 */
struct RecoveryAction {
    std::string name;
    std::function<bool()> executeFunction;
    int priority;                          // 1-10, lower = higher priority
    int maxAttempts;                       // Maximum retry attempts
    std::chrono::milliseconds delay{0};    // Delay between attempts
    bool requiresUserAction = false;
    std::vector<FaultType> applicableFaults;
};

/**
 * @brief System health status
 */
struct SystemHealthStatus {
    bool displayHealthy = true;
    bool touchHealthy = true;
    bool imuHealthy = true;
    bool audioHealthy = true;
    bool powerHealthy = true;
    bool memoryHealthy = true;
    bool communicationHealthy = true;
    bool temperatureHealthy = true;
    bool batteryHealthy = true;

    float overallHealth = 100.0f;           // 0-100 percentage
    int activeFaults = 0;
    int resolvedFaults = 0;
    std::vector<FaultType> degradedFeatures;
    bool safeModeActive = false;
    std::chrono::milliseconds lastHealthCheck{0};
};

/**
 * @brief Fault tolerance test results
 */
struct FaultToleranceTestResults {
    std::string testName;
    std::vector<FaultEvent> injectedFaults;
    std::vector<FaultEvent> detectedFaults;
    std::vector<RecoveryAction> recoveryActions;
    SystemHealthStatus finalHealth;

    // Performance metrics
    std::chrono::milliseconds totalTestTime{0};
    std::chrono::milliseconds averageRecoveryTime{0};
    std::chrono::milliseconds maxRecoveryTime{0};
    float detectionAccuracy = 0.0f;         // Percentage of faults detected
    float recoverySuccessRate = 0.0f;       // Percentage of successful recoveries
    int falsePositives = 0;                  // Faults detected that weren't injected
    int missedFaults = 0;                    // Injected faults not detected

    // Quality assessment
    float faultToleranceScore = 0.0f;       // 0-100 score
    bool meetsAAAStandards = false;
    std::vector<std::string> criticalFailures;
    std::vector<std::string> recommendations;
};

// =============================================================================
// FAULT TOLERANCE AND RECOVERY FRAMEWORK
// =============================================================================

class FaultToleranceRecoveryTester {
private:
    FaultToleranceConfig config;
    SystemHealthStatus currentHealth;
    std::vector<FaultEvent> faultHistory;
    std::vector<RecoveryAction> recoveryActions;
    std::vector<FaultToleranceTestResults> testResults;
    bool isTesting = false;

    // Fault injection state
    std::vector<FaultType> activeInjectedFaults;
    std::chrono::milliseconds lastFaultInjection{0};
    int currentRecoveryAttempts = 0;

    // Health monitoring
    std::chrono::milliseconds lastHealthCheck{0};
    bool watchdogActive = false;
    std::chrono::milliseconds lastWatchdogReset{0};

    // Degradation tracking
    std::map<FaultType, bool> degradedComponents;
    int degradedFeatureCount = 0;
    bool safeModeEnabled = false;

public:
    FaultToleranceRecoveryTester();

    // =============================================================================
    // INITIALIZATION AND CONFIGURATION
    // =============================================================================

    /**
     * @brief Initialize fault tolerance tester
     * @param config Test configuration
     * @return True if initialization successful
     */
    bool initialize(const FaultToleranceConfig& config = FaultToleranceConfig{});

    /**
     * @brief Set fault tolerance configuration
     * @param newConfig New configuration
     */
    void setConfig(const FaultToleranceConfig& newConfig) { config = newConfig; }

    /**
     * @brief Get current configuration
     * @return Current configuration
     */
    const FaultToleranceConfig& getConfig() const { return config; }

    /**
     * @brief Initialize recovery actions
     */
    void initializeRecoveryActions();

    /**
     * @brief Start health monitoring
     */
    void startHealthMonitoring();

    /**
     * @brief Stop health monitoring
     */
    void stopHealthMonitoring();

    // =============================================================================
    // FAULT INJECTION
    // =============================================================================

    /**
     * @brief Inject hardware fault
     * @param type Fault type
     * @param severity Fault severity
     * @param parameters Fault parameters
     * @return True if fault injected successfully
     */
    bool injectFault(FaultType type, FaultSeverity severity,
                   const std::map<std::string, std::string>& parameters = {});

    /**
     * @brief Inject random fault
     * @return Injected fault type
     */
    FaultType injectRandomFault();

    /**
     * @brief Inject cascading faults
     * @param primaryFault Primary fault type
     * @param cascadeDepth Number of cascading faults
     * @return Vector of injected faults
     */
    std::vector<FaultType> injectCascadingFaults(FaultType primaryFault, int cascadeDepth = 2);

    /**
     * @brief Clear injected faults
     */
    void clearInjectedFaults();

    /**
     * @brief Get active injected faults
     * @return Vector of active fault types
     */
    const std::vector<FaultType>& getActiveFaults() const { return activeInjectedFaults; }

    // =============================================================================
    // FAULT DETECTION
    // =============================================================================

    /**
     * @brief Run comprehensive fault detection
     * @return Detected faults
     */
    std::vector<FaultEvent> detectFaults();

    /**
     * @brief Detect display faults
     * @return Display fault events
     */
    std::vector<FaultEvent> detectDisplayFaults();

    /**
     * @brief Detect touch screen faults
     * @return Touch screen fault events
     */
    std::vector<FaultEvent> detectTouchFaults();

    /**
     * @brief Detect IMU faults
     * @return IMU fault events
     */
    std::vector<FaultEvent> detectIMUFaults();

    /**
     * @brief Detect audio system faults
     * @return Audio fault events
     */
    std::vector<FaultEvent> detectAudioFaults();

    /**
     * @brief Detect power management faults
     * @return Power fault events
     */
    std::vector<FaultEvent> detectPowerFaults();

    /**
     * @brief Detect memory faults
     * @return Memory fault events
     */
    std::vector<FaultEvent> detectMemoryFaults();

    /**
     * @brief Detect communication faults
     * @return Communication fault events
     */
    std::vector<FaultEvent> detectCommunicationFaults();

    /**
     * @brief Detect thermal faults
     * @return Thermal fault events
     */
    std::vector<FaultEvent> detectThermalFaults();

    // =============================================================================
    // RECOVERY MECHANISMS
    // =============================================================================

    /**
     * @brief Execute recovery actions
     * @param faults Faults to recover from
     * @return Recovery success status
     */
    bool executeRecovery(const std::vector<FaultEvent>& faults);

    /**
     * @brief Attempt automatic recovery
     * @param fault Fault to recover from
     * @return Recovery success status
     */
    bool attemptAutoRecovery(const FaultEvent& fault);

    /**
     * @brief Execute safe mode recovery
     * @return Safe mode activation success
     */
    bool activateSafeMode();

    /**
     * @brief Deactivate safe mode
     * @return Deactivation success
     */
    bool deactivateSafeMode();

    /**
     * @brief Perform graceful degradation
     * @param criticality Level of degradation needed
     * @return Degradation success
     */
    bool performGracefulDegradation(int criticality);

    /**
     * @brief Reset hardware component
     * @param component Component to reset
     * @return Reset success
     */
    bool resetHardwareComponent(const std::string& component);

    // =============================================================================
    // SYSTEM RECOVERY TESTING
    // =============================================================================

    /**
     * @brief Run display fault tolerance test
     * @return Display fault tolerance results
     */
    FaultToleranceTestResults testDisplayFaultTolerance();

    /**
     * @brief Run touch system fault tolerance test
     * @return Touch fault tolerance results
     */
    FaultToleranceTestResults testTouchFaultTolerance();

    /**
     * @brief Run IMU fault tolerance test
     * @return IMU fault tolerance results
     */
    FaultToleranceTestResults testIMUFaultTolerance();

    /**
     * @brief Run audio system fault tolerance test
     * @return Audio fault tolerance results
     */
    FaultToleranceTestResults testAudioFaultTolerance();

    /**
     * @brief Run power management fault tolerance test
     * @return Power fault tolerance results
     */
    FaultToleranceTestResults testPowerFaultTolerance();

    /**
     * @brief Run memory fault tolerance test
     * @return Memory fault tolerance results
     */
    FaultToleranceTestResults testMemoryFaultTolerance();

    // =============================================================================
    // COMPREHENSIVE TESTING
    // =============================================================================

    /**
     * @brief Run complete fault tolerance test suite
     * @return Complete test results
     */
    FaultToleranceTestResults runCompleteFaultToleranceTest();

    /**
     * @brief Run cascading failure test
     * @param primaryFault Primary fault to start cascade
     * @return Cascading failure test results
     */
    FaultToleranceTestResults runCascadingFailureTest(FaultType primaryFault);

    /**
     * @brief Run system recovery stress test
     * @param duration Test duration in minutes
     * @return Stress test results
     */
    FaultToleranceTestResults runRecoveryStressTest(int duration = 30);

    /**
     * @brief Run watchdog functionality test
     * @return Watchdog test results
     */
    FaultToleranceTestResults runWatchdogTest();

    /**
     * @brief Run safe mode functionality test
     * @return Safe mode test results
     */
    FaultToleranceTestResults runSafeModeTest();

    // =============================================================================
    // HEALTH MONITORING
    // =============================================================================

    /**
     * @brief Perform health check
     * @return Current system health status
     */
    SystemHealthStatus performHealthCheck();

    /**
     * @brief Monitor system health continuously
     */
    void monitorSystemHealth();

    /**
     * @brief Get current health status
     * @return Current health status
     */
    const SystemHealthStatus& getCurrentHealth() const { return currentHealth; }

    /**
     * @brief Check if system is in safe mode
     * @return True if safe mode is active
     */
    bool isSafeModeActive() const { return safeModeEnabled; }

    /**
     * @brief Get degraded features
     * @return Vector of degraded feature types
     */
    std::vector<FaultType> getDegradedFeatures() const;

    // =============================================================================
    // WATCHDOG FUNCTIONALITY
    // =============================================================================

    /**
     * @brief Initialize hardware watchdog
     * @return True if initialization successful
     */
    bool initializeWatchdog();

    /**
     * @brief Reset watchdog timer
     */
    void resetWatchdog();

    /**
     * @brief Check watchdog status
     * @return True if watchdog is active
     */
    bool isWatchdogActive() const { return watchdogActive; }

    /**
     * @brief Test watchdog timeout handling
     * @return Watchdog test results
     */
    bool testWatchdogTimeout();

    // =============================================================================
    // ANALYSIS AND REPORTING
    // =============================================================================

    /**
     * @brief Analyze fault tolerance performance
     * @param results Test results
     * @return Performance analysis
     */
    std::map<std::string, float> analyzeFaultTolerancePerformance(const FaultToleranceTestResults& results);

    /**
     * @brief Calculate fault tolerance score
     * @param results Test results
     * @return Score (0-100)
     */
    float calculateFaultToleranceScore(const FaultToleranceTestResults& results);

    /**
     * @brief Identify critical failure points
     * @return List of critical failure points
     */
    std::vector<std::string> identifyCriticalFailurePoints();

    /**
     * @brief Generate fault tolerance report
     * @param results Test results
     * @return Formatted report
     */
    std::string generateFaultToleranceReport(const FaultToleranceTestResults& results);

    /**
     * @brief Check AAA fault tolerance standards
     * @param results Test results
     * @return True if AAA compliant
     */
    bool meetsAAAFaultToleranceStandards(const FaultToleranceTestResults& results);

    /**
     * @brief Get recovery recommendations
     * @return List of recovery recommendations
     */
    std::vector<std::string> getRecoveryRecommendations();

    // =============================================================================
    // UTILITY METHODS
    // =============================================================================

    /**
     * @brief Get fault history
     * @return Vector of fault events
     */
    const std::vector<FaultEvent>& getFaultHistory() const { return faultHistory; }

    /**
     * @brief Get test results
     * @return Vector of test results
     */
    const std::vector<FaultToleranceTestResults>& getTestResults() const { return testResults; }

    /**
     * @brief Clear fault history
     */
    void clearFaultHistory() { faultHistory.clear(); }

    /**
     * @brief Is fault tolerance testing active
     * @return True if testing in progress
     */
    bool isTestActive() const { return isTesting; }

    /**
     * @brief Fault type to string conversion
     * @param type Fault type
     * @return String representation
     */
    static std::string faultTypeToString(FaultType type);

    /**
     * @brief Severity to string conversion
     * @param severity Fault severity
     * @return String representation
     */
    static std::string severityToString(FaultSeverity severity);

private:
    // =============================================================================
    // INTERNAL METHODS
    =============================================================================

    void initializeHealthMonitoring();
    void updateHealthStatus();
    void recordFaultEvent(const FaultEvent& event);
    bool isWithinRecoveryTime(const FaultEvent& event);
    void updateDegradedFeatures();

    FaultSeverity determineFaultSeverity(FaultType type);
    std::vector<RecoveryAction> getApplicableRecoveryActions(FaultType type);
    bool executeRecoveryAction(const RecoveryAction& action);

    bool validateSystemState();
    void triggerWatchdogReset();
    void handleWatchdogTimeout();
};

// =============================================================================
// FAULT TOLERANCE TESTING MACROS
// =============================================================================

#define FAULT_TOLERANCE_TEST(name, description, faultType) \
    STRESS_TEST(name, description, []() -> TestResult { \
        FaultToleranceRecoveryTester tester; \
        tester.initialize(); \
        tester.injectFault(faultType, FaultSeverity::ERROR); \
        FaultToleranceTestResults results = tester.runCompleteFaultToleranceTest(); \
        return TEST_ASSERT_GREATER(0.8f, results.faultToleranceScore, "Fault tolerance score should exceed 80%"); \
    })

#define RECOVERY_TEST(name, description, faultType) \
    HARDWARE_TEST(name, description, []() -> TestResult { \
        FaultToleranceRecoveryTester tester; \
        tester.initialize(); \
        tester.injectFault(faultType, FaultSeverity::ERROR); \
        std::vector<FaultEvent> faults = tester.detectFaults(); \
        bool recovered = tester.executeRecovery(faults); \
        return TEST_ASSERT_TRUE(recovered, "System should recover from injected fault"); \
    })

#define WATCHDOG_TEST(name, description) \
    HARDWARE_TEST(name, description, []() -> TestResult { \
        FaultToleranceRecoveryTester tester; \
        tester.initialize(); \
        bool watchdogTest = tester.testWatchdogTimeout(); \
        return TEST_ASSERT_TRUE(watchdogTest, "Watchdog should function correctly"); \
    })

// =============================================================================
// TEST REGISTRATION
// =============================================================================

// Display fault tolerance tests
FAULT_TOLERANCE_TEST(Display_Fault_Tolerance, "Test display fault detection and recovery", FaultType::DISPLAY_FAILURE)
FAULT_TOLERANCE_TEST(Display_Cable_Failure, "Test display cable connection failure", FaultType::DISPLAY_FAILURE)
FAULT_TOLERANCE_TEST(Display_Controller_Reset, "Test display controller reset capability", FaultType::DISPLAY_FAILURE)

// Touch system fault tolerance tests
FAULT_TOLERANCE_TEST(Touch_Controller_Failure, "Test touch controller fault tolerance", FaultType::TOUCH_FAILURE)
FAULT_TOLERANCE_TEST(Touch_Calibration_Loss, "Test touch calibration loss recovery", FaultType::TOUCH_FAILURE)
FAULT_TOLERANCE_TEST(Multi_Touch_Failure, "Test multi-touch failure scenarios", FaultType::TOUCH_FAILURE)

// IMU fault tolerance tests
FAULT_TOLERANCE_TEST(IMU_Sensor_Failure, "Test IMU sensor failure tolerance", FaultType::IMU_FAILURE)
FAULT_TOLERANCE_TEST(IMU_Calibration_Drift, "Test IMU calibration drift recovery", FaultType::IMU_FAILURE)
FAULT_TOLERANCE_TEST(Gyroscope_Failure, "Test gyroscope failure tolerance", FaultType::IMU_FAILURE)

// Audio system fault tolerance tests
FAULT_TOLERANCE_TEST(Audio_Amplifier_Failure, "Test audio amplifier failure tolerance", FaultType::AUDIO_FAILURE)
FAULT_TOLERANCE_TEST(Speaker_Failure, "Test speaker failure tolerance", FaultType::AUDIO_FAILURE)
FAULT_TOLERANCE_TEST(Audio_Codec_Failure, "Test audio codec failure tolerance", FaultType::AUDIO_FAILURE)

// Power management fault tolerance tests
FAULT_TOLERANCE_TEST(PMIC_Failure, "Test power management IC failure tolerance", FaultType::POWER_FAILURE)
FAULT_TOLERANCE_TEST(Battery_Critical, "Test critical battery level handling", FaultType::BATTERY_CRITICAL)
FAULT_TOLERANCE_TEST(Power_Surge_Protection, "Test power surge protection", FaultType::POWER_FAILURE)

// Memory fault tolerance tests
FAULT_TOLERANCE_TEST(Memory_Corruption, "Test memory corruption detection", FaultType::MEMORY_CORRUPTION)
FAULT_TOLERANCE_TEST(Heap_Exhaustion, "Test heap exhaustion recovery", FaultType::MEMORY_CORRUPTION)
FAULT_TOLERANCE_TEST(Stack_Overflow, "Test stack overflow protection", FaultType::MEMORY_CORRUPTION)

// Communication fault tolerance tests
FAULT_TOLERANCE_TEST(I2C_Communication_Failure, "Test I2C communication failure tolerance", FaultType::COMMUNICATION_FAILURE)
FAULT_TOLERANCE_TEST(SPI_Communication_Failure, "Test SPI communication failure tolerance", FaultType::COMMUNICATION_FAILURE)
FAULT_TOLERANCE_TEST(SD_Card_Failure, "Test SD card failure tolerance", FaultType::COMMUNICATION_FAILURE)

// Thermal fault tolerance tests
FAULT_TOLERANCE_TEST(CPU_Overheating, "Test CPU overheating protection", FaultType::CPU_OVERHEAT)
FAULT_TOLERANCE_TEST(Thermal_Throttling, "Test thermal throttling effectiveness", FaultType::CPU_OVERHEAT)

// System-level fault tolerance tests
FAULT_TOLERANCE_TEST(System_Freeze, "Test system freeze detection and recovery", FaultType::SYSTEM_FREEZE)
FAULT_TOLERANCE_TEST(Cascading_Failure_Test, "Test cascading failure scenarios", FaultType::DISPLAY_FAILURE)

// Recovery mechanism tests
RECOVERY_TEST(Auto_Recovery_Test, "Test automatic recovery mechanisms", FaultType::TOUCH_FAILURE)
RECOVERY_TEST(Safe_Mode_Activation, "Test safe mode activation and functionality", FaultType::MEMORY_CORRUPTION)
RECOVERY_TEST(Graceful_Degradation, "Test graceful degradation under failure", FaultType::AUDIO_FAILURE)
RECOVERY_TEST(Component_Reset, "Test hardware component reset capability", FaultType::IMU_FAILURE)

// Watchdog tests
WATCHDOG_TEST(Watchdog_Timeout_Test, "Test hardware watchdog timeout functionality")
WATCHDOG_TEST(Watchdog_Reset_Test, "Test watchdog reset mechanism")
HARDWARE_TEST(Watchdog_Configuration, "Test watchdog configuration and limits")

// Health monitoring tests
HARDWARE_TEST(Health_Monitoring_Accuracy, "Test health monitoring accuracy and completeness")
HARDWARE_TEST(Health_Status_Reporting, "Test health status reporting functionality")
HARDWARE_TEST(Preventive_Health_Checks, "Test preventive health check effectiveness")

// Integration tests
INTEGRATION_TEST(Multi_Component_Failure, "Test multi-component failure scenarios")
INTEGRATION_TEST(Game_Recovery_Integration, "Test fault recovery integration with game engine")
INTEGRATION_TEST(Menu_Recovery_Integration, "Test fault recovery integration with menu system")

// Stress tests
STRESS_TEST(Continuous_Fault_Injection, "Stress test with continuous fault injection")
STRESS_TEST(Rapid_Failure_Recovery, "Stress test rapid failure and recovery cycles")
STRESS_TEST(Resource_Exhaustion_Recovery, "Stress test recovery under resource exhaustion")

#endif // FAULT_TOLERANCE_RECOVERY_TESTS_H