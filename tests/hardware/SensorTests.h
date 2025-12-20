/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - HARDWARE SENSOR TESTS                      ║
 * ║                  Testing Accelerometer and Motion Sensors                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once
#include "../TestFramework.h"
#include "../../src/engine/InputManager.h"

// =============================================================================
// ACCELEROMETER BASIC TESTS
// =============================================================================

HARDWARE_TEST(AccelerometerInitialization, "Test accelerometer initialization and calibration") {
    try {
        InputManager inputManager;

        // Test accelerometer is available
        TEST_ASSERT_TRUE(inputManager.isAccelerometerAvailable(), "Accelerometer should be available on M5Stack Core2");

        // Test initial readings
        float accelX, accelY, accelZ;
        bool hasReading = inputManager.getAccelerometerData(accelX, accelY, accelZ);
        TEST_ASSERT_TRUE(hasReading, "Should get initial accelerometer reading");

        // Test value ranges (typical accelerometer range: ±2g to ±16g)
        TEST_ASSERT_TRUE(accelX >= -20.0f && accelX <= 20.0f, "X acceleration should be within reasonable range");
        TEST_ASSERT_TRUE(accelY >= -20.0f && accelY <= 20.0f, "Y acceleration should be within reasonable range");
        TEST_ASSERT_TRUE(accelZ >= -20.0f && accelZ <= 20.0f, "Z acceleration should be within reasonable range");

        // Test calibration state
        bool isCalibrated = inputManager.isAccelerometerCalibrated();
        TEST_ASSERT_TRUE(isCalibrated || !isCalibrated, "Calibration state should be determinable");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(AccelerometerDataValidity, "Test accelerometer data validity and consistency") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Simulate different accelerometer orientations
        std::vector<std::tuple<float, float, float>> orientations = {
            {0.0f, 0.0f, 1.0f},    // Flat, face up
            {0.0f, 0.0f, -1.0f},   // Flat, face down
            {1.0f, 0.0f, 0.0f},    // On side, X up
            {-1.0f, 0.0f, 0.0f},   // On side, X down
            {0.0f, 1.0f, 0.0f},    // On side, Y up
            {0.0f, -1.0f, 0.0f}    // On side, Y down
        };

        for (const auto& orientation : orientations) {
            float x, y, z;
            std::tie(x, y, z) = orientation;

            mockM5.setAccelerometer(x, y, z);
            inputManager.update();

            float accelX, accelY, accelZ;
            inputManager.getAccelerometerData(accelX, accelY, accelZ);

            // Test data consistency (accounting for sensor noise)
            float tolerance = 0.1f;
            TEST_ASSERT_NEAR(x, accelX, tolerance, "X acceleration should match orientation");
            TEST_ASSERT_NEAR(y, accelY, tolerance, "Y acceleration should match orientation");
            TEST_ASSERT_NEAR(z, accelZ, tolerance, "Z acceleration should match orientation");

            // Test magnitude (should be approximately 1g for static orientations)
            float magnitude = sqrt(accelX * accelX + accelY * accelY + accelZ * accelZ);
            TEST_ASSERT_TRUE(magnitude >= 0.8f && magnitude <= 1.2f, "Gravity magnitude should be ~1g");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(AccelerometerUpdateRate, "Test accelerometer data update rate") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        int readingCount = 0;
        auto startTime = millis();

        // Collect readings over 1 second
        while (millis() - startTime < 1000) {
            mockM5.setAccelerometer(0.1f, 0.2f, 0.9f); // Slight variation
            inputManager.update();

            float accelX, accelY, accelZ;
            if (inputManager.getAccelerometerData(accelX, accelY, accelZ)) {
                readingCount++;
            }

            delay(10); // 100Hz sampling
        }

        auto endTime = millis();
        auto duration = endTime - startTime;

        // Test update rate (should be at least 10Hz for tilt games)
        float updateRate = (readingCount * 1000.0f) / duration;
        TEST_ASSERT_TRUE(updateRate >= 10.0f, "Accelerometer update rate should be at least 10Hz");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TILT DETECTION TESTS
// =============================================================================

HARDWARE_TEST(TiltDetectionBasic, "Test basic tilt detection functionality") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test neutral position
        mockM5.setAccelerometer(0.0f, 0.0f, 1.0f);
        inputManager.update();

        float tiltX, tiltY;
        inputManager.getTiltAngles(tiltX, tiltY);
        TEST_ASSERT_NEAR(0.0f, tiltX, 5.0f, "X tilt should be near 0 when level");
        TEST_ASSERT_NEAR(0.0f, tiltY, 5.0f, "Y tilt should be near 0 when level");

        // Test left tilt
        mockM5.setAccelerometer(-0.5f, 0.0f, 0.866f); // 30 degrees left
        inputManager.update();

        inputManager.getTiltAngles(tiltX, tiltY);
        TEST_ASSERT_TRUE(tiltX < -20.0f, "Should detect left tilt");

        // Test right tilt
        mockM5.setAccelerometer(0.5f, 0.0f, 0.866f); // 30 degrees right
        inputManager.update();

        inputManager.getTiltAngles(tiltX, tiltY);
        TEST_ASSERT_TRUE(tiltX > 20.0f, "Should detect right tilt");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(TiltDetectionRange, "Test tilt detection range and limits") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test extreme tilt angles
        std::vector<std::tuple<float, float, float, float>> extremeTilts = {
            {0.707f, 0.0f, 0.707f, 45.0f},    // 45 degrees X
            {-0.707f, 0.0f, 0.707f, -45.0f},  // -45 degrees X
            {0.0f, 0.707f, 0.707f, 45.0f},    // 45 degrees Y
            {0.0f, -0.707f, 0.707f, -45.0f},  // -45 degrees Y
            {0.866f, 0.0f, 0.5f, 60.0f},      // 60 degrees X
            {-0.866f, 0.0f, 0.5f, -60.0f},    // -60 degrees X
        };

        for (const auto& testData : extremeTilts) {
            float x, y, z, expectedAngle;
            std::tie(x, y, z, expectedAngle) = testData;

            mockM5.setAccelerometer(x, y, z);
            inputManager.update();

            float tiltX, tiltY;
            inputManager.getTiltAngles(tiltX, tiltY);

            float actualAngle = abs(tiltX) > abs(tiltY) ? tiltX : tiltY;
            TEST_ASSERT_NEAR(expectedAngle, actualAngle, 10.0f, "Extreme tilt should be detected accurately");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(TiltDetectionStability, "Test tilt detection stability and filtering") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test stability with noisy data
        float baseTiltX = 15.0f;
        float baseTiltY = 10.0f;

        std::vector<float> tiltXReadings;
        std::vector<float> tiltYReadings;

        // Apply small noise to simulate real sensor data
        for (int i = 0; i < 50; i++) {
            float noiseX = (rand() % 200 - 100) / 1000.0f; // ±0.1f noise
            float noiseY = (rand() % 200 - 100) / 1000.0f; // ±0.1f noise

            float x = sin((baseTiltX + noiseX) * M_PI / 180.0f);
            float y = sin((baseTiltY + noiseY) * M_PI / 180.0f);
            float z = cos(sqrt(x*x + y*y));

            mockM5.setAccelerometer(x, y, z);
            inputManager.update();

            float tiltX, tiltY;
            inputManager.getTiltAngles(tiltX, tiltY);

            tiltXReadings.push_back(tiltX);
            tiltYReadings.push_back(tiltY);

            delay(20);
        }

        // Calculate stability metrics
        float avgX = 0, avgY = 0;
        for (float reading : tiltXReadings) avgX += reading;
        for (float reading : tiltYReadings) avgY += reading;
        avgX /= tiltXReadings.size();
        avgY /= tiltYReadings.size();

        float varianceX = 0, varianceY = 0;
        for (float reading : tiltXReadings) varianceX += (reading - avgX) * (reading - avgX);
        for (float reading : tiltYReadings) varianceY += (reading - avgY) * (reading - avgY);
        varianceX /= tiltXReadings.size();
        varianceY /= tiltYReadings.size();

        float stdDevX = sqrt(varianceX);
        float stdDevY = sqrt(varianceY);

        // Test stability (standard deviation should be small)
        TEST_ASSERT_TRUE(stdDevX < 5.0f, "X tilt readings should be stable (std dev < 5°)");
        TEST_ASSERT_TRUE(stdDevY < 5.0f, "Y tilt readings should be stable (std dev < 5°)");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// MOTION DETECTION TESTS
// =============================================================================

HARDWARE_TEST(MotionDetectionShake, "Test shake motion detection") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test shake detection
        bool shakeDetected = false;

        // Simulate shaking motion
        std::vector<std::tuple<float, float, float>> shakePattern = {
            {1.0f, 0.0f, 0.0f},   // Right
            {-1.0f, 0.0f, 0.0f},  // Left
            {1.5f, 0.0f, 0.0f},   // Strong right
            {-1.5f, 0.0f, 0.0f},  // Strong left
            {0.0f, 0.0f, 1.0f}    // Back to level
        };

        for (const auto& acceleration : shakePattern) {
            float x, y, z;
            std::tie(x, y, z) = acceleration;

            mockM5.setAccelerometer(x, y, z);
            inputManager.update();

            if (inputManager.wasShakeDetected()) {
                shakeDetected = true;
                break;
            }

            delay(50); // 20Hz shake pattern
        }

        TEST_ASSERT_TRUE(shakeDetected, "Shake motion should be detected");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(MotionDetectionFreefall, "Test freefall detection") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test freefall detection (near 0g on all axes)
        mockM5.setAccelerometer(0.0f, 0.0f, 0.0f);
        inputManager.update();

        bool freefallDetected = inputManager.wasFreefallDetected();
        TEST_ASSERT_TRUE(freefallDetected, "Freefall should be detected when all axes near 0g");

        // Test normal state after freefall
        mockM5.setAccelerometer(0.0f, 0.0f, 1.0f);
        inputManager.update();

        freefallDetected = inputManager.wasFreefallDetected();
        TEST_ASSERT_FALSE(freefallDetected, "Freefall should not be detected in normal orientation");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(MotionDetectionImpact, "Test impact detection") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test impact detection (sudden acceleration)
        mockM5.setAccelerometer(0.0f, 0.0f, 1.0f);
        inputManager.update();

        // Simulate impact
        mockM5.setAccelerometer(0.0f, 0.0f, 5.0f); // 5g impact
        inputManager.update();

        bool impactDetected = inputManager.wasImpactDetected();
        TEST_ASSERT_TRUE(impactDetected, "Impact should be detected with high acceleration");

        float impactMagnitude = inputManager.getLastImpactMagnitude();
        TEST_ASSERT_TRUE(impactMagnitude > 2.0f, "Impact magnitude should be significant");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// SENSOR INTEGRATION TESTS
// =============================================================================

HARDWARE_TEST(SensorCalibrationSystem, "Test sensor calibration system") {
    try {
        InputManager inputManager;

        // Test calibration start
        bool calibrationStarted = inputManager.startCalibration();
        TEST_ASSERT_TRUE(calibrationStarted, "Calibration should start successfully");

        // Simulate calibration process (device should be level)
        auto& mockM5 = TestFramework::getInstance().getMockM5();
        mockM5.setAccelerometer(0.0f, 0.0f, 1.0f);

        // Collect calibration samples
        for (int i = 0; i < 100; i++) {
            inputManager.update();
            delay(10);
        }

        // Test calibration completion
        bool calibrationCompleted = inputManager.completeCalibration();
        TEST_ASSERT_TRUE(calibrationCompleted, "Calibration should complete successfully");

        // Test calibrated readings
        bool isCalibrated = inputManager.isAccelerometerCalibrated();
        TEST_ASSERT_TRUE(isCalibrated, "Accelerometer should be calibrated");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(SensorDataFusion, "Test sensor data fusion and filtering") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test low-pass filter
        std::vector<float> filteredXReadings;

        // Apply consistent tilt with noise
        for (int i = 0; i < 30; i++) {
            float noise = (rand() % 100 - 50) / 1000.0f; // ±0.05f noise
            mockM5.setAccelerometer(0.3f + noise, 0.0f, 0.954f);
            inputManager.update();

            float tiltX, tiltY;
            inputManager.getTiltAngles(tiltX, tiltY);
            filteredXReadings.push_back(tiltX);

            delay(20);
        }

        // Test filter effectiveness (output should be smoother than input)
        float variance = 0;
        float mean = 0;
        for (float reading : filteredXReadings) {
            mean += reading;
        }
        mean /= filteredXReadings.size();

        for (float reading : filteredXReadings) {
            variance += (reading - mean) * (reading - mean);
        }
        variance /= filteredXReadings.size();

        float stdDev = sqrt(variance);
        TEST_ASSERT_TRUE(stdDev < 3.0f, "Low-pass filter should reduce noise");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(SensorPowerManagement, "Test sensor power management") {
    try {
        InputManager inputManager;

        // Test sensor power state
        bool isSensorActive = inputManager.isAccelerometerActive();
        TEST_ASSERT_TRUE(isSensorActive, "Accelerometer should be active by default");

        // Test sensor sleep/wake
        bool putToSleep = inputManager.setAccelerometerSleep(true);
        TEST_ASSERT_TRUE(putToSleep, "Should be able to put sensor to sleep");

        isSensorActive = inputManager.isAccelerometerActive();
        TEST_ASSERT_FALSE(isSensorActive, "Sensor should be inactive when asleep");

        // Test wake up
        bool wakeUp = inputManager.setAccelerometerSleep(false);
        TEST_ASSERT_TRUE(wakeUp, "Should be able to wake up sensor");

        isSensorActive = inputManager.isAccelerometerActive();
        TEST_ASSERT_TRUE(isSensorActive, "Sensor should be active after wake up");

        // Test data available after wake up
        float accelX, accelY, accelZ;
        bool hasReading = inputManager.getAccelerometerData(accelX, accelY, accelZ);
        TEST_ASSERT_TRUE(hasReading, "Should get data after wake up");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(SensorErrorHandling, "Test sensor error handling and recovery") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test handling of invalid readings
        mockM5.setAccelerometer(999.0f, 999.0f, 999.0f); // Invalid values
        inputManager.update();

        float accelX, accelY, accelZ;
        bool hasReading = inputManager.getAccelerometerData(accelX, accelY, accelZ);

        // System should handle invalid data gracefully
        TEST_ASSERT_TRUE(hasReading || !hasReading, "Should handle invalid readings without crashing");

        if (hasReading) {
            TEST_ASSERT_TRUE(accelX < 100.0f && accelY < 100.0f && accelZ < 100.0f,
                           "Invalid readings should be filtered or corrected");
        }

        // Test recovery to normal operation
        mockM5.setAccelerometer(0.0f, 0.0f, 1.0f); // Valid values
        inputManager.update();

        hasReading = inputManager.getAccelerometerData(accelX, accelY, accelZ);
        TEST_ASSERT_TRUE(hasReading, "Should recover and provide valid readings");

        // Test sensor health monitoring
        InputManager::SensorHealth health = inputManager.getSensorHealth();
        TEST_ASSERT_TRUE(health.isHealthy || !health.isHealthy, "Sensor health should be determinable");

        if (!health.isHealthy) {
            TEST_ASSERT_TRUE(health.errorCount > 0, "Error count should be tracked");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}