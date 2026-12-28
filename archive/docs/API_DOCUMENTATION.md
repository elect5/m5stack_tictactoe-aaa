# Hive Multi-Game Platform - API Documentation

## Overview

This document provides comprehensive API documentation for the Hive Multi-Game Platform v2.0. It covers all engine components, game interfaces, and development APIs.

## Table of Contents
1. [Core Engine API](#1-core-engine-api)
2. [Game Interface API](#2-game-interface-api)
3. [Component APIs](#3-component-apis)
4. [Input System API](#4-input-system-api)
5. [Audio/Haptic API](#5-audiotactile-api)
6. [Rendering API](#6-rendering-api)
7. [Configuration API](#7-configuration-api)
8. [Memory Management API](#8-memory-management-api)
9. [Performance Monitoring API](#9-performance-monitoring-api)
10. [Examples and Code Samples](#10-examples-and-code-samples)

---

## 1. Core Engine API

### GameEngine Class

#### Initialization
```cpp
class GameEngine {
public:
    /**
     * @brief Initialize the game engine with configuration
     * @param config Engine configuration parameters
     * @return true if successful, false otherwise
     */
    bool initialize(const EngineConfig& config);

    /**
     * @brief Get default engine configuration
     * @return Default configuration structure
     */
    static EngineConfig getDefaultConfig();
};
```

#### Engine Configuration
```cpp
struct EngineConfig {
    int screenWidth = 320;               // Screen width in pixels
    int screenHeight = 240;              // Screen height in pixels
    bool doubleBuffering = true;         // Enable double buffering
    bool enableParticles = true;         // Enable particle system
    bool enableThemes = true;            // Enable theme management
    bool enableAnimations = true;        // Enable animation system
    bool enableAudio = true;             // Enable audio system
    bool enableHaptics = true;           // Enable haptic feedback
    bool enableGestures = true;          // Enable gesture recognition
    int targetFPS = 60;                  // Target frame rate
    bool performanceMonitoring = true;   // Enable performance monitoring
};
```

#### Main Loop Methods
```cpp
/**
 * @brief Update engine systems
 * @param deltaTime Time since last frame in seconds
 */
void update(float deltaTime);

/**
 * @brief Render current frame
 */
void render();

/**
 * @brief Handle input events
 */
void handleInput();

/**
 * @brief Get delta time between frames
 * @return Delta time in seconds
 */
float getDeltaTime() const;

/**
 * @brief Get current FPS
 * @return Current frames per second
 */
float getCurrentFPS() const;
```

#### System Access
```cpp
/**
 * @brief Get particle system instance
 * @return Pointer to particle system
 */
ParticleSystem* getParticleSystem();

/**
 * @brief Get theme manager instance
 * @return Pointer to theme manager
 */
ThemeManager* getThemeManager();

/**
 * @brief Get animation framework instance
 * @return Pointer to animation framework
 */
AnimationFramework* getAnimationFramework();

/**
 * @brief Get input manager instance
 * @return Pointer to input manager
 */
InputManager* getInputManager();

/**
 * @brief Get audio/haptic system instance
 * @return Pointer to audio/haptic system
 */
AudioHapticSystem* getAudioHapticSystem();
```

---

## 2. Game Interface API

### IGame Interface

#### Core Methods
```cpp
class IGame {
public:
    virtual ~IGame() = default;

    /**
     * @brief Initialize the game
     * @return true if successful, false otherwise
     */
    virtual bool initialize() = 0;

    /**
     * @brief Update game logic
     * @param deltaTime Time since last frame in seconds
     */
    virtual void update(float deltaTime) = 0;

    /**
     * @brief Render the game
     */
    virtual void render() = 0;

    /**
     * @brief Handle input events
     */
    virtual void handleInput() = 0;

    /**
     * @brief Pause the game
     */
    virtual void pause() = 0;

    /**
     * @brief Resume the game
     */
    virtual void resume() = 0;

    /**
     * @brief Cleanup resources
     */
    virtual void cleanup() = 0;
};
```

#### Game Information Methods
```cpp
/**
 * @brief Get game metadata
 * @return Game metadata structure
 */
virtual GameMetadata getMetadata() const = 0;

/**
 * @brief Get current memory usage
 * @return Memory usage in bytes
 */
virtual uint32_t getMemoryUsage() const = 0;

/**
 * @brief Apply configuration
 * @param config Game configuration
 */
virtual void applyConfig(const GameConfig& config) = 0;

/**
 * @brief Get current configuration
 * @return Current game configuration
 */
virtual GameConfig getConfig() const = 0;
```

#### Game Metadata
```cpp
struct GameMetadata {
    std::string gameId;              // Unique game identifier
    std::string name;                // Display name
    std::string description;         // Game description
    std::string version;             // Game version
    std::string author;              // Game author
    uint32_t memoryRequirement;      // Memory requirement in bytes
    std::vector<std::string> tags;   // Game tags for categorization
};
```

#### Game Configuration
```cpp
struct GameConfig {
    bool soundEnabled = true;        // Enable sound effects
    bool hapticEnabled = true;       // Enable haptic feedback
    bool particlesEnabled = true;    // Enable particle effects
    bool animationsEnabled = true;   // Enable animations
    uint8_t difficulty = 1;          // Difficulty level (0-3)
    std::string theme;               // Theme name
    std::map<std::string, int> customSettings; // Custom game settings
};
```

---

## 3. Component APIs

### Particle System

#### Particle Structure
```cpp
struct Particle {
    float x, y;                      // Position
    float vx, vy;                    // Velocity
    float size;                      // Particle size
    float life;                      // Life remaining (0-1)
    uint16_t color;                  // Particle color
    uint8_t alpha;                   // Transparency (0-255)
    bool active;                     // Whether particle is active
};
```

#### Particle Management
```cpp
class ParticleSystem {
public:
    /**
     * @brief Initialize particle system
     * @param maxParticles Maximum number of particles
     * @return true if successful
     */
    bool initialize(int maxParticles = 100);

    /**
     * @brief Add a new particle
     * @param particle Particle to add
     * @return true if particle was added
     */
    bool addParticle(const Particle& particle);

    /**
     * @brief Create explosion effect
     * @param x Center X position
     * @param y Center Y position
     * @param count Number of particles
     * @param color Particle color
     */
    void createExplosion(float x, float y, int count, uint16_t color);

    /**
     * @brief Create fountain effect
     * @param X position
     * @param y Y position
     * @param direction Direction in radians
     * @param color Particle color
     */
    void createFountain(float x, float y, float direction, uint16_t color);

    /**
     * @brief Update all particles
     * @param deltaTime Time since last frame
     */
    void update(float deltaTime);

    /**
     * @brief Render all particles
     */
    void render();

    /**
     * @brief Clear all particles
     */
    void clear();

    /**
     * @brief Get active particle count
     * @return Number of active particles
     */
    int getActiveParticleCount() const;
};
```

### Theme Manager

#### Theme Structure
```cpp
struct ThemePalette {
    uint16_t primary;        // Primary color
    uint16_t secondary;      // Secondary color
    uint16_t accent;         // Accent color
    uint16_t background;     // Background color
    uint16_t text;           // Text color
    uint16_t grid;           // Grid lines color
    uint16_t particle;       // Particle effects color
    uint16_t glow;           // Glow effects color
    uint16_t success;        // Success color
    uint16_t warning;        // Warning color
    uint16_t error;          // Error color
};
```

#### Theme Management
```cpp
class ThemeManager {
public:
    /**
     * @brief Initialize theme manager
     * @return true if successful
     */
    bool initialize();

    /**
     * @brief Register a new theme
     * @param name Theme name
     * @param palette Theme color palette
     */
    void registerTheme(const std::string& name, const ThemePalette& palette);

    /**
     * @brief Apply a theme by name
     * @param name Theme name
     * @return true if theme was applied
     */
    bool applyTheme(const std::string& name);

    /**
     * @brief Apply a theme directly
     * @param palette Theme color palette
     */
    void applyTheme(const ThemePalette& palette);

    /**
     * @brief Get current theme
     * @return Current theme palette
     */
    const ThemePalette& getCurrentTheme() const;

    /**
     * @brief Get theme by name
     * @param name Theme name
     * @return Theme palette or nullptr if not found
     */
    const ThemePalette* getTheme(const std::string& name) const;

    /**
     * @brief Get list of available themes
     * @return Vector of theme names
     */
    std::vector<std::string> getAvailableThemes() const;

    /**
     * @brief Blend two colors
     * @param color1 First color
     * @param color2 Second color
     * @param t Blend factor (0-1)
     * @return Blended color
     */
    static uint16_t blendColors(uint16_t color1, uint16_t color2, float t);
};
```

### Animation Framework

#### Animation Structure
```cpp
struct Animation {
    int id;                         // Animation ID
    float duration;                 // Animation duration in seconds
    float currentTime;              // Current time in animation
    bool looping;                   // Whether animation loops
    bool active;                    // Whether animation is active
    std::function<void(float, float)> updateCallback; // Update callback
    std::function<void()> completeCallback; // Completion callback
};
```

#### Animation Management
```cpp
class AnimationFramework {
public:
    /**
     * @brief Initialize animation framework
     * @return true if successful
     */
    bool initialize();

    /**
     * @brief Create a new animation
     * @param duration Animation duration in seconds
     * @param looping Whether animation loops
     * @return Animation ID
     */
    int createAnimation(float duration, bool looping = false);

    /**
     * @brief Set animation update callback
     * @param id Animation ID
     * @param callback Update function callback
     */
    void setUpdateCallback(int id, std::function<void(float, float)> callback);

    /**
     * @brief Set animation completion callback
     * @param id Animation ID
     * @param callback Completion callback
     */
    void setCompleteCallback(int id, std::function<void()> callback);

    /**
     * @brief Start an animation
     * @param id Animation ID
     */
    void startAnimation(int id);

    /**
     * @brief Stop an animation
     * @param id Animation ID
     */
    void stopAnimation(int id);

    /**
     * @brief Update all animations
     * @param deltaTime Time since last frame
     */
    void update(float deltaTime);

    /**
     * @brief Check if animation is active
     * @param id Animation ID
     * @return true if animation is active
     */
    bool isAnimationActive(int id) const;

    /**
     * @brief Get animation progress
     * @param id Animation ID
     * @return Progress (0-1)
     */
    float getAnimationProgress(int id) const;
};
```

---

## 4. Input System API

### Input Events

#### Touch Event
```cpp
struct TouchEvent {
    float x, y;                    // Touch coordinates
    bool pressed;                  // Whether touch is pressed
    bool released;                 // Whether touch was released
    uint8_t pressure;              // Pressure level (0-255)
    unsigned long timestamp;       // Event timestamp
};
```

#### Swipe Event
```cpp
struct SwipeEvent {
    float startX, startY;          // Start position
    float endX, endY;              // End position
    float velocity;                // Swipe velocity
    SwipeDirection direction;      // Swipe direction
    unsigned long timestamp;       // Event timestamp
};

enum class SwipeDirection {
    UP, DOWN, LEFT, RIGHT
};
```

#### Button Event
```cpp
struct ButtonEvent {
    uint8_t button;                // Button ID (A, B, C)
    bool pressed;                  // Whether button is pressed
    bool released;                 // Whether button was released
    uint32_t pressDuration;        // Press duration in milliseconds
    unsigned long timestamp;       // Event timestamp
};
```

### Input Manager

#### Input Handling
```cpp
class InputManager {
public:
    /**
     * @brief Initialize input manager
     * @return true if successful
     */
    bool initialize();

    /**
     * @brief Update input state
     */
    void update();

    /**
     * @brief Register touch handler
     * @param handler Touch event callback function
     */
    void registerTouchHandler(std::function<void(const TouchEvent&)> handler);

    /**
     * @brief Register swipe handler
     * @param handler Swipe event callback function
     */
    void registerSwipeHandler(std::function<void(const SwipeEvent&)> handler);

    /**
     * @brief Register button handler
     * @param handler Button event callback function
     */
    void registerButtonHandler(std::function<void(const ButtonEvent&)> handler);

    /**
     * @brief Get current touch state
     * @return Current touch event
     */
    TouchEvent getCurrentTouch() const;

    /**
     * @brief Get last swipe event
     * @return Last swipe event
     */
    SwipeEvent getLastSwipe() const;

    /**
     * @brief Check if button is pressed
     * @param button Button ID
     * @return true if button is pressed
     */
    bool isButtonPressed(uint8_t button) const;

    /**
     * @brief Enable/disable gesture recognition
     * @param enabled Enable gestures
     */
    void setGestureRecognition(bool enabled);

    /**
     * @brief Set gesture sensitivity
     * @param sensitivity Sensitivity level (0-1)
     */
    void setGestureSensitivity(float sensitivity);
};
```

---

## 5. Audio/Haptic API

### Audio Types
```cpp
enum class SoundType {
    MOVE,           // Move/selection sound
    WIN,            // Victory sound
    LOSE,           // Defeat sound
    CLICK,          // Click sound
    ERROR,          // Error sound
    SUCCESS,        // Success sound
    BACKGROUND      // Background music
};

enum class HapticPattern {
    LIGHT,          // Light vibration
    MEDIUM,         // Medium vibration
    STRONG,         // Strong vibration
    CELEBRATION,    // Celebration pattern
    ERROR,          // Error pattern
    NOTIFICATION    // Notification pattern
};
```

### Audio/Haptic System
```cpp
class AudioHapticSystem {
public:
    /**
     * @brief Initialize audio/haptic system
     * @return true if successful
     */
    bool initialize();

    /**
     * @brief Play a sound effect
     * @param type Sound type
     * @param volume Volume level (0-255)
     */
    void playSound(SoundType type, uint8_t volume = 255);

    /**
     * @brief Play custom sound
     * @param data Audio data
     * @param length Data length
     * @param sampleRate Sample rate in Hz
     */
    void playCustomSound(const uint8_t* data, size_t length, uint16_t sampleRate);

    /**
     * @brief Stop all sounds
     */
    void stopSounds();

    /**
     * @brief Trigger haptic feedback
     * @param pattern Haptic pattern
     * @param intensity Intensity level (0-255)
     * @param duration Duration in milliseconds
     */
    void triggerHaptic(HapticPattern pattern, uint8_t intensity = 128, uint16_t duration = 100);

    /**
     * @brief Trigger custom haptic pattern
     * @param pattern Array of intensities
     * @param length Pattern length
     * @param interval Time between pulses
     */
    void triggerCustomHaptic(const uint8_t* pattern, size_t length, uint16_t interval);

    /**
     * @brief Set master volume
     * @param volume Volume level (0-255)
     */
    void setMasterVolume(uint8_t volume);

    /**
     * @brief Get master volume
     * @return Current volume level
     */
    uint8_t getMasterVolume() const;

    /**
     * @brief Enable/disable audio
     * @param enabled Enable audio
     */
    void setAudioEnabled(bool enabled);

    /**
     * @brief Enable/disable haptic feedback
     * @param enabled Enable haptics
     */
    void setHapticEnabled(bool enabled);

    /**
     * @brief Check if audio is enabled
     * @return true if audio is enabled
     */
    bool isAudioEnabled() const;

    /**
     * @brief Check if haptics are enabled
     * @return true if haptics are enabled
     */
    bool isHapticEnabled() const;
};
```

---

## 6. Rendering API

### Rendering Utils
```cpp
class RenderingUtils {
public:
    /**
     * @brief Initialize rendering utilities
     * @return true if successful
     */
    bool initialize();

    /**
     * @brief Clear screen with color
     * @param color Clear color
     */
    void clearScreen(uint16_t color);

    /**
     * @brief Draw rounded rectangle
     * @param x X position
     * @param y Y position
     * @param width Rectangle width
     * @param height Rectangle height
     * @param radius Corner radius
     * @param color Fill color
     * @param borderColor Border color
     */
    void drawRoundedRect(int x, int y, int width, int height, int radius,
                        uint16_t color, uint16_t borderColor);

    /**
     * @brief Draw circle with glow effect
     * @param cx Center X position
     * @param cy Center Y position
     * @param radius Circle radius
     * @param color Circle color
     * @param glowColor Glow color
     * @param glowRadius Glow radius
     */
    void drawGlowCircle(int cx, int cy, int radius, uint16_t color,
                       uint16_t glowColor, int glowRadius);

    /**
     * @brief Draw text with shadow
     * @param text Text to draw
     * @param x X position
     * @param y Y position
     * @param font Font to use
     * @param color Text color
     * @param shadowColor Shadow color
     * @param shadowOffset Shadow offset
     */
    void drawTextWithShadow(const char* text, int x, int y, const GFXfont* font,
                           uint16_t color, uint16_t shadowColor, int shadowOffset);

    /**
     * @brief Draw progress bar
     * @param x X position
     * @param y Y position
     * @param width Progress bar width
     * @param height Progress bar height
     * @param progress Progress value (0-1)
     * @param backgroundColor Background color
     * @param foregroundColor Foreground color
     * @param borderColor Border color
     */
    void drawProgressBar(int x, int y, int width, int height, float progress,
                        uint16_t backgroundColor, uint16_t foregroundColor,
                        uint16_t borderColor);

    /**
     * @brief Draw grid
     * @param x Grid X position
     * @param y Grid Y position
     * @param cellSize Cell size in pixels
     * @param cols Number of columns
     * @param rows Number of rows
     * @param color Grid color
     */
    void drawGrid(int x, int y, int cellSize, int cols, int rows, uint16_t color);

    /**
     * @brief Set render target
     * @param sprite Sprite to render to (null for screen)
     */
    void setRenderTarget(TFT_eSprite* sprite);

    /**
     * @brief Enable/disable double buffering
     * @param enabled Enable double buffering
     */
    void setDoubleBuffering(bool enabled);

    /**
     * @brief Swap buffers (if double buffering enabled)
     */
    void swapBuffers();

    /**
     * @brief Get screen width
     * @return Screen width in pixels
     */
    int getScreenWidth() const;

    /**
     * @brief Get screen height
     * @return Screen height in pixels
     */
    int getScreenHeight() const;
};
```

---

## 7. Configuration API

### Configuration Manager
```cpp
class ConfigManager {
public:
    /**
     * @brief Initialize configuration manager
     * @return true if successful
     */
    bool initialize();

    /**
     * @brief Load configuration from storage
     * @return true if successful
     */
    bool loadConfig();

    /**
     * @brief Save configuration to storage
     * @return true if successful
     */
    bool saveConfig();

    /**
     * @brief Get system configuration
     * @return System configuration
     */
    SystemConfig getSystemConfig() const;

    /**
     * @brief Set system configuration
     * @param config New configuration
     */
    void setSystemConfig(const SystemConfig& config);

    /**
     * @brief Get game configuration
     * @param gameId Game ID
     * @return Game configuration
     */
    GameConfig getGameConfig(const std::string& gameId) const;

    /**
     * @brief Set game configuration
     * @param gameId Game ID
     * @param config Game configuration
     */
    void setGameConfig(const std::string& gameId, const GameConfig& config);

    /**
     * @brief Reset all settings to defaults
     */
    void resetToDefaults();

    /**
     * @brief Backup current configuration
     * @return true if backup successful
     */
    bool backupConfig();

    /**
     * @brief Restore configuration from backup
     * @return true if restore successful
     */
    bool restoreConfig();

    /**
     * @brief Export configuration to file
     * @param filename Output filename
     * @return true if export successful
     */
    bool exportConfig(const char* filename);

    /**
     * @brief Import configuration from file
     * @param filename Input filename
     * @return true if import successful
     */
    bool importConfig(const char* filename);
};
```

---

## 8. Memory Management API

### Memory Manager
```cpp
class MemoryManager {
public:
    /**
     * @brief Initialize memory manager
     * @param poolSize Memory pool size in bytes
     * @return true if successful
     */
    bool initialize(size_t poolSize);

    /**
     * @brief Allocate memory from pool
     * @param size Size to allocate in bytes
     * @return Pointer to allocated memory or nullptr
     */
    void* allocate(size_t size);

    /**
     * @brief Free allocated memory
     * @param pointer Pointer to free
     */
    void free(void* pointer);

    /**
     * @brief Get available memory
     * @return Available memory in bytes
     */
    size_t getAvailableMemory() const;

    /**
     * @brief Get used memory
     * @return Used memory in bytes
     */
    size_t getUsedMemory() const;

    /**
     * @brief Get memory usage percentage
     * @return Memory usage (0-100)
     */
    float getMemoryUsagePercentage() const;

    /**
     * @brief Force garbage collection
     */
    void garbageCollect();

    /**
     * @brief Get memory statistics
     * @return Memory statistics structure
     */
    MemoryStats getMemoryStats() const;

    /**
     * @brief Check if memory is low
     * @param threshold Threshold percentage (0-100)
     * @return true if memory usage exceeds threshold
     */
    bool isMemoryLow(float threshold = 90.0f) const;

    /**
     * @brief Set memory pressure callback
     * @param callback Callback function
     */
    void setMemoryPressureCallback(std::function<void(float)> callback);
};
```

### Memory Statistics
```cpp
struct MemoryStats {
    size_t totalPoolSize;       // Total memory pool size
    size_t usedMemory;          // Used memory
    size_t freeMemory;          // Free memory
    size_t peakUsage;           // Peak memory usage
    uint32_t allocationCount;   // Number of allocations
    uint32_t deallocationCount; // Number of deallocations
    uint32_t fragmentationLevel; // Memory fragmentation level
};
```

---

## 9. Performance Monitoring API

### Performance Monitor
```cpp
class PerformanceMonitor {
public:
    /**
     * @brief Initialize performance monitor
     * @return true if successful
     */
    bool initialize();

    /**
     * @brief Update performance statistics
     * @param currentFPS Current frame rate
     * @param memoryUsage Current memory usage
     */
    void update(float currentFPS, uint32_t memoryUsage);

    /**
     * @brief Get average FPS
     * @return Average frames per second
     */
    float getAverageFPS() const;

    /**
     * @brief Get current FPS
     * @return Current frames per second
     */
    float getCurrentFPS() const;

    /**
     * @brief Get average memory usage
     * @return Average memory usage in bytes
     */
    uint32_t getAverageMemoryUsage() const;

    /**
     * @brief Get performance statistics
     * @return Performance statistics structure
     */
    PerformanceStats getPerformanceStats() const;

    /**
     * @brief Check if performance is good
     * @return true if performance is acceptable
     */
    bool isPerformanceGood() const;

    /**
     * @brief Enable/disable monitoring
     * @param enabled Enable monitoring
     */
    void setEnabled(bool enabled);

    /**
     * @brief Check if monitoring is enabled
     * @return true if monitoring is enabled
     */
    bool isEnabled() const;

    /**
     * @brief Reset statistics
     */
    void reset();

    /**
     * @brief Generate performance report
     * @return Formatted report string
     */
    std::string generateReport() const;

    /**
     * @brief Set performance warning callback
     * @param callback Callback function
     */
    void setWarningCallback(std::function<void(const std::string&)> callback);
};
```

### Performance Statistics
```cpp
struct PerformanceStats {
    float currentFPS;              // Current frames per second
    float averageFPS;              // Average FPS over time
    float minFPS;                  // Minimum FPS recorded
    float maxFPS;                  // Maximum FPS recorded
    uint32_t frameCount;           // Total frame count
    uint32_t memoryUsage;          // Current memory usage
    uint32_t peakMemoryUsage;      // Peak memory usage
    float cpuUsage;                // Estimated CPU usage
    uint32_t sampleCount;          // Number of samples
    unsigned long startTime;       // Monitoring start time
    bool performanceGood;          // Overall performance assessment
};
```

---

## 10. Examples and Code Samples

### Basic Game Example
```cpp
#include "GameEngine.h"
#include "GameManager.h"

class SimpleGame : public HiveEngine::IGame {
private:
    std::unique_ptr<ParticleSystem> particles;
    std::unique_ptr<ThemeManager> themes;
    bool initialized;
    int score;

public:
    bool initialize() override {
        particles = std::make_unique<ParticleSystem>();
        themes = std::make_unique<ThemeManager>();

        if (!particles->initialize(50) || !themes->initialize()) {
            return false;
        }

        score = 0;
        initialized = true;
        return true;
    }

    void update(float deltaTime) override {
        if (!initialized) return;

        // Update particles
        particles->update(deltaTime);

        // Update game logic
        updateGameLogic(deltaTime);
    }

    void render() override {
        if (!initialized) return;

        // Clear screen
        M5.Lcd.fillScreen(TFT_BLACK);

        // Render game elements
        renderGame();

        // Render particles
        particles->render();
    }

    void handleInput() override {
        if (!initialized) return;

        M5.update();

        if (M5.BtnA.wasPressed()) {
            score++;
            particles->createExplosion(160, 120, 10, TFT_GREEN);
        }
    }

    GameMetadata getMetadata() const override {
        GameMetadata metadata;
        metadata.gameId = "simple-game";
        metadata.name = "Simple Game";
        metadata.description = "A basic game example";
        metadata.version = "1.0.0";
        metadata.memoryRequirement = sizeof(*this);
        return metadata;
    }

    uint32_t getMemoryUsage() const override {
        return sizeof(*this) + particles->getActiveParticleCount() * sizeof(Particle);
    }

private:
    void updateGameLogic(float deltaTime) {
        // Game-specific logic here
    }

    void renderGame() {
        // Render game-specific elements
        M5.Lcd.setTextColor(TFT_WHITE);
        M5.Lcd.setTextSize(2);
        M5.Lcd.setCursor(10, 10);
        M5.Lcd.printf("Score: %d", score);
    }
};
```

### Particle Effects Example
```cpp
void createVictoryEffect(ParticleSystem* particles, int x, int y) {
    // Create golden explosion
    particles->createExplosion(x, y, 30, TFT_GOLD);

    // Create spiral of particles
    for (int i = 0; i < 20; i++) {
        float angle = (i / 20.0f) * 2 * M_PI;
        float radius = 50;
        float px = x + cos(angle) * radius;
        float py = y + sin(angle) * radius;
        float vx = cos(angle) * 2;
        float vy = sin(angle) * 2;

        Particle p;
        p.x = px;
        p.y = py;
        p.vx = vx;
        p.vy = vy;
        p.size = 3;
        p.life = 1.0f;
        p.color = TFT_YELLOW;
        p.alpha = 255;
        p.active = true;

        particles->addParticle(p);
    }
}
```

### Theme System Example
```cpp
void setupCustomThemes(ThemeManager* themeManager) {
    // Create ocean theme
    ThemePalette oceanTheme = {
        .primary = TFT_BLUE,
        .secondary = TFT_CYAN,
        .accent = TFT_WHITE,
        .background = TFT_NAVY,
        .text = TFT_WHITE,
        .grid = TFT_DARKBLUE,
        .particle = TFT_CYAN,
        .glow = TFT_BLUE,
        .success = TFT_GREEN,
        .warning = TFT_YELLOW,
        .error = TFT_RED
    };

    // Create fire theme
    ThemePalette fireTheme = {
        .primary = TFT_ORANGE,
        .secondary = TFT_RED,
        .accent = TFT_YELLOW,
        .background = TFT_BLACK,
        .text = TFT_WHITE,
        .grid = TFT_DARKGREY,
        .particle = TFT_ORANGE,
        .glow = TFT_RED,
        .success = TFT_GREEN,
        .warning = TFT_YELLOW,
        .error = TFT_RED
    };

    // Register themes
    themeManager->registerTheme("ocean", oceanTheme);
    themeManager->registerTheme("fire", fireTheme);
}
```

### Input Handling Example
```cpp
void setupInputHandlers(InputManager* inputManager, Game* game) {
    // Touch handler
    inputManager->registerTouchHandler([game](const TouchEvent& event) {
        if (event.pressed) {
            game->handleTouch(event.x, event.y);
        }
    });

    // Swipe handler
    inputManager->registerSwipeHandler([game](const SwipeEvent& event) {
        switch (event.direction) {
            case SwipeDirection::UP:
                game->handleSwipeUp();
                break;
            case SwipeDirection::DOWN:
                game->handleSwipeDown();
                break;
            case SwipeDirection::LEFT:
                game->handleSwipeLeft();
                break;
            case SwipeDirection::RIGHT:
                game->handleSwipeRight();
                break;
        }
    });

    // Button handler
    inputManager->registerButtonHandler([game](const ButtonEvent& event) {
        if (event.pressed) {
            switch (event.button) {
                case 0: // Button A
                    game->handleButtonA();
                    break;
                case 1: // Button B
                    game->handleButtonB();
                    break;
                case 2: // Button C
                    game->handleButtonC();
                    break;
            }
        }
    });
}
```

### Animation Example
```cpp
void setupMenuAnimations(AnimationFramework* animations) {
    // Create menu slide-in animation
    int slideAnim = animations->createAnimation(0.5f, false);
    animations->setUpdateCallback(slideAnim, [](float progress, float deltaTime) {
        float x = -320 * (1.0f - progress); // Slide from left
        M5.Lcd.setCursor(x, 100);
        M5.Lcd.println("Menu Item");
    });

    // Create button pulse animation
    int pulseAnim = animations->createAnimation(1.0f, true);
    animations->setUpdateCallback(pulseAnim, [](float progress, float deltaTime) {
        float scale = 1.0f + 0.2f * sin(progress * 2 * M_PI);
        // Scale button based on scale value
    });

    // Start animations
    animations->startAnimation(slideAnim);
    animations->startAnimation(pulseAnim);
}
```

### Performance Monitoring Example
```cpp
void setupPerformanceMonitoring(PerformanceMonitor* monitor) {
    // Set warning callback
    monitor->setWarningCallback([](const std::string& warning) {
        Serial.printf("Performance Warning: %s\n", warning.c_str());
        // Take corrective action
        reduceVisualQuality();
    });

    // Start monitoring
    monitor->setEnabled(true);

    // Periodically check performance
    if (!monitor->isPerformanceGood()) {
        Serial.println("Performance issues detected");
        auto stats = monitor->getPerformanceStats();
        Serial.printf("Average FPS: %.1f\n", stats.averageFPS);
        Serial.printf("Memory usage: %d bytes\n", stats.memoryUsage);
    }
}
```

---

## Error Handling

### Error Codes
```cpp
enum class ErrorCode {
    NONE = 0,
    INITIALIZATION_FAILED = 1,
    OUT_OF_MEMORY = 2,
    INVALID_PARAMETER = 3,
    FILE_NOT_FOUND = 4,
    PERMISSION_DENIED = 5,
    HARDWARE_ERROR = 6,
    NETWORK_ERROR = 7,
    TIMEOUT = 8,
    UNKNOWN_ERROR = 999
};
```

### Error Handling Pattern
```cpp
Result<bool> initializeGame() {
    try {
        // Initialize game components
        if (!initializeEngine()) {
            return Result<bool>::error(ErrorCode::INITIALIZATION_FAILED,
                                     "Failed to initialize engine");
        }

        if (!allocateMemory()) {
            return Result<bool>::error(ErrorCode::OUT_OF_MEMORY,
                                     "Insufficient memory");
        }

        return Result<bool>::success(true);
    }
    catch (const std::exception& e) {
        return Result<bool>::error(ErrorCode::UNKNOWN_ERROR, e.what());
    }
}
```

---

## Best Practices

### Memory Management
```cpp
// Good: Use smart pointers
std::unique_ptr<ParticleSystem> particles = std::make_unique<ParticleSystem>();

// Good: Use RAII
class Game {
public:
    Game() { initialize(); }
    ~Game() { cleanup(); }
};

// Bad: Raw pointers without cleanup
ParticleSystem* particles = new ParticleSystem(); // Memory leak!
```

### Performance Optimization
```cpp
// Good: Batch operations
void renderGame() {
    M5.Lcd.startWrite();
    // Batch all drawing operations
    drawBackground();
    drawGameObjects();
    drawUI();
    M5.Lcd.endWrite();
}

// Good: Cache expensive calculations
class Game {
private:
    bool matrixDirty = true;
    float cachedMatrix[16];

    void updateMatrix() {
        if (matrixDirty) {
            calculateTransformMatrix(cachedMatrix);
            matrixDirty = false;
        }
    }
};
```

### Error Handling
```cpp
// Good: Check return values
bool loadResources() {
    if (!loadTextures()) {
        logError("Failed to load textures");
        return false;
    }

    if (!loadSounds()) {
        logError("Failed to load sounds");
        return false;
    }

    return true;
}

// Good: Use assertions for debugging
void drawElement(int x, int y) {
    assert(x >= 0 && x < SCREEN_WIDTH);
    assert(y >= 0 && y < SCREEN_HEIGHT);
    // Draw element
}
```

---

## Integration Examples

### Complete Game Integration
```cpp
// Game registration
void registerCustomGame() {
    auto& gameManager = HiveEngine::GameManager::getInstance();

    gameManager.registerGameCreator("my-custom-game", []() {
        return std::make_unique<MyCustomGame>();
    });

    // Set game metadata
    HiveEngine::GameMetadata metadata;
    metadata.gameId = "my-custom-game";
    metadata.name = "My Custom Game";
    metadata.description = "A fantastic custom game";
    metadata.author = "Your Name";
    metadata.version = "1.0.0";

    gameManager.setGameMetadata("my-custom-game", metadata);
}

// Main game loop integration
void gameLoop() {
    GameEngine engine;
    PerformanceMonitor monitor;

    // Initialize systems
    EngineConfig config = GameEngine::getDefaultConfig();
    engine.initialize(config);
    monitor.initialize();

    while (engine.isRunning()) {
        float deltaTime = engine.getDeltaTime();

        // Update
        engine.update(deltaTime);

        // Update performance monitor
        monitor.update(engine.getCurrentFPS(), ESP.getFreeHeap());

        // Render
        engine.render();

        // Check performance
        if (!monitor.isPerformanceGood()) {
            handlePerformanceIssues();
        }
    }
}
```

---

*This API documentation is continuously updated. For the latest version, please check the GitHub repository or contact the development team.*