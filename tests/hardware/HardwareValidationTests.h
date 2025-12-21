/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                HARDWARE VALIDATION TESTING SUITE                           ║
 * ║              Comprehensive M5Stack Hardware QA System                      ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Thorough testing of M5Stack Core2 hardware components and reliability    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once

#include <Arduino.h>
#include <M5Core2.h>
#include <Wire.h>
#include <SPI.h>
#include <vector>
#include <functional>
#include "TestFramework.h"

// =============================================================================
// HARDWARE TEST CONFIGURATION
// =============================================================================

/**
 * @brief Hardware component specifications
 */
struct HardwareSpecs {
    // Display specifications
    int displayWidth = 320;
    int displayHeight = 240;
    int displayColorDepth = 16;
    float displayRefreshRate = 60.0f;
    uint16_t displayController = 0x9342; // ILI9342C

    // Touch screen specifications
    int touchPoints = 1;
    float touchAccuracy = 1.0f; // mm
    float touchResponseTime = 10.0f; // ms
    int touchPressureLevels = 256;

    // IMU specifications
    float accelRange = 2.0f; // g
    float accelResolution = 16384.0f; // LSB/g
    float accelNoiseDensity = 150.0f; // μg/√Hz
    float gyroRange = 250.0f; // dps
    float gyroResolution = 131.0f; // LSB/dps

    // Power management specifications
    float batteryCapacity = 500.0f; // mAh
    float chargingCurrent = 450.0f; // mA
    float operatingVoltage = 3.7f; // V
    float cutoffVoltage = 3.0f; // V

    // Audio specifications
    int speakerPower = 1; // W
    int audioSampleRate = 22050; // Hz
    int audioBitDepth = 16;
    float audioFrequencyRange[2] = {100.0f, 20000.0f}; // Hz

    // Haptic specifications
    int hapticMotorType = 1; // Linear resonant actuator
    float hapticFrequency = 175.0f; // Hz
    int hapticAmplitudeLevels = 256;

    // Temperature specifications
    float operatingTempMin = -10.0f; // °C
    float operatingTempMax = 60.0f; // °C
    float storageTempMin = -20.0f; // °C
    float storageTempMax = 70.0f; // °C
};

/**
 * @brief Hardware test results
 */
struct HardwareTestResults {
    std::string componentName;
    bool passed = false;
    float score = 0.0f; // 0-100

    // Test-specific metrics
    std::map<std::string, float> measurements;
    std::vector<std::string> failures;
    std::vector<std::string> warnings;
    std::vector<std::string> recommendations;

    // Performance metrics
    float accuracy = 0.0f;
    float precision = 0.0f;
    float reliability = 0.0f;
    float responseTime = 0.0f;

    // Environmental metrics
    float temperature = 0.0f;
    float humidity = 0.0f;
    float powerConsumption = 0.0f;

    unsigned long testDuration = 0;
    std::chrono::milliseconds timestamp;
};

/**
 * @brief Fault injection configuration
 */
struct FaultInjectionConfig {
    bool enablePowerFailures = false;
    bool enableSensorNoise = false;
    bool enableTouchInterference = false;
    bool enableMemoryErrors = false;
    bool enableCommunicationFailures = false;
    float failureProbability = 0.01f; // 1% chance
};

// =============================================================================
// HARDWARE VALIDATION FRAMEWORK
// =============================================================================

class HardwareValidator {
private:
    HardwareSpecs specs;
    std::vector<HardwareTestResults> testResults;
    FaultInjectionConfig faultConfig;
    bool isInitialized = false;

    // Calibration data
    float accelOffsetX = 0.0f, accelOffsetY = 0.0f, accelOffsetZ = 0.0f;
    float gyroOffsetX = 0.0f, gyroOffsetY = 0.0f, gyroOffsetZ = 0.0f;
    int touchCalibrationData[6] = {0}; // x_min, x_max, y_min, y_max, x_rot, y_rot

    // Performance tracking
    unsigned long lastTestTime = 0;
    int totalTests = 0;
    int passedTests = 0;

public:
    HardwareValidator();

    // =============================================================================
    // INITIALIZATION AND CALIBRATION
    // =============================================================================

    /**
     * @brief Initialize hardware validator
     * @return True if initialization successful
     */
    bool initialize();

    /**
     * @brief Calibrate touch screen
     * @return True if calibration successful
     */
    bool calibrateTouchscreen();

    /**
     * @brief Calibrate IMU sensors
     * @return True if calibration successful
     */
    bool calibrateIMU();

    /**
     * @brief Load calibration data from persistent storage
     * @return True if loading successful
     */
    bool loadCalibrationData();

    /**
     * @brief Save calibration data to persistent storage
     * @return True if saving successful
     */
    bool saveCalibrationData();

    // =============================================================================
    // DISPLAY TESTING
    // =============================================================================

    /**
     * @brief Test display functionality
     * @return Display test results
     */
    HardwareTestResults testDisplay();

    /**
     * @brief Test display color accuracy
     * @return Color accuracy test results
     */
    HardwareTestResults testDisplayColorAccuracy();

    /**
     * @brief Test display refresh rate
     * @return Refresh rate test results
     */
    HardwareTestResults testDisplayRefreshRate();

    /**
     * @brief Test display uniformity
     * @return Uniformity test results
     */
    HardwareTestResults testDisplayUniformity();

    /**
     * @brief Test display response time
     * @return Response time test results
     */
    HardwareTestResults testDisplayResponseTime();

    // =============================================================================
    // TOUCH SCREEN TESTING
    // =============================================================================

    /**
     * @brief Test touch screen functionality
     * @return Touch screen test results
     */
    HardwareTestResults testTouchscreen();

    /**
     * @brief Test touch accuracy
     * @return Touch accuracy test results
     */
    HardwareTestResults testTouchAccuracy();

    /**
     * @brief Test touch response time
     * @return Touch response time test results
     */
    HardwareTestResults testTouchResponseTime();

    /**
     * @brief Test multi-touch capability
     * @return Multi-touch test results
     */
    HardwareTestResults testMultiTouch();

    /**
     * @brief Test touch pressure sensitivity
     * @return Touch pressure test results
     */
    HardwareTestResults testTouchPressure();

    /**
     * @brief Test touch interference resistance
     * @return Touch interference test results
     */
    HardwareTestResults testTouchInterference();

    // =============================================================================
    // IMU SENSOR TESTING
    // =============================================================================

    /**
     * @brief Test accelerometer functionality
     * @return Accelerometer test results
     */
    HardwareTestResults testAccelerometer();

    /**
     * @brief Test gyroscope functionality
     * @return Gyroscope test results
     */
    HardwareTestResults testGyroscope();

    /**
     * @brief Test sensor fusion accuracy
     * @return Sensor fusion test results
     */
    HardwareTestResults testSensorFusion();

    /**
     * @brief Test IMU noise levels
     * @return IMU noise test results
     */
    HardwareTestResults testIMUNoise();

    /**
     * @brief Test IMU drift
     * @return IMU drift test results
     */
    HardwareTestResults testIMUDrift();

    /**
     * @brief Test IMU temperature compensation
     * @return Temperature compensation test results
     */
    HardwareTestResults testIMUTemperatureCompensation();

    // =============================================================================
    // POWER MANAGEMENT TESTING
    // =============================================================================

    /**
     * @brief Test battery management
     * @return Battery test results
     */
    HardwareTestResults testBatteryManagement();

    /**
     * @brief Test charging system
     * @return Charging test results
     */
    HardwareTestResults testChargingSystem();

    /**
     * @brief Test power consumption
     * @return Power consumption test results
     */
    HardwareTestResults testPowerConsumption();

    /**
     * @brief test power efficiency
     * @return Power efficiency test results
     */
    HardwareTestResults testPowerEfficiency();

    /**
     * @brief Test low voltage handling
     * @return Low voltage test results
     */
    HardwareTestResults testLowVoltageHandling();

    /**
     * @brief Test power management IC
     * @return PMIC test results
     */
    HardwareTestResults testPowerManagementIC();

    // =============================================================================
    // AUDIO AND HAPTIC TESTING
    // =============================================================================

    /**
     * @brief Test audio system
     * @return Audio test results
     */
    HardwareTestResults testAudioSystem();

    /**
     * @brief Test audio frequency response
     * @return Audio frequency test results
     */
    HardwareTestResults testAudioFrequencyResponse();

    /**
     * @brief Test haptic feedback system
     * @return Haptic test results
     */
    HardwareTestResults testHapticSystem();

    /**
     * @brief Test haptic response accuracy
     * @return Haptic response test results
     */
    HardwareTestResults testHapticResponseAccuracy();

    /**
     * @brief Test audio-haptic synchronization
     * @return Sync test results
     */
    HardwareTestResults testAudioHapticSync();

    // =============================================================================
    // COMMUNICATION TESTING
    // =============================================================================

    /**
     * @brief Test I2C communication
     * @return I2C test results
     */
    HardwareTestResults testI2CCommunication();

    /**
     * @brief Test SPI communication
     * @return SPI test results
     */
    HardwareTestResults testSPICommunication();

    /**
     * @brief Test SD card interface
     * @return SD card test results
     */
    HardwareTestResults testSDCardInterface();

    /**
     * @brief Test WiFi module
     * @return WiFi test results
     */
    HardwareTestResults testWiFiModule();

    // =============================================================================
    // ENVIRONMENTAL TESTING
    // =============================================================================

    /**
     * @brief Test temperature range
     * @return Temperature test results
     */
    HardwareTestResults testTemperatureRange();

    /**
     * @brief Test thermal management
     * @return Thermal test results
     */
    HardwareTestResults testThermalManagement();

    /**
     * @brief Test humidity resistance
     * @return Humidity test results
     */
    HardwareTestResults testHumidityResistance();

    // =============================================================================
    // FAULT TOLERANCE TESTING
    // =============================================================================

    /**
     * @brief Test fault injection capabilities
     * @param config Fault injection configuration
     * @return Fault tolerance test results
     */
    HardwareTestResults testFaultTolerance(const FaultInjectionConfig& config);

    /**
     * @brief Test system recovery from failures
     * @return Recovery test results
     */
    HardwareTestResults testSystemRecovery();

    /**
     * @brief Test graceful degradation
     * @return Degradation test results
     */
    HardwareTestResults testGracefulDegradation();

    /**
     * @brief Test watchdog functionality
     * @return Watchdog test results
     */
    HardwareTestResults testWatchdog();

    // =============================================================================
    // COMPREHENSIVE TESTING
    // =============================================================================

    /**
     * @brief Run all hardware tests
     * @return Overall test results
     */
    std::vector<HardwareTestResults> runAllTests();

    /**
     * @brief Run quick health check
     * @return Health check results
     */
    HardwareTestResults runQuickHealthCheck();

    /**
     * @brief Run stress test on all components
     * @param duration Duration in minutes
     * @return Stress test results
     */
    std::vector<HardwareTestResults> runStressTest(int durationMinutes = 60);

    // =============================================================================
    // REPORTING AND ANALYSIS
    // =============================================================================

    /**
     * @brief Generate hardware health report
     * @return Formatted report
     */
    std::string generateHardwareReport();

    /**
     * @brief Get overall hardware health score
     * @return Health score (0-100)
     */
    float getOverallHealthScore();

    /**
     * @brief Identify critical issues
     * @return List of critical issues
     */
    std::vector<std::string> identifyCriticalIssues();

    /**
     * @brief Get maintenance recommendations
     * @return List of recommendations
     */
    std::vector<std::string> getMaintenanceRecommendations();

    // =============================================================================
    // UTILITY METHODS
    // =============================================================================

    /**
     * @brief Get hardware specifications
     * @return Current specs
     */
    const HardwareSpecs& getSpecs() const { return specs; }

    /**
     * @brief Get all test results
     * @return All results
     */
    const std::vector<HardwareTestResults>& getAllResults() const { return testResults; }

    /**
     * @brief Check if hardware is certified
     * @return True if all critical tests pass
     */
    bool isHardwareCertified();

private:
    // =============================================================================
    // INTERNAL TESTING METHODS
    // =============================================================================

    bool initializeDisplay();
    bool initializeTouchscreen();
    bool initializeIMU();
    bool initializePowerManagement();
    bool initializeAudio();
    bool initializeHaptics();

    void collectSensorData();
    void measurePowerConsumption();
    void monitorTemperature();

    bool validateDisplayController();
    bool validateTouchController();
    bool validateIMUController();
    bool validatePowerController();

    void injectFaults(const FaultInjectionConfig& config);
    void simulatePowerFailure();
    void simulateSensorNoise();
    void simulateTouchInterference();
};

// =============================================================================
// HARDWARE TESTING MACROS
// =============================================================================

#define HARDWARE_TEST_DISPLAY(name, description) \
    HARDWARE_TEST(name, description, []() -> HardwareTestResults { \
        HardwareValidator validator; \
        validator.initialize(); \
        return validator.testDisplay(); \
    })

#define HARDWARE_TEST_TOUCH(name, description) \
    HARDWARE_TEST(name, description, []() -> HardwareTestResults { \
        HardwareValidator validator; \
        validator.initialize(); \
        return validator.testTouchscreen(); \
    })

#define HARDWARE_TEST_IMU(name, description) \
    HARDWARE_TEST(name, description, []() -> HardwareTestResults { \
        HardwareValidator validator; \
        validator.initialize(); \
        return validator.testAccelerometer(); \
    })

#define HARDWARE_TEST_POWER(name, description) \
    HARDWARE_TEST(name, description, []() -> HardwareTestResults { \
        HardwareValidator validator; \
        validator.initialize(); \
        return validator.testBatteryManagement(); \
    })

// =============================================================================
// TEST REGISTRATION
// =============================================================================

// Display hardware tests
HARDWARE_TEST(Display_Controller_Test, "Test display controller initialization and basic functionality")
HARDWARE_TEST(Display_Color_Accuracy, "Test display color accuracy and calibration")
HARDWARE_TEST(Display_Refresh_Rate, "Test display refresh rate stability")
HARDWARE_TEST(Display_Response_Time, "Test display pixel response time")

// Touch screen hardware tests
HARDWARE_TEST(Touch_Controller_Test, "Test touch controller initialization and basic functionality")
HARDWARE_TEST(Touch_Accuracy_Validation, "Validate touch accuracy across the screen")
HARDWARE_TEST(Touch_Response_Time, "Test touch screen response time")
HARDWARE_TEST(Touch_Pressure_Sensitivity, "Test touch pressure sensitivity")
HARDWARE_TEST(Touch_Multi_Point, "Test multi-touch capability")

// IMU hardware tests
HARDWARE_TEST(IMU_Accelerometer_Test, "Test accelerometer accuracy and noise")
HARDWARE_TEST(IMU_Gyroscope_Test, "Test gyroscope accuracy and drift")
HARDWARE_TEST(IMU_Sensor_Fusion, "Test sensor fusion algorithm performance")
HARDWARE_TEST(IMU_Temperature_Compensation, "Test IMU temperature compensation")

// Power management hardware tests
HARDWARE_TEST(Power_Management_Test, "Test power management IC functionality")
HARDWARE_TEST(Battery_Monitoring_Test, "Test battery voltage and current monitoring")
HARDWARE_TEST(Charging_System_Test, "Test charging system functionality")
HARDWARE_TEST(Power_Efficiency_Test, "Test overall power efficiency")

// Audio and haptic hardware tests
HARDWARE_TEST(Audio_System_Test, "Test audio amplifier and speaker")
HARDWARE_TEST(Haptic_System_Test, "Test haptic feedback motor")
HARDWARE_TEST(Audio_Haptic_Sync_Test, "Test audio-haptic synchronization")

// Communication hardware tests
HARDWARE_TEST(I2C_Communication_Test, "Test I2C bus communication")
HARDWARE_TEST(SPI_Communication_Test, "Test SPI bus communication")
HARDWARE_TEST(SD_Card_Test, "Test SD card interface and access")
HARDWARE_TEST(WiFi_Module_Test, "Test WiFi module functionality")

// Environmental hardware tests
HARDWARE_TEST(Temperature_Range_Test, "Test operation across temperature range")
HARDWARE_TEST(Thermal_Management_Test, "Test thermal management and throttling")

// Fault tolerance hardware tests
HARDWARE_TEST(Fault_Tolerance_Test, "Test system fault tolerance")
HARDWARE_TEST(System_Recovery_Test, "Test system recovery from failures")
HARDWARE_TEST(Watchdog_Test, "Test hardware watchdog functionality")

#endif // HARDWARE_VALIDATION_TESTS_H