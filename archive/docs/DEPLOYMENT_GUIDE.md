# Hive Multi-Game Platform v2.0 - Complete Deployment & User Guide

## Table of Contents
1. [Hardware Setup Guide](#1-hardware-setup-guide)
2. [Software Installation](#2-software-installation)
3. [Build & Deployment](#3-build--deployment)
4. [Game Controls & User Manual](#4-game-controls--user-manual)
5. [Performance Optimization](#5-performance-optimization)
6. [Configuration & Customization](#6-configuration--customization)
7. [Development Guide](#7-development-guide)
8. [Technical Specifications](#8-technical-specifications)
9. [Troubleshooting FAQ](#9-troubleshooting-faq)
10. [Release Notes](#10-release-notes)

---

## Overview

The Hive Multi-Game Platform v2.0 is a comprehensive gaming system for M5Stack Core2 devices featuring:

- **4 Built-in Games**: Tic-Tac-Toe, Snake, Tetris, Tilt Maze
- **Advanced Engine**: Particle effects, themes, animations, haptic feedback
- **Multiple Control Schemes**: Touch, buttons, gestures, accelerometer
- **Auto-discovery Game Registry**: Easy game addition
- **Performance Monitoring**: FPS tracking, memory management
- **Persistent Configuration**: Save game progress and settings

---

## 1. Hardware Setup Guide

### 1.1 Required Hardware

#### Essential Components
- **M5Stack Core2 Device**: Main gaming hardware
- **USB-C Cable**: For programming and power
- **Computer**: Windows/macOS/Linux with development tools

#### Optional Accessories
- **M5Stack Battery Base**: Extended battery life
- **SD Card (16GB+)**: For additional game storage
- **M5Stack Speaker Module**: Enhanced audio
- **Protective Case**: Device protection during gameplay

### 1.2 Device Connection

#### Step 1: Physical Setup
```
1. Unpack M5Stack Core2 device
2. Remove protective film from screen
3. Insert SD card (if using)
4. Connect speaker module (optional)
5. Attach battery base (optional)
```

#### Step 2: USB Connection
```
1. Connect USB-C cable to M5Stack Core2
2. Connect other end to computer
3. Device should power on automatically
4. Screen will display M5Stack logo
```

#### Step 3: Driver Installation (Windows Only)
```
1. Install CP210x USB to UART Bridge drivers
2. Download from: https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers
3. Install drivers and restart computer
4. Verify device appears in Device Manager
```

### 1.3 Device Verification

#### Testing Hardware
```cpp
// Upload this test sketch to verify hardware
void setup() {
  M5.begin(true, true, true, true, kMBusModeInput);
  M5.Lcd.fillScreen(TFT_BLACK);
  M5.Lcd.setTextColor(TFT_WHITE);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(10, 50);
  M5.Lcd.println("M5Stack Core2 Ready!");
}

void loop() {
  M5.update();
  if (M5.BtnA.wasPressed()) {
    M5.Lcd.setCursor(10, 100);
    M5.Lcd.println("Button A Pressed");
  }
  delay(100);
}
```

#### Expected Results
- Screen displays "M5Stack Core2 Ready!"
- Touch screen responds to touches
- Buttons A, B, C respond to presses
- LCD backlight functions properly
- Battery charges when connected to USB

### 1.4 Troubleshooting Hardware Issues

#### Common Problems

**Device Not Recognized**
```
Solution:
1. Check USB cable is data-capable (not charge-only)
2. Try different USB port
3. Install/reinstall CP210x drivers
4. Verify device powers on
```

**Screen Not Working**
```
Solution:
1. Press and hold power button for 3 seconds
2. Check device is charging (LED indicator)
3. Reset device: Hold power button for 10 seconds
4. Contact support if screen remains black
```

**Touch Not Responding**
```
Solution:
1. Clean screen surface
2. Calibrate touch: Settings > Touch Calibration
3. Reset device and test touch again
4. Check for physical damage to screen
```

---

## 2. Software Installation

### 2.1 Development Environment Setup

#### Prerequisites
- **PlatformIO**: Version 6.0 or later
- **VS Code**: Recommended IDE (or PlatformIO IDE)
- **Git**: For version control
- **Python 3.7+**: Required by PlatformIO

#### Installation Steps

**Step 1: Install VS Code**
```bash
# Download and install VS Code
# https://code.visualstudio.com/

# Install PlatformIO extension
# Open VS Code > Extensions > Search "PlatformIO"
```

**Step 2: Install PlatformIO CLI**
```bash
# Using pip
pip install platformio

# Or using brew (macOS)
brew install platformio

# Verify installation
pio --version
```

**Step 3: Configure PlatformIO**
```bash
# Create new project
pio project init --board m5stack-core2

# Install required libraries
pio lib install "M5Core2@^0.1.6"
pio lib install "ArduinoJson@^6.21.3"
pio lib install "Adafruit GFX Library@^1.11.9"
```

### 2.2 Project Setup

#### Clone Repository
```bash
git clone https://github.com/your-org/m5stack_tictactoe-aaa.git
cd m5stack_tictactoe-aaa
```

#### Directory Structure
```
m5stack_tictactoe-aaa/
├── src/                    # Source code
│   ├── main.cpp           # Main application
│   ├── engine/            # Game engine components
│   ├── games/             # Individual games
│   └── menu/              # Menu system
├── include/               # Header files
├── tests/                 # Unit tests
├── docs/                  # Documentation
├── scripts/               # Build scripts
├── memory/                # Memory management
├── lib/                   # External libraries
└── platformio.ini         # PlatformIO configuration
```

#### Dependencies Installation
```bash
# Install all project dependencies
pio lib install

# Verify library installation
pio lib list
```

### 2.3 Development Tools

#### Serial Monitor Setup
```bash
# Open serial monitor
pio device monitor --port /dev/ttyUSB0 --baud 115200

# Or use VS Code integrated terminal
# PlatformIO: Serial Monitor
```

#### Build Configuration
```ini
# platformio.ini key settings
[env:m5stack-core2-hive]
platform = espressif32
board = m5stack-core2
framework = arduino
build_type = release
upload_speed = 921600
monitor_speed = 115200
```

### 2.4 Verification Steps

#### Build Test
```bash
# Clean build
pio run --target clean

# Build project
pio run

# Check for compilation errors
pio check
```

#### Upload Test
```bash
# Upload to device
pio run --target upload

# Monitor serial output
pio device monitor
```

#### Expected Results
- Project compiles without errors
- Upload completes successfully
- Device shows Hive Platform splash screen
- Serial monitor shows startup messages

---

## 3. Build & Deployment

### 3.1 Build Process

#### Standard Build
```bash
# Development build (debug info enabled)
pio run -e m5stack-core2-dev

# Production build (optimized)
pio run -e m5stack-core2-hive

# Test build (with testing framework)
pio run -e m5stack-core2-test
```

#### Build Options
```bash
# Clean rebuild
pio run --target clean && pio run

# Verbose build output
pio run -v

# Build specific source files
pio run --build-dir .pio/build/m5stack-core2-hive
```

### 3.2 Build Configuration Files

#### platformio.ini Environment Selection
```ini
# Development environment
[env:m5stack-core2-dev]
build_type = debug
build_flags = -DDEBUG_MODE=1 -DENABLE_VERBOSE_LOGGING=1

# Production environment
[env:m5stack-core2-hive]
build_type = release
build_flags = -DDEBUG_MODE=0 -O2

# Testing environment
[env:m5stack-core2-test]
build_type = test
build_flags = -DTEST_MODE=1 -DENABLE_MOCK_HARDWARE=1
```

### 3.3 Deployment Process

#### Direct USB Deployment
```bash
# Upload via USB
pio run --target upload

# Specific environment upload
pio run -e m5stack-core2-hive --target upload

# Upload with custom port
pio run --upload-port /dev/ttyUSB0 --target upload
```

#### OTA (Over-The-Air) Deployment
```ini
# platformio.ini OTA configuration
[env:m5stack-core2-ota]
upload_protocol = espota
upload_port = hive-m5stack.local
upload_flags = --port=3232 --auth=hive_password
```

```bash
# OTA upload
pio run -e m5stack-core2-ota --target upload
```

#### Network Deployment
```bash
# Configure WiFi settings
pio run --upload-port serial:///dev/ttyUSB0 --target upload

# After initial setup, use network deployment
pio run --upload-port 192.168.1.100 --target upload
```

### 3.4 Build Troubleshooting

#### Common Build Issues

**Compilation Errors**
```
Problem: Header file not found
Solution:
1. Check include paths in platformio.ini
2. Verify library installation
3. Check file naming (case sensitivity)
4. Clear build cache: pio run --target clean
```

**Memory Issues**
```
Problem: Out of memory errors
Solution:
1. Increase memory pool size in config
2. Enable PSRAM in platformio.ini
3. Reduce debug symbols in production
4. Optimize memory usage in code
```

**Upload Failures**
```
Problem: Upload fails or times out
Solution:
1. Check USB connection
2. Try different upload speed
3. Reset device before upload
4. Check for port conflicts
```

### 3.5 Performance Testing

#### Build Performance Metrics
```bash
# Measure build time
time pio run

# Analyze binary size
pio run --target size

# Memory usage analysis
pio run --target size --verbose
```

#### Runtime Performance
```cpp
// Enable performance monitoring
#define ENABLE_PERFORMANCE_MONITORING 1

// Check available memory
Serial.printf("Free heap: %d bytes\n", ESP.getFreeHeap());
Serial.printf("Free PSRAM: %d bytes\n", ESP.getFreePsram());
```

---

## 4. Game Controls & User Manual

### 4.1 Universal Controls

#### System Controls
- **Button A**: Select/Confirm action
- **Button B**: Pause/Resume game
- **Button C**: Return to menu (emergency exit)
- **Long Press A (3s)**: System menu
- **Touch**: Navigate menus and games

#### Menu Navigation
```
Main Menu Controls:
- Swipe Up/Down: Navigate game list
- Tap: Select game
- Button A: Launch selected game
- Button B: View game info
- Button C: Power options
```

### 4.2 Tic-Tac-Toe Game

#### Controls
- **Touch Grid**: Place X/O in cell
- **Button A**: Toggle AI difficulty
- **Button B**: New game
- **Button C**: Return to menu

#### Gameplay
```
1. Select AI difficulty (Off, Easy, Medium, Hard)
2. Touch empty cell to place your mark (X)
3. AI places O automatically (if enabled)
4. Win by getting 3 in a row (horizontal, vertical, diagonal)
5. Game ends in win or draw - starts new round automatically
```

#### AI Difficulty Levels
- **Off**: Two-player mode
- **Easy**: Random moves with some blocking
- **Medium**: Basic strategy, blocks wins
- **Hard**: Minimax algorithm, optimal play

#### Scoring System
```
- Win: +1 point for winner
- Draw: +0.5 points each player
- Statistics tracked: Wins, losses, draws, games played
```

### 4.3 Snake Game

#### Control Schemes

**Swipe Gestures (Default)**
```
- Swipe Up: Move snake up
- Swipe Down: Move snake down
- Swipe Left: Move snake left
- Swipe Right: Move snake right
```

**Button Controls**
```
- Button A: Change direction clockwise
- Button B: Pause/Resume
- Button C: Return to menu
```

**Tilt Controls**
```
- Tilt device forward: Move up
- Tilt device backward: Move down
- Tilt left: Move left
- Tilt right: Move right
- Calibration: Place device flat, press Button A
```

#### Gameplay
```
1. Snake starts moving in current direction
2. Eat food (red particles) to grow
3. Avoid walls and snake body
4. Speed increases as score increases
5. Game ends on collision
```

#### Scoring
```
- Food eaten: +10 points
- Length bonus: +5 points per segment
- Speed bonus: Multiplier for high speed
- High score saved automatically
```

#### Themes
- **Classic**: Traditional green snake
- **Neon**: Cyberpunk colors
- **Rainbow**: Color-changing body
- **Fire**: Flame colors
- **Ocean**: Blue gradient

### 4.4 Tetris Game

#### Controls
- **Swipe Left/Right**: Move piece left/right
- **Swipe Down**: Soft drop (faster fall)
- **Tap**: Rotate piece clockwise
- **Swipe Up**: Rotate piece counter-clockwise
- **Button A**: Hard drop (instant placement)
- **Button B**: Pause/Resume
- **Button C**: Return to menu

#### Gameplay
```
1. Tetriminos fall from top
2. Move and rotate pieces to fit
3. Complete horizontal lines to clear them
4. Game speeds up as level increases
5. Game ends when pieces reach top
```

#### Scoring System
```
- Single line: 100 points × level
- Double line: 300 points × level
- Triple line: 500 points × level
- Tetris (4 lines): 800 points × level
- Soft drop: 1 point per cell
- Hard drop: 2 points per cell
```

#### Tetriminos
- **I-Block**: Straight line (4 cells)
- **O-Block**: Square (2×2)
- **T-Block**: T-shape
- **S-Block**: S-shape
- **Z-Block**: Z-shape
- **J-Block**: L-shape (mirrored)
- **L-Block**: L-shape

### 4.5 Tilt Maze Game

#### Controls
- **Tilt Device**: Navigate ball through maze
- **Calibration**: Place device flat, hold Button A for 2 seconds
- **Button A**: Reset ball position
- **Button B**: Show/hide solution path
- **Button C**: Return to menu

#### Gameplay
```
1. Tilt device to control ball movement
2. Navigate through maze to reach goal (green zone)
3. Avoid holes (red zones) - reset ball if fallen
4. Time and moves are tracked
5. Multiple difficulty levels with increasing complexity
```

#### Maze Levels
```
Beginner:
- Simple paths, few obstacles
- Large holes, forgiving gameplay

Intermediate:
- Complex paths, multiple routes
- Narrow passages, smaller holes

Expert:
- Challenging layouts, precise control required
- Minimal room for error, timing challenges
```

#### Scoring
```
- Completion time: Primary score
- Move count: Secondary score
- Best times saved per level
- Accuracy bonus for few moves
```

### 4.6 General Tips

#### Battery Conservation
```
- Reduce screen brightness in settings
- Disable haptic feedback when not needed
- Use button controls instead of gestures (less processing)
- Turn off unused features in system menu
```

#### Performance Optimization
```
- Close background processes
- Use appropriate control scheme for game
- Calibrate accelerometer regularly
- Keep device firmware updated
```

---

## 5. Performance Optimization

### 5.1 Battery Life Extension

#### Power Management Settings
```cpp
// Configure power management in platformio.ini
build_flags =
    -DENABLE_POWER_SAVE=1
    -DAUTO_SLEEP_TIMEOUT=300000  // 5 minutes
    -DLOW_POWER_THRESHOLD=20     // 20% battery
```

#### Optimization Strategies

**Screen Optimization**
```
- Reduce brightness to 50-60%
- Use dark themes when possible
- Set auto-sleep to 2-3 minutes
- Disable animations to save power
```

**Audio/Haptic Settings**
```
- Reduce haptic feedback intensity
- Lower audio volume levels
- Disable sound effects when not needed
- Use shorter haptic pulses
```

**Processing Optimization**
```
- Lower target FPS to 30 for battery saving
- Reduce particle effects count
- Disable gesture recognition when not used
- Use simpler rendering for complex scenes
```

### 5.2 Memory Management

#### Memory Pool Configuration
```cpp
// Optimize memory allocation
#define MEMORY_POOL_SIZE (512 * 1024)  // 512KB total
#define GAME_MEMORY_LIMIT (256 * 1024)  // 256KB per game
#define PARTICLE_LIMIT 50               // Max particles
#define ANIMATION_LIMIT 20              // Max concurrent animations
```

#### Memory Usage Monitoring
```cpp
// Check memory usage in game
void monitorMemory() {
    uint32_t freeHeap = ESP.getFreeHeap();
    uint32_t freePsram = ESP.getFreePsram();
    uint32_t minFreeHeap = ESP.getMinFreeHeap();

    Serial.printf("Free heap: %d bytes\n", freeHeap);
    Serial.printf("Free PSRAM: %d bytes\n", freePsram);
    Serial.printf("Minimum free heap: %d bytes\n", minFreeHeap);
}
```

### 5.3 Frame Rate Optimization

#### Target FPS Settings
```cpp
// Configure frame rates for different scenarios
#define PERFORMANCE_FPS 60    // Normal gameplay
#define POWER_SAVE_FPS 30     // Battery saving mode
#define MENU_FPS 30           // Menu navigation
#define SCREEN_SAVER_FPS 15   // Idle screen
```

#### Rendering Optimization
```cpp
// Optimize rendering pipeline
void optimizeRendering() {
    // Use dirty rectangle updates
    // Implement sprite batching
    // Cache static elements
    // Use texture atlases
    // Implement level-of-detail (LOD)
}
```

### 5.4 Storage Optimization

#### File System Management
```cpp
// Optimize SPIFFS usage
#define MAX_LOG_SIZE 1024        // Limit log file size
#define AUTO_CLEANUP_INTERVAL 86400  // Clean daily
#define COMPRESS_SAVES true       // Compress save files
```

#### Cache Management
```cpp
// Implement smart caching
class CacheManager {
public:
    void clearCache() {
        // Clear unused cached assets
    }

    void preloadCriticalAssets() {
        // Load frequently used assets
    }

    void optimizeCacheSize() {
        // Adjust cache based on available memory
    }
};
```

### 5.5 Network Optimization (WiFi Features)

#### WiFi Management
```cpp
// Optimize WiFi usage
void optimizeWiFi() {
    // Disable WiFi when not needed
    WiFi.mode(WIFI_OFF);

    // Enable only when updating
    WiFi.mode(WIFI_STA);
    WiFi.begin("SSID", "PASSWORD");

    // Set power saving mode
    WiFi.setSleep(true);
}
```

#### Data Sync Optimization
```cpp
// Efficient data synchronization
void syncEfficiently() {
    // Batch small updates
    // Compress data before transmission
    // Use delta updates for large files
    // Implement retry logic with exponential backoff
}
```

### 5.6 Performance Monitoring

#### Real-time Metrics
```cpp
// Performance monitoring system
class PerformanceMonitor {
private:
    float currentFPS;
    uint32_t frameTime;
    uint32_t renderTime;
    uint32_t updateTime;

public:
    void update() {
        // Calculate FPS
        // Measure frame times
        // Track memory usage
        // Log performance issues
    }

    void getReport() {
        // Generate performance report
        // Identify bottlenecks
        // Suggest optimizations
    }
};
```

#### Automated Optimization
```cpp
// Self-optimizing system
void autoOptimize() {
    if (getBatteryLevel() < 20) {
        enablePowerSaveMode();
    }

    if (getCurrentFPS() < 30) {
        reduceVisualQuality();
    }

    if (getMemoryUsage() > 90) {
        garbageCollect();
    }
}
```

---

## 6. Configuration & Customization

### 6.1 System Configuration

#### Global Settings
```cpp
// Configuration structure
struct SystemConfig {
    // Display settings
    uint8_t brightness = 128;        // 0-255
    uint16_t screenTimeout = 300;    // seconds
    bool autoRotate = false;         // Screen rotation

    // Audio settings
    uint8_t volume = 180;            // 0-255
    bool soundEnabled = true;
    bool hapticEnabled = true;
    uint8_t hapticIntensity = 128;   // 0-255

    // Game settings
    uint8_t defaultDifficulty = 2;   // 0=Easy, 1=Medium, 2=Hard
    bool autoSave = true;
    bool showFPS = false;

    // Power settings
    uint16_t autoSleepTime = 600;    // seconds
    uint8_t lowBatteryWarning = 20;  // percentage
    bool powerSaveMode = false;
};
```

#### Configuration File Location
```
Device storage: /config/system.json
Backup location: /config/system_backup.json
Reset default: Hold Button A + C at startup
```

### 6.2 Game-Specific Configuration

#### Tic-Tac-Toe Settings
```cpp
struct TicTacToeConfig {
    bool aiEnabled = true;
    int aiDifficulty = 2;           // 0-3
    bool showHints = false;
    bool animationsEnabled = true;
    bool soundEffects = true;
    bool celebrationEffects = true;
    uint16_t themeColor = TFT_CYAN;
};
```

#### Snake Game Settings
```cpp
struct SnakeConfig {
    ControlScheme controlScheme = SWIPE_GESTURES;
    SnakeTheme theme = CLASSIC;
    float initialSpeed = 2.0f;
    float maxSpeed = 8.0f;
    bool particlesEnabled = true;
    bool gridEnabled = true;
    bool smoothMovement = true;
};
```

#### Tetris Settings
```cpp
struct TetrisConfig {
    bool ghostPieceEnabled = true;
    bool holdPieceEnabled = true;
    bool nextPiecePreview = true;
    uint8_t dropSpeed = 1;          // 0-5
    bool particleEffects = true;
    bool soundEnabled = true;
    TetrisTheme theme = MODERN;
};
```

#### Tilt Maze Settings
```cpp
struct TiltMazeConfig {
    float sensitivity = 1.0f;       // 0.5-2.0
    bool autoCalibrate = true;
    bool showTimer = true;
    bool showMoveCounter = true;
    bool hintSystem = true;
    uint8_t difficultyLevel = 1;     // 0-3
};
```

### 6.3 Theme Customization

#### Color Scheme Editor
```cpp
// Theme structure
struct Theme {
    uint16_t primary;       // Main color
    uint16_t secondary;     // Secondary color
    uint16_t accent;        // Highlight color
    uint16_t background;    // Background color
    uint16_t text;          // Text color
    uint16_t grid;          // Grid lines
    uint16_t particle;      // Particle effects
    uint16_t glow;          // Glow effects
};

// Create custom theme
Theme customTheme = {
    .primary = TFT_BLUE,
    .secondary = TFT_CYAN,
    .accent = TFT_WHITE,
    .background = TFT_BLACK,
    .text = TFT_WHITE,
    .grid = TFT_DARKGREY,
    .particle = TFT_YELLOW,
    .glow = TFT_NAVY
};
```

#### Theme Application
```cpp
// Apply theme to game
void applyTheme(Theme& theme) {
    themeManager->setTheme(theme);
    particleSystem->setColor(theme.particle);
    renderingUtils->setColors(theme);

    // Save theme preference
    saveThemePreference(theme);
}
```

### 6.4 Control Scheme Customization

#### Gesture Customization
```cpp
// Gesture mapping structure
struct GestureMapping {
    SwipeDirection up = SWIPE_UP;
    SwipeDirection down = SWIPE_DOWN;
    SwipeDirection left = SWIPE_LEFT;
    SwipeDirection right = SWIPE_RIGHT;
    TapAction singleTap = ACTION_SELECT;
    TapAction doubleTap = ACTION_BACK;
    LongPressAction longPress = ACTION_MENU;
};

// Customize gestures
GestureMapping customGestures = {
    .up = ACTION_JUMP,
    .down = ACTION_CROUCH,
    .left = ACTION_MOVE_LEFT,
    .right = ACTION_MOVE_RIGHT,
    .singleTap = ACTION_INTERACT,
    .doubleTap = ACTION_SPECIAL,
    .longPress = ACTION_PAUSE
};
```

#### Button Remapping
```cpp
// Button mapping structure
struct ButtonMapping {
    uint8_t buttonA = ACTION_CONFIRM;
    uint8_t buttonB = ACTION_PAUSE;
    uint8_t buttonC = ACTION_BACK;
    uint8_t longPressA = ACTION_MENU;
    uint8_t longPressB = ACTION_RESET;
    uint8_t longPressC = ACTION_POWER;
};
```

### 6.5 Audio Customization

#### Sound Pack Installation
```cpp
// Sound pack structure
struct SoundPack {
    const char* name;
    const char* version;
    uint8_t moveSound[1024];
    uint8_t winSound[2048];
    uint8_t loseSound[2048];
    uint8_t clickSound[512];
    uint8_t backgroundMusic[8192];
};

// Install custom sound pack
bool installSoundPack(const char* filename) {
    File file = SD.open(filename);
    if (!file) return false;

    SoundPack pack;
    file.read((uint8_t*)&pack, sizeof(pack));

    audioSystem->loadSoundPack(pack);
    return true;
}
```

### 6.6 Advanced Configuration

#### Performance Profiles
```cpp
// Performance profile structure
struct PerformanceProfile {
    uint8_t targetFPS;
    uint8_t particleLimit;
    uint8_t animationLimit;
    bool antiAliasing;
    bool motionBlur;
    uint8_t textureQuality;     // 0-2 (low, medium, high)
    uint8_t shadowQuality;      // 0-2
};

// Predefined profiles
PerformanceProfile profiles[] = {
    {30, 20, 10, false, false, 0, 0},  // Power saving
    {45, 35, 20, true, false, 1, 1},   // Balanced
    {60, 50, 30, true, true, 2, 2}     // High performance
};
```

#### Developer Settings
```cpp
// Developer configuration
struct DeveloperConfig {
    bool debugMode = false;
    bool showFPS = false;
    bool showMemory = false;
    bool showBoundingBoxes = false;
    bool logInput = false;
    bool enableProfiler = false;
    uint8_t logLevel = 1;              // 0-3 (error, warn, info, debug)
};
```

### 6.7 Configuration Management

#### Save/Load System
```cpp
class ConfigManager {
private:
    SystemConfig systemConfig;
    Preferences preferences;

public:
    bool loadConfig() {
        preferences.begin("hive_config", true);

        systemConfig.brightness = preferences.getUChar("brightness", 128);
        systemConfig.volume = preferences.getUChar("volume", 180);
        systemConfig.soundEnabled = preferences.getBool("sound_enabled", true);

        preferences.end();
        return true;
    }

    bool saveConfig() {
        preferences.begin("hive_config", false);

        preferences.putUChar("brightness", systemConfig.brightness);
        preferences.putUChar("volume", systemConfig.volume);
        preferences.putBool("sound_enabled", systemConfig.soundEnabled);

        preferences.end();
        return true;
    }

    void resetToDefaults() {
        systemConfig = SystemConfig();
        saveConfig();
    }
};
```

---

## 7. Development Guide

### 7.1 Game Development Architecture

#### Game Interface
```cpp
// All games must implement IGame interface
class IGame {
public:
    virtual bool initialize() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void handleInput() = 0;
    virtual void pause() = 0;
    virtual void resume() = 0;
    virtual void cleanup() = 0;

    virtual GameMetadata getMetadata() const = 0;
    virtual uint32_t getMemoryUsage() const = 0;
    virtual void applyConfig(const GameConfig& config) = 0;
    virtual GameConfig getConfig() const = 0;
};
```

#### Game Registration
```cpp
// Auto-discovery game registration
class GameRegistry {
public:
    template<typename GameType>
    void registerGame(const char* gameId, const char* name, const char* description) {
        GameMetadata metadata;
        metadata.gameId = gameId;
        metadata.name = name;
        metadata.description = description;
        metadata.creator = [](void*) { return new GameType(); };
        metadata.memoryRequirement = sizeof(GameType);

        games.push_back(metadata);
    }

    bool launchGame(const char* gameId);
    void stopGame(const char* gameId);
    std::vector<std::string> getRegisteredGames() const;
};
```

### 7.2 Creating a New Game

#### Step 1: Create Game Header
```cpp
// MyNewGame.h
#pragma once
#include "../engine/GameManager.h"

class MyNewGame : public HiveEngine::IGame {
private:
    // Game state variables
    bool initialized;
    float gameTime;

    // Engine components
    std::unique_ptr<ParticleSystem> particles;
    std::unique_ptr<ThemeManager> themes;

public:
    MyNewGame();
    virtual ~MyNewGame();

    // IGame interface
    bool initialize() override;
    void update(float deltaTime) override;
    void render() override;
    void handleInput() override;
    void pause() override;
    void resume() override;
    void cleanup() override;

    GameMetadata getMetadata() const override;
    uint32_t getMemoryUsage() const override;
    void applyConfig(const HiveEngine::GameConfig& config) override;
    HiveEngine::GameConfig getConfig() const override;
};
```

#### Step 2: Implement Game Logic
```cpp
// MyNewGame.cpp
#include "MyNewGame.h"

MyNewGame::MyNewGame() : initialized(false), gameTime(0.0f) {
    particles = std::make_unique<ParticleSystem>();
    themes = std::make_unique<ThemeManager>();
}

bool MyNewGame::initialize() {
    Serial.println("Initializing MyNewGame");

    // Initialize engine components
    if (!particles->initialize(50)) {
        return false;
    }

    if (!themes->initialize()) {
        return false;
    }

    // Apply default theme
    themes->applyTheme(ThemeManager::DEFAULT);

    // Initialize game state
    gameTime = 0.0f;
    initialized = true;

    return true;
}

void MyNewGame::update(float deltaTime) {
    if (!initialized) return;

    gameTime += deltaTime;

    // Update particles
    particles->update(deltaTime);

    // Update game logic here
    updateGameLogic(deltaTime);
}

void MyNewGame::render() {
    if (!initialized) return;

    // Clear screen
    M5.Lcd.fillScreen(TFT_BLACK);

    // Render game elements
    renderGameElements();

    // Render particles
    particles->render();

    // Render UI
    renderUI();
}

void MyNewGame::handleInput() {
    if (!initialized) return;

    M5.update();

    // Handle touch input
    if (M5.Touch.changed()) {
        auto touch = M5.Touch.getDetail();
        handleTouch(touch.x, touch.y);
    }

    // Handle button input
    if (M5.BtnA.wasPressed()) {
        handleButtonA();
    }
    if (M5.BtnB.wasPressed()) {
        handleButtonB();
    }
    if (M5.BtnC.wasPressed()) {
        handleButtonC();
    }
}

GameMetadata MyNewGame::getMetadata() const {
    GameMetadata metadata;
    metadata.gameId = "my-new-game";
    metadata.name = "My New Game";
    metadata.description = "A fantastic new game for Hive Platform";
    metadata.version = "1.0.0";
    metadata.author = "Your Name";
    metadata.memoryRequirement = sizeof(*this) + (50 * sizeof(Particle));
    return metadata;
}
```

#### Step 3: Register Game
```cpp
// In GameRegistry.cpp
void registerAllGames() {
    // Register existing games
    registerTicTacToeGame();
    registerSnakeGame();
    registerTetrisGame();
    registerTiltMazeGame();

    // Register new game
    gameManager->registerGameCreator("my-new-game", []() {
        return std::make_unique<MyNewGame>();
    });
}
```

### 7.3 Engine Component Usage

#### Particle System
```cpp
// Create particle effects
void createExplosion(int x, int y) {
    for (int i = 0; i < 20; i++) {
        Particle p;
        p.x = x;
        p.y = y;
        p.vx = random(-5, 5);
        p.vy = random(-5, 5);
        p.life = 1.0f;
        p.color = TFT_ORANGE;
        p.size = random(2, 6);

        particleSystem->addParticle(p);
    }
}

// Update particle system
particleSystem->update(deltaTime);

// Render particles
particleSystem->render();
```

#### Theme Manager
```cpp
// Apply theme to game
void applyTheme(const ThemePalette& theme) {
    themeManager->setTheme(theme);

    // Update UI colors
    setTitleColor(theme.primary);
    setBackgroundColor(theme.background);
    setTextColor(theme.text);

    // Update particle colors
    particleSystem->setDefaultColor(theme.particle);
}

// Create custom theme
ThemePalette myTheme = {
    .primary = TFT_BLUE,
    .secondary = TFT_CYAN,
    .accent = TFT_WHITE,
    .background = TFT_BLACK,
    .text = TFT_WHITE,
    .grid = TFT_DARKGREY,
    .particle = TFT_YELLOW,
    .glow = TFT_NAVY
};

themeManager->registerTheme("my-theme", myTheme);
```

#### Input Manager
```cpp
// Register input handlers
void setupInput() {
    inputManager->registerSwipeHandler([this](const SwipeEvent& event) {
        switch (event.direction) {
            case SwipeDirection::UP:
                handleSwipeUp();
                break;
            case SwipeDirection::DOWN:
                handleSwipeDown();
                break;
            case SwipeDirection::LEFT:
                handleSwipeLeft();
                break;
            case SwipeDirection::RIGHT:
                handleSwipeRight();
                break;
        }
    });

    inputManager->registerTapHandler([this](const TapEvent& event) {
        handleTap(event.x, event.y);
    });
}
```

#### Audio/Haptic System
```cpp
// Play sound effects
void playMoveSound() {
    audioHaptic->playSound(SoundType::MOVE);
    audioHaptic->triggerHaptic(HapticPattern::LIGHT);
}

void playWinSound() {
    audioHaptic->playSound(SoundType::WIN);
    audioHaptic->triggerHaptic(HapticPattern::CELEBRATION);
}
```

### 7.4 Testing Framework

#### Unit Tests
```cpp
// Test game initialization
TEST_CASE("Game initialization") {
    MyNewGame game;

    REQUIRE(game.initialize() == true);
    REQUIRE(game.getMemoryUsage() > 0);

    GameMetadata metadata = game.getMetadata();
    REQUIRE(strlen(metadata.gameId) > 0);
    REQUIRE(strlen(metadata.name) > 0);
}

// Test game mechanics
TEST_CASE("Game mechanics") {
    MyNewGame game;
    game.initialize();

    // Test initial state
    REQUIRE(game.getScore() == 0);
    REQUIRE(game.isGameOver() == false);

    // Test game logic
    game.processMove(0, 0);
    REQUIRE(game.getScore() > 0);
}
```

#### Integration Tests
```cpp
// Test game integration with engine
TEST_CASE("Engine integration") {
    auto game = std::make_unique<MyNewGame>();

    // Test initialization
    REQUIRE(game->initialize());

    // Test update loop
    for (int i = 0; i < 100; i++) {
        game->update(0.016f); // 60 FPS
    }

    // Test rendering
    game->render();

    // Test cleanup
    game->cleanup();
}
```

#### Performance Tests
```cpp
// Test performance benchmarks
TEST_CASE("Performance benchmarks") {
    MyNewGame game;
    game.initialize();

    auto startTime = millis();

    // Run 1000 frames
    for (int i = 0; i < 1000; i++) {
        game.update(0.016f);
        game.render();
    }

    auto endTime = millis();
    auto frameTime = (endTime - startTime) / 1000.0f;

    // Should maintain 60 FPS
    REQUIRE(frameTime < 16.67f);
}
```

### 7.5 Build System Integration

#### CMake Integration (Optional)
```cmake
# CMakeLists.txt for custom game
cmake_minimum_required(VERSION 3.16)
project(MyNewGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include engine headers
include_directories(../engine)
include_directories(../include)

# Add game source files
add_library(MyNewGame STATIC
    MyNewGame.cpp
    MyNewGame.h
)

# Link with engine components
target_link_libraries(MyNewGame
    GameEngine
    ParticleSystem
    ThemeManager
    InputManager
)
```

#### Make Integration
```makefile
# Makefile for game development
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
INCLUDES = -I../engine -I../include
SOURCES = MyNewGame.cpp ../engine/*.cpp
TARGET = mynewgame

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $(TARGET) $(SOURCES)

test: $(TARGET)
	./run_tests.sh

clean:
	rm -f $(TARGET)
```

### 7.6 Documentation Standards

#### Code Documentation
```cpp
/**
 * @brief Processes player move in the game
 *
 * This function validates and processes a player's move at the specified
 * coordinates. It updates the game state, checks for win conditions,
 * and triggers appropriate visual/audio feedback.
 *
 * @param x The x coordinate of the move (0-2)
 * @param y The y coordinate of the move (0-2)
 * @return true if the move was valid and processed, false otherwise
 *
 * @throws std::out_of_range if coordinates are outside valid range
 *
 * @see checkWinCondition()
 * @see playMoveSound()
 *
 * @since v2.0.0
 *
 * Example:
 * @code
 * if (game.processMove(1, 1)) {
 *     Serial.println("Move processed successfully");
 * }
 * @endcode
 */
bool processMove(int x, int y);
```

#### API Documentation
```yaml
# OpenAPI specification for game endpoints
openapi: 3.0.0
info:
  title: Hive Game Platform API
  version: 2.0.0
  description: RESTful API for game management

paths:
  /games:
    get:
      summary: List all available games
      responses:
        '200':
          description: List of games
          content:
            application/json:
              schema:
                type: array
                items:
                  $ref: '#/components/schemas/GameMetadata'
```

### 7.7 Release Process

#### Version Management
```bash
# Semantic versioning
git tag -a v2.1.0 -m "Release version 2.1.0"
git push origin v2.1.0

# Create release branch
git checkout -b release/v2.1.0
```

#### Automated Testing
```bash
# Continuous integration script
#!/bin/bash
set -e

echo "Building Hive Game Platform..."
pio run

echo "Running unit tests..."
pio test

echo "Running integration tests..."
./run_integration_tests.sh

echo "Performance benchmarks..."
./run_benchmarks.sh

echo "Static analysis..."
cppcheck --enable=all src/

echo "All tests passed! Ready for release."
```

---

## 8. Technical Specifications

### 8.1 Hardware Requirements

#### Minimum Requirements
- **Device**: M5Stack Core2
- **Processor**: ESP32-D0WDQ6 SoC (dual core, 240MHz)
- **Memory**: 16MB flash + 8MB PSRAM
- **Display**: 2.0" LCD (320x240, ILI9342C)
- **Touch**: Capacitive touch controller (FT6336U)
- **Audio**: Built-in speaker/amplifier (AW88298)
- **Power**: 390mAh LiPo battery
- **Connectivity**: USB-C, WiFi, Bluetooth

#### Recommended Requirements
- **Additional Storage**: 16GB+ SD card
- **Audio Enhancement**: M5Stack Speaker Module
- **Power**: Battery Base for extended playtime
- **Protection**: Protective case for durability

### 8.2 Software Requirements

#### Development Environment
- **IDE**: VS Code with PlatformIO extension
- **Compiler**: GCC 8.4.0+ (ESP32 toolchain)
- **Framework**: Arduino framework for ESP32
- **PlatformIO**: Version 6.0+
- **Python**: 3.7+ (for PlatformIO)

#### Runtime Requirements
- **Firmware**: ESP-IDF 4.4+
- **Bootloader**: Custom Hive bootloader
- **File System**: SPIFFS or LittleFS
- **Real-time OS**: FreeRTOS (built into ESP32)

### 8.3 Performance Specifications

#### Frame Rate Performance
```
Target FPS: 60 frames per second
Minimum Acceptable: 30 FPS
Frame Time: 16.67ms (target), 33.33ms (minimum)
Render Time: <10ms per frame
Update Time: <5ms per frame
```

#### Memory Usage
```
Total RAM: 520KB
Available for Games: 256KB
Engine Overhead: 100KB
System Reserved: 164KB

PSRAM: 8MB (optional)
Particle System: 1MB max
Asset Storage: 4MB max
Cache System: 2MB max
Free Memory: 1MB
```

#### Storage Requirements
```
Firmware Size: ~2MB
Game Data: ~1MB
Configuration: ~100KB
Logs: ~500KB
Free Space: ~12.4MB (on 16MB flash)

Optional SD Card Storage:
Game Assets: ~100MB
User Data: ~50MB
Backup Files: ~50MB
Available: ~3.8GB (on 4GB card)
```

### 8.4 Display Specifications

#### Screen Parameters
```
Resolution: 320x240 pixels
Pixel Density: ~200 PPI
Color Depth: 16-bit (65,536 colors)
Display Type: TFT LCD
Touch Type: Capacitive multi-touch
Viewing Angle: 160° (typical)
Brightness: 300 nits (typical)
```

#### Color Format
```
Color Space: RGB565
Bit Depth: 16 bits per pixel
Red Channel: 5 bits
Green Channel: 6 bits
Blue Channel: 5 bits
Color Gamut: ~65% sRGB
```

#### Touch Interface
```
Touch Points: Multi-touch (up to 5 points)
Touch Accuracy: ±1mm
Response Time: <10ms
Gestures Supported: Tap, swipe, pinch, rotate
Pressure Sensitivity: Not supported
```

### 8.5 Audio Specifications

#### Audio Output
```
Speaker: Built-in mono speaker
Audio Codec: AW88298
Sample Rate: 8kHz - 48kHz
Bit Depth: 16-bit
Power Output: 1.2W (max)
Frequency Response: 100Hz - 20kHz
```

#### Haptic Feedback
```
Motor: Linear resonant actuator
Frequency Range: 100Hz - 200Hz
Intensity Levels: 8 (0-7)
Response Time: <5ms
Power Consumption: 50mA (max)
```

### 8.6 Power Specifications

#### Battery Specifications
```
Battery Type: LiPo polymer
Capacity: 390mAh (3.7V)
Voltage Range: 3.0V - 4.2V
Charging Current: 500mA (max)
Charging Time: ~2 hours (full charge)
Battery Life: 3-8 hours (gaming)
```

#### Power Consumption
```
Idle Mode: 50mA
Menu Mode: 150mA
Gaming Mode: 300-500mA
Audio Playback: +50mA
Haptic Feedback: +50mA (peak)
Charging: 500mA
Sleep Mode: 5mA
Deep Sleep: 1mA
```

#### Power Management Features
```
Auto-Sleep: Configurable (1-60 minutes)
Low Power Mode: Reduces FPS to 30
Battery Monitoring: Real-time voltage/current
Charging Status: LED indication
Power Save Profiles: 3 preset modes
```

### 8.7 Connectivity Specifications

#### WiFi Interface
```
Standard: 802.11 b/g/n
Frequency: 2.4GHz
Data Rate: Up to 150Mbps
Security: WEP, WPA, WPA2
Range: ~50m (indoor)
Power Save: Supported
```

#### Bluetooth Interface
```
Version: Bluetooth 4.2 BR/EDR and BLE
Class: Class 2
Range: ~10m
Profiles: SPP, HID, GATT
Power Consumption: ~20mA
```

#### USB Interface
```
Connector: USB-C
Version: USB 2.0 High Speed
Speed: 480Mbps
Function: Programming + power
Power Input: 5V @ 500mA
OTG: Not supported
```

### 8.8 Environmental Specifications

#### Operating Conditions
```
Temperature: 0°C to 45°C (operating)
Storage: -20°C to 70°C (non-operating)
Humidity: 10% to 90% (non-condensing)
Altitude: Up to 2,000m
Shock Resistance: 1.22m drop test
Vibration Resistance: 10-2000Hz, 1.5mm amplitude
```

#### Regulatory Compliance
```
FCC: Part 15.247 (US)
CE: EN 300 328 (Europe)
IC: RSS-247 (Canada)
RoHS: Compliant
WEEE: Compliant
```

### 8.9 Software Specifications

#### System Architecture
```
Operating System: FreeRTOS
Kernel Version: FreeRTOS 10.4+
Memory Management: Heap + PSRAM
Task Scheduler: Preemptive priority-based
Max Tasks: 20 concurrent tasks
Task Stack: 4KB minimum per task
```

#### Graphics Pipeline
```
Graphics Library: TFT_eSPI
Rendering Pipeline: Double buffered
Sprite Engine: Hardware accelerated
Rotation Support: 0°, 90°, 180°, 270°
Font Support: Custom fonts + built-in
Image Formats: BMP, JPEG (limited)
```

#### Audio Pipeline
```
Audio Library: ESP8266Audio
Supported Formats: WAV, MP3 (limited)
Sample Rates: 8kHz, 16kHz, 22kHz, 44kHz
Channels: Mono (built-in), Stereo (external)
Effects: Volume, pan, basic DSP
Buffer Size: 2KB - 8KB
```

### 8.10 Development Specifications

#### Build System
```
Build Tool: PlatformIO
Compiler: xtensa-esp32-elf-gcc
Optimization: -O2 (release), -O0 (debug)
Linker: ESP32-specific linker script
Build Time: 2-5 minutes (full rebuild)
Incremental Build: 10-30 seconds
```

#### Debugging Features
```
Serial Debug: 115200 baud
GDB Support: Yes
SWD Debug: Limited
Core Dump: Available
Stack Trace: Limited
Memory Profiling: Basic
Performance Analysis: Basic
```

#### Testing Framework
```
Unit Testing: Unity framework
Integration Testing: Custom framework
Mock Hardware: Supported in test mode
Automated Testing: CI/CD pipeline supported
Coverage Analysis: Limited
Memory Testing: Valgrind (host simulation)
```

---

## 9. Troubleshooting FAQ

### 9.1 Installation & Setup Issues

#### Q: Device not recognized by computer
**A:**
- Check USB cable is data-capable (not charge-only)
- Try different USB port on computer
- Install CP210x drivers (Windows only)
- Test with another computer
- Check device is powered on (screen should light up)

#### Q: PlatformIO can't find M5Stack board
**A:**
```bash
# Update PlatformIO core
pio upgrade

# Install ESP32 platform
pio platform install espressif32

# Verify board is available
pio boards | grep m5stack
```

#### Q: Compilation errors with missing headers
**A:**
- Ensure all libraries are installed: `pio lib install`
- Check include paths in platformio.ini
- Verify file naming is case-sensitive
- Clear build cache: `pio run --target clean`

#### Q: Upload fails with "no device found"
**A:**
- Check USB connection
- Try different upload speed in platformio.ini
- Reset device before upload
- Verify correct port: `pio device list`
- Try pressing and holding Button C during upload

### 9.2 Runtime Issues

#### Q: Game crashes on startup
**A:**
- Check serial monitor for error messages
- Verify sufficient memory available
- Check for null pointer access
- Enable debug mode in platformio.ini:
```ini
build_flags = -DDEBUG_MODE=1 -DCORE_DEBUG_LEVEL=3
```

#### Q: Touch screen not responding
**A:**
- Clean screen surface
- Recalibrate touch in system settings
- Check touch controller initialization in code
- Test with simple touch sketch to verify hardware

#### Q: Audio not working
**A:**
- Check volume settings in system configuration
- Verify audio initialization in game code
- Test with basic tone generation:
```cpp
M5.Axp.SetSpkEnable(true);
M5.Spk.PlayMusic(1000, 200); // 1000Hz for 200ms
```

#### Q: Haptic feedback not working
**A:**
- Check haptic settings are enabled
- Verify motor initialization
- Test with basic vibration:
```cpp
M5.Axp.SetLDOEnable(3, true); // Enable LDO3 for haptic
delay(100);
M5.Axp.SetLDOEnable(3, false);
```

### 9.3 Performance Issues

#### Q: Low frame rate (<30 FPS)
**A:**
- Check performance monitor in system menu
- Reduce particle effects count
- Lower target FPS in configuration
- Optimize rendering code
- Check for memory leaks

#### Q: Game runs slowly over time
**A:**
- Monitor memory usage in system menu
- Check for memory leaks in game code
- Restart device periodically
- Clear cache regularly
- Update to latest firmware

#### Q: Battery drains quickly
**A:**
- Reduce screen brightness to 50-60%
- Disable haptic feedback if not needed
- Use power saving mode
- Close unused background processes
- Replace battery if old (>2 years)

### 9.4 Game-Specific Issues

#### Q: Tic-Tac-Toe AI too difficult
**A:**
- Change AI difficulty in game settings
- Reset to easier difficulty level
- Check game configuration:
```cpp
game->setDifficulty(TicTacToeGame::AI_EASY);
```

#### Q: Snake controls not responsive
**A:**
- Recalibrate accelerometer (if using tilt controls)
- Check gesture recognition settings
- Try different control scheme
- Check input manager initialization

#### Q: Tetris pieces move too fast
**A:**
- Lower game speed in settings
- Check level progression system
- Verify timing code:
```cpp
float dropSpeed = 1.0f + (level * 0.1f);
```

#### Q: Tilt Maze calibration issues
**A:**
- Place device on flat surface
- Hold Button A for 3 seconds to recalibrate
- Check accelerometer initialization
- Verify sensitivity settings

### 9.5 Memory & Storage Issues

#### Q: Out of memory errors
**A:**
- Check memory usage in system monitor
- Close other running games
- Restart device to clear memory
- Reduce particle limits
- Increase memory pool size in configuration

#### Q: Can't save game progress
**A:**
- Check file system is mounted
- Verify sufficient storage space
- Check write permissions
- Test file system with simple write:
```cpp
File file = SD.open("/test.txt", FILE_WRITE);
if (file) {
    file.println("test");
    file.close();
}
```

#### Q: Configuration resets on restart
**A:**
- Check preferences namespace
- Verify save operation completes
- Check for corruption in configuration file
- Reset to defaults and reconfigure

### 9.6 Network & Connectivity Issues

#### Q: WiFi connection fails
**A:**
- Check WiFi credentials
- Verify network availability
- Check WiFi initialization
- Test with simple WiFi sketch:
```cpp
WiFi.begin("SSID", "PASSWORD");
while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
}
```

#### Q: OTA updates not working
**A:**
- Check device is on same network
- Verify OTA configuration
- Check firewall settings
- Ensure sufficient free space for update

### 9.7 Development & Debugging Issues

#### Q: Can't debug device
**A:**
- Check GDB configuration in platformio.ini
- Verify debug probes are connected
- Use serial debugging instead
- Enable debug output in code

#### Q: Unit tests not running
**A:**
- Check test framework configuration
- Verify test environment setup
- Use correct build target: `pio test`
- Check test file naming conventions

#### Q: Performance profiling not working
**A:**
- Enable profiling flags in platformio.ini
- Check profiling library installation
- Verify profiler initialization
- Use performance monitor in system menu

### 9.8 Hardware Issues

#### Q: Screen flickering
**A:**
- Check display initialization
- Verify power supply stability
- Check for loose connections
- Try different brightness level

#### Q: Buttons not working
**A:**
- Check button initialization code
- Verify button hardware connections
- Test with simple button sketch
- Check for hardware damage

#### Q: Speaker not working
**A:**
- Check speaker enable pin
- Verify audio codec initialization
- Test with simple tone generation
- Check speaker hardware connection

### 9.9 Advanced Troubleshooting

#### System Diagnostics
```cpp
// Run comprehensive diagnostics
void runDiagnostics() {
    Serial.println("=== SYSTEM DIAGNOSTICS ===");

    // Memory
    Serial.printf("Free heap: %d bytes\n", ESP.getFreeHeap());
    Serial.printf("Free PSRAM: %d bytes\n", ESP.getFreePsram());

    // CPU
    Serial.printf("CPU frequency: %d MHz\n", ESP.getCpuFreqMHz());

    // Flash
    Serial.printf("Flash size: %d bytes\n", ESP.getFlashChipSize());

    // WiFi
    Serial.printf("WiFi status: %d\n", WiFi.status());

    // Battery
    float voltage = M5.Axp.GetBatVoltage();
    Serial.printf("Battery voltage: %.2fV\n", voltage);
}
```

#### Factory Reset
```bash
# Complete factory reset
1. Hold Button A + C while powering on
2. Keep buttons held for 5 seconds
3. Release buttons when factory reset menu appears
4. Select "Reset to Factory Defaults"
5. Confirm reset
```

#### Recovery Mode
```bash
# Enter recovery mode
1. Power off device
2. Hold Button B
3. Connect USB cable while holding B
4. Device enters bootloader mode
5. Flash firmware using esptool
```

### 9.10 Contact Support

#### Information to Provide
- Device model and firmware version
- Detailed description of issue
- Steps to reproduce the problem
- Error messages from serial monitor
- System diagnostic output

#### Support Channels
- **GitHub Issues**: https://github.com/your-org/hive-platform/issues
- **Documentation**: https://docs.hive-platform.com
- **Community Forum**: https://community.hive-platform.com
- **Email Support**: support@hive-platform.com

#### Bug Report Template
```
**Device**: M5Stack Core2
**Firmware**: v2.0.0
**Issue**: Brief description
**Steps to Reproduce**:
1. Step 1
2. Step 2
3. Step 3
**Expected**: What should happen
**Actual**: What actually happened
**Additional Notes**: Any other relevant information
```

---

## 10. Release Notes

### Version 2.0.0 - Current Release

#### Release Date: December 20, 2024

#### Major Features
- **Hive Multi-Game Platform**: Unified gaming system with 4 built-in games
- **Advanced Game Engine**: Particle effects, themes, animations, haptic feedback
- **Auto-Discovery Game Registry**: Easy game addition and management
- **Multiple Control Schemes**: Touch, buttons, gestures, accelerometer support
- **Performance Monitoring**: Real-time FPS tracking and memory management
- **Persistent Configuration**: Save game progress and settings across sessions

#### New Games
- **Tic-Tac-Toe**: Classic game with AI opponent (4 difficulty levels)
- **Snake**: Modern implementation with gesture controls and themes
- **Tetris**: Complete implementation with scoring and levels
- **Tilt Maze**: Physics-based maze game using accelerometer

#### Technical Improvements
- **Memory Management**: Optimized 512KB memory pool with dynamic allocation
- **Rendering Pipeline**: Double-buffered rendering at 60 FPS
- **Audio System**: Integrated sound effects and haptic feedback
- **Touch Interface**: Multi-touch support with gesture recognition
- **Power Management**: Advanced battery monitoring and power saving modes

#### System Features
- **Menu System**: Unified game selection and settings management
- **Performance Monitor**: Real-time system statistics and optimization
- **Error Handling**: Comprehensive error recovery and logging system
- **Configuration Management**: Persistent settings with backup/restore
- **OTA Updates**: Over-the-air firmware updates (WiFi enabled)

#### Development Tools
- **Build System**: PlatformIO with multiple build environments
- **Testing Framework**: Unit tests and integration tests
- **Debug Support**: Serial debugging and performance profiling
- **Documentation**: Complete API documentation and user guides

#### Known Issues
- WiFi features require manual network configuration
- Some gesture combinations may conflict
- Battery life varies significantly with usage patterns
- Large game assets may cause memory pressure

#### Compatibility
- **Hardware**: M5Stack Core2 only
- **Firmware**: Requires ESP-IDF 4.4+
- **Development**: PlatformIO 6.0+ with VS Code recommended

---

### Version 1.2.1 - Maintenance Release

#### Release Date: November 15, 2024

#### Bug Fixes
- Fixed touch screen calibration issue on some devices
- Resolved memory leak in particle system
- Fixed game state corruption during rapid menu navigation
- Addressed audio popping noise on certain actions

#### Performance Improvements
- Optimized rendering pipeline for better frame consistency
- Reduced memory fragmentation in long-running sessions
- Improved gesture recognition accuracy
- Enhanced battery life in power save mode

#### Minor Features
- Added battery percentage indicator
- Improved error messages for better debugging
- Added game statistics tracking
- Enhanced theme management system

---

### Version 1.2.0 - Feature Enhancement

#### Release Date: October 28, 2024

#### New Features
- **Gesture Controls**: Added swipe gesture recognition
- **Theme System**: Multiple color themes with smooth transitions
- **Particle Effects**: Visual feedback system with customizable particles
- **Haptic Feedback**: Enhanced tactile feedback system
- **Performance Monitor**: Real-time FPS and memory tracking

#### Game Enhancements
- **Tic-Tac-Toe**: Added AI difficulty levels and scoring
- **Snake**: Implemented smooth movement and food particles
- **Tetris**: Added ghost piece and next piece preview
- **Tilt Maze**: Improved physics and calibration system

#### System Improvements
- **Memory Management**: Optimized memory allocation and garbage collection
- **Audio Engine**: Improved sound quality and reduced latency
- **Menu System**: Enhanced navigation and visual design
- **Configuration**: Added persistent settings management

---

### Version 1.1.0 - UI Enhancement

#### Release Date: September 12, 2024

#### New Features
- **Improved Menu System**: Better navigation and visual design
- **Game Selection**: Enhanced game browsing and information display
- **Settings Menu**: System configuration and customization options
- **Save System**: Game progress saving and loading
- **High Scores**: Persistent high score tracking

#### UI Improvements
- **Touch Interface**: Improved touch responsiveness and accuracy
- **Visual Effects**: Added smooth transitions and animations
- **Color Themes**: Multiple color schemes for accessibility
- **Font System**: Improved text rendering with custom fonts

#### Game Updates
- **Tic-Tac-Toe**: Enhanced AI and scoring system
- **Snake**: Better collision detection and visual feedback
- **Tetris**: Improved piece rotation and hold functionality
- **Tilt Maze**: Better calibration and sensitivity controls

---

### Version 1.0.0 - Initial Release

#### Release Date: August 1, 2024

#### Initial Features
- **Basic Game Framework**: Core game engine and management system
- **Four Games**: Tic-Tac-Toe, Snake, Tetris, Tilt Maze basic implementations
- **Touch Controls**: Basic touch screen interaction
- **Button Controls**: Physical button navigation
- **Simple Menu**: Basic game selection interface

#### Technical Foundation
- **M5Stack Integration**: Basic hardware support and initialization
- **Rendering System**: Simple 2D graphics rendering
- **Input Handling**: Touch and button input processing
- **Game Loop**: Basic game update and render cycle
- **Memory Management**: Basic memory allocation and cleanup

#### Known Limitations
- No particle effects or advanced visual effects
- Limited customization options
- Basic audio support only
- No gesture recognition
- Simple menu system
- No persistent settings

---

### Future Roadmap

#### Version 2.1.0 (Planned Q1 2025)
- **Additional Games**: Chess, Checkers, Puzzle games
- **Multiplayer Support**: Local multiplayer via Bluetooth
- **Online Features**: Leaderboards and achievement system
- **Advanced Physics**: More realistic physics simulation
- **Asset Store**: Downloadable game content and themes

#### Version 2.2.0 (Planned Q2 2025)
- **Cloud Integration**: Cloud save synchronization
- **Social Features**: Friend system and sharing
- **Advanced AI**: Machine learning-based game AI
- **Voice Control**: Voice commands and feedback
- **Accessibility**: Enhanced accessibility features

#### Version 3.0.0 (Planned Q3 2025)
- **3D Graphics**: Basic 3D rendering support
- **VR Support**: Virtual reality game modes
- **Advanced Networking**: Real-time multiplayer
- **Machine Learning**: On-device AI training
- **Cross-Platform**: Support for additional M5Stack models

---

## Support & Community

### Getting Help
- **Documentation**: https://docs.hive-platform.com
- **GitHub Issues**: https://github.com/your-org/hive-platform/issues
- **Community Forum**: https://community.hive-platform.com
- **Discord Server**: https://discord.gg/hive-platform
- **Email Support**: support@hive-platform.com

### Contributing
- **Source Code**: https://github.com/your-org/hive-platform
- **Development Guide**: See Section 7 of this guide
- **Contributing Guidelines**: CONTRIBUTING.md in repository
- **Code of Conduct**: CODE_OF_CONDUCT.md in repository

### Licensing
- **Platform License**: MIT License
- **Game Licenses**: Individual game licenses apply
- **Third-party Libraries**: Various open source licenses
- **Documentation**: Creative Commons Attribution 4.0

### Acknowledgments
- **M5Stack Team**: Hardware platform and libraries
- **ESP32 Community**: Firmware development support
- **PlatformIO Team**: Build system and tools
- **Contributors**: All open source contributors
- **Beta Testers**: Community feedback and testing

---

*This documentation is maintained by the Hive Platform development team. For the most up-to-date information, please visit our official website or GitHub repository.*