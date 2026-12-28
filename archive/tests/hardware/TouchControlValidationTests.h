/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                TOUCH CONTROL VALIDATION TESTING FRAMEWORK                    ║
 * ║                   AAA Quality Touch Interface Validation                   ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Comprehensive touch screen accuracy, responsiveness, and reliability      ║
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
// TOUCH TESTING CONFIGURATION
// =============================================================================

/**
 * @brief Touch testing configuration
 */
struct TouchTestConfig {
    // Touch screen specifications
    int touchScreenWidth = 320;
    int touchScreenHeight = 240;
    int maxTouchPoints = 10;
    float touchAccuracy = 1.0f;        // mm
    float touchResolution = 0.1f;      // mm
    float touchResponseTime = 10.0f;   // ms

    // Quality thresholds (AAA standards)
    float minAccuracy = 0.8f;          // 80% accuracy
    float maxResponseTime = 16.67f;    // 1 frame at 60fps
    float minRepeatability = 0.95f;    // 95% repeatability
    int maxJitter = 2;                 // pixels
    float maxDrift = 5.0f;             // pixels

    // Test parameters
    int testPointsPerAxis = 16;        // Grid points for accuracy testing
    int responseTestSamples = 100;     // Samples for response time testing
    int gestureTestRepetitions = 10;   // Repetitions for gesture testing
    float pressureTestSteps = 10;      // Pressure sensitivity steps

    // Environmental conditions
    float testTemperature = 25.0f;     // °C
    float humidityRange = 40.0f;       // %RH
    bool enableEnvironmentalTesting = false;

    // Calibration requirements
    bool requireCalibration = true;
    int calibrationPoints = 5;         // Standard 5-point calibration
    float calibrationTolerance = 2.0f; // pixels
};

/**
 * @brief Touch event data
 */
struct TouchEvent {
    std::chrono::milliseconds timestamp;
    int x;                            // Touch X coordinate
    int y;                            // Touch Y coordinate
    float pressure;                   // Touch pressure (0-1)
    int touchId;                      // Touch point identifier
    std::string eventType;            // touch, release, move, gesture
    std::chrono::milliseconds responseTime; // Time from actual touch to detection
    bool valid = true;                // Whether event is valid
    std::map<std::string, float> additionalData;
};

/**
 * @brief Touch accuracy test point
 */
struct AccuracyTestPoint {
    int expectedX;
    int expectedY;
    int actualX;
    int actualY;
    float deviation;                  // Distance from expected
    float pressure;
    std::chrono::milliseconds responseTime;
    bool accurate;
};

/**
 * @brief Touch gesture data
 */
struct TouchGesture {
    std::string gestureType;          // tap, swipe, pinch, rotate, etc.
    std::vector<TouchEvent> events;   // Sequence of touch events
    std::chrono::milliseconds startTime;
    std::chrono::milliseconds endTime;
    float confidence;                 // Gesture recognition confidence
    bool recognized;                  // Whether gesture was correctly recognized
    std::map<std::string, float> parameters;
};

/**
 * @brief Touch performance metrics
 */
struct TouchPerformanceMetrics {
    // Accuracy metrics
    float averageAccuracy = 0.0f;     // Percentage of accurate touches
    float maxDeviation = 0.0f;        // Maximum deviation in pixels
    float averageDeviation = 0.0f;    // Average deviation in pixels
    float standardDeviation = 0.0f;   // Standard deviation of touch accuracy

    // Responsiveness metrics
    float averageResponseTime = 0.0f; // Average response time in ms
    float maxResponseTime = 0.0f;     // Maximum response time in ms
    float minResponseTime = 999999.0f; // Minimum response time in ms
    float responseTimeVariance = 0.0f;

    // Reliability metrics
    float repeatability = 0.0f;       // Touch repeatability percentage
    int missedTouches = 0;            // Number of missed touches
    int falseTouches = 0;             // Number of false touches
    float touchSuccessRate = 0.0f;     // Overall touch success rate

    // Gesture metrics
    float gestureRecognitionRate = 0.0f; // Gesture recognition success rate
    std::map<std::string, float> gestureAccuracy; // Per-gesture accuracy
    std::chrono::milliseconds averageGestureTime{0};

    // Environmental metrics
    float temperatureEffect = 0.0f;   // Temperature impact on touch performance
    float humidityEffect = 0.0f;      // Humidity impact on touch performance

    // Quality assessment
    float overallScore = 0.0f;        // Overall touch quality score (0-100)
    bool meetsAAAStandards = false;
    std::vector<std::string> issues;
    std::vector<std::string> recommendations;
};

/**
 * @brief Touch test results
 */
struct TouchTestResults {
    std::string testName;
    TouchPerformanceMetrics metrics;
    std::vector<AccuracyTestPoint> accuracyPoints;
    std::vector<TouchEvent> touchEvents;
    std::vector<TouchGesture> gestures;
    std::chrono::milliseconds testDuration{0};
    std::chrono::milliseconds timestamp;
    bool passed = false;
    std::vector<std::string> failures;
};

// =============================================================================
// TOUCH CONTROL VALIDATION FRAMEWORK
// =============================================================================

class TouchControlValidator {
private:
    TouchTestConfig config;
    TouchTestResults currentResults;
    std::vector<TouchTestResults> testHistory;
    bool isTesting = false;

    // Test state
    std::vector<AccuracyTestPoint> testGrid;
    std::chrono::milliseconds testStartTime;
    int currentTestPoint = 0;
    std::vector<TouchEvent> eventBuffer;

    // Calibration data
    bool isCalibrated = false;
    std::vector<std::pair<int, int>> calibrationPoints;
    float calibrationMatrix[6] = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f};

    // Performance tracking
    std::map<std::string, std::vector<float>> responseTimes;
    std::map<std::string, int> touchCounts;
    std::chrono::milliseconds lastTouchTime{0};

public:
    TouchControlValidator();

    // =============================================================================
    // INITIALIZATION AND CONFIGURATION
    // =============================================================================

    /**
     * @brief Initialize touch validator
     * @param config Touch testing configuration
     * @return True if initialization successful
     */
    bool initialize(const TouchTestConfig& config = TouchTestConfig{});

    /**
     * @brief Calibrate touch screen
     * @return True if calibration successful
     */
    bool calibrateTouchscreen();

    /**
     * @brief Load calibration data
     * @return True if loading successful
     */
    bool loadCalibrationData();

    /**
     * @brief Save calibration data
     * @return True if saving successful
     */
    bool saveCalibrationData();

    /**
     * @brief Set test configuration
     * @param newConfig New configuration
     */
    void setConfig(const TouchTestConfig& newConfig) { config = newConfig; }

    /**
     * @brief Get current configuration
     * @return Current configuration
     */
    const TouchTestConfig& getConfig() const { return config; }

    // =============================================================================
    // TOUCH ACCURACY TESTING
    // =============================================================================

    /**
     * @brief Run touch accuracy test
     * @return Touch accuracy test results
     */
    TouchTestResults runAccuracyTest();

    /**
     * @brief Test specific touch point accuracy
     * @param x Expected X coordinate
     * @param y Expected Y coordinate
     * @return Accuracy test result for point
     */
    AccuracyTestPoint testPointAccuracy(int x, int y);

    /**
     * @brief Run grid accuracy test
     * @return Grid accuracy test results
     */
    TouchTestResults runGridAccuracyTest();

    /**
     * @brief Test touch linearity
     * @return Linearity test results
     */
    TouchTestResults testLinearity();

    /**
     * @brief Test touch scaling accuracy
     * @return Scaling accuracy test results
     */
    TouchTestResults testScalingAccuracy();

    // =============================================================================
    // TOUCH RESPONSIVENESS TESTING
    // =============================================================================

    /**
     * @brief Run touch response time test
     * @return Response time test results
     */
    TouchTestResults runResponseTimeTest();

    /**
     * @brief Measure touch response time
     * @param x Touch X coordinate
     * @param y Touch Y coordinate
     * @return Measured response time
     */
    std::chrono::milliseconds measureResponseTime(int x, int y);

    /**
     * @brief Test touch latency under load
     * @param loadLevel System load level (0-100)
     * @return Latency test results
     */
    TouchTestResults testLatencyUnderLoad(int loadLevel);

    /**
     * @brief Test multi-touch responsiveness
     * @return Multi-touch response test results
     */
    TouchTestResults testMultiTouchResponsiveness();

    // =============================================================================
    // TOUCH RELIABILITY TESTING
    // =============================================================================

    /**
     * @brief Run touch reliability test
     * @return Reliability test results
     */
    TouchTestResults runReliabilityTest();

    /**
     * @brief Test touch repeatability
     * @param repetitions Number of test repetitions
     * @return Repeatability test results
     */
    TouchTestResults testRepeatability(int repetitions = 100);

    /**
     * @brief Test touch drift
     * @param duration Test duration in seconds
     * @return Drift test results
     */
    TouchTestResults testTouchDrift(int duration = 60);

    /**
     * @brief test touch jitter
     * @param holdDuration Duration to hold touch
     * @return Jitter test results
     */
    TouchTestResults testTouchJitter(std::chrono::milliseconds holdDuration = std::chrono::milliseconds(1000));

    /**
     * @brief Test ghost touch detection
     * @return Ghost touch test results
     */
    TouchTestResults testGhostTouchDetection();

    // =============================================================================
    // GESTURE RECOGNITION TESTING
    // =============================================================================

    /**
     * @brief Run gesture recognition test
     * @return Gesture recognition test results
     */
    TouchTestResults runGestureRecognitionTest();

    /**
     * @brief Test tap gesture recognition
     * @return Tap gesture test results
     */
    TouchTestResults testTapGesture();

    /**
     * @brief Test swipe gesture recognition
     * @return Swipe gesture test results
     */
    TouchTestResults testSwipeGesture();

    /**
     * @brief Test pinch gesture recognition
     * @return Pinch gesture test results
     */
    TouchTestResults testPinchGesture();

    /**
     * @brief Test rotate gesture recognition
     * @return Rotate gesture test results
     */
    TouchTestResults testRotateGesture();

    /**
     * @brief Test custom gesture recognition
     * @param gestureTemplate Template gesture to test
     * @return Custom gesture test results
     */
    TouchTestResults testCustomGesture(const std::vector<TouchEvent>& gestureTemplate);

    // =============================================================================
    // PRESSURE SENSITIVITY TESTING
    // =============================================================================

    /**
     * @brief Test pressure sensitivity
     * @return Pressure sensitivity test results
     */
    TouchTestResults testPressureSensitivity();

    /**
     * @brief Test pressure linearity
     * @return Pressure linearity test results
     */
    TouchTestResults testPressureLinearity();

    /**
     * @brief Test pressure repeatability
     * @return Pressure repeatability test results
     */
    TouchTestResults testPressureRepeatability();

    // =============================================================================
    // ENVIRONMENTAL TESTING
    // =============================================================================

    /**
     * @brief Test touch performance at different temperatures
     * @param temperatures Vector of test temperatures
     * @return Temperature test results
     */
    std::vector<TouchTestResults> testTemperatureEffects(const std::vector<float>& temperatures);

    /**
     * @brief Test touch performance at different humidity levels
     * @param humidityLevels Vector of test humidity levels
     * @return Humidity test results
     */
    std::vector<TouchTestResults> testHumidityEffects(const std::vector<float>& humidityLevels);

    /**
     * @brief Test touch interference resistance
     * @return Interference test results
     */
    TouchTestResults testInterferenceResistance();

    // =============================================================================
    // INTEGRATION TESTING
    // =============================================================================

    /**
     * @brief Test touch control with game engine
     * @return Integration test results
     */
    TouchTestResults testGameEngineIntegration();

    /**
     * @brief Test touch control with menu system
     * @return Menu integration test results
     */
    TouchTestResults testMenuSystemIntegration();

    /**
     * @brief Test touch control across games
     * @return Cross-game touch test results
     */
    std::vector<TouchTestResults> testCrossGameTouchControl();

    // =============================================================================
    // COMPREHENSIVE TESTING
    // =============================================================================

    /**
     * @brief Run complete touch validation suite
     * @return Complete test results
     */
    TouchTestResults runCompleteValidationSuite();

    /**
     * @brief Run quick touch check
     * @return Quick check results
     */
    TouchTestResults runQuickTouchCheck();

    /**
     * @brief Run stress test with rapid touches
     * @param duration Test duration in seconds
     * @param touchRate Touches per second
     * @return Stress test results
     */
    TouchTestResults runRapidTouchStressTest(int duration = 60, int touchRate = 10);

    // =============================================================================
    // ANALYSIS AND REPORTING
    // =============================================================================

    /**
     * @brief Analyze touch performance
     * @param results Touch test results
     * @return Performance analysis
     */
    std::map<std::string, float> analyzePerformance(const TouchTestResults& results);

    /**
     * @brief Identify touch issues
     * @param results Touch test results
     * @return List of identified issues
     */
    std::vector<std::string> identifyTouchIssues(const TouchTestResults& results);

    /**
     * @brief Generate touch calibration recommendations
     * @return Calibration recommendations
     */
    std::vector<std::string> generateCalibrationRecommendations();

    /**
     * @brief Generate touch validation report
     * @param results Touch test results
     * @return Formatted validation report
     */
    std::string generateValidationReport(const TouchTestResults& results);

    /**
     * @brief Check AAA touch standards compliance
     * @param results Touch test results
     * @return True if AAA compliant
     */
    bool meetsAAATouchStandards(const TouchTestResults& results);

    // =============================================================================
    // UTILITY METHODS
    // =============================================================================

    /**
     * @brief Get current touch metrics
     * @return Current performance metrics
     */
    const TouchPerformanceMetrics& getCurrentMetrics() const { return currentResults.metrics; }

    /**
     * @brief Get test history
     * @return Vector of historical test results
     */
    const std::vector<TouchTestResults>& getTestHistory() const { return testHistory; }

    /**
     * @brief Is touch testing active
     * @return True if testing in progress
     */
    bool isTestActive() const { return isTesting; }

    /**
     * @brief Clear test history
     */
    void clearTestHistory() { testHistory.clear(); }

private:
    // =============================================================================
    // INTERNAL METHODS
    =============================================================================

    void initializeTestGrid();
    void applyCalibrationTransform(int& x, int& y);
    void recordTouchEvent(const TouchEvent& event);
    void calculateMetrics();

    std::chrono::milliseconds measureSystemResponseTime();
    bool detectGhostTouch();
    float calculateTouchJitter(const std::vector<TouchEvent>& events);
    float calculateTouchAccuracy(const std::vector<AccuracyTestPoint>& points);

    TouchGesture recognizeGesture(const std::vector<TouchEvent>& events);
    bool validateTouchInput(int x, int y, float pressure);
    void simulateTouchConditions();
};

// =============================================================================
// TOUCH TESTING MACROS
// =============================================================================

#define TOUCH_ACCURACY_TEST(name, description) \
    HARDWARE_TEST(name, description, []() -> TestResult { \
        TouchControlValidator validator; \
        validator.initialize(); \
        TouchTestResults results = validator.runAccuracyTest(); \
        return TEST_ASSERT_GREATER(0.8f, results.metrics.averageAccuracy, "Touch accuracy should exceed 80%"); \
    })

#define TOUCH_RESPONSE_TEST(name, description) \
    HARDWARE_TEST(name, description, []() -> TestResult { \
        TouchControlValidator validator; \
        validator.initialize(); \
        TouchTestResults results = validator.runResponseTimeTest(); \
        return TEST_ASSERT_LESS(16.67f, results.metrics.averageResponseTime, "Touch response time should be under 16.67ms"); \
    })

#define TOUCH_RELIABILITY_TEST(name, description) \
    HARDWARE_TEST(name, description, []() -> TestResult { \
        TouchControlValidator validator; \
        validator.initialize(); \
        TouchTestResults results = validator.runReliabilityTest(); \
        return TEST_ASSERT_GREATER(0.95f, results.metrics.repeatability, "Touch repeatability should exceed 95%"); \
    })

#define TOUCH_GESTURE_TEST(name, description) \
    HARDWARE_TEST(name, description, []() -> TestResult { \
        TouchControlValidator validator; \
        validator.initialize(); \
        TouchTestResults results = validator.runGestureRecognitionTest(); \
        return TEST_ASSERT_GREATER(0.9f, results.metrics.gestureRecognitionRate, "Gesture recognition should exceed 90%"); \
    })

// =============================================================================
// TEST REGISTRATION
// =============================================================================

// Touch accuracy tests
TOUCH_ACCURACY_TEST(Touch_Grid_Accuracy, "Test touch accuracy across screen grid")
TOUCH_ACCURACY_TEST(Touch_Linearity, "Test touch input linearity")
TOUCH_ACCURACY_TEST(Touch_Scaling_Accuracy, "Test touch scaling accuracy")
TOUCH_ACCURACY_TEST(Touch_Edge_Accuracy, "Test touch accuracy at screen edges")

// Touch response time tests
TOUCH_RESPONSE_TEST(Touch_Response_Time, "Test touch screen response time")
TOUCH_RESPONSE_TEST(Touch_Latency_Under_Load, "Test touch latency under system load")
TOUCH_RESPONSE_TEST(Multi_Touch_Responsiveness, "Test multi-touch responsiveness")
TOUCH_RESPONSE_TEST(Touch_Input_Buffering, "Test touch input buffering performance")

// Touch reliability tests
TOUCH_RELIABILITY_TEST(Touch_Repeatability, "Test touch input repeatability")
TOUCH_RELIABILITY_TEST(Touch_Drift, "Test touch drift over time")
TOUCH_RELIABILITY_TEST(Touch_Jitter, "Test touch input jitter")
TOUCH_RELIABILITY_TEST(Ghost_Touch_Detection, "Test ghost touch detection and filtering")

// Gesture recognition tests
TOUCH_GESTURE_TEST(Tap_Gesture_Recognition, "Test tap gesture recognition")
TOUCH_GESTURE_TEST(Swipe_Gesture_Recognition, "Test swipe gesture recognition")
TOUCH_GESTURE_TEST(Pinch_Gesture_Recognition, "Test pinch gesture recognition")
TOUCH_GESTURE_TEST(Rotate_Gesture_Recognition, "Test rotate gesture recognition")

// Pressure sensitivity tests
HARDWARE_TEST(Pressure_Sensitivity, "Test touch pressure sensitivity")
HARDWARE_TEST(Pressure_Linearity, "Test pressure response linearity")
HARDWARE_TEST(Pressure_Repeatability, "Test pressure measurement repeatability")

// Environmental tests
HARDWARE_TEST(Temperature_Effects, "Test touch performance at different temperatures")
HARDWARE_TEST(Humidity_Effects, "Test touch performance at different humidity levels")
HARDWARE_TEST(Touch_Interference_Resistance, "Test touch interference resistance")

// Integration tests
INTEGRATION_TEST(Touch_Game_Engine_Integration, "Test touch control with game engine")
INTEGRATION_TEST(Touch_Menu_System_Integration, "Test touch control with menu system")
INTEGRATION_TEST(Cross_Game_Touch_Consistency, "Test touch consistency across games")

// Stress tests
STRESS_TEST(Rapid_Touch_Stress, "Stress test with rapid touch inputs")
STRESS_TEST(Continuous_Touch_Stress, "Stress test with continuous touch input")
STRESS_TEST(Multi_Point_Touch_Stress, "Stress test with multiple simultaneous touches")

#endif // TOUCH_CONTROL_VALIDATION_TESTS_H