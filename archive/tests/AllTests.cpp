/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - COMPREHENSIVE TEST SUITE                      ║
 * ║                       All Tests Registration Point                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "TestFramework.h"

// Include all test modules
#include "unit/EngineTests.h"
#include "unit/MenuTests.h"
#include "unit/GameTests.h"
#include "integration/TransitionTests.h"
#include "integration/CrossGameCompatibilityTests.h"
#include "hardware/InputTests.h"
#include "hardware/SensorTests.h"
#include "hardware/HardwareValidationTests.h"
#include "hardware/TouchControlValidationTests.h"
#include "hardware/FaultToleranceRecoveryTests.h"
#include "performance/PerformanceTests.h"
#include "performance/AdvancedPerformanceTests.h"
#include "performance/BatteryLifeImpactTests.h"
#include "stress/MemoryTests.h"
#include "stress/MemoryLeakDetectionTests.h"
#include "game-specific/TicTacToeTests.h"
#include "game-specific/TetrisTests.h"
#include "game-specific/SnakeTests.h"
#include "game-specific/TiltMazeTests.h"
#include "build/CompilationTests.h"
#include "automation/AutomationTestingFramework.h"
#include "usability/UserAcceptanceTestingFramework.h"
#include "ComprehensiveTestingFramework.h"

// =============================================================================
// AUTOMATIC TEST REGISTRATION
// =============================================================================

// This file automatically registers all tests when included
// No additional code needed - test registration happens via TEST_CASE macros

// =============================================================================
// MAIN ENTRY POINT FOR STANDALONE TEST EXECUTION
// =============================================================================

#ifdef TESTS_STANDALONE

int main() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("╔═══════════════════════════════════════════════════════════════════════════╗");
    Serial.println("║                    HIVE GAMES - COMPREHENSIVE TEST SUITE              ║");
    Serial.println("║                         AAA Quality Assurance                        ║");
    Serial.println("╚═══════════════════════════════════════════════════════════════════════════╝");
    Serial.println();

    // Initialize collective memory with test suite metadata
    TestFramework::getInstance().getMemoryUsage().action = "store";
    TestFramework::getInstance().getMemoryUsage().key = "hive/testing/metadata";
    TestFramework::getInstance().getMemoryUsage().namespace = "hive";
    TestFramework::getInstance().getMemoryUsage().value = R"({
        "testSuite": "comprehensive",
        "version": "1.0.0",
        "platform": "M5Stack Core2",
        "targetFPS": 40,
        "screenDimensions": {"width": 320, "height": 240},
        "testCategories": [
            "unit", "integration", "hardware",
            "performance", "stress", "game-specific",
            "build", "error-handling", "usability"
        ],
        "qualityGates": {
            "minFPS": 35,
            "maxMemoryUsage": 28000,
            "minTestCoverage": 80,
            "maxTestDuration": 300
        },
        "timestamp": "2025-12-20T10:00:00Z"
    })";

    // Run all tests
    TestFramework& framework = TestFramework::getInstance();
    framework.runAllTests();

    // Store final results in collective memory
    auto stats = framework.getStats();
    std::string resultsJson = R"({
        "totalTests": )" + std::to_string(stats.totalTests) + R"(,
        "passedTests": )" + std::to_string(stats.passedTests) + R"(,
        "failedTests": )" + std::to_string(stats.failedTests) + R"(,
        "skippedTests": )" + std::to_string(stats.skippedTests) + R"(,
        "errorTests": )" + std::to_string(stats.errorTests) + R"(,
        "coveragePercent": )" + std::to_string(stats.coveragePercent) + R"(,
        "qualityGatePassed": )" + std::to_string(stats.qualityGatePassed ? "true" : "false") + R"(,
        "executionTimeMs": )" + std::to_string(stats.totalDuration.count()) + R"(
    })";

    TestFramework::getInstance().getMemoryUsage().action = "store";
    TestFramework::getInstance().getMemoryUsage().key = "hive/testing/results";
    TestFramework::getInstance().getMemoryUsage().namespace = "hive";
    TestFramework::getInstance().getMemoryUsage().value = resultsJson;

    // Return appropriate exit code
    return stats.qualityGatePassed ? 0 : 1;
}

// Arduino compatibility
void setup() {
    main();
}

void loop() {
    // Empty loop for Arduino framework
}

#endif // TESTS_STANDALONE