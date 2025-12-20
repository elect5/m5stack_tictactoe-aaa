/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - HARDWARE INPUT TESTS                       ║
 * ║                  Testing Touch, Buttons, and Input Systems                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once
#include "../TestFramework.h"
#include "../../src/engine/InputManager.h"

// =============================================================================
// BUTTON INPUT TESTS
// =============================================================================

HARDWARE_TEST(ButtonInputDetection, "Test button press detection and timing") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test initial state
        inputManager.update();
        TEST_ASSERT_FALSE(inputManager.wasButtonPressed(InputManager::BUTTON_A), "Button A should not be pressed initially");
        TEST_ASSERT_FALSE(inputManager.wasButtonPressed(InputManager::BUTTON_B), "Button B should not be pressed initially");
        TEST_ASSERT_FALSE(inputManager.wasButtonPressed(InputManager::BUTTON_C), "Button C should not be pressed initially");

        // Test single button press
        mockM5.pressButtonA();
        inputManager.update();

        TEST_ASSERT_TRUE(inputManager.wasButtonPressed(InputManager::BUTTON_A), "Button A press should be detected");
        TEST_ASSERT_FALSE(inputManager.wasButtonPressed(InputManager::BUTTON_B), "Button B should not be pressed");
        TEST_ASSERT_FALSE(inputManager.wasButtonPressed(InputManager::BUTTON_C), "Button C should not be pressed");

        // Test button release
        mockM5.resetButtons();
        inputManager.update();

        TEST_ASSERT_FALSE(inputManager.wasButtonPressed(InputManager::BUTTON_A), "Button A should not be pressed after release");

        // Test multiple button presses
        mockM5.pressButtonB();
        mockM5.pressButtonC();
        inputManager.update();

        TEST_ASSERT_TRUE(inputManager.wasButtonPressed(InputManager::BUTTON_B), "Button B press should be detected");
        TEST_ASSERT_TRUE(inputManager.wasButtonPressed(InputManager::BUTTON_C), "Button C press should be detected");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(ButtonInputTiming, "Test button input timing and debouncing") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        int pressCount = 0;
        unsigned long lastPressTime = 0;

        // Test button press timing
        for (int i = 0; i < 10; i++) {
            mockM5.pressButtonA();
            inputManager.update();

            if (inputManager.wasButtonPressed(InputManager::BUTTON_A)) {
                pressCount++;
                auto currentTime = millis(); // Mock timing
                if (lastPressTime > 0) {
                    auto timeDiff = currentTime - lastPressTime;
                    TEST_ASSERT_TRUE(timeDiff >= 50, "Button presses should be debounced (50ms minimum)");
                }
                lastPressTime = currentTime;
            }

            mockM5.resetButtons();
            inputManager.update();
            delay(10); // Small delay between tests
        }

        TEST_ASSERT_EQUAL(10, pressCount, "All button presses should be detected with proper timing");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(ButtonInputCombinations, "Test multiple button combination detection") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test two-button combinations
        mockM5.pressButtonA();
        mockM5.pressButtonB();
        inputManager.update();

        TEST_ASSERT_TRUE(inputManager.wasButtonPressed(InputManager::BUTTON_A), "Button A should be detected");
        TEST_ASSERT_TRUE(inputManager.wasButtonPressed(InputManager::BUTTON_B), "Button B should be detected");

        // Test three-button combinations
        mockM5.pressButtonC();
        inputManager.update();

        TEST_ASSERT_TRUE(inputManager.wasButtonPressed(InputManager::BUTTON_C), "Button C should be detected");

        // Test simultaneous press detection
        bool allPressed = inputManager.wasButtonPressed(InputManager::BUTTON_A) &&
                         inputManager.wasButtonPressed(InputManager::BUTTON_B) &&
                         inputManager.wasButtonPressed(InputManager::BUTTON_C);

        TEST_ASSERT_TRUE(allPressed, "All three buttons should be detected simultaneously");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(ButtonInputHoldDetection, "Test button hold and long press detection") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test short press
        mockM5.pressButtonA();
        inputManager.update();
        TEST_ASSERT_FALSE(inputManager.wasButtonHeld(InputManager::BUTTON_A), "Short press should not be detected as hold");

        mockM5.resetButtons();
        inputManager.update();

        // Test long press simulation
        unsigned long holdStartTime = millis();
        mockM5.pressButtonA();

        // Simulate holding button for extended period
        for (int i = 0; i < 20; i++) { // 20 * 25ms = 500ms
            inputManager.update();
            delay(25);
        }

        TEST_ASSERT_TRUE(inputManager.wasButtonHeld(InputManager::BUTTON_A), "Long press should be detected as hold");

        auto holdDuration = millis() - holdStartTime;
        TEST_ASSERT_TRUE(holdDuration >= 500, "Hold should be detected after 500ms");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// TOUCH INPUT TESTS
// =============================================================================

HARDWARE_TEST(TouchInputDetection, "Test touch input detection and positioning") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test initial state
        inputManager.update();
        TEST_ASSERT_FALSE(inputManager.isTouchPressed(), "Touch should not be pressed initially");

        int touchX, touchY;
        bool hasTouchPosition = inputManager.getTouchPosition(touchX, touchY);
        TEST_ASSERT_FALSE(hasTouchPosition, "Should not have touch position initially");

        // Test single touch
        mockM5.setTouch(100, 150);
        inputManager.update();

        TEST_ASSERT_TRUE(inputManager.isTouchPressed(), "Touch should be detected");
        TEST_ASSERT_TRUE(inputManager.getTouchPosition(touchX, touchY), "Should have touch position");
        TEST_ASSERT_EQUAL(100, touchX, "Touch X position should be accurate");
        TEST_ASSERT_EQUAL(150, touchY, "Touch Y position should be accurate");

        // Test touch release
        mockM5.clearTouch();
        inputManager.update();

        TEST_ASSERT_FALSE(inputManager.isTouchPressed(), "Touch should not be pressed after release");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(TouchInputRange, "Test touch input across full screen range") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test touch at screen corners and edges
        std::vector<std::pair<int, int>> testPoints = {
            {0, 0},       // Top-left
            {319, 0},     // Top-right
            {0, 239},     // Bottom-left
            {319, 239},   // Bottom-right
            {160, 120},   // Center
            {50, 200},    // Random point
            {300, 50}     // Another random point
        };

        for (const auto& point : testPoints) {
            mockM5.setTouch(point.first, point.second);
            inputManager.update();

            TEST_ASSERT_TRUE(inputManager.isTouchPressed(), "Touch should be detected at all positions");

            int touchX, touchY;
            if (inputManager.getTouchPosition(touchX, touchY)) {
                TEST_ASSERT_EQUAL(point.first, touchX, "Touch X should be accurate at all positions");
                TEST_ASSERT_EQUAL(point.second, touchY, "Touch Y should be accurate at all positions");
            }

            mockM5.clearTouch();
            inputManager.update();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(TouchInputMultiTouch, "Test multi-touch input handling") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Note: M5Stack Core2 supports limited multi-touch
        // This test focuses on basic multi-touch detection

        // Test single touch
        mockM5.setTouch(100, 100);
        inputManager.update();

        TEST_ASSERT_TRUE(inputManager.isTouchPressed(), "Single touch should be detected");

        int touchCount = inputManager.getTouchPointCount();
        TEST_ASSERT_TRUE(touchCount >= 1, "Should detect at least one touch point");

        // Test touch movement (drag)
        mockM5.setTouch(120, 120);
        inputManager.update();

        int touchX, touchY;
        if (inputManager.getTouchPosition(touchX, touchY)) {
            TEST_ASSERT_EQUAL(120, touchX, "Touch movement should be tracked");
            TEST_ASSERT_EQUAL(120, touchY, "Touch movement should be tracked");
        }

        // Test touch release
        mockM5.clearTouch();
        inputManager.update();

        TEST_ASSERT_FALSE(inputManager.isTouchPressed(), "Touch should be released");
        TEST_ASSERT_EQUAL(0, inputManager.getTouchPointCount(), "Touch point count should be 0");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(TouchInputPressure, "Test touch pressure sensitivity") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test pressure detection (if supported)
        mockM5.setTouch(160, 120); // Center position
        inputManager.update();

        if (inputManager.isTouchPressed()) {
            uint8_t pressure = inputManager.getTouchPressure();
            TEST_ASSERT_TRUE(pressure > 0, "Touch pressure should be positive when touched");

            // Test pressure ranges
            TEST_ASSERT_TRUE(pressure <= 255, "Touch pressure should be within valid range");
        }

        // Test light vs firm touch (simulated)
        // Note: This would require actual hardware for accurate testing
        // For now, we test the interface exists and doesn't crash

        mockM5.clearTouch();
        inputManager.update();

        uint8_t noPressure = inputManager.getTouchPressure();
        TEST_ASSERT_EQUAL(0, noPressure, "Pressure should be 0 when not touched");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// GESTURE RECOGNITION TESTS
// =============================================================================

HARDWARE_TEST(GestureRecognitionTap, "Test tap gesture recognition") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test simple tap gesture
        mockM5.setTouch(100, 100);
        inputManager.update();

        // Simulate quick touch and release (within 200ms)
        delay(50);
        mockM5.clearTouch();
        inputManager.update();

        TEST_ASSERT_TRUE(inputManager.wasTapGesture(), "Tap gesture should be detected");

        int tapX, tapY;
        if (inputManager.getTapPosition(tapX, tapY)) {
            TEST_ASSERT_EQUAL(100, tapX, "Tap X position should be captured");
            TEST_ASSERT_EQUAL(100, tapY, "Tap Y position should be captured");
        }

        // Test tap reset
        inputManager.update(); // Next frame should reset tap state
        TEST_ASSERT_FALSE(inputManager.wasTapGesture(), "Tap gesture should be reset after reading");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(GestureRecognitionSwipe, "Test swipe gesture recognition") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test horizontal swipe
        mockM5.setTouch(50, 120);
        inputManager.update();

        // Simulate swipe movement
        std::vector<std::pair<int, int>> swipePath = {
            {70, 120}, {90, 120}, {110, 120}, {130, 120},
            {150, 120}, {170, 120}, {190, 120}, {210, 120},
            {230, 120}, {250, 120}
        };

        for (const auto& point : swipePath) {
            mockM5.setTouch(point.first, point.second);
            inputManager.update();
            delay(10); // 10ms between points for realistic swipe speed
        }

        mockM5.clearTouch();
        inputManager.update();

        TEST_ASSERT_TRUE(inputManager.wasSwipeGesture(), "Swipe gesture should be detected");

        auto swipeDirection = inputManager.getSwipeDirection();
        TEST_ASSERT_EQUAL(InputManager::SwipeDirection::RIGHT, swipeDirection, "Right swipe should be detected");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(GestureRecognitionPinch, "Test pinch gesture recognition") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Note: Pinch gesture requires multi-touch support
        // This test validates the gesture detection framework

        // Simulate pinch start (two fingers far apart)
        // Since we're mocking, we test the recognition logic exists
        mockM5.setTouch(80, 120); // First finger
        inputManager.update();

        // Test that gesture system is active
        bool gestureSystemActive = inputManager.isGestureRecognitionEnabled();
        TEST_ASSERT_TRUE(gestureSystemActive, "Gesture recognition should be enabled");

        // Test gesture timing
        unsigned long gestureStartTime = inputManager.getLastGestureTime();
        TEST_ASSERT_TRUE(gestureStartTime > 0, "Gesture timing should be tracked");

        mockM5.clearTouch();
        inputManager.update();

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// INPUT MANAGER INTEGRATION TESTS
// =============================================================================

HARDWARE_TEST(InputManagerButtonMapping, "Test button mapping and configuration") {
    try {
        InputManager inputManager;

        // Test button mapping
        InputManager::ButtonMapping mapping = inputManager.getButtonMapping();
        TEST_ASSERT_TRUE(mapping.aButton >= 0, "A button should be mapped");
        TEST_ASSERT_TRUE(mapping.bButton >= 0, "B button should be mapped");
        TEST_ASSERT_TRUE(mapping.cButton >= 0, "C button should be mapped");

        // Test custom button mapping
        InputManager::ButtonMapping customMapping;
        customMapping.aButton = 0;
        customMapping.bButton = 1;
        customMapping.cButton = 2;

        bool mappingSet = inputManager.setButtonMapping(customMapping);
        TEST_ASSERT_TRUE(mappingSet, "Custom button mapping should be accepted");

        // Verify mapping was applied
        auto currentMapping = inputManager.getButtonMapping();
        TEST_ASSERT_EQUAL(0, currentMapping.aButton, "A button mapping should be applied");
        TEST_ASSERT_EQUAL(1, currentMapping.bButton, "B button mapping should be applied");
        TEST_ASSERT_EQUAL(2, currentMapping.cButton, "C button mapping should be applied");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(InputManagerTouchCalibration, "Test touch input calibration") {
    try {
        InputManager inputManager;

        // Test calibration data
        InputManager::TouchCalibration calibration = inputManager.getTouchCalibration();
        TEST_ASSERT_TRUE(calibration.xMin >= 0, "X minimum calibration should be valid");
        TEST_ASSERT_TRUE(calibration.xMax > calibration.xMin, "X maximum should be greater than minimum");
        TEST_ASSERT_TRUE(calibration.yMin >= 0, "Y minimum calibration should be valid");
        TEST_ASSERT_TRUE(calibration.yMax > calibration.yMin, "Y maximum should be greater than minimum");

        // Test custom calibration
        InputManager::TouchCalibration customCalibration;
        customCalibration.xMin = 0;
        customCalibration.xMax = 319;
        customCalibration.yMin = 0;
        customCalibration.yMax = 239;

        bool calibrationSet = inputManager.setTouchCalibration(customCalibration);
        TEST_ASSERT_TRUE(calibrationSet, "Custom calibration should be accepted");

        // Verify calibration was applied
        auto currentCalibration = inputManager.getTouchCalibration();
        TEST_ASSERT_EQUAL(0, currentCalibration.xMin, "X minimum calibration should be applied");
        TEST_ASSERT_EQUAL(319, currentCalibration.xMax, "X maximum calibration should be applied");
        TEST_ASSERT_EQUAL(0, currentCalibration.yMin, "Y minimum calibration should be applied");
        TEST_ASSERT_EQUAL(239, currentCalibration.yMax, "Y maximum calibration should be applied");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(InputManagerDeadZones, "Test input dead zone configuration") {
    try {
        InputManager inputManager;

        // Test button dead zones
        uint16_t buttonDeadZone = inputManager.getButtonDeadZone();
        TEST_ASSERT_TRUE(buttonDeadZone <= 100, "Button dead zone should be reasonable");

        inputManager.setButtonDeadZone(50);
        TEST_ASSERT_EQUAL(50, inputManager.getButtonDeadZone(), "Button dead zone should be configurable");

        // Test touch dead zone (minimum movement for gesture detection)
        uint16_t touchDeadZone = inputManager.getTouchDeadZone();
        TEST_ASSERT_TRUE(touchDeadZone <= 20, "Touch dead zone should be reasonable");

        inputManager.setTouchDeadZone(10);
        TEST_ASSERT_EQUAL(10, inputManager.getTouchDeadZone(), "Touch dead zone should be configurable");

        // Test gesture threshold
        uint16_t gestureThreshold = inputManager.getGestureThreshold();
        TEST_ASSERT_TRUE(gestureThreshold > 0, "Gesture threshold should be positive");

        inputManager.setGestureThreshold(30);
        TEST_ASSERT_EQUAL(30, inputManager.getGestureThreshold(), "Gesture threshold should be configurable");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

HARDWARE_TEST(InputManagerPerformance, "Test input manager performance under load") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        auto startTime = millis();

        // Simulate high-frequency input
        for (int i = 0; i < 1000; i++) {
            // Rapid button presses
            if (i % 10 == 0) {
                mockM5.pressButtonA();
            } else if (i % 10 == 5) {
                mockM5.resetButtons();
            }

            // Rapid touch movements
            if (i % 5 == 0) {
                int touchX = (i * 3) % 320;
                int touchY = (i * 2) % 240;
                mockM5.setTouch(touchX, touchY);
            } else if (i % 5 == 3) {
                mockM5.clearTouch();
            }

            inputManager.update();
        }

        auto endTime = millis();
        auto processingTime = endTime - startTime;

        // Input processing should be efficient
        TEST_ASSERT_TRUE(processingTime < 100, "1000 input updates should complete in under 100ms");

        // System should remain stable
        TEST_ASSERT_TRUE(inputManager.isInitialized(), "Input manager should remain stable under load");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}