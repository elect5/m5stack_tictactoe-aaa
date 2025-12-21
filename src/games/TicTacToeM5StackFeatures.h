/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                TICTACTOE M5STACK HARDWARE FEATURES                           ║
 * ║                   M5Stack-Specific Enhancements                             ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • IMU tilt controls for game input                                        ║
 * ║  • Advanced haptic feedback patterns                                       ║
 * ║  • Battery-aware performance optimization                                  ║
 * ║  • SD card save/load system                                                ║
 * ║  • Bluetooth multiplayer support                                           ║
 * ║  • WiFi leaderboard and achievements                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef TICTACTOE_M5STACK_FEATURES_H
#define TICTACTOE_M5STACK_FEATURES_H

#include <Arduino.h>
#include <M5Core2.h>
#include <WiFi.h>
#include <BluetoothSerial.h>
#include <Preferences.h>
#include <SD.h>
#include <FS.h>
#include <vector>
#include <memory>

// Forward declarations
class TicTacToeGame;
class TicTacToeEnhancedModes;

/**
 * @brief IMU control modes
 */
enum class IMUControlMode {
    DISABLED = 0,           // IMU controls disabled
    TILT_NAVIGATE = 1,      // Tilt to navigate board
    TILT_SELECT = 2,        // Tilt to select cell
    GESTURE_BASED = 3,      // Gesture-based controls
    MOTION_DETECT = 4       // Motion-based game interactions
};

/**
 * @brief Haptic feedback patterns
 */
enum class HapticPattern {
    NONE = 0,
    GENTLE_TAP,             // Soft tap feedback
    CONFIRM,                // Confirmation vibration
    ERROR,                  // Error/warning vibration
    VICTORY,                // Victory celebration pattern
    WARNING,                // Low battery/warning
    COUNTDOWN,              // Countdown timer pulse
    MOVE_CONFIRM,           // Move placement confirmation
    POWER_UP,               // Power-up activation
    CONNECTION,             // Network/Bluetooth connection
    CUSTOM                  // Custom pattern
};

/**
 * @brief Battery optimization levels
 */
enum class BatteryLevel {
    CRITICAL = 0,           // < 10% battery
    LOW = 1,                // 10-25% battery
    MEDIUM = 2,             // 25-50% battery
    HIGH = 3,               // 50-75% battery
    FULL = 4                // > 75% battery
};

/**
 * @brief Performance profiles based on battery
 */
enum class PerformanceProfile {
    POWER_SAVE = 0,         // Maximum battery saving
    BALANCED = 1,           // Balanced performance/battery
    HIGH_PERFORMANCE = 2,   // Maximum performance
    ADAPTIVE = 3            // Automatically adjust
};

/**
 * @brief Multiplayer connection types
 */
enum class MultiplayerType {
    LOCAL_HOT_SEAT = 0,     // Local hot-seat multiplayer
    BLUETOOTH_P2P = 1,      // Bluetooth peer-to-peer
    WIFI_ONLINE = 2,        // WiFi online multiplayer
    WIFI_LAN = 3            // Local WiFi network
};

/**
 * @brief Achievement types
 */
enum class AchievementType {
    FIRST_WIN = 0,          // First game won
    STREAK_MASTER = 1,      // Win 5 games in a row
    SPEED_DEMON = 2,        // Win in under 10 seconds
    PERFECT_GAME = 3,       // Win without losing any pieces
    POWER_USER = 4,         // Use all power-ups
    CHAOS_SURVIVOR = 5,     // Survive chaos mode
    PUZZLE_MASTER = 6,      // Complete all puzzles
    TOURNAMENT_CHAMP = 7,   // Win tournament
    SURVIVAL_LEGEND = 8,    // Reach wave 10 in survival
    TOTAL_WINS_50 = 9,      // Win 50 total games
    TOTAL_WINS_100 = 10,    // Win 100 total games
    ACHIEVEMENT_COUNT = 11
};

/**
 * @brief Leaderboard entry
 */
struct LeaderboardEntry {
    char playerName[16];           // Player name
    int score;                     // Score
    int wins;                      // Total wins
    int streak;                    // Current streak
    char gameMode[16];             // Game mode name
    unsigned long timestamp;       // Achievement timestamp
    bool isLocal;                  // Local or online entry

    LeaderboardEntry() : score(0), wins(0), streak(0), timestamp(0), isLocal(true) {
        memset(playerName, 0, sizeof(playerName));
        memset(gameMode, 0, sizeof(gameMode));
    }
};

/**
 * @brief Achievement data
 */
struct Achievement {
    AchievementType type;
    bool unlocked;                 // Is achievement unlocked
    unsigned long unlockTime;      // When it was unlocked
    int progress;                  // Progress toward achievement
    int requiredProgress;          // Required progress
    const char* name;              // Achievement name
    const char* description;       // Achievement description
    uint16_t iconColor;            // Icon color for display

    Achievement() : type(AchievementType::FIRST_WIN), unlocked(false),
                   unlockTime(0), progress(0), requiredProgress(1),
                   name(""), description(""), iconColor(0xFFFF) {}
};

/**
 * @brief IMU calibration data
 */
struct IMUCalibration {
    float accelOffsetX;            // Accelerometer X offset
    float accelOffsetY;            // Accelerometer Y offset
    float accelOffsetZ;            // Accelerometer Z offset
    float gyroOffsetX;             // Gyroscope X offset
    float gyroOffsetY;             // Gyroscope Y offset
    float gyroOffsetZ;             // Gyroscope Z offset
    float tiltSensitivity;         // Tilt sensitivity multiplier
    bool isCalibrated;             // Calibration status

    IMUCalibration() : accelOffsetX(0), accelOffsetY(0), accelOffsetZ(0),
                      gyroOffsetX(0), gyroOffsetY(0), gyroOffsetZ(0),
                      tiltSensitivity(1.0f), isCalibrated(false) {}
};

/**
 * @brief Custom haptic pattern
 */
struct CustomHapticPattern {
    std::vector<int> durations;    // Vibration durations in ms
    std::vector<int> intensities;  // Vibration intensities (0-100)
    int repeatCount;               // Number of times to repeat pattern

    CustomHapticPattern() : repeatCount(1) {}
};

/**
 * @brief Game save data structure
 */
struct GameSaveData {
    char playerName[16];           // Player name
    int totalGames;                // Total games played
    int totalWins;                 // Total wins
    int totalLosses;               // Total losses
    int highScore;                 // High score
    int currentStreak;             // Current win streak
    int bestStreak;                // Best win streak
    unsigned long totalPlayTime;   // Total play time in seconds
    unsigned long lastPlayed;      // Last time played
    bool soundEnabled;             // Sound settings
    bool hapticEnabled;            // Haptic settings
    bool autoSaveEnabled;          // Auto-save setting
    EnhancedGameMode lastMode;     // Last played mode

    GameSaveData() : totalGames(0), totalWins(0), totalLosses(0),
                    highScore(0), currentStreak(0), bestStreak(0),
                    totalPlayTime(0), lastPlayed(0), soundEnabled(true),
                    hapticEnabled(true), autoSaveEnabled(true),
                    lastMode(EnhancedGameMode::CLASSIC_3X3) {
        memset(playerName, 0, sizeof(playerName));
    }
};

/**
 * @brief Multiplayer session data
 */
struct MultiplayerSession {
    MultiplayerType type;          // Connection type
    bool isHost;                   // Is this device the host
    char opponentName[16];         // Opponent player name
    bool isConnected;              // Connection status
    unsigned long sessionStart;    // Session start time
    int localScore;                // Local player score
    int remoteScore;               // Remote player score
    bool isMyTurn;                 // Is it local player's turn
    int moveTimeout;               // Move timeout in seconds

    MultiplayerSession() : type(MultiplayerType::LOCAL_HOT_SEAT), isHost(false),
                          isConnected(false), sessionStart(0), localScore(0),
                          remoteScore(0), isMyTurn(true), moveTimeout(30) {
        memset(opponentName, 0, sizeof(opponentName));
    }
};

/**
 * @brief M5Stack-specific features manager
 *
 * This class manages all M5Stack hardware-specific features including:
 * - IMU tilt controls and calibration
 * - Advanced haptic feedback patterns
 * - Battery monitoring and performance optimization
 * - SD card save/load system
 * - Bluetooth and WiFi multiplayer
 * - Online leaderboards and achievements
 */
class TicTacToeM5StackFeatures {
private:
    // Component references
    TicTacToeGame* parentGame;
    TicTacToeEnhancedModes* enhancedModes;

    // IMU control system
    IMUControlMode imuMode;
    IMUCalibration imuCalibration;
    float currentTiltX;
    float currentTiltY;
    float currentTiltZ;
    bool imuDataReady;
    unsigned long lastIMUUpdate;

    // Haptic feedback system
    std::vector<CustomHapticPattern> customPatterns;
    bool hapticEnabled;
    int hapticIntensity;
    bool hapticQueueActive;
    std::vector<HapticPattern> hapticQueue;

    // Battery and performance management
    BatteryLevel currentBatteryLevel;
    PerformanceProfile currentProfile;
    unsigned long lastBatteryCheck;
    bool lowPowerMode;
    float performanceScale;

    // Save/load system
    Preferences preferences;
    bool sdCardAvailable;
    char saveFilePath[64];
    bool autoSaveEnabled;
    unsigned long lastAutoSave;

    // Multiplayer system
    BluetoothSerial bluetoothSerial;
    MultiplayerSession multiplayerSession;
    bool bluetoothEnabled;
    bool wifiEnabled;
    char deviceName[32];

    // Leaderboard and achievements
    std::vector<LeaderboardEntry> localLeaderboard;
    std::vector<LeaderboardEntry> onlineLeaderboard;
    std::vector<Achievement> achievements;
    bool onlineModeEnabled;
    char leaderboardURL[128];

    // Network status
    bool wifiConnected;
    unsigned long lastLeaderboardUpdate;
    unsigned long lastAchievementSync;

    // Performance monitoring
    unsigned long frameStartTime;
    float currentFPS;
    int droppedFrames;
    unsigned long totalFrames;
    float averageFPS;

public:
    /**
     * @brief Constructor
     * @param game Reference to parent game
     * @param enhanced Reference to enhanced modes
     */
    TicTacToeM5StackFeatures(TicTacToeGame* game, TicTacToeEnhancedModes* enhanced);

    /**
     * @brief Initialize M5Stack features
     * @return True if initialization successful
     */
    bool initialize();

    /**
     * @brief Update all M5Stack features
     * @param deltaTime Time since last frame
     */
    void update(float deltaTime);

    /**
     * @brief Cleanup resources
     */
    void cleanup();

    // ============================================================================
    // IMU CONTROL SYSTEM
    // ============================================================================

    /**
     * @brief Set IMU control mode
     * @param mode Control mode to use
     */
    void setIMUControlMode(IMUControlMode mode);

    /**
     * @brief Get current IMU control mode
     * @return Current IMU mode
     */
    IMUControlMode getIMUControlMode() const { return imuMode; }

    /**
     * @brief Calibrate IMU
     * @return True if calibration successful
     */
    bool calibrateIMU();

    /**
     * @brief Is IMU calibrated
     * @return True if calibrated
     */
    bool isIMUCalibrated() const { return imuCalibration.isCalibrated; }

    /**
     * @brief Update IMU readings
     */
    void updateIMU();

    /**
     * @brief Get current tilt values
     * @return Tilt values [x, y, z]
     */
    std::tuple<float, float, float> getCurrentTilt() const;

    /**
     * @brief Convert tilt to board position
     * @param boardSize Size of the game board
     * @return Board position [row, col]
     */
    std::pair<int, int> tiltToBoardPosition(int boardSize) const;

    /**
     * @brief Detect gesture from IMU data
     * @return Detected gesture type
     */
    int detectGesture() const;

    // ============================================================================
    // HAPTIC FEEDBACK SYSTEM
    // ============================================================================

    /**
     * @brief Play haptic pattern
     * @param pattern Pattern to play
     * @param intensity Haptic intensity (0-100)
     */
    void playHapticPattern(HapticPattern pattern, int intensity = 50);

    /**
     * @brief Play custom haptic pattern
     * @param customPattern Custom pattern to play
     */
    void playCustomHapticPattern(const CustomHapticPattern& customPattern);

    /**
     * @brief Queue haptic pattern for delayed play
     * @param pattern Pattern to queue
     * @param delayMs Delay in milliseconds
     */
    void queueHapticPattern(HapticPattern pattern, int delayMs = 0);

    /**
     * @brief Create custom haptic pattern
     * @param durations Vibration durations
     * @param intensities Vibration intensities
     * @param repeatCount Number of repeats
     * @return Custom pattern
     */
    CustomHapticPattern createCustomPattern(
        const std::vector<int>& durations,
        const std::vector<int>& intensities,
        int repeatCount = 1
    );

    /**
     * @brief Set haptic intensity
     * @param intensity Intensity level (0-100)
     */
    void setHapticIntensity(int intensity);

    /**
     * @brief Enable/disable haptic feedback
     * @param enabled Enable haptic feedback
     */
    void setHapticEnabled(bool enabled);

    /**
     * @brief Update haptic queue
     */
    void updateHapticQueue();

    // ============================================================================
    // BATTERY AND PERFORMANCE MANAGEMENT
    // ============================================================================

    /**
     * @brief Get current battery level
     * @return Battery level
     */
    BatteryLevel getBatteryLevel() const;

    /**
     * @brief Get battery percentage
     * @return Battery percentage (0-100)
     */
    float getBatteryPercentage() const;

    /**
     * @brief Set performance profile
     * @param profile Performance profile to use
     */
    void setPerformanceProfile(PerformanceProfile profile);

    /**
     * @brief Get current performance profile
     * @return Current profile
     */
    PerformanceProfile getPerformanceProfile() const { return currentProfile; }

    /**
     * @brief Update battery status
     */
    void updateBatteryStatus();

    /**
     * @brief Optimize performance for battery level
     */
    void optimizeForBatteryLevel();

    /**
     * @brief Enable low power mode
     * @param enabled Enable low power mode
     */
    void setLowPowerMode(bool enabled);

    /**
     * @brief Get performance scale factor
     * @return Performance scale (0.0 to 1.0)
     */
    float getPerformanceScale() const { return performanceScale; }

    // ============================================================================
    // SAVE/LOAD SYSTEM
    // ============================================================================

    /**
     * @brief Initialize SD card
     * @return True if SD card available
     */
    bool initializeSDCard();

    /**
     * @brief Save game data
     * @param saveData Game data to save
     * @return True if save successful
     */
    bool saveGameData(const GameSaveData& saveData);

    /**
     * @brief Load game data
     * @param saveData Output for loaded data
     * @return True if load successful
     */
    bool loadGameData(GameSaveData& saveData);

    /**
     * @brief Auto-save current game state
     */
    void autoSave();

    /**
     * @brief Enable/disable auto-save
     * @param enabled Enable auto-save
     */
    void setAutoSaveEnabled(bool enabled);

    /**
     * @brief Get save file list
     * @return List of save files
     */
    std::vector<String> getSaveFileList();

    /**
     * @brief Delete save file
     * @param filename File to delete
     * @return True if deletion successful
     */
    bool deleteSaveFile(const char* filename);

    /**
     * @brief Export save data to file
     * @param filename Export filename
     * @return True if export successful
     */
    bool exportSaveData(const char* filename);

    // ============================================================================
    // MULTIPLAYER SYSTEM
    // ============================================================================

    /**
     * @brief Initialize Bluetooth
     * @param deviceName Bluetooth device name
     * @return True if initialization successful
     */
    bool initializeBluetooth(const char* deviceName = "M5TacToe");

    /**
     * @brief Start Bluetooth host mode
     * @return True if host mode started
     */
    bool startBluetoothHost();

    /**
     * @brief Start Bluetooth client mode
     * @param hostName Host device name
     * @return True if connected to host
     */
    bool startBluetoothClient(const char* hostName);

    /**
     * @brief Send multiplayer move
     * @param row Move row
     * @param col Move column
     * @return True if send successful
     */
    bool sendMultiplayerMove(int row, int col);

    /**
     * @brief Receive multiplayer move
     * @param row Output for received row
     * @param col Output for received column
     * @return True if move received
     */
    bool receiveMultiplayerMove(int& row, int& col);

    /**
     * @brief Initialize WiFi
     * @param ssid WiFi network name
     * @param password WiFi password
     * @return True if connection successful
     */
    bool initializeWiFi(const char* ssid, const char* password);

    /**
     * @brief Get multiplayer session info
     * @return Current session data
     */
    const MultiplayerSession& getMultiplayerSession() const { return multiplayerSession; }

    /**
     * @brief End multiplayer session
     */
    void endMultiplayerSession();

    // ============================================================================
    // LEADERBOARD AND ACHIEVEMENTS
    // ============================================================================

    /**
     * @brief Update local leaderboard
     * @param entry New leaderboard entry
     */
    void updateLocalLeaderboard(const LeaderboardEntry& entry);

    /**
     * @brief Get local leaderboard
     * @return Local leaderboard entries
     */
    const std::vector<LeaderboardEntry>& getLocalLeaderboard() const { return localLeaderboard; }

    /**
     * @brief Sync online leaderboard
     * @return True if sync successful
     */
    bool syncOnlineLeaderboard();

    /**
     * @brief Get online leaderboard
     * @return Online leaderboard entries
     */
    const std::vector<LeaderboardEntry>& getOnlineLeaderboard() const { return onlineLeaderboard; }

    /**
     * @brief Unlock achievement
     * @param type Achievement type
     * @param progress Progress toward achievement
     * @return True if achievement unlocked
     */
    bool unlockAchievement(AchievementType type, int progress = 1);

    /**
     * @brief Get achievement progress
     * @param type Achievement type
     * @return Achievement data
     */
    const Achievement& getAchievement(AchievementType type) const;

    /**
     * @brief Get all achievements
     * @return All achievement data
     */
    const std::vector<Achievement>& getAllAchievements() const { return achievements; }

    /**
     * @brief Check if achievement is unlocked
     * @param type Achievement type
     * @return True if unlocked
     */
    bool isAchievementUnlocked(AchievementType type) const;

    /**
     * @brief Sync achievements online
     * @return True if sync successful
     */
    bool syncAchievementsOnline();

    // ============================================================================
    // PERFORMANCE MONITORING
    // ============================================================================

    /**
     * @brief Start frame timing
     */
    void startFrameTiming();

    /**
     * @brief End frame timing and update FPS
     */
    void endFrameTiming();

    /**
     * @brief Get current FPS
     * @return Current frames per second
     */
    float getCurrentFPS() const { return currentFPS; }

    /**
     * @brief Get average FPS
     * @return Average frames per second
     */
    float getAverageFPS() const { return averageFPS; }

    /**
     * @brief Get dropped frames count
     * @return Number of dropped frames
     */
    int getDroppedFrames() const { return droppedFrames; }

    /**
     * @brief Reset performance statistics
     */
    void resetPerformanceStats();

    /**
     * @brief Get performance report
     * @return Performance report string
     */
    String getPerformanceReport() const;

    // ============================================================================
    // UTILITY METHODS
    // ============================================================================

    /**
     * @brief Get device information
     * @return Device info string
     */
    String getDeviceInfo() const;

    /**
     * @brief Get system status summary
     * @return Status summary
     */
    String getSystemStatus() const;

    /**
     * @brief Check if all features are ready
     * @return True if systems are ready
     */
    bool isSystemReady() const;

    /**
     * @brief Perform system diagnostics
     * @return Diagnostic results
     */
    std::vector<String> runSystemDiagnostics();

    /**
     * @brief Get memory usage
     * @return Memory usage in bytes
     */
    uint32_t getMemoryUsage() const;

    /**
     * @brief Reset all settings to defaults
     */
    void resetAllSettings();

private:
    // Helper methods
    void initializeAchievements();
    void saveAchievements();
    void loadAchievements();
    void updateAchievementProgress(AchievementType type, int progress);
    void playAchievementUnlockSound();
    void updateNetworkStatus();
    void processBluetoothData();
    void processWiFiData();
    void sendHeartbeat();
    bool validateSaveData(const GameSaveData& data);
    void cleanupOldSaves();
    void optimizePerformance();
    void adjustVisualSettings();
    void adjustAudioSettings();
    void adjustIMUSettings();
};

#endif // TICTACTOE_M5STACK_FEATURES_H