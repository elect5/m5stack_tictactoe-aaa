/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        GAME ENGINE COORDINATOR                             ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Central coordination of all engine systems                            ║
 * ║  • Unified game loop management                                           ║
 * ║  • System initialization and lifecycle                                     ║
 * ║  • Performance monitoring and statistics                                   ║
 * ║  • Asset management and loading                                            ║
 * ║  • Scene and state management                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H

#include <Arduino.h>
#include <M5Core2.h>
#include <functional>
#include <vector>
#include <memory>

// Forward declarations of engine components
class ParticleSystem;
class ThemeManager;
class AnimationFramework;
class InputManager;
class AudioHapticSystem;
class RenderingUtils;

/**
 * @brief Engine initialization configuration
 */
struct EngineConfig {
    int screenWidth;               // Screen width
    int screenHeight;              // Screen height
    bool doubleBuffering;          // Enable double buffering
    bool enableParticles;          // Enable particle system
    bool enableThemes;             // Enable theme management
    bool enableAnimations;         // Enable animation system
    bool enableAudio;              // Enable audio system
    bool enableHaptics;            // Enable haptic feedback
    bool enableGestures;           // Enable gesture recognition
    int targetFPS;                 // Target frame rate
    bool performanceMonitoring;    // Enable performance monitoring
};

/**
 * @brief Performance statistics
 */
struct PerformanceStats {
    float currentFPS;              // Current frames per second
    float averageFPS;              // Average FPS over time
    int frameCount;                // Total frame count
    unsigned long lastFPSTime;     // Last FPS calculation time
    unsigned long engineStartTime; // Engine start time
    float cpuUsage;                // Estimated CPU usage percentage
    int memoryUsage;               // Memory usage in bytes
    int particleCount;             // Active particle count
    int animationCount;            // Active animation count
    bool dropFrames;               // Frame dropping detected
};

/**
 * @brief Game state enumeration
 */
enum GameState {
    STATE_INITIALIZING = 0,
    STATE_SPLASH,
    STATE_MENU,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER,
    STATE_LOADING,
    STATE_CUTSCENE,
    STATE_SETTINGS,
    STATE_QUITTING
};

/**
 * @brief Scene interface
 */
class Scene {
public:
    virtual ~Scene() = default;
    virtual void enter() = 0;
    virtual void exit() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void handleInput() = 0;
};

/**
 * @brief Game lifecycle callbacks
 */
typedef std::function<void()> UpdateCallback;
typedef std::function<void()> RenderCallback;
typedef std::function<void()> InitCallback;

/**
 * @brief Main game engine coordinator
 */
class GameEngine {
public:
    /**
     * @brief Construct game engine
     */
    GameEngine();

    /**
     * @brief Initialize game engine
     * @param config Engine configuration
     * @return True if initialization successful
     */
    bool initialize(const EngineConfig& config);

    /**
     * @brief Start game engine main loop
     */
    void run();

    /**
     * @brief Shutdown game engine
     */
    void shutdown();

    /**
     * @brief Update engine systems (called internally)
     * @param deltaTime Time since last frame
     */
    void update(float deltaTime);

    /**
     * @brief Render frame (called internally)
     */
    void render();

    /**
     * @brief Handle input (called internally)
     */
    void handleInput();

    // ============================================================================
    // SYSTEM ACCESS
    // ============================================================================

    /**
     * @brief Get particle system
     * @return Particle system pointer
     */
    ParticleSystem* getParticleSystem();

    /**
     * @brief Get theme manager
     * @return Theme manager pointer
     */
    ThemeManager* getThemeManager();

    /**
     * @brief Get animation framework
     * @return Animation framework pointer
     */
    AnimationFramework* getAnimationFramework();

    /**
     * @brief Get input manager
     * @return Input manager pointer
     */
    InputManager* getInputManager();

    /**
     * @brief Get audio/haptic system
     * @return Audio/haptic system pointer
     */
    AudioHapticSystem* getAudioHapticSystem();

    /**
     * @brief Get rendering utilities
     * @return Rendering utilities pointer
     */
    RenderingUtils* getRenderingUtils();

    // ============================================================================
    // GAME STATE MANAGEMENT
    // ============================================================================

    /**
     * @brief Set current game state
     * @param state New game state
     */
    void setGameState(GameState state);

    /**
     * @brief Get current game state
     * @return Current game state
     */
    GameState getGameState() const;

    /**
     * @brief Register scene
     * @param state Game state
     * @param scene Scene implementation
     */
    void registerScene(GameState state, std::shared_ptr<Scene> scene);

    /**
     * @brief Change to different scene
     * @param state Target game state
     */
    void changeScene(GameState state);

    // ============================================================================
    // ENGINE CONFIGURATION
    // ============================================================================

    /**
     * @brief Set target frame rate
     * @param fps Target FPS
     */
    void setTargetFPS(int fps);

    /**
     * @brief Get target frame rate
     * @return Target FPS
     */
    int getTargetFPS() const;

    /**
     * @brief Get actual frame rate
     * @return Current FPS
     */
    float getCurrentFPS() const;

    /**
     * @brief Enable/disable performance monitoring
     * @param enabled Enable monitoring
     */
    void setPerformanceMonitoring(bool enabled);

    /**
     * @brief Get performance statistics
     * @return Performance stats structure
     */
    const PerformanceStats& getPerformanceStats() const;

    // ============================================================================
    // CALLBACKS
    // ============================================================================

    /**
     * @brief Add update callback
     * @param callback Update function
     */
    void addUpdateCallback(UpdateCallback callback);

    /**
     * @brief Add render callback
     * @param callback Render function
     */
    void addRenderCallback(RenderCallback callback);

    /**
     * @brief Add initialization callback
     * @param callback Initialization function
     */
    void addInitCallback(InitCallback callback);

    // ============================================================================
    // UTILITY FUNCTIONS
    // ============================================================================

    /**
     * @brief Get screen dimensions
     * @param width Width output
     * @param height Height output
     */
    void getScreenDimensions(int& width, int& height) const;

    /**
     * @brief Get delta time
     * @return Time since last frame in seconds
     */
    float getDeltaTime() const;

    /**
     * @brief Get total elapsed time
     * @return Time since engine start in seconds
     */
    float getElapsedTime() const;

    /**
     * @brief Pause/resume engine
     * @param paused Pause state
     */
    void setPaused(bool paused);

    /**
     * @brief Check if engine is paused
     * @return True if paused
     */
    bool isPaused() const;

    /**
     * @brief Force garbage collection
     */
    void collectGarbage();

    /**
     * @brief Create default engine configuration
     * @return Default config
     */
    static EngineConfig getDefaultConfig();

private:
    EngineConfig config;                         // Engine configuration
    PerformanceStats stats;                     // Performance statistics
    GameState currentState;                      // Current game state
    GameState previousState;                     // Previous game state

    // Engine systems
    std::unique_ptr<ParticleSystem> particleSystem;
    std::unique_ptr<ThemeManager> themeManager;
    std::unique_ptr<AnimationFramework> animationFramework;
    std::unique_ptr<InputManager> inputManager;
    std::unique_ptr<AudioHapticSystem> audioHapticSystem;
    std::unique_ptr<RenderingUtils> renderingUtils;

    // Scene management
    std::vector<std::shared_ptr<Scene>> scenes;
    std::shared_ptr<Scene> currentScene;
    int currentSceneIndex;

    // Timing
    unsigned long lastFrameTime;                // Last frame timestamp
    float deltaTime;                           // Delta time in seconds
    float elapsedTime;                         // Total elapsed time
    bool running;                             // Engine running flag
    bool paused;                              // Engine paused flag
    int targetFrameTime;                      // Target frame time in ms

    // Callbacks
    std::vector<UpdateCallback> updateCallbacks;
    std::vector<RenderCallback> renderCallbacks;
    std::vector<InitCallback> initCallbacks;

    /**
     * @brief Initialize all engine systems
     * @return True if successful
     */
    bool initializeSystems();

    /**
     * @brief Update performance statistics
     */
    void updatePerformanceStats();

    /**
     * @brief Calculate current FPS
     */
    void calculateFPS();

    /**
     * @brief Process frame timing
     */
    void processFrameTiming();

    /**
     * @brief Handle game state changes
     */
    void handleGameStateChange();

    /**
     * @brief Render debug information
     */
    void renderDebugInfo();

    /**
     * @brief Initialize M5Stack hardware
     * @return True if successful
     */
    bool initializeHardware();
};

#endif // GAME_ENGINE_H