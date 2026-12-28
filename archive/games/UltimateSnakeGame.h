/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      ULTIMATE SNAKE GAME - ENHANCED                         ║
 * ║              Complete Integration of All Enhancement Systems                ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  This is the main integration class that combines all enhancement systems:  ║
 * ║  • AdvancedGestureController - Precision IMU controls                      ║
 * ║  • AdvancedSnakeMechanics - Power-ups, obstacles, AI enemies               ║
 * ║  • EnhancedVisualEffects - Advanced particles & themes                     ║
 * ║  • MultiSnakeOptimizer - Performance optimization                         ║
 * ║  • SnakeProgressionSystem - Achievements & social features                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef ULTIMATE_SNAKE_GAME_H
#define ULTIMATE_SNAKE_GAME_H

#include "SnakeGame.h"
#include "AdvancedGestureController.h"
#include "AdvancedSnakeMechanics.h"
#include "EnhancedVisualEffects.h"
#include "MultiSnakeOptimizer.h"
#include "SnakeProgressionSystem.h"

namespace HiveGames {

/**
 * @brief Ultimate Snake Game with all enhancements
 */
class UltimateSnakeGame : public SnakeGame {
private:
    // Enhancement systems
    std::unique_ptr<AdvancedGestureController> gestureController;
    std::unique_ptr<AdvancedSnakeMechanics> gameMechanics;
    std::unique_ptr<EnhancedVisualEffects> visualEffects;
    std::unique_ptr<MultiSnakeOptimizer> optimizer;
    std::unique_ptr<SnakeProgressionSystem> progression;

    // Enhanced game state
    bool advancedControlsEnabled;
    bool powerUpsEnabled;
    bool aiEnemiesEnabled;
    bool mazesEnabled;
    bool visualEffectsEnabled;
    bool progressionEnabled;

    // Performance settings
    PerformanceLevel currentPerformanceLevel;
    RenderingMode currentRenderingMode;
    bool adaptiveQuality;

    // Configuration
    struct UltimateConfig {
        // Controls
        bool useAdvancedGestures;
        bool useTiltControls;
        float gestureSensitivity;
        bool autoCalibration;

        // Gameplay
        bool enablePowerUps;
        bool enableObstacles;
        bool enableAIEnemies;
        bool enableMazes;
        GameMode defaultGameMode;
        float difficultyScaling;

        // Visuals
        AdvancedTheme defaultTheme;
        bool enableParticleEffects;
        bool enableLighting;
        bool enableShadows;
        bool enableWeather;
        int maxParticles;

        // Performance
        PerformanceLevel targetPerformance;
        bool enableAdaptiveQuality;
        bool enableBatteryOptimization;
        int targetFrameRate;

        // Progression
        bool enableAchievements;
        bool enableLeaderboards;
        bool enableChallenges;
        bool enableUnlockables;
        bool cloudSync;
    } ultimateConfig;

public:
    /**
     * @brief Constructor
     */
    UltimateSnakeGame();

    /**
     * @brief Initialize ultimate snake game with all enhancements
     */
    bool initialize() override;

    /**
     * @brief Update ultimate snake game
     */
    void update(float deltaTime) override;

    /**
     * @brief Render ultimate snake game
     */
    void render() override;

    /**
     * @brief Handle input with advanced gesture recognition
     */
    void handleInput() override;

    /**
     * @brief Cleanup all enhancement systems
     */
    void cleanup() override;

    /**
     * @brief Apply ultimate configuration
     */
    void applyConfig(const HiveEngine::GameConfig& config) override;

    /**
     * @brief Get ultimate configuration
     */
    HiveEngine::GameConfig getConfig() const override;

    // Enhanced configuration methods
    void setUltimateConfig(const UltimateConfig& config);
    const UltimateConfig& getUltimateConfig() const;

    // Game mode management
    void setGameMode(GameMode mode);
    GameMode getCurrentGameMode() const;

    // Advanced controls
    void enableAdvancedControls(bool enabled);
    bool isAdvancedControlsEnabled() const;

    // Gesture control configuration
    void setGestureSensitivity(float sensitivity);
    void calibrateGestures();
    void setGestureProfile(const GestureProfile& profile);

    // Power-up system
    void enablePowerUps(bool enabled);
    bool arePowerUpsEnabled() const;
    void spawnPowerUp(PowerUpType type);

    // AI enemies
    void enableAIEnemies(bool enabled);
    bool areAIEnemiesEnabled() const;
    void spawnAIEnemy(AIBehavior behavior);

    // Maze system
    void enableMazes(bool enabled);
    bool areMazesEnabled() const;
    void generateMaze(MazeAlgorithm algorithm);

    // Visual effects
    void enableVisualEffects(bool enabled);
    bool areVisualEffectsEnabled() const;
    void setTheme(AdvancedTheme theme);
    void addScreenEffect(ScreenEffectType effect, float intensity);

    // Weather system
    void setWeather(WeatherEffect::WeatherType weather, float intensity);

    // Performance optimization
    void setPerformanceLevel(PerformanceLevel level);
    void setRenderingMode(RenderingMode mode);
    void enableAdaptiveQuality(bool enabled);
    const PerformanceMetrics& getPerformanceMetrics() const;

    // Progression system
    void enableProgression(bool enabled);
    bool isProgressionEnabled() const;
    void updatePlayerStats(const std::string& statName, int value);
    void addExperience(int exp);
    std::vector<Achievement> getUnlockedAchievements();
    std::vector<LeaderboardEntry> getLeaderboard(LeaderboardType type);

    // Multiplayer and social features
    bool addFriend(const std::string& friendId);
    bool joinClan(const std::string& clanId);
    std::vector<PlayerProfile> getFriendsList();

    // Advanced gameplay features
    void triggerSpecialEvent();
    void createSpecialEffect(const std::string& effectName, const Position& pos);
    void applyPowerUpEffect(PowerUpType type);

    // Debug and development
    void enableDebugMode(bool enabled);
    void showPerformanceOverlay(bool enabled);
    std::string getSystemStatusReport() const;

    // Save/load management
    bool saveGameState();
    bool loadGameState();
    std::string exportSaveData() const;
    bool importSaveData(const std::string& data);

    // Reset and recovery
    void resetAllProgress();
    void resetGameSettings();
    void factoryReset();

private:
    /**
     * @brief Initialize enhancement systems
     */
    bool initializeEnhancementSystems();

    /**
     * @brief Update enhancement systems
     */
    void updateEnhancementSystems(float deltaTime);

    /**
     * @brief Render enhancement systems
     */
    void renderEnhancementSystems();

    /**
     * @brief Handle advanced input
     */
    void handleAdvancedInput();

    /**
     * @brief Process recognized gestures
     */
    void processAdvancedGestures();

    /**
     * @brief Update game mechanics
     */
    void updateGameMechanics(float deltaTime);

    /**
     * @brief Apply performance optimizations
     */
    void applyPerformanceOptimizations();

    /**
     * @brief Sync progression data
     */
    void syncProgressionData();

    /**
     * @brief Handle system events
     */
    void handleSystemEvents();

    /**
     * @brief Create default configuration
     */
    UltimateConfig createDefaultConfig();

    /**
     * @brief Validate configuration
     */
    bool validateConfig(const UltimateConfig& config);

    /**
     * @brief Apply configuration changes
     */
    void applyConfigurationChanges();

    /**
     * @brief Check system requirements
     */
    bool checkSystemRequirements();

    /**
     * @brief Initialize save data directory
     */
    bool initializeSaveDirectory();
};

} // namespace HiveGames

#endif // ULTIMATE_SNAKE_GAME_H