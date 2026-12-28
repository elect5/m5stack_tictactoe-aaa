# Enhanced Audio/Haptic Integration Guide

## Overview

The Enhanced Audio/Haptic System provides a sophisticated sensory experience engine that adapts to gameplay intensity, supports accessibility features, and optimizes for battery efficiency. This guide shows how to integrate it into your games.

## Key Features

### 🎵 Advanced Audio System
- **Procedural Audio Generation**: Dynamic sound creation based on game state
- **ADSR Envelopes**: Professional audio shaping with attack, decay, sustain, release
- **Audio Filters**: Low-pass, high-pass, band-pass, and resonance filters
- **Spatial Audio**: 3D positioning with distance and direction simulation
- **Dynamic Intensity**: Audio adapts to gameplay intensity in real-time
- **Audio Themes**: Cross-game consistency with theme-based modifications

### 🔊 Sophisticated Haptic Feedback
- **Physiological Patterns**: Heartbeat, breathing, and other natural patterns
- **Directional Haptics**: Feedback that indicates direction and movement
- **Complex Celebrations**: Multi-stage celebration patterns for achievements
- **Adaptive Patterns**: Haptics that respond to game intensity and context
- **Accessibility Modes**: Haptic-only feedback for hearing-impaired users

### ⚡ Performance & Battery Optimization
- **Power-Saving Mode**: Automatic adaptation based on battery level
- **Resource Management**: Intelligent concurrent sound/haptic limiting
- **Performance Metrics**: Real-time monitoring of CPU and memory usage
- **Battery Awareness**: System adjusts behavior based on battery status

## Quick Start

### 1. Initialization

```cpp
#include "engine/EnhancedAudioHapticSystem.h"

// Global instance
EnhancedAudioHapticSystem* audioHapticSystem = nullptr;

void setup() {
    // Create enhanced audio/haptic system
    audioHapticSystem = new EnhancedAudioHapticSystem();

    // Get default configurations
    auto audioConfig = EnhancedAudioHapticSystem::getDefaultEnhancedAudioConfig();
    auto hapticConfig = EnhancedAudioHapticSystem::getDefaultEnhancedHapticConfig();

    // Customize configurations
    audioConfig.masterVolume = 0.8f;
    audioConfig.proceduralEnabled = true;
    audioConfig.spatialAudioEnabled = true;

    hapticConfig.intensity = 0.9f;
    hapticConfig.physiologicalPatternsEnabled = true;
    hapticConfig.directionalPatternsEnabled = true;

    // Initialize system
    audioHapticSystem->begin(audioConfig, hapticConfig);
}

void loop() {
    // Update system
    audioHapticSystem->update(millis());
}
```

### 2. Game State Integration

```cpp
void updateGame() {
    // Update game state for dynamic audio/haptic adaptation
    GameState state;
    state.score = currentScore;
    state.level = currentLevel;
    state.timeRemaining = timeLeft;
    state.intensity = calculateGameIntensity();
    state.dangerMode = (timeLeft < 10.0f);
    state.celebrationMode = justWon;
    state.comboCount = currentCombo;
    state.playerHealth = playerHealth;

    // Send to audio/haptic system
    audioHapticSystem->updateGameState(state);
}
```

### 3. Basic Audio/Haptic Playback

```cpp
// Play enhanced sound with automatic haptic
audioHapticSystem->playEnhancedSound(SOUND_CLICK);

// Play with custom volume and intensity
audioHapticSystem->playEnhancedSound(SOUND_PLACE, 0.8f, INTENSITY_HIGH);

// Play spatial sound (for directional feedback)
audioHapticSystem->playSpatialSound(SOUND_MOVE_START, 0.5f, 0.0f, 0.2f); // Right, center, close

// Play procedural sound (dynamic generation)
ProceduralAudioParams params;
params.baseFrequency = 440.0f;
params.modulationDepth = 0.2f;
params.harmonics = 3;
audioHapticSystem->playProceduralSound(params, 200, 0.7f, true);
```

### 4. Advanced Haptic Patterns

```cpp
// Trigger advanced haptic patterns
audioHapticSystem->triggerAdvancedHaptic(HAPTIC_IMPACT_HARD);
audioHapticSystem->triggerAdvancedHaptic(HAPTIC_CELEBRATION_FIREWORKS);

// Play physiological patterns
audioHapticSystem->playPhysiologicalHaptic(HAPTIC_HEARTBEAT_FAST, 2.0f, 0.8f, -1);

// Directional haptic feedback
audioHapticSystem->playDirectionalHaptic(HAPTIC_SWIPE_RIGHT, 1.0f, 0.0f, 0.9f);

// Dynamic pattern creation
std::vector<int> customPattern = audioHapticSystem->createDynamicPattern(HAPTIC_PULSE, 0.8f);
```

## Game-Specific Integration Examples

### Tic-Tac-Toe Integration

```cpp
class TicTacToeAudioHaptic {
private:
    EnhancedAudioHapticSystem* audioHaptic;

public:
    TicTacToeAudioHaptic(EnhancedAudioHapticSystem* system) : audioHaptic(system) {}

    void onMoveStart() {
        // Spatial audio indicates move intention
        audioHaptic->playSpatialSound(SOUND_MOVE_START, 0.0f, 0.0f, 0.0f);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_TAP, 0.5f);
    }

    void onMoveConfirm(int row, int col) {
        // Calculate position for spatial audio
        float x = (col - 1.0f) / 1.0f;  // -1, 0, 1
        float y = (row - 1.0f) / 1.0f;  // -1, 0, 1

        audioHaptic->playSpatialSound(SOUND_PLACE, x, y, 0.0f);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_BUMP, 0.7f);
    }

    void onWin() {
        // Celebration sequence
        audioHaptic->playEnhancedSound(SOUND_WIN);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_CELEBRATION_FIREWORKS);

        // Follow-up celebration
        delay(200);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_CELEBRATION_CASCADE);
    }

    void onDraw() {
        // Draw indication
        audioHaptic->playEnhancedSound(SOUND_LOSE, 0.6f);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_PULSE, 0.8f);
    }

    void onInvalidMove() {
        // Error feedback
        audioHaptic->playEnhancedSound(SOUND_ERROR);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_IMPACT_MEDIUM, 1.0f);
    }

    void updateGameIntensity(int moves, bool nearWin) {
        // Update intensity based on game progress
        GameState state;
        state.intensity = nearWin ? 0.8f : (moves / 9.0f) * 0.5f;
        audioHaptic->updateGameState(state);
    }
};
```

### Tetris Integration

```cpp
class TetrisAudioHaptic {
private:
    EnhancedAudioHapticSystem* audioHaptic;
    int comboCount = 0;

public:
    TetrisAudioHaptic(EnhancedAudioHapticSystem* system) : audioHaptic(system) {}

    void onPieceMove() {
        audioHaptic->playEnhancedSound(SOUND_MOVE_START, 0.4f);
    }

    void onPieceRotate() {
        audioHaptic->playEnhancedSound(SOUND_ROTATE, 0.5f);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_TAP, 0.6f);
    }

    void onPieceLand() {
        // Intensity based on drop height
        float intensity = std::min(1.0f, dropHeight / 10.0f);
        audioHaptic->playEnhancedSound(SOUND_LAND, 0.3f + intensity * 0.4f,
                                     (GameIntensity)(INTENSITY_LOW + intensity * INTENSITY_HIGH));
        audioHaptic->triggerAdvancedHaptic(HAPTIC_IMPACT_SOFT + intensity * 2, 0.5f + intensity * 0.5f);
    }

    void onLineClear(int lines) {
        comboCount++;

        // Different feedback for different line clears
        switch (lines) {
            case 1:
                audioHaptic->playEnhancedSound(SOUND_LINE_CLEAR, 0.6f);
                audioHaptic->triggerAdvancedHaptic(HAPTIC_PULSE, 0.7f);
                break;
            case 2:
                audioHaptic->playEnhancedSound(SOUND_LINE_CLEAR, 0.7f, INTENSITY_MEDIUM);
                audioHaptic->triggerAdvancedHaptic(HAPTIC_BUZZ, 0.8f);
                break;
            case 3:
                audioHaptic->playEnhancedSound(SOUND_LINE_CLEAR, 0.8f, INTENSITY_HIGH);
                audioHaptic->triggerAdvancedHaptic(HAPTIC_RUMBLE, 0.9f);
                break;
            case 4: // Tetris!
                audioHaptic->playEnhancedSound(SOUND_EXPLOSION, 1.0f, INTENSITY_MAXIMUM);
                audioHaptic->triggerAdvancedHaptic(HAPTIC_CELEBRATION_LONG, 1.0f);
                break;
        }

        // Combo celebration
        if (comboCount > 1) {
            delay(100);
            audioHaptic->triggerAdvancedHaptic(HAPTIC_CELEBRATION_SHORT,
                                              0.5f + comboCount * 0.1f);
        }
    }

    void onDangerZone() {
        // Stack getting high - danger warning
        audioHaptic->playEnhancedSound(SOUND_DANGER_WARNING, 0.8f);
        audioHaptic->playPhysiologicalHaptic(HAPTIC_HEARTBEAT_FAST, 1.5f, 0.7f, -1);
    }

    void onGameOver() {
        comboCount = 0;
        audioHaptic->playEnhancedSound(SOUND_LOSE, 0.9f);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_IMPACT_HARD, 1.0f);

        // Stop physiological patterns
        audioHaptic->stopAllHaptic();
    }

    void onLevelUp() {
        audioHaptic->playEnhancedSound(SOUND_LEVEL_UP, 0.8f, INTENSITY_HIGH);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_CELEBRATION_MEDIUM, 0.9f);
    }

    void updateGameState(int level, int lines, int timeLeft, int stackHeight) {
        GameState state;
        state.score = lines * 100;
        state.level = level;
        state.timeRemaining = timeLeft;
        state.comboCount = comboCount;
        state.dangerMode = (stackHeight > 15);
        state.intensity = std::min(1.0f, (level / 15.0f) + (stackHeight / 20.0f));

        audioHaptic->updateGameState(state);
    }
};
```

### Snake Game Integration

```cpp
class SnakeAudioHaptic {
private:
    EnhancedAudioHapticSystem* audioHaptic;
    float lastFoodX = 0.0f;
    float lastFoodY = 0.0f;

public:
    SnakeAudioHaptic(EnhancedAudioHapticSystem* system) : audioHaptic(system) {}

    void onMove() {
        // Subtle movement feedback
        audioHaptic->playEnhancedSound(SOUND_MOVE_CONTINUE, 0.2f);
    }

    void onFoodEaten(int foodX, int foodY, int boardWidth, int boardHeight) {
        // Calculate spatial position
        float x = (foodX - boardWidth/2.0f) / (boardWidth/2.0f);
        float y = (foodY - boardHeight/2.0f) / (boardHeight/2.0f);

        // Spatial audio indicates food position
        audioHaptic->playSpatialSound(SOUND_POWER_UP, x, y, 0.0f, 0.7f);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_PULSE, 0.6f);

        lastFoodX = x;
        lastFoodY = y;
    }

    void onFoodProximity(int distance) {
        // Haptic proximity indicator (closer = faster pulse)
        if (distance < 5) {
            float rate = 0.5f + (5 - distance) * 0.5f; // 0.5Hz to 3Hz
            float intensity = 0.3f + (5 - distance) * 0.14f; // 0.3 to 1.0
            audioHaptic->playPhysiologicalHaptic(HAPTIC_HEARTBEAT_NORMAL, rate, intensity, 200);
        }
    }

    void onCollision() {
        audioHaptic->playEnhancedSound(SOUND_ERROR, 0.9f);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_IMPACT_HARD, 1.0f);
    }

    void onDirectionChange(Direction newDirection) {
        // Directional haptic indicates turn direction
        switch (newDirection) {
            case Direction::UP:
                audioHaptic->playDirectionalHaptic(HAPTIC_SWIPE_UP, 0.0f, -1.0f, 0.7f);
                break;
            case Direction::DOWN:
                audioHaptic->playDirectionalHaptic(HAPTIC_SWIPE_DOWN, 0.0f, 1.0f, 0.7f);
                break;
            case Direction::LEFT:
                audioHaptic->playDirectionalHaptic(HAPTIC_SWIPE_LEFT, -1.0f, 0.0f, 0.7f);
                break;
            case Direction::RIGHT:
                audioHaptic->playDirectionalHaptic(HAPTIC_SWIPE_RIGHT, 1.0f, 0.0f, 0.7f);
                break;
        }
    }

    void onSpeedIncrease() {
        audioHaptic->playEnhancedSound(SOUND_LEVEL_UP, 0.6f, INTENSITY_MEDIUM);
        audioHaptic->triggerAdvancedHaptic(HAPTIC_RUMBLE, 0.8f);
    }

    void updateGameState(int snakeLength, int score, float speed, int timeLeft) {
        GameState state;
        state.score = score;
        state.level = snakeLength / 5; // Level every 5 segments
        state.timeRemaining = timeLeft;
        state.intensity = std::min(1.0f, speed / 5.0f); // Normalize speed to intensity
        state.dangerMode = (timeLeft < 10.0f);

        // Add custom data for proximity
        state.customData["food_distance"] = getDistanceToFood();

        audioHaptic->updateGameState(state);
    }
};
```

## Accessibility Features

### Haptic-Only Mode

```cpp
void enableAccessibilityMode() {
    // Configure for hearing-impaired users
    audioHapticSystem->configureAccessibility(
        true,   // hapticOnlyMode
        true,   // enhancedSpatialAudio
        false   // visualIndicators (if available)
    );

    // Use accessibility effects for all game events
    audioHapticSystem->playAccessibilityEffect(0, 0.8f, true); // Warning
    audioHapticSystem->playAccessibilityEffect(1, 0.9f, true); // Success
    audioHapticSystem->playAccessibilityEffect(2, 1.0f, true); // Error
    audioHapticSystem->playAccessibilityEffect(3, 0.7f, true); // Direction
    audioHapticSystem->playAccessibilityEffect(4, 0.6f, true); // Proximity
}
```

### Visual Indicators

```cpp
void setupVisualIndicators() {
    audioHapticSystem->configureAccessibility(
        false,  // hapticOnlyMode
        true,   // enhancedSpatialAudio
        true    // visualIndicators
    );

    // Visual indicators would be handled by your game's rendering system
    // when audio/haptic events occur
}
```

## Performance Optimization

### Battery Management

```cpp
void optimizeForBattery(float batteryLevel) {
    if (batteryLevel < 0.2f) {
        // Critical battery - enable aggressive power saving
        audioHapticSystem->setPowerSavingMode(true, batteryLevel);

        // Reduce intensity and disable non-essential features
        auto audioConfig = audioHapticSystem->getDefaultEnhancedAudioConfig();
        audioConfig.masterVolume = 0.5f;
        audioConfig.proceduralEnabled = false;
        audioConfig.spatialAudioEnabled = false;
        audioConfig.maxConcurrentSounds = 2;

        auto hapticConfig = audioHapticSystem->getDefaultEnhancedHapticConfig();
        hapticConfig.intensity = 0.6f;
        hapticConfig.physiologicalPatternsEnabled = false;
        hapticConfig.maxConcurrentPatterns = 1;
    } else if (batteryLevel < 0.4f) {
        // Low battery - moderate power saving
        audioHapticSystem->setPowerSavingMode(true, batteryLevel);
    } else {
        // Normal operation
        audioHapticSystem->setPowerSavingMode(false);
    }
}
```

### Performance Monitoring

```cpp
void monitorPerformance() {
    auto metrics = audioHapticSystem->getPerformanceMetrics();

    float audioCPU = metrics["audio_cpu_usage"];
    float hapticCPU = metrics["haptic_cpu_usage"];
    float memoryUsage = metrics["memory_usage"];
    float batteryDrain = metrics["battery_drain"];

    // Adjust based on performance
    if (audioCPU > 0.8f) {
        // Reduce audio quality for performance
        audioHapticSystem->setMasterVolume(audioHapticSystem->getMasterVolume() * 0.9f);
    }

    if (memoryUsage > 50.0f) { // 50KB
        // Clear old audio/haptic data
        audioHapticSystem->stopAll();
    }

    // Log performance data
    Serial.printf("Audio CPU: %.2f%%, Haptic CPU: %.2f%%, Memory: %.1fKB, Battery: %.3f\n",
                  audioCPU * 100, hapticCPU * 100, memoryUsage, batteryDrain);
}
```

## Theme Integration

### Creating Custom Themes

```cpp
void registerGameTheme() {
    // Create game-specific audio theme
    std::map<EnhancedSoundId, float> gameTheme;
    gameTheme[SOUND_CLICK] = 0.9f;        // Softer clicks
    gameTheme[SOUND_PLACE] = 1.1f;        // Emphasize placements
    gameTheme[SOUND_WIN] = 1.3f;          // Higher celebration
    gameTheme[SOUND_MOVE_START] = 0.8f;   // Subtle move starts
    gameTheme[SOUND_ERROR] = 1.2f;        // Emphasize errors

    // Register theme with the system
    audioHapticSystem->setAudioTheme("mygame_theme");

    // Theme modifications would be applied automatically
}
```

## Best Practices

### Audio Design Principles

1. **Consistency**: Use similar audio patterns across games for user familiarity
2. **Intensity Scaling**: Ensure audio intensity matches visual intensity
3. **Spatial Awareness**: Use spatial audio to indicate important positions
4. **Accessibility**: Always provide haptic alternatives for important audio cues
5. **Battery Awareness**: Limit continuous audio/haptic on battery-powered devices

### Haptic Design Principles

1. **Context Appropriateness**: Match haptic intensity to action importance
2. **Physiological Patterns**: Use natural patterns (heartbeat, breathing) for immersion
3. **Directional Feedback**: Use directional haptics to guide user attention
4. **Avoid Overuse**: Don't overstimulate users with excessive haptic feedback
5. **Duration Limits**: Keep haptic patterns short and meaningful

### Performance Guidelines

1. **Resource Management**: Limit concurrent sounds and haptic patterns
2. **Power Optimization**: Enable power-saving modes based on battery level
3. **Memory Efficiency**: Reuse audio patterns and haptic sequences
4. **CPU Monitoring**: Track audio/haptic CPU usage and adjust quality as needed
5. **Cleanup**: Properly stop and clean up audio/haptic resources

## Troubleshooting

### Common Issues

1. **Audio Not Playing**: Check if audio is enabled and volume is set correctly
2. **Haptic Not Working**: Verify haptic is enabled and intensity is sufficient
3. **Performance Issues**: Reduce concurrent sounds/haptics or enable power-saving
4. **Battery Drain**: Enable power-saving mode and reduce intensity settings
5. **Accessibility Issues**: Ensure haptic-only mode is properly configured

### Debug Information

```cpp
void debugAudioHapticSystem() {
    Serial.println("=== Audio/Haptic System Debug ===");

    // Check if systems are enabled
    Serial.printf("Audio Enabled: %s\n", audioHapticSystem->isAudioEnabled() ? "Yes" : "No");
    Serial.printf("Haptic Enabled: %s\n", audioHapticSystem->isHapticEnabled() ? "Yes" : "No");

    // Check current settings
    Serial.printf("Master Volume: %.2f\n", audioHapticSystem->getMasterVolume());
    Serial.printf("Haptic Intensity: %.2f\n", audioHapticSystem->getHapticIntensity());
    Serial.printf("Current Intensity: %.2f\n", audioHapticSystem->getCurrentIntensity());
    Serial.printf("Power Saving Mode: %s\n", audioHapticSystem->isPowerSavingMode() ? "Yes" : "No");

    // Performance metrics
    auto metrics = audioHapticSystem->getPerformanceMetrics();
    for (const auto& metric : metrics) {
        Serial.printf("%s: %.2f\n", metric.first.c_str(), metric.second);
    }

    Serial.println("=== End Debug ===");
}
```

This integration guide provides comprehensive examples for implementing the enhanced audio/haptic system in your games. The system is designed to be flexible, accessible, and performance-optimized while providing an immersive sensory experience for users.