/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                USER ACCEPTANCE TESTING (UAT) FRAMEWORK                       ║
 * ║                   AAA Quality User Experience Validation                    ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Comprehensive user experience testing for M5Stack gaming platform        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once

#include <Arduino.h>
#include <vector>
#include <string>
#include <map>
#include <functional>
#include <chrono>
#include "TestFramework.h"

// =============================================================================
// UAT CONFIGURATION
// =============================================================================

/**
 * @brief User testing configuration
 */
struct UATConfig {
    // Test environment
    std::string testEnvironment = "production";
    bool enableRealUserTesting = false;
    bool enableAutomatedUAT = true;
    bool enableAccessibilityTesting = true;
    bool enableUsabilityMetrics = true;

    // User profiles
    std::vector<std::string> userProfiles = {"beginner", "intermediate", "expert", "child", "elderly"};
    std::vector<std::string> testScenarios = {"first-time", "returning", "power-user", "accessibility"};

    // Quality thresholds
    float minUserSatisfactionScore = 4.0f; // out of 5
    int maxTaskCompletionTime = 300; // seconds
    float minTaskSuccessRate = 95.0f; // percentage
    int maxUserErrorsPerTask = 3;

    // Response time requirements
    float maxMenuResponseTime = 100.0f; // milliseconds
    float maxGameLoadTime = 3000.0f; // milliseconds
    float maxInputResponseTime = 50.0f; // milliseconds
    float maxTransitionTime = 500.0f; // milliseconds

    // Accessibility requirements
    bool requireColorBlindSupport = true;
    bool requireLargeTextSupport = true;
    bool requireHighContrastSupport = true;
    bool requireSimpleNavigation = true;
};

/**
 * @brief User task definition
 */
struct UserTask {
    std::string name;
    std::string description;
    std::string category;
    std::function<bool()> executeFunction;
    std::vector<std::string> prerequisites;
    std::vector<std::string> successCriteria;
    int maxCompletionTime = 300;
    int difficulty = 1; // 1-5 scale
    bool critical = false;
};

/**
 * @brief User interaction event
 */
struct UserInteraction {
    std::string type; // touch, button, gesture, voice
    std::string target; // UI element or game object
    std::chrono::milliseconds timestamp;
    std::chrono::milliseconds responseTime;
    bool successful = true;
    std::map<std::string, std::string> parameters;
};

/**
 * @brief User session data
 */
struct UserSession {
    std::string userId;
    std::string userProfile;
    std::chrono::milliseconds startTime;
    std::chrono::milliseconds endTime;
    std::vector<UserInteraction> interactions;
    std::vector<std::string> completedTasks;
    std::vector<std::string> failedTasks;
    std::map<std::string, int> errorCounts;
    float satisfactionScore = 0.0f;
    std::vector<std::string> feedback;
};

/**
 * @brief UAT results
 */
struct UATResults {
    std::string testSuiteName;
    std::vector<UserSession> userSessions;
    std::chrono::milliseconds totalDuration{0};

    // Task completion metrics
    int totalTasks = 0;
    int completedTasks = 0;
    int failedTasks = 0;
    float taskSuccessRate = 0.0f;
    std::chrono::milliseconds averageTaskCompletionTime{0};
    std::chrono::milliseconds longestTaskCompletionTime{0};

    // User satisfaction metrics
    float averageSatisfactionScore = 0.0f;
    float satisfactionScoreVariance = 0.0f;
    std::map<std::string, float> profileSatisfactionScores;

    // Usability metrics
    float learnabilityScore = 0.0f;      // How easy to learn
    float efficiencyScore = 0.0f;        // Task completion speed
    float memorabilityScore = 0.0f;      // Reusability after time
    float errorRate = 0.0f;              // Error frequency
    float satisfactionScore = 0.0f;      // Overall satisfaction

    // Accessibility metrics
    bool accessibilityCompliant = false;
    std::vector<std::string> accessibilityIssues;
    float accessibilityScore = 0.0f;

    // Response time metrics
    std::map<std::string, float> averageResponseTimes;
    std::map<std::string, float> maxResponseTimes;
    bool responseTimeCompliant = false;

    // Quality assessment
    bool meetsAAAStandards = false;
    std::vector<std::string> criticalIssues;
    std::vector<std::string> recommendations;
    float overallUXScore = 0.0f;
};

// =============================================================================
// USER ACCEPTANCE TESTING FRAMEWORK
// =============================================================================

class UserAcceptanceTestingFramework {
private:
    UATConfig config;
    std::vector<UserTask> tasks;
    std::vector<UserSession> sessions;
    std::vector<UATResults> testResults;
    bool isTesting = false;

    // Current session tracking
    UserSession* currentSession = nullptr;
    std::chrono::milliseconds taskStartTime;
    std::string currentTask;

    // Metrics collection
    std::vector<UserInteraction> interactionHistory;
    std::map<std::string, std::chrono::milliseconds> responseTimes;
    std::map<std::string, int> errorCounts;

public:
    UserAcceptanceTestingFramework();

    // =============================================================================
    // INITIALIZATION AND CONFIGURATION
    // =============================================================================

    /**
     * @brief Initialize UAT framework
     * @param config UAT configuration
     * @return True if initialization successful
     */
    bool initialize(const UATConfig& config = UATConfig{});

    /**
     * @brief Set UAT configuration
     * @param newConfig New configuration
     */
    void setConfig(const UATConfig& newConfig) { config = newConfig; }

    /**
     * @brief Get current configuration
     * @return Current configuration
     */
    const UATConfig& getConfig() const { return config; }

    // =============================================================================
    // TASK MANAGEMENT
    // =============================================================================

    /**
     * @brief Register user task
     * @param task User task to register
     */
    void registerTask(const UserTask& task);

    /**
     * @brief Create user task
     * @param name Task name
     * @param description Task description
     * @param category Task category
     * @param executeFunction Task execution function
     * @return Created user task
     */
    UserTask createTask(const std::string& name, const std::string& description,
                       const std::string& category, std::function<bool()> executeFunction);

    /**
     * @brief Get registered tasks
     * @return Vector of tasks
     */
    const std::vector<UserTask>& getTasks() const { return tasks; }

    /**
     * @brief Get tasks by category
     * @param category Task category
     * @return Vector of tasks in category
     */
    std::vector<UserTask> getTasksByCategory(const std::string& category);

    /**
     * @brief Get tasks by difficulty
     * @param difficulty Difficulty level
     * @return Vector of tasks with difficulty
     */
    std::vector<UserTask> getTasksByDifficulty(int difficulty);

    // =============================================================================
    // USER SESSION MANAGEMENT
    // =============================================================================

    /**
     * @brief Start user session
     * @param userId User identifier
     * @param userProfile User profile type
     * @return True if session started successfully
     */
    bool startUserSession(const std::string& userId, const std::string& userProfile);

    /**
     * @brief End user session
     * @param satisfactionScore User satisfaction score
     * @param feedback User feedback
     * @return True if session ended successfully
     */
    bool endUserSession(float satisfactionScore, const std::vector<std::string>& feedback = {});

    /**
     * @brief Get current session
     * @return Current user session or nullptr
     */
    UserSession* getCurrentSession() { return currentSession; }

    /**
     * @brief Get session history
     * @return Vector of past sessions
     */
    const std::vector<UserSession>& getSessionHistory() const { return sessions; }

    // =============================================================================
    // TASK EXECUTION AND MONITORING
    // =============================================================================

    /**
     * @brief Execute user task
     * @param taskName Task name
     * @return True if task completed successfully
     */
    bool executeTask(const std::string& taskName);

    /**
     * @brief Record user interaction
     * @param type Interaction type
     * @param target Interaction target
     * @param successful Whether interaction was successful
     * @param parameters Additional parameters
     */
    void recordInteraction(const std::string& type, const std::string& target,
                          bool successful, const std::map<std::string, std::string>& parameters = {});

    /**
     * @brief Record user error
     * @param taskName Task where error occurred
     * @param errorType Type of error
     * @param errorMessage Error message
     */
    void recordError(const std::string& taskName, const std::string& errorType, const std::string& errorMessage);

    /**
     * @brief Start task timing
     * @param taskName Task name
     */
    void startTaskTimer(const std::string& taskName);

    /**
     * @brief End task timing
     * @param taskName Task name
     * @return Task completion time
     */
    std::chrono::milliseconds endTaskTimer(const std::string& taskName);

    // =============================================================================
    // USABILITY TESTING
    // =============================================================================

    /**
     * @brief Run comprehensive usability test
     * @param userProfile User profile to test
     * @return Usability test results
     */
    UATResults runUsabilityTest(const std::string& userProfile);

    /**
     * @brief Run task completion test
     * @param tasks Tasks to test
     * @return Task completion results
     */
    UATResults runTaskCompletionTest(const std::vector<std::string>& tasks);

    /**
     * @brief Run learnability test
     * @return Learnability assessment
     */
    UATResults runLearnabilityTest();

    /**
     * @brief Run efficiency test
     * @return Efficiency assessment
     */
    UATResults runEfficiencyTest();

    /**
     * @brief Run memorability test
     * @return Memorability assessment
     */
    UATResults runMemorabilityTest();

    // =============================================================================
    // ACCESSIBILITY TESTING
    // =============================================================================

    /**
     * @brief Run accessibility compliance test
     * @return Accessibility test results
     */
    UATResults runAccessibilityTest();

    /**
     * @brief Test color blind support
     * @return Color blind support test results
     */
    UATResults testColorBlindSupport();

    /**
     * @brief Test large text support
     * @return Large text support test results
     */
    UATResults testLargeTextSupport();

    /**
     * @brief Test high contrast support
     * @return High contrast support test results
     */
    UATResults testHighContrastSupport();

    /**
     * @brief Test simple navigation
     * @return Navigation simplicity test results
     */
    UATResults testSimpleNavigation();

    // =============================================================================
    // RESPONSE TIME TESTING
    // =============================================================================

    /**
     * @brief Test response times
     * @return Response time test results
     */
    UATResults testResponseTimes();

    /**
     * @brief Measure menu response time
     * @return Menu response time
     */
    std::chrono::milliseconds measureMenuResponseTime();

    /**
     * @brief Measure game load time
     * @return Game load time
     */
    std::chrono::milliseconds measureGameLoadTime();

    /**
     * @brief Measure input response time
     * @return Input response time
     */
    std::chrono::milliseconds measureInputResponseTime();

    /**
     * @brief Measure transition time
     * @return Transition time
     */
    std::chrono::milliseconds measureTransitionTime();

    // =============================================================================
    // COMPREHENSIVE TESTING
    // =============================================================================

    /**
     * @brief Run full UAT suite
     * @return Complete UAT results
     */
    UATResults runFullUATSuite();

    /**
     * @brief Run quick UAT check
     * @return Quick UAT results
     */
    UATResults runQuickUATCheck();

    /**
     * @brief Run accessibility audit
     * @return Accessibility audit results
     */
    UATResults runAccessibilityAudit();

    /**
     * @brief Run user profile testing
     * @param profile Profile to test
     * @return Profile test results
     */
    UATResults runUserProfileTest(const std::string& profile);

    // =============================================================================
    // ANALYSIS AND REPORTING
    // =============================================================================

    /**
     * @brief Analyze user satisfaction
     * @return Satisfaction analysis
     */
    std::map<std::string, float> analyzeUserSatisfaction();

    /**
     * @brief Analyze task completion patterns
     * @return Task completion analysis
     */
    std::map<std::string, float> analyzeTaskCompletion();

    /**
     * @brief Analyze common errors
     * @return Error analysis
     */
    std::map<std::string, int> analyzeCommonErrors();

    /**
     * @brief Calculate usability scores
     * @param results UAT results
     * @return Usability scores
     */
    std::map<std::string, float> calculateUsabilityScores(const UATResults& results);

    /**
     * @brief Generate UAT report
     * @param results UAT results
     * @return Formatted UAT report
     */
    std::string generateUATReport(const UATResults& results);

    /**
     * @brief Generate accessibility report
     * @param results UAT results
     * @return Formatted accessibility report
     */
    std::string generateAccessibilityReport(const UATResults& results);

    /**
     * @brief Get UX recommendations
     * @param results UAT results
     * @return List of recommendations
     */
    std::vector<std::string> getUXRecommendations(const UATResults& results);

    // =============================================================================
    // QUALITY ASSESSMENT
    // =============================================================================

    /**
     * @brief Check AAA UX standards compliance
     * @param results UAT results
     * @return True if AAA compliant
     */
    bool meetsAAAUXStandards(const UATResults& results);

    /**
     * @brief Get overall UX score
     * @param results UAT results
     * @return UX score (0-100)
     */
    float getOverallUXScore(const UATResults& results);

    /**
     * @brief Identify critical UX issues
     * @param results UAT results
     * @return List of critical issues
     */
    std::vector<std::string> identifyCriticalUXIssues(const UATResults& results);

private:
    // =============================================================================
    // INTERNAL METHODS
    =============================================================================

    void initializeUserProfiles();
    void createDefaultTasks();
    void startMetricsCollection();
    void stopMetricsCollection();
    void recordResponseTime(const std::string& operation, std::chrono::milliseconds responseTime);

    float calculateTaskSuccessRate(const std::vector<UserSession>& sessions);
    float calculateSatisfactionScore(const std::vector<UserSession>& sessions);
    std::chrono::milliseconds calculateAverageTaskTime(const std::vector<UserSession>& sessions);

    bool validateTaskCompletion(const UserTask& task, const UserSession& session);
    void analyzeUserBehavior(const UserSession& session);
    void generateInteractionHeatmap(const std::vector<UserInteraction>& interactions);
};

// =============================================================================
// UAT TESTING MACROS
// =============================================================================

#define UAT_TASK(name, description, category, difficulty, critical) \
    UserTask create##name##Task() { \
        UserTask task; \
        task.name = #name; \
        task.description = description; \
        task.category = category; \
        task.difficulty = difficulty; \
        task.critical = critical; \
        task.executeFunction = []() -> bool { \
            /* Task implementation here */ \
            return true; \
        }; \
        return task; \
    }

#define USABILITY_TEST(name, description) \
    USABILITY_TEST(name, description, []() -> TestResult { \
        UserAcceptanceTestingFramework& uat = UserAcceptanceTestingFramework::getInstance(); \
        UATResults results = uat.runUsabilityTest("default"); \
        return TEST_ASSERT_GREATER(80.0f, results.overallUXScore, "UX score should be above 80"); \
    })

#define ACCESSIBILITY_TEST(name, description) \
    USABILITY_TEST(name, description, []() -> TestResult { \
        UserAcceptanceTestingFramework& uat = UserAcceptanceTestingFramework::getInstance(); \
        UATResults results = uat.runAccessibilityTest(); \
        return TEST_ASSERT_TRUE(results.accessibilityCompliant, "Accessibility compliance required"); \
    })

// =============================================================================
// PREDEFINED USER TASKS
// =============================================================================

UAT_TASK(Navigate_Menu, "Navigate through game menu system", "navigation", 1, true)
UAT_TASK(Start_Game, "Start a new game", "gameplay", 1, true)
UAT_TASK(Play_TicTacToe, "Complete a TicTacToe game", "gameplay", 2, true)
UAT_TASK(Pause_Resume, "Pause and resume gameplay", "gameplay", 2, false)
UAT_TASK(Switch_Game, "Switch between different games", "navigation", 3, false)
UAT_TASK(Adjust_Settings, "Adjust game settings", "settings", 3, false)
UAT_TASK(Use_Touch_Controls, "Use touch controls effectively", "controls", 1, true)
UAT_TASK(Use_Button_Controls, "Use button controls effectively", "controls", 1, true)
UAT_TASK(Understand_Help, "Access and understand help system", "help", 2, false)
UAT_TASK(Recover_From_Error, "Recover from error conditions", "recovery", 4, false)

// =============================================================================
// TEST REGISTRATION
// =============================================================================

// Usability tests
USABILITY_TEST(Menu_Navigation_Usability, "Test menu navigation usability")
USABILITY_TEST(Game_Controls_Usability, "Test game control usability")
USABILITY_TEST(Learning_Curve_Test, "Test learning curve for new users")
USABILITY_TEST(Task_Completion_Efficiency, "Test task completion efficiency")
USABILITY_TEST(Error_Recovery_Usability, "Test error recovery usability")

// Accessibility tests
ACCESSIBILITY_TEST(Color_Blind_Accessibility, "Test color blind accessibility")
ACCESSIBILITY_TEST(Large_Text_Accessibility, "Test large text accessibility")
ACCESSIBILITY_TEST(High_Contrast_Accessibility, "Test high contrast accessibility")
ACCESSIBILITY_TEST(Simple_Navigation_Accessibility, "Test navigation simplicity")

// Response time tests
USABILITY_TEST(Menu_Response_Time, "Test menu system response times")
USABILITY_TEST(Game_Load_Response_Time, "Test game loading response times")
USABILITY_TEST(Input_Response_Time, "Test input response times")
USABILITY_TEST(Transition_Response_Time, "Test screen transition response times")

// User experience tests
USABILITY_TEST(First_Time_User_Experience, "Test first-time user experience")
USABILITY_TEST(Returning_User_Experience, "Test returning user experience")
USABILITY_TEST(Power_User_Experience, "Test power user experience")
USABILITY_TEST(Child_User_Experience, "Test child user experience")
USABILITY_TEST(Elderly_User_Experience, "Test elderly user experience")

// Integration tests
INTEGRATION_TEST(Cross_Game_Usability, "Test usability consistency across games")
INTEGRATION_TEST(Control_Scheme_Usability, "Test control scheme usability")
INTEGRATION_TEST(Audio_Haptic_Usability, "Test audio and haptic feedback usability")

// Stress tests
STRESS_TEST(Rapid_Interaction_Test, "Test user behavior under rapid interactions")
STRESS_TEST(Long_Session_Usability, "Test usability during long gaming sessions")
STRESS_TEST(Error_Handling_Usability, "Test error handling usability under stress")

#endif // USER_ACCEPTANCE_TESTING_FRAMEWORK_H