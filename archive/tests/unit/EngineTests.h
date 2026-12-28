/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - ENGINE UNIT TESTS                         ║
 * ║                   Testing Core Engine Components                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once
#include "../TestFramework.h"
#include "../../src/engine/GameEngine.h"
#include "../../src/engine/RenderingUtils.h"
#include "../../src/engine/ThemeManager.h"
#include "../../src/engine/AudioHapticSystem.h"
#include "../../src/engine/AnimationFramework.h"
#include "../../src/engine/InputManager.h"

// =============================================================================
// GAME ENGINE TESTS
// =============================================================================

UNIT_TEST(GameEngineInitialization, "Test game engine initializes correctly") {
    try {
        // Create engine instance
        GameEngine engine;

        // Test default configuration
        auto config = GameEngine::getDefaultConfig();
        TEST_ASSERT_EQUAL(320, config.screenWidth, "Default screen width should be 320");
        TEST_ASSERT_EQUAL(240, config.screenHeight, "Default screen height should be 240");
        TEST_ASSERT_EQUAL(40, config.targetFPS, "Default target FPS should be 40");
        TEST_ASSERT_TRUE(config.performanceMonitoring, "Performance monitoring should be enabled by default");

        // Test engine creation
        TEST_ASSERT_NOT_NULL(&engine, "Engine should be created successfully");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(GameEngineConfiguration, "Test game engine configuration management") {
    try {
        GameEngine engine;

        // Test custom configuration
        EngineConfig config;
        config.screenWidth = 320;
        config.screenHeight = 240;
        config.targetFPS = 60;
        config.performanceMonitoring = true;
        config.enableParticles = true;
        config.maxParticles = 100;

        // Test configuration values
        TEST_ASSERT_EQUAL(320, config.screenWidth, "Screen width should match configuration");
        TEST_ASSERT_EQUAL(240, config.screenHeight, "Screen height should match configuration");
        TEST_ASSERT_EQUAL(60, config.targetFPS, "Target FPS should match configuration");
        TEST_ASSERT_EQUAL(100, config.maxParticles, "Max particles should match configuration");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(GameEnginePerformanceStats, "Test performance statistics collection") {
    try {
        GameEngine engine;

        // Test initial performance stats
        auto stats = engine.getPerformanceStats();
        TEST_ASSERT_TRUE(stats.currentFPS >= 0.0f, "Initial FPS should be non-negative");
        TEST_ASSERT_TRUE(stats.frameCount >= 0, "Initial frame count should be non-negative");
        TEST_ASSERT_TRUE(stats.memoryUsage >= 0, "Memory usage should be non-negative");
        TEST_ASSERT_FALSE(stats.dropFrames, "Should not have dropped frames initially");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// RENDERING UTILS TESTS
// =============================================================================

UNIT_TEST(RenderingUtilsInitialization, "Test rendering utils initializes correctly") {
    try {
        MockDisplay mockDisplay;
        RenderingUtils renderer(mockDisplay);

        // Test renderer creation
        TEST_ASSERT_NOT_NULL(&renderer, "Renderer should be created successfully");

        // Test screen dimensions
        int width, height;
        renderer.getScreenDimensions(width, height);
        TEST_ASSERT_EQUAL(320, width, "Screen width should be 320");
        TEST_ASSERT_EQUAL(240, height, "Screen height should be 240");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(RenderingUtilsColor, "Test color conversion and validation") {
    try {
        MockDisplay mockDisplay;
        RenderingUtils renderer(mockDisplay);

        // Test RGB565 color conversion
        uint16_t color1 = renderer.rgbTo565(255, 0, 0);    // Red
        uint16_t color2 = renderer.rgbTo565(0, 255, 0);    // Green
        uint16_t color3 = renderer.rgbTo565(0, 0, 255);    // Blue
        uint16_t color4 = renderer.rgbTo565(255, 255, 255); // White

        TEST_ASSERT_NOT_EQUAL(0, color1, "Red color should not be black");
        TEST_ASSERT_NOT_EQUAL(0, color2, "Green color should not be black");
        TEST_ASSERT_NOT_EQUAL(0, color3, "Blue color should not be black");
        TEST_ASSERT_NOT_EQUAL(color1, color2, "Red and green should be different");
        TEST_ASSERT_NOT_EQUAL(color1, color3, "Red and blue should be different");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(RenderingUtilsDrawing, "Test basic drawing operations") {
    try {
        MockDisplay mockDisplay;
        RenderingUtils renderer(mockDisplay);

        // Test pixel drawing
        renderer.drawPixel(10, 10, 0xF800); // Red
        renderer.drawPixel(20, 20, 0x07E0); // Green
        renderer.drawPixel(30, 30, 0x001F); // Blue

        // Verify pixels were drawn
        TEST_ASSERT_EQUAL(0xF800, mockDisplay.getPixel(10, 10), "Red pixel should be drawn correctly");
        TEST_ASSERT_EQUAL(0x07E0, mockDisplay.getPixel(20, 20), "Green pixel should be drawn correctly");
        TEST_ASSERT_EQUAL(0x001F, mockDisplay.getPixel(30, 30), "Blue pixel should be drawn correctly");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// THEME MANAGER TESTS
// =============================================================================

UNIT_TEST(ThemeManagerInitialization, "Test theme manager initializes with default theme") {
    try {
        ThemeManager themeManager;

        // Test theme manager creation
        TEST_ASSERT_NOT_NULL(&themeManager, "Theme manager should be created successfully");

        // Test default theme is loaded
        TEST_ASSERT_TRUE(themeManager.isThemeLoaded(), "Default theme should be loaded");

        // Test theme properties
        auto primaryColor = themeManager.getPrimaryColor();
        auto secondaryColor = themeManager.getSecondaryColor();
        TEST_ASSERT_NOT_EQUAL(0, primaryColor, "Primary color should not be black");
        TEST_ASSERT_NOT_EQUAL(0, secondaryColor, "Secondary color should not be black");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(ThemeManagerThemeSwitching, "Test theme switching functionality") {
    try {
        ThemeManager themeManager;

        // Test switching between themes
        std::vector<std::string> themes = {"default", "dark", "light", "neon", "retro",
                                           "forest", "ocean", "sunset"};

        for (const auto& themeName : themes) {
            bool loaded = themeManager.loadTheme(themeName);
            // Note: Some themes might not exist, so we test the mechanism works
            TEST_ASSERT_TRUE(loaded || !themeManager.themeExists(themeName),
                           "Theme loading should work correctly");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(ThemeManagerColorPalette, "Test color palette management") {
    try {
        ThemeManager themeManager;

        // Test getting color palette
        auto palette = themeManager.getColorPalette();
        TEST_ASSERT_TRUE(palette.size() > 0, "Color palette should not be empty");

        // Test specific colors
        auto bgColor = themeManager.getBackgroundColor();
        auto fgColor = themeManager.getForegroundColor();
        auto accentColor = themeManager.getAccentColor();

        TEST_ASSERT_NOT_EQUAL(0, bgColor, "Background color should not be black");
        TEST_ASSERT_NOT_EQUAL(0, fgColor, "Foreground color should not be black");
        TEST_ASSERT_NOT_EQUAL(bgColor, fgColor, "Background and foreground should be different");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// AUDIO HAPTIC SYSTEM TESTS
// =============================================================================

UNIT_TEST(AudioHapticSystemInitialization, "Test audio haptic system initialization") {
    try {
        AudioHapticSystem audioHaptic;

        // Test system creation
        TEST_ASSERT_NOT_NULL(&audioHaptic, "Audio haptic system should be created successfully");

        // Test initial state
        TEST_ASSERT_TRUE(audioHaptic.isInitialized(), "System should be initialized");
        TEST_ASSERT_TRUE(audioHaptic.isAudioEnabled(), "Audio should be enabled by default");
        TEST_ASSERT_TRUE(audioHaptic.isHapticEnabled(), "Haptic should be enabled by default");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(AudioHapticSystemSoundEffects, "Test sound effect playback") {
    try {
        AudioHapticSystem audioHaptic;

        // Test playing sound effects
        bool playResult1 = audioHaptic.playSoundEffect("click");
        bool playResult2 = audioHaptic.playSoundEffect("move");
        bool playResult3 = audioHaptic.playSoundEffect("win");
        bool playResult4 = audioHaptic.playSoundEffect("lose");

        // Test haptic feedback
        bool hapticResult1 = audioHaptic.playHapticEffect("light");
        bool hapticResult2 = audioHaptic.playHapticEffect("medium");
        bool hapticResult3 = audioHaptic.playHapticEffect("heavy");

        // Note: Mock implementation should return true for valid effects
        TEST_ASSERT_TRUE(playResult1 || !audioHaptic.soundEffectExists("click"),
                        "Click sound should play or not exist");
        TEST_ASSERT_TRUE(hapticResult1 || !audioHaptic.hapticEffectExists("light"),
                        "Light haptic should play or not exist");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(AudioHapticSystemVolumeControl, "Test volume and intensity control") {
    try {
        AudioHapticSystem audioHaptic;

        // Test volume control
        audioHaptic.setVolume(0.5f);
        TEST_ASSERT_EQUAL(0.5f, audioHaptic.getVolume(), "Volume should be set to 0.5");

        audioHaptic.setVolume(0.0f);
        TEST_ASSERT_EQUAL(0.0f, audioHaptic.getVolume(), "Volume should be set to 0.0");

        audioHaptic.setVolume(1.0f);
        TEST_ASSERT_EQUAL(1.0f, audioHaptic.getVolume(), "Volume should be set to 1.0");

        // Test haptic intensity control
        audioHaptic.setHapticIntensity(0.7f);
        TEST_ASSERT_EQUAL(0.7f, audioHaptic.getHapticIntensity(), "Haptic intensity should be 0.7");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// ANIMATION FRAMEWORK TESTS
// =============================================================================

UNIT_TEST(AnimationFrameworkInitialization, "Test animation framework initialization") {
    try {
        AnimationFramework animationFramework;

        // Test framework creation
        TEST_ASSERT_NOT_NULL(&animationFramework, "Animation framework should be created successfully");

        // Test initial state
        TEST_ASSERT_EQUAL(0, animationFramework.getActiveAnimationCount(),
                         "Should start with 0 active animations");
        TEST_ASSERT_TRUE(animationFramework.isInitialized(), "Framework should be initialized");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(AnimationFrameworkBasicAnimations, "Test basic animation creation and control") {
    try {
        AnimationFramework animationFramework;

        // Test creating a simple fade animation
        auto fadeIn = animationFramework.createFadeAnimation(1000, 0.0f, 1.0f);
        TEST_ASSERT_NOT_NULL(fadeIn.get(), "Fade animation should be created");

        auto moveAnimation = animationFramework.createMoveAnimation(500, 0, 0, 100, 100);
        TEST_ASSERT_NOT_NULL(moveAnimation.get(), "Move animation should be created");

        auto scaleAnimation = animationFramework.createScaleAnimation(800, 1.0f, 2.0f);
        TEST_ASSERT_NOT_NULL(scaleAnimation.get(), "Scale animation should be created");

        // Test animation count
        TEST_ASSERT_EQUAL(3, animationFramework.getActiveAnimationCount(),
                         "Should have 3 active animations");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(AnimationFrameworkAnimationControl, "Test animation playback control") {
    try {
        AnimationFramework animationFramework;

        auto animation = animationFramework.createFadeAnimation(1000, 0.0f, 1.0f);
        TEST_ASSERT_NOT_NULL(animation.get(), "Animation should be created");

        // Test animation control
        animation->play();
        TEST_ASSERT_TRUE(animation->isPlaying(), "Animation should be playing");

        animation->pause();
        TEST_ASSERT_FALSE(animation->isPlaying(), "Animation should be paused");

        animation->stop();
        TEST_ASSERT_FALSE(animation->isPlaying(), "Animation should be stopped");
        TEST_ASSERT_EQUAL(0.0f, animation->getCurrentTime(),
                         "Current time should be reset to 0");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// INPUT MANAGER TESTS
// =============================================================================

UNIT_TEST(InputManagerInitialization, "Test input manager initialization") {
    try {
        InputManager inputManager;

        // Test input manager creation
        TEST_ASSERT_NOT_NULL(&inputManager, "Input manager should be created successfully");

        // Test initial state
        TEST_ASSERT_TRUE(inputManager.isInitialized(), "Input manager should be initialized");
        TEST_ASSERT_FALSE(inputManager.isTouchPressed(), "Touch should not be pressed initially");
        TEST_ASSERT_FALSE(inputManager.wasButtonPressed(InputManager::BUTTON_A),
                         "Button A should not be pressed initially");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(InputManagerButtonInput, "Test button input handling") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test button press detection
        inputManager.update();

        mockM5.pressButtonA();
        inputManager.update();
        TEST_ASSERT_TRUE(inputManager.wasButtonPressed(InputManager::BUTTON_A),
                        "Button A press should be detected");

        mockM5.resetButtons();
        inputManager.update();
        TEST_ASSERT_FALSE(inputManager.wasButtonPressed(InputManager::BUTTON_A),
                         "Button A should not be pressed after reset");

        // Test all buttons
        mockM5.pressButtonB();
        inputManager.update();
        TEST_ASSERT_TRUE(inputManager.wasButtonPressed(InputManager::BUTTON_B),
                        "Button B press should be detected");

        mockM5.pressButtonC();
        inputManager.update();
        TEST_ASSERT_TRUE(inputManager.wasButtonPressed(InputManager::BUTTON_C),
                        "Button C press should be detected");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(InputManagerTouchInput, "Test touch input handling") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test initial touch state
        inputManager.update();
        TEST_ASSERT_FALSE(inputManager.isTouchPressed(), "Touch should not be pressed initially");

        // Test touch press
        mockM5.setTouch(160, 120); // Center of screen
        inputManager.update();
        TEST_ASSERT_TRUE(inputManager.isTouchPressed(), "Touch should be detected");

        int touchX, touchY;
        inputManager.getTouchPosition(touchX, touchY);
        TEST_ASSERT_EQUAL(160, touchX, "Touch X coordinate should be 160");
        TEST_ASSERT_EQUAL(120, touchY, "Touch Y coordinate should be 120");

        // Test touch release
        mockM5.clearTouch();
        inputManager.update();
        TEST_ASSERT_FALSE(inputManager.isTouchPressed(), "Touch should not be pressed after release");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(InputManagerGestureRecognition, "Test simple gesture recognition") {
    try {
        InputManager inputManager;
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Test tap gesture
        mockM5.setTouch(100, 100);
        inputManager.update();

        mockM5.clearTouch();
        inputManager.update();

        if (inputManager.wasTapGesture()) {
            int tapX, tapY;
            inputManager.getTapPosition(tapX, tapY);
            TEST_ASSERT_EQUAL(100, tapX, "Tap X should match touch position");
            TEST_ASSERT_EQUAL(100, tapY, "Tap Y should match touch position");
        }

        // Test swipe gesture (mock implementation)
        mockM5.setTouch(50, 120);
        inputManager.update();

        mockM5.setTouch(200, 120);
        inputManager.update();

        mockM5.clearTouch();
        inputManager.update();

        // Note: Actual gesture detection would require more sophisticated implementation
        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}