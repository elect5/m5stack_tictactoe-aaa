/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            CROSS-GAME COMPATIBILITY TESTING FRAMEWORK                        ║
 * ║               AAA Quality Game Interoperability System                     ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Ensures consistent behavior and compatibility across all platform games   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once

#include <Arduino.h>
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <functional>
#include "../include/games/GameRegistry.h"
#include "../include/games/AutoDiscoveryGameRegistry.h"
#include "TestFramework.h"

// =============================================================================
// COMPATIBILITY TESTING CONFIGURATION
// =============================================================================

/**
 * @brief Game compatibility requirements
 */
struct CompatibilityRequirements {
    // API compatibility
    bool consistentGameInterface = true;
    bool uniformInputHandling = true;
    bool standardizedAudioAPI = true;
    bool consistentHapticAPI = true;
    bool unifiedSaveSystem = true;

    // Performance compatibility
    float minFPS = 30.0f;
    size_t maxMemoryUsage = 256 * 1024; // 256KB
    float maxLoadTime = 3.0f; // seconds
    int maxTransitionTime = 500; // milliseconds

    // State management
    bool consistentGameStateHandling = true;
    bool uniformPauseBehavior = true;
    bool standardizedSaveFormat = true;
    bool compatibleScoreSystem = true;

    // UI compatibility
    bool consistentMenuNavigation = true;
    bool uniformButtonMappings = true;
    bool standardizedThemeSupport = true;
    bool compatibleFontRendering = true;

    // Hardware compatibility
    bool consistentTouchHandling = true;
    bool uniformIMUCalibration = true;
    bool standardizedPowerManagement = true;
    bool compatibleAudioLevels = true;
};

/**
 * @brief Game interaction test case
 */
struct GameInteractionTest {
    std::string testName;
    std::string gameA;
    std::string gameB;
    std::function<TestResult()> testFunction;
    std::string description;
    bool critical = false;
};

/**
 * @brief Compatibility test results
 */
struct CompatibilityTestResults {
    std::string testSuiteName;
    int totalTests = 0;
    int passedTests = 0;
    int failedTests = 0;
    int warningTests = 0;

    float compatibilityScore = 0.0f; // 0-100
    bool isAAACompliant = false;

    std::vector<std::string> criticalFailures;
    std::vector<std::string> warnings;
    std::vector<std::string> recommendations;

    std::map<std::string, bool> categoryResults; // API, Performance, State, UI, Hardware
    std::chrono::milliseconds totalTestTime;
};

/**
 * @brief Game state snapshot
 */
struct GameStateSnapshot {
    std::string gameName;
    std::string version;
    std::map<std::string, std::string> variables;
    std::vector<uint8_t> binaryState;
    size_t memoryUsage;
    float currentFPS;
    uint32_t timestamp;
};

// =============================================================================
// CROSS-GAME COMPATIBILITY FRAMEWORK
// =============================================================================

class CrossGameCompatibilityTester {
private:
    CompatibilityRequirements requirements;
    std::vector<std::string> availableGames;
    std::map<std::string, GameStateSnapshot> gameStates;
    std::vector<CompatibilityTestResults> testResults;
    bool isInitialized = false;

    // Test categories
    enum class TestCategory {
        API_COMPATIBILITY,
        PERFORMANCE_COMPATIBILITY,
        STATE_COMPATIBILITY,
        UI_COMPATIBILITY,
        HARDWARE_COMPATIBILITY,
        RESOURCE_COMPATIBILITY,
        TRANSITION_COMPATIBILITY
    };

public:
    CrossGameCompatibilityTester();

    // =============================================================================
    // INITIALIZATION
    // =============================================================================

    /**
     * @brief Initialize compatibility tester
     * @return True if initialization successful
     */
    bool initialize();

    /**
     * @brief Discover all available games
     * @return True if discovery successful
     */
    bool discoverGames();

    /**
     * @brief Load all games for testing
     * @return True if loading successful
     */
    bool loadAllGames();

    /**
     * @brief Set compatibility requirements
     * @param req New requirements
     */
    void setRequirements(const CompatibilityRequirements& req) { requirements = req; }

    // =============================================================================
    // API COMPATIBILITY TESTING
    // =============================================================================

    /**
     * @brief Test API compatibility across games
     * @return API compatibility results
     */
    CompatibilityTestResults testAPICompatibility();

    /**
     * @brief Test input API consistency
     * @return Input API test results
     */
    TestResult testInputAPIConsistency();

    /**
     * @brief Test audio API compatibility
     * @return Audio API test results
     */
    TestResult testAudioAPICompatibility();

    /**
     * @brief Test haptic API compatibility
     * @return Haptic API test results
     */
    TestResult testHapticAPICompatibility();

    /**
     * @brief Test rendering API consistency
     * @return Rendering API test results
     */
    TestResult testRenderingAPIConsistency();

    /**
     * @brief Test save system compatibility
     * @return Save system test results
     */
    TestResult testSaveSystemCompatibility();

    // =============================================================================
    // PERFORMANCE COMPATIBILITY TESTING
    // =============================================================================

    /**
     * @brief Test performance compatibility across games
     * @return Performance compatibility results
     */
    CompatibilityTestResults testPerformanceCompatibility();

    /**
     * @brief Test memory usage consistency
     * @return Memory usage test results
     */
    TestResult testMemoryUsageConsistency();

    /**
     * @brief Test FPS consistency across games
     * @return FPS consistency test results
     */
    TestResult testFPSConsistency();

    /**
     * @brief Test load time consistency
     * @return Load time test results
     */
    TestResult testLoadTimeConsistency();

    /**
     * @brief Test CPU usage compatibility
     * @return CPU usage test results
     */
    TestResult testCPUUsageCompatibility();

    // =============================================================================
    // STATE MANAGEMENT COMPATIBILITY
    // =============================================================================

    /**
     * @brief Test state management compatibility
     * @return State compatibility results
     */
    CompatibilityTestResults testStateCompatibility();

    /**
     * @brief Test pause/resume behavior consistency
     * @return Pause behavior test results
     */
    TestResult testPauseBehaviorConsistency();

    /**
     * @brief Test save/load state compatibility
     * @return Save/load test results
     */
    TestResult testSaveLoadStateCompatibility();

    /**
     * @brief Test score system compatibility
     * @return Score system test results
     */
    TestResult testScoreSystemCompatibility();

    /**
     * @brief Test settings compatibility
     * @return Settings test results
     */
    TestResult testSettingsCompatibility();

    // =============================================================================
    // UI COMPATIBILITY TESTING
    // =============================================================================

    /**
     * @brief Test UI compatibility across games
     * @return UI compatibility results
     */
    CompatibilityTestResults testUICompatibility();

    /**
     * @brief Test menu navigation consistency
     * @return Menu navigation test results
     */
    TestResult testMenuNavigationConsistency();

    /**
     * @brief Test button mapping consistency
     * @return Button mapping test results
     */
    TestResult testButtonMappingConsistency();

    /**
     * @brief Test theme compatibility
     * @return Theme compatibility test results
     */
    TestResult testThemeCompatibility();

    /**
     * @brief Test font rendering consistency
     * @return Font rendering test results
     */
    TestResult testFontRenderingConsistency();

    // =============================================================================
    // HARDWARE COMPATIBILITY TESTING
    // =============================================================================

    /**
     * @brief Test hardware compatibility across games
     * @return Hardware compatibility results
     */
    CompatibilityTestResults testHardwareCompatibility();

    /**
     * @brief Test touch handling consistency
     * @return Touch handling test results
     */
    TestResult testTouchHandlingConsistency();

    /**
     * @brief Test IMU usage compatibility
     * @return IMU usage test results
     */
    TestResult testIMUUsageCompatibility();

    /**
     * @brief Test power management consistency
     * @return Power management test results
     */
    TestResult testPowerManagementConsistency();

    /**
     * @brief Test audio level consistency
     * @return Audio level test results
     */
    TestResult testAudioLevelConsistency();

    // =============================================================================
    // GAME TRANSITION TESTING
    // =============================================================================

    /**
     * @brief Test game transition compatibility
     * @return Transition compatibility results
     */
    CompatibilityTestResults testGameTransitions();

    /**
     * @brief Test smooth game switching
     * @return Game switching test results
     */
    TestResult testSmoothGameSwitching();

    /**
     * @brief Test resource cleanup during transitions
     * @return Resource cleanup test results
     */
    TestResult testResourceCleanup();

    /**
     * @brief Test state preservation during transitions
     * @return State preservation test results
     */
    TestResult testStatePreservation();

    /**
     * @brief Test memory leak prevention during transitions
     * @return Memory leak test results
     */
    TestResult testMemoryLeakPrevention();

    // =============================================================================
    // RESOURCE COMPATIBILITY TESTING
    // =============================================================================

    /**
     * @brief Test resource compatibility across games
     * @return Resource compatibility results
     */
    CompatibilityTestResults testResourceCompatibility();

    /**
     * @brief Test shared resource access
     * @return Shared resource test results
     */
    TestResult testSharedResourceAccess();

    /**
     * @brief Test resource contention handling
     * @return Resource contention test results
     */
    TestResult testResourceContentionHandling();

    /**
     * @brief Test resource cleanup consistency
     * @return Resource cleanup test results
     */
    TestResult testResourceCleanupConsistency();

    // =============================================================================
    // INTEGRATION TESTING
    // =============================================================================

    /**
     * @brief Test integration between specific games
     * @param gameA First game name
     * @param gameB Second game name
     * @return Integration test results
     */
    CompatibilityTestResults testGameIntegration(const std::string& gameA, const std::string& gameB);

    /**
     * @brief Test all game interactions
     * @return All interaction test results
     */
    std::vector<CompatibilityTestResults> testAllGameInteractions();

    /**
     * @brief Test game sequence execution
     * @param gameSequence Ordered list of games to test
     * @return Sequence test results
     */
    CompatibilityTestResults testGameSequence(const std::vector<std::string>& gameSequence);

    // =============================================================================
    // COMPREHENSIVE TESTING
    // =============================================================================

    /**
     * @brief Run full compatibility test suite
     * @return Complete test results
     */
    CompatibilityTestResults runFullCompatibilityTestSuite();

    /**
     * @brief Run quick compatibility check
     * @return Quick check results
     */
    CompatibilityTestResults runQuickCompatibilityCheck();

    /**
     * @brief Run stress test with rapid game switching
     * @param cycles Number of game switching cycles
     * @return Stress test results
     */
    CompatibilityTestResults runGameSwitchingStressTest(int cycles = 1000);

    // =============================================================================
    // REPORTING AND ANALYSIS
    // =============================================================================

    /**
     * @brief Generate compatibility report
     * @return Formatted compatibility report
     */
    std::string generateCompatibilityReport();

    /**
     * @brief Get overall compatibility score
     * @return Compatibility score (0-100)
     */
    float getOverallCompatibilityScore();

    /**
     * @brief Identify compatibility issues
     * @return List of identified issues
     */
    std::vector<std::string> identifyCompatibilityIssues();

    /**
     * @brief Get compatibility recommendations
     * @return List of recommendations
     */
    std::vector<std::string> getCompatibilityRecommendations();

    /**
     * @brief Check if platform meets AAA standards
     * @return True if AAA compliant
     */
    bool meetsAAAStandards();

    // =============================================================================
    // UTILITY METHODS
    // =============================================================================

    /**
     * @brief Get available games list
     * @return List of available games
     */
    const std::vector<std::string>& getAvailableGames() const { return availableGames; }

    /**
     * @brief Get all test results
     * @return All test results
     */
    const std::vector<CompatibilityTestResults>& getAllResults() const { return testResults; }

    /**
     * @brief Add custom interaction test
     * @param test Test case to add
     */
    void addInteractionTest(const GameInteractionTest& test);

private:
    // =============================================================================
    // INTERNAL TESTING METHODS
    // =============================================================================

    void initializeGameRegistry();
    void loadGameState(const std::string& gameName);
    void saveGameState(const std::string& gameName);
    void switchToGame(const std::string& gameName);
    void cleanupGameResources(const std::string& gameName);

    bool validateGameState(const GameStateSnapshot& state);
    bool compareGameStates(const GameStateSnapshot& stateA, const GameStateSnapshot& stateB);

    void measurePerformanceMetrics(const std::string& gameName);
    void measureMemoryUsage(const std::string& gameName);
    void measureResourceUsage(const std::string& gameName);

    std::vector<GameInteractionTest> interactionTests;
    void createDefaultInteractionTests();
};

// =============================================================================
// COMPATIBILITY TESTING MACROS
// =============================================================================

#define COMPATIBILITY_TEST_API(name, description) \
    INTEGRATION_TEST(name, description, []() -> TestResult { \
        CrossGameCompatibilityTester tester; \
        tester.initialize(); \
        return tester.testInputAPIConsistency(); \
    })

#define COMPATIBILITY_TEST_PERFORMANCE(name, description) \
    INTEGRATION_TEST(name, description, []() -> TestResult { \
        CrossGameCompatibilityTester tester; \
        tester.initialize(); \
        return tester.testMemoryUsageConsistency(); \
    })

#define COMPATIBILITY_TEST_TRANSITION(name, description) \
    INTEGRATION_TEST(name, description, []() -> TestResult { \
        CrossGameCompatibilityTester tester; \
        tester.initialize(); \
        return tester.testSmoothGameSwitching(); \
    })

// =============================================================================
// TEST REGISTRATION
// =============================================================================

// API Compatibility Tests
COMPATIBILITY_TEST_API(Input_API_Consistency, "Test input handling API consistency across all games")
COMPATIBILITY_TEST_API(Audio_API_Compatibility, "Test audio API compatibility across games")
COMPATIBILITY_TEST_API(Haptic_API_Compatibility, "Test haptic feedback API compatibility")
COMPATIBILITY_TEST_API(Rendering_API_Consistency, "Test rendering API consistency across games")
COMPATIBILITY_TEST_API(Save_System_Compatibility, "Test save/load system compatibility")

// Performance Compatibility Tests
COMPATIBILITY_TEST_PERFORMANCE(Memory_Usage_Consistency, "Test memory usage patterns across games")
COMPATIBILITY_TEST_PERFORMANCE(FPS_Consistency, "Test frame rate consistency across games")
COMPATIBILITY_TEST_PERFORMANCE(Load_Time_Consistency, "Test game loading time consistency")
COMPATIBILITY_TEST_PERFORMANCE(CPU_Usage_Consistency, "Test CPU usage patterns across games")

// State Management Compatibility Tests
INTEGRATION_TEST(Pause_Behavior_Consistency, "Test pause/resume behavior consistency")
INTEGRATION_TEST(Save_Load_State_Compatibility, "Test save/load state compatibility")
INTEGRATION_TEST(Score_System_Compatibility, "Test scoring system compatibility")
INTEGRATION_TEST(Settings_Compatibility, "Test game settings compatibility")

// UI Compatibility Tests
INTEGRATION_TEST(Menu_Navigation_Consistency, "Test menu navigation consistency")
INTEGRATION_TEST(Button_Mapping_Consistency, "Test button mapping consistency")
INTEGRATION_TEST(Theme_Compatibility, "Test theme system compatibility")
INTEGRATION_TEST(Font_Rendering_Consistency, "Test font rendering consistency")

// Hardware Compatibility Tests
INTEGRATION_TEST(Touch_Handling_Consistency, "Test touch handling consistency")
INTEGRATION_TEST(IMU_Usage_Compatibility, "Test IMU sensor usage compatibility")
INTEGRATION_TEST(Power_Management_Consistency, "Test power management consistency")
INTEGRATION_TEST(Audio_Level_Consistency, "Test audio level consistency")

// Game Transition Tests
COMPATIBILITY_TEST_TRANSITION(Smooth_Game_Switching, "Test smooth game switching without issues")
COMPATIBILITY_TEST_TRANSITION(Resource_Cleanup, "Test proper resource cleanup during transitions")
COMPATIBILITY_TEST_TRANSITION(State_Preservation, "Test game state preservation during transitions")
COMPATIBILITY_TEST_TRANSITION(Memory_Leak_Prevention, "Test memory leak prevention during game switching")

// Resource Compatibility Tests
INTEGRATION_TEST(Shared_Resource_Access, "Test shared resource access patterns")
INTEGRATION_TEST(Resource_Contention, "Test resource contention handling")
INTEGRATION_TEST(Resource_Cleanup_Consistency, "Test resource cleanup consistency")

// Integration Stress Tests
STRESS_TEST(Game_Switching_Stress, "Stress test rapid game switching")
STRESS_TEST(Resource_Contention_Stress, "Stress test resource contention scenarios")
STRESS_TEST_Memory_Transition_Stress, "Stress test memory usage during transitions")

#endif // CROSS_GAME_COMPATIBILITY_TESTS_H