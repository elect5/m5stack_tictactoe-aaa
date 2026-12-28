# Hive Engine - Game Manager Usage Guide

## Overview

The Game Manager is the central coordination system for the Hive Engine, providing a unified interface for managing multiple games, menu navigation, and inter-game communication. It's designed specifically for the M5Stack platform with a focus on efficiency and clean architecture.

## Quick Start

### Basic Initialization

```cpp
#include "engine/GameManager.h"

void setup() {
    // Initialize Game Manager
    auto& gameManager = HiveEngine::GameManager::getInstance();

    if (!gameManager.initialize("/config/games.json")) {
        // Handle initialization error
        Serial.println("Failed to initialize Game Manager");
        return;
    }

    // Register your games
    registerGames();

    Serial.println("Game Manager initialized successfully");
}

void loop() {
    auto& gameManager = HiveEngine::GameManager::getInstance();

    // Update and render loop
    gameManager.update();
    gameManager.render();

    delay(16); // ~60 FPS
}

void registerGames() {
    auto& gameManager = HiveEngine::GameManager::getInstance();

    // Register Tic-Tac-Toe game
    HiveEngine::GameMetadata tictactoeMeta;
    tictactoeMeta.id = "tictactoe";
    tictactoeMeta.name = "Tic-Tac-Toe";
    tictactoeMeta.description = "Classic two-player game";
    tictactoeMeta.version = "1.0.0";
    tictactoeMeta.author = "Hive Studio";
    tictactoeMeta.memoryRequirement = 1024; // bytes

    gameManager.registerGame(tictactoeMeta, []() {
        return std::make_unique<TicTacToeGame>();
    });
}
```

## Core Concepts

### 1. Game Registration

Games are registered with metadata and a factory function:

```cpp
// Create game metadata
HiveEngine::GameMetadata meta;
meta.id = "mygame";
meta.name = "My Game";
meta.description = "A fun game";
meta.version = "1.0.0";
meta.author = "Developer";
meta.memoryRequirement = 2048;
meta.requiresNetwork = false;
meta.dependencies = {"base-game"}; // Optional dependencies

// Register with factory function
gameManager.registerGame(meta, []() {
    return std::make_unique<MyGame>();
});
```

### 2. Game Interface

All games must implement the `IGame` interface:

```cpp
class MyGame : public HiveEngine::IGame {
public:
    bool initialize() override {
        // Initialize game resources
        return true;
    }

    void update(float deltaTime) override {
        // Update game logic
    }

    void render() override {
        // Render game graphics
        gameManager.drawText(10, 10, "My Game", TFT_WHITE);
    }

    void handleInput() override {
        // Handle M5Stack button inputs
        if (M5.BtnA.wasPressed()) {
            // Handle button A press
        }
    }

    void pause() override {
        // Game paused - save state if needed
    }

    void resume() override {
        // Game resumed - restore state if needed
    }

    void cleanup() override {
        // Clean up resources
    }

    HiveEngine::GameMetadata getMetadata() const override {
        return metadata;
    }

    uint32_t getMemoryUsage() const override {
        return 1024; // Return actual memory usage
    }

    void applyConfig(const HiveEngine::GameConfig& config) override {
        // Apply configuration settings
        soundEnabled = config.soundEnabled;
    }

    HiveEngine::GameConfig getConfig() const override {
        HiveEngine::GameConfig config;
        config.soundEnabled = soundEnabled;
        return config;
    }
};
```

### 3. Game Lifecycle

```cpp
// Launch a game
if (gameManager.launchGame("tictactoe")) {
    Serial.println("Game launched successfully");
}

// Pause current game
gameManager.pauseGame();

// Resume game
gameManager.resumeGame();

// Return to menu
gameManager.returnToMenu();

// Quit current game
gameManager.quitCurrentGame();
```

### 4. Menu Management

```cpp
// Get current menu state
HiveEngine::MenuState currentState = gameManager.getMenuState();

// Set menu state
gameManager.setMenuState(HiveEngine::MenuState::GAME_SELECT);

// Push state onto stack (for nested menus)
gameManager.pushMenuState(HiveEngine::MenuState::SETTINGS);

// Pop state from stack
gameManager.popMenuState();

// Clear entire stack
gameManager.clearMenuStack();
```

### 5. Screen Transitions

```cpp
// Start a transition effect
gameManager.startTransition(HiveEngine::TransitionType::FADE, []() {
    Serial.println("Transition complete");
});

// Set transition speed
gameManager.setTransitionSpeed(300); // milliseconds

// Check if transitioning
if (gameManager.isTransitioning()) {
    Serial.println("Transition in progress");
}
```

### 6. Configuration Management

```cpp
// Save game configuration
HiveEngine::GameConfig config;
config.soundEnabled = true;
config.brightness = 200;
config.settings["difficulty"] = "hard";
gameManager.saveGameConfig("tictactoe", config);

// Load game configuration
HiveEngine::GameConfig loadedConfig = gameManager.loadGameConfig("tictactoe");

// Check if configuration exists
if (gameManager.hasGameConfig("tictactoe")) {
    // Configuration exists
}

// Global configuration
gameManager.applyGlobalConfig(globalConfig);
```

### 7. Memory Coordination

```cpp
// Set shared memory value
gameManager.setSharedMemory("highscore", "100", "tictactoe");

// Get shared memory value
std::string highscore = gameManager.getSharedMemory("highscore");

// Check if key exists
if (gameManager.hasSharedMemory("highscore")) {
    // Key exists
}

// Clear memory for specific game
gameManager.clearSharedMemoryForGame("tictactoe");

// Get all memory for a game
auto memoryItems = gameManager.getSharedMemoryByGame("tictactoe");
```

### 8. Performance Monitoring

```cpp
// Get current FPS
uint32_t fps = gameManager.getCurrentFPS();

// Get memory usage
uint32_t memoryUsage = gameManager.getMemoryUsage();

// Get comprehensive performance info
std::string perfInfo = gameManager.getPerformanceInfo();

// Get frame count
uint32_t frameCount = gameManager.getFrameCount();

// Get delta time
float deltaTime = gameManager.getDeltaTime();
```

## Advanced Usage

### Custom Screen Rendering

```cpp
// Direct screen manipulation
gameManager.clearScreen(TFT_BLACK);
gameManager.drawRect(10, 10, 100, 50, TFT_WHITE);
gameManager.fillRect(15, 15, 90, 40, TFT_BLUE);
gameManager.drawText(20, 30, "Custom UI", TFT_WHITE, 2);
gameManager.drawLine(0, 0, 320, 240, TFT_RED);
```

### Dependency Management

```cpp
// Check game dependencies
if (gameManager.validateGameDependencies("mygame")) {
    // All dependencies satisfied
}

// Get missing dependencies
auto missing = gameManager.getMissingDependencies("mygame");
for (const auto& dep : missing) {
    Serial.printf("Missing dependency: %s\n", dep.c_str());
}
```

### Error Handling

```cpp
// Check for errors
if (gameManager.hasError()) {
    std::string error = gameManager.getLastError();
    Serial.printf("Error: %s\n", error.c_str());
    gameManager.clearError();
}
```

## Best Practices

### 1. Memory Management
- Keep memory usage under the M5Stack's available RAM (typically 520KB for ESP32)
- Use `getMemoryUsage()` to monitor your game's memory footprint
- Clean up resources in the `cleanup()` method

### 2. Performance Optimization
- Aim for 60 FPS (16ms frame time)
- Use `getDeltaTime()` for frame-rate independent updates
- Monitor performance with `getPerformanceInfo()`

### 3. Game Registration
- Register games during setup, not during runtime
- Use meaningful IDs and descriptions
- Specify accurate memory requirements

### 4. Configuration
- Save game state when paused
- Load configuration during initialization
- Use shared memory for cross-game data

### 5. Error Handling
- Always check return values from Game Manager methods
- Implement graceful degradation for missing dependencies
- Log errors for debugging

## Integration with Existing Games

To integrate existing games with the Game Manager:

1. **Create a wrapper class** that implements `IGame`
2. **Wrap existing game logic** in the wrapper methods
3. **Register the wrapper** with the Game Manager
4. **Handle configuration** through the Game Manager system

Example wrapper:

```cpp
class ExistingGameWrapper : public HiveEngine::IGame {
private:
    ExistingGame* game;

public:
    ExistingGameWrapper() : game(new ExistingGame()) {}

    bool initialize() override {
        return game->init();
    }

    void update(float deltaTime) override {
        game->update();
    }

    void render() override {
        game->draw();
    }

    // ... implement other interface methods

private:
    ~ExistingGameWrapper() {
        delete game;
    }
};
```

## Troubleshooting

### Common Issues

1. **Game fails to launch**
   - Check if game is properly registered
   - Verify dependencies are satisfied
   - Ensure sufficient memory is available

2. **Performance issues**
   - Monitor FPS and memory usage
   - Optimize render loops
   - Reduce unnecessary allocations

3. **Configuration not saving**
   - Check file system permissions
   - Verify SD card is present and writable
   - Ensure configuration path is correct

### Debug Information

```cpp
// Print debug information
void printDebugInfo() {
    auto& gameManager = HiveEngine::GameManager::getInstance();

    Serial.println("=== Game Manager Debug Info ===");
    Serial.printf("State: %d\n", static_cast<int>(gameManager.getGameState()));
    Serial.printf("FPS: %lu\n", gameManager.getCurrentFPS());
    Serial.printf("Memory: %lu bytes\n", gameManager.getMemoryUsage());
    Serial.printf("Frame: %lu\n", gameManager.getFrameCount());
    Serial.printf("Performance: %s\n", gameManager.getPerformanceInfo().c_str());

    // List registered games
    auto games = gameManager.getAvailableGames();
    Serial.printf("Registered games: %d\n", games.size());
    for (const auto& game : games) {
        Serial.printf("- %s (%s)\n", game.name.c_str(), game.id.c_str());
    }

    Serial.println("===============================");
}
```

## Complete Example

See the included `examples/` directory for complete working examples of:

- Basic game registration and management
- Custom game implementation
- Advanced configuration management
- Inter-game communication through shared memory

## API Reference

For complete API documentation, see the inline documentation in `GameManager.h`.