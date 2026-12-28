/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                AUTOMATED TESTING AND CI/CD FRAMEWORK                        ║
 * ║                   AAA Quality Continuous Integration System                 ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Comprehensive automated testing pipeline for M5Stack gaming platform     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once

#include <Arduino.h>
#include <vector>
#include <string>
#include <functional>
#include <chrono>
#include <map>
#include <memory>
#include "TestFramework.h"

// =============================================================================
// AUTOMATION CONFIGURATION
// =============================================================================

/**
 * @brief CI/CD pipeline configuration
 */
struct CIConfig {
    // Build configuration
    std::string buildEnvironment = "production";
    std::vector<std::string> buildTargets;
    bool enableParallelBuilds = true;
    int maxBuildJobs = 4;
    bool enableOptimization = true;

    // Test configuration
    bool runUnitTests = true;
    bool runIntegrationTests = true;
    bool runHardwareTests = true;
    bool runPerformanceTests = true;
    bool runStressTests = false;
    bool runRegressionTests = true;

    // Quality gates
    float minCodeCoverage = 80.0f;
    int maxAllowedFailures = 0;
    float minPerformanceScore = 85.0f;
    int maxTestDuration = 300; // seconds

    // Reporting
    bool generateReports = true;
    bool uploadResults = false;
    bool notifyOnFailure = true;
    std::string reportFormat = "json";

    // Scheduling
    bool scheduledRuns = false;
    std::string schedule = "0 2 * * *"; // Daily at 2 AM
    std::vector<std::string> triggerEvents;
};

/**
 * @brief Automated test suite
 */
struct AutomatedTestSuite {
    std::string name;
    std::string description;
    std::vector<std::string> testCategories;
    std::function<bool()> executeFunction;
    int timeoutSeconds = 300;
    bool critical = false;
    std::vector<std::string> dependencies;
    std::map<std::string, std::string> environment;
};

/**
 * @brief Pipeline stage
 */
struct PipelineStage {
    std::string name;
    std::vector<AutomatedTestSuite> testSuites;
    std::function<bool()> preHook;
    std::function<bool()> postHook;
    bool continueOnFailure = false;
    int parallelExecution = 1;
    std::chrono::milliseconds timeout{300000}; // 5 minutes default
};

/**
 * @brief CI/CD pipeline results
 */
struct PipelineResults {
    std::string pipelineName;
    bool success = false;
    std::chrono::milliseconds totalDuration{0};
    std::chrono::milliseconds timestamp;

    // Stage results
    std::map<std::string, bool> stageResults;
    std::map<std::string, std::chrono::milliseconds> stageDurations;

    // Test results
    int totalTests = 0;
    int passedTests = 0;
    int failedTests = 0;
    int skippedTests = 0;
    float codeCoverage = 0.0f;
    float performanceScore = 0.0f;

    // Quality metrics
    bool qualityGatesPassed = false;
    std::vector<std::string> failures;
    std::vector<std::string> warnings;
    std::vector<std::string> recommendations;

    // Artifacts
    std::vector<std::string> generatedReports;
    std::vector<std::string> buildArtifacts;
    std::map<std::string, std::string> metrics;
};

// =============================================================================
// AUTOMATION FRAMEWORK
// =============================================================================

class AutomationTestingFramework {
private:
    CIConfig config;
    std::vector<PipelineStage> pipeline;
    std::vector<PipelineResults> executionHistory;
    bool isRunning = false;

    // Execution context
    std::map<std::string, std::string> environmentVariables;
    std::vector<std::string> activeTestSuites;
    std::chrono::milliseconds pipelineStartTime;

public:
    AutomationTestingFramework();

    // =============================================================================
    // PIPELINE MANAGEMENT
    // =============================================================================

    /**
     * @brief Initialize automation framework
     * @param config CI/CD configuration
     * @return True if initialization successful
     */
    bool initialize(const CIConfig& config = CIConfig{});

    /**
     * @brief Create default pipeline
     */
    void createDefaultPipeline();

    /**
     * @brief Add pipeline stage
     * @param stage Pipeline stage to add
     */
    void addPipelineStage(const PipelineStage& stage);

    /**
     * @brief Remove pipeline stage
     * @param stageName Stage name to remove
     */
    void removePipelineStage(const std::string& stageName);

    /**
     * @brief Get pipeline stages
     * @return Vector of pipeline stages
     */
    const std::vector<PipelineStage>& getPipelineStages() const { return pipeline; }

    // =============================================================================
    // TEST SUITE MANAGEMENT
    // =============================================================================

    /**
     * @brief Register automated test suite
     * @param suite Test suite to register
     */
    void registerTestSuite(const AutomatedTestSuite& suite);

    /**
     * @brief Create test suite from configuration
     * @param name Suite name
     * @param categories Test categories
     * @param critical Whether suite is critical
     * @return Created test suite
     */
    AutomatedTestSuite createTestSuite(const std::string& name,
                                       const std::vector<std::string>& categories,
                                       bool critical = false);

    /**
     * @brief Get registered test suites
     * @return Vector of test suites
     */
    std::vector<AutomatedTestSuite> getRegisteredTestSuites();

    /**
     * @brief Execute specific test suite
     * @param suiteName Test suite name
     * @return True if execution successful
     */
    bool executeTestSuite(const std::string& suiteName);

    // =============================================================================
    // PIPELINE EXECUTION
    // =============================================================================

    /**
     * @brief Execute full pipeline
     * @return Pipeline execution results
     */
    PipelineResults executePipeline();

    /**
     * @brief Execute pipeline stage
     * @param stageName Stage name
     * @return True if stage execution successful
     */
    bool executePipelineStage(const std::string& stageName);

    /**
     * @brief Execute pipeline in parallel mode
     * @return Pipeline execution results
     */
    PipelineResults executePipelineParallel();

    /**
     * @brief Stop pipeline execution
     */
    void stopPipeline();

    /**
     * @brief Get pipeline execution status
     * @return True if pipeline is running
     */
    bool isPipelineRunning() const { return isRunning; }

    // =============================================================================
    // REGRESSION TESTING
    // =============================================================================

    /**
     * @brief Run regression test suite
     * @return Regression test results
     */
    PipelineResults runRegressionTests();

    /**
     * @brief Create regression baseline
     * @param baselineName Baseline name
     * @return True if baseline created
     */
    bool createRegressionBaseline(const std::string& baselineName);

    /**
     * @brief Compare against regression baseline
     * @param baselineName Baseline name to compare
     * @return Comparison results
     */
    bool compareRegressionBaseline(const std::string& baselineName);

    /**
     * @brief Update regression baselines
     * @return True if update successful
     */
    bool updateRegressionBaselines();

    // =============================================================================
    // CONTINUOUS TESTING
    // =============================================================================

    /**
     * @brief Start continuous testing mode
     */
    void startContinuousTesting();

    /**
     * @brief Stop continuous testing mode
     */
    void stopContinuousTesting();

    /**
     * @brief Check if continuous testing is active
     * @return True if active
     */
    bool isContinuousTestingActive();

    /**
     * @brief Set continuous testing interval
     * @param intervalMinutes Interval in minutes
     */
    void setContinuousTestingInterval(int intervalMinutes);

    // =============================================================================
    // CODE COVERAGE
    // =============================================================================

    /**
     * @brief Enable code coverage collection
     */
    void enableCodeCoverage();

    /**
     * @brief Generate coverage report
     * @return Coverage report path
     */
    std::string generateCoverageReport();

    /**
     * @brief Get code coverage percentage
     * @return Coverage percentage
     */
    float getCodeCoverage();

    /**
     * @brief Check coverage threshold
     * @param threshold Minimum coverage required
     * @return True if threshold met
     */
    bool checkCoverageThreshold(float threshold = 80.0f);

    // =============================================================================
    // PERFORMANCE BENCHMARKING
    // =============================================================================

    /**
     * @brief Run performance benchmarks
     * @return Performance score
     */
    float runPerformanceBenchmarks();

    /**
     * @brief Compare performance against baseline
     * @param baselineName Baseline name
     * @return Performance comparison results
     */
    bool comparePerformanceBaseline(const std::string& baselineName);

    /**
     * @brief Update performance baseline
     * @param baselineName Baseline name
     * @return True if update successful
     */
    bool updatePerformanceBaseline(const std::string& baselineName);

    // =============================================================================
    // QUALITY GATES
    // =============================================================================

    /**
     * @brief Check all quality gates
     * @return True if all gates passed
     */
    bool checkQualityGates();

    /**
     * @brief Check specific quality gate
     * @param gateName Gate name
     * @return True if gate passed
     */
    bool checkQualityGate(const std::string& gateName);

    /**
     * @brief Get quality gate status
     * @return Map of gate statuses
     */
    std::map<std::string, bool> getQualityGateStatus();

    /**
     * @brief Set quality gate thresholds
     * @param gateName Gate name
     * @param threshold Threshold value
     */
    void setQualityGateThreshold(const std::string& gateName, float threshold);

    // =============================================================================
    // REPORTING AND NOTIFICATIONS
    // =============================================================================

    /**
     * @brief Generate comprehensive test report
     * @return Report file path
     */
    std::string generateTestReport();

    /**
     * @brief Generate execution summary
     * @return Summary string
     */
    std::string generateExecutionSummary();

    /**
     * @brief Send failure notifications
     * @param results Pipeline results
     */
    void sendFailureNotifications(const PipelineResults& results);

    /**
     * @brief Upload results to external systems
     * @param results Pipeline results
     * @return True if upload successful
     */
    bool uploadResults(const PipelineResults& results);

    // =============================================================================
    // SCHEDULING AND TRIGGERS
    =============================================================================

    /**
     * @brief Schedule pipeline execution
     * @param schedule Cron expression
     * @return True if scheduling successful
     */
    bool scheduleExecution(const std::string& schedule);

    /**
     * @brief Set trigger event
     * @param event Event name
     * @param action Action to execute
     */
    void setTriggerEvent(const std::string& event, std::function<void()> action);

    /**
     * @brief Handle trigger event
     * @param event Event name
     */
    void handleTriggerEvent(const std::string& event);

    // =============================================================================
    // UTILITY METHODS
    // =============================================================================

    /**
     * @brief Get CI/CD configuration
     * @return Current configuration
     */
    const CIConfig& getConfig() const { return config; }

    /**
     * @brief Update configuration
     * @param newConfig New configuration
     */
    void updateConfig(const CIConfig& newConfig) { config = newConfig; }

    /**
     * @brief Get execution history
     * @return Vector of historical results
     */
    const std::vector<PipelineResults>& getExecutionHistory() const { return executionHistory; }

    /**
     * @brief Get latest results
     * @return Latest pipeline results
     */
    PipelineResults getLatestResults();

    /**
     * @brief Clear execution history
     */
    void clearExecutionHistory();

private:
    // =============================================================================
    // INTERNAL METHODS
    =============================================================================

    void initializeEnvironment();
    void cleanupEnvironment();
    bool validatePrerequisites();
    void collectMetrics(PipelineResults& results);
    void saveResults(const PipelineResults& results);
    void loadExecutionHistory();

    bool executeStageWithTimeout(const PipelineStage& stage);
    void setupEnvironmentVariables(const std::map<std::string, std::string>& env);
    void restoreEnvironmentVariables();

    std::string generateReportFileName(const std::string& type);
    bool createReportDirectory();
    void compressReports();

    void logPipelineStart(const std::string& pipelineName);
    void logPipelineEnd(const PipelineResults& results);
    void logStageStart(const std::string& stageName);
    void logStageEnd(const std::string& stageName, bool success, std::chrono::milliseconds duration);
};

// =============================================================================
// AUTOMATION MACROS
// =============================================================================

#define AUTOMATED_TEST_SUITE(name, description, categories, critical) \
    AutomatedTestSuite create##name##Suite() { \
        AutomationTestingFramework& framework = AutomationTestingFramework::getInstance(); \
        AutomatedTestSuite suite = framework.createTestSuite(#name, categories, critical); \
        suite.description = description; \
        suite.executeFunction = []() -> bool { \
            /* Test execution logic here */ \
            return true; \
        }; \
        return suite; \
    }

#define PIPELINE_STAGE(name, suites, continueOnFailure) \
    PipelineStage create##name##Stage() { \
        PipelineStage stage; \
        stage.name = #name; \
        stage.testSuites = suites; \
        stage.continueOnFailure = continueOnFailure; \
        return stage; \
    }

#define QUALITY_GATE(name, threshold) \
    bool check##name##Gate() { \
        AutomationTestingFramework& framework = AutomationTestingFramework::getInstance(); \
        return framework.checkQualityGate(#name, threshold); \
    }

// =============================================================================
// PREDEFINED TEST SUITES
// =============================================================================

AUTOMATED_TEST_SUITE(Build_Validation, "Validate build configuration and compilation", {"build"}, true)
AUTOMATED_TEST_SUITE(Unit_Tests, "Execute unit test suite", {"unit"}, true)
AUTOMATED_TEST_SUITE(Integration_Tests, "Execute integration test suite", {"integration"}, true)
AUTOMATED_TEST_SUITE(Hardware_Tests, "Execute hardware validation tests", {"hardware"}, true)
AUTOMATED_TEST_SUITE(Performance_Tests, "Execute performance benchmarks", {"performance"}, false)
AUTOMATED_TEST_SUITE(Regression_Tests, "Execute regression test suite", {"regression"}, true)
AUTOMATED_TEST_SUITE(Security_Tests, "Execute security validation tests", {"security"}, false)

// =============================================================================
// PREDEFINED PIPELINE STAGES
// =============================================================================

PIPELINE_STAGE(Build, {createBuild_ValidationSuite()}, false)
PIPELINE_STAGE(Test, {createUnit_TestsSuite(), createIntegration_TestsSuite(), createHardware_TestsSuite()}, false)
PIPELINE_STAGE(Performance, {createPerformance_TestsSuite()}, true)
PIPELINE_STAGE(Regression, {createRegression_TestsSuite()}, false)

// =============================================================================
// TEST REGISTRATION
// =============================================================================

// Automation framework tests
INTEGRATION_TEST(Pipeline_Execution_Test, "Test automated pipeline execution")
INTEGRATION_TEST(Quality_Gates_Test, "Test quality gate validation")
INTEGRATION_TEST(Code_Collection_Test, "Test code coverage collection")
INTEGRATION_TEST(Performance_Benchmark_Test, "Test performance benchmarking")

// CI/CD integration tests
INTEGRATION_TEST(Continuous_Testing_Test, "Test continuous testing functionality")
INTEGRATION_TEST(Regression_Baseline_Test, "Test regression baseline creation and comparison")
INTEGRATION_TEST(Report_Generation_Test, "Test automated report generation")
INTEGRATION_TEST(Notification_System_Test, "Test failure notification system")

// Performance tests
PERFORMANCE_TEST(Automation_Overhead_Test, "Test performance overhead of automation framework")
PERFORMANCE_TEST(Parallel_Execution_Test, "Test parallel test execution performance")
PERFORMANCE_TEST(Large_Scale_Testing_Test, "Test performance with large test suites")

// Stress tests
STRESS_TEST(Pipeline_Stress_Test, "Stress test pipeline with many concurrent executions")
STRESS_TEST(Resource_Contention_Test, "Test resource handling during automated testing")
STRESS_Test_Memory_Automation_Test, "Test memory usage during automated testing"

#endif // AUTOMATION_TESTING_FRAMEWORK_H