/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        GAME ENGINE COORDINATOR                             ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation:                                                            ║
 * ║  • Central coordination of all engine subsystems                         ║
 * ║  • Efficient game loop with frame timing control                         ║
 * ║  • Performance monitoring and optimization                             ║
 * ║  • Scene management with proper lifecycle                                 ║
 * ║  • Resource management and memory optimization                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "GameEngine.h"
#include "ParticleSystem.h"
#include "ThemeManager.h"
#include "AnimationFramework.h"
#include "InputManager.h"
#include "AudioHapticSystem.h"
#include "RenderingUtils.h"
#include <algorithm>

GameEngine::GameEngine()
    : currentState(STATE_INITIALIZING), previousState(STATE_INITIALIZING),
      currentSceneIndex(-1), lastFrameTime(0), deltaTime(0.0f),
      elapsedTime(0.0f), running(false), paused(false),
      targetFrameTime(16) { // ~60 FPS by default

    // Initialize stats
    stats.currentFPS = 0.0f;
    stats.averageFPS = 0.0f;
    stats.frameCount = 0;
    stats.lastFPSTime = 0;
    stats.engineStartTime = 0;
    stats.cpuUsage = 0.0f;
    stats.memoryUsage = 0;
    stats.particleCount = 0;
    stats.animationCount = 0;
    stats.dropFrames = false;

    // Resize scenes vector
    scenes.resize(STATE_QUITTING + 1);
}

bool GameEngine::initialize(const EngineConfig& engineConfig) {
    config = engineConfig;
    stats.engineStartTime = millis();

    // Initialize hardware first
    if (!initializeHardware()) {
        return false;
    }

    // Initialize engine systems
    if (!initializeSystems()) {
        return false;
    }

    // Calculate target frame time
    if (config.targetFPS > 0) {
        targetFrameTime = 1000 / config.targetFPS;
    }

    // Call initialization callbacks
    for (auto& callback : initCallbacks) {
        if (callback) {
            callback();
        }
    }

    // Set initial state
    setGameState(STATE_SPLASH);

    running = true;
    return true;
}

void GameEngine::run() {
    if (!running) return;

    while (running) {
        unsigned long frameStart = millis();

        // Update delta time
        processFrameTiming();

        // Update engine systems
        if (!paused) {
            update(deltaTime);
        }

        // Handle input
        handleInput();

        // Render frame
        render();

        // Update performance statistics
        if (config.performanceMonitoring) {
            updatePerformanceStats();
        }

        // Frame timing control
        unsigned long frameTime = millis() - frameStart;
        if (frameTime < targetFrameTime) {
            delay(targetFrameTime - frameTime);
        }

        // Check for quit state
        if (currentState == STATE_QUITTING) {
            running = false;
        }
    }

    shutdown();
}

void GameEngine::shutdown() {
    running = false;

    // Cleanup current scene
    if (currentScene) {
        currentScene->exit();
        currentScene.reset();
    }

    // Clear all scenes
    for (auto& scene : scenes) {
        if (scene) {
            scene.reset();
        }
    }

    // Cleanup engine systems (smart pointers will handle cleanup)
    particleSystem.reset();
    themeManager.reset();
    animationFramework.reset();
    inputManager.reset();
    audioHapticSystem.reset();
    renderingUtils.reset();
}

void GameEngine::update(float deltaTime) {
    // Update engine subsystems
    unsigned long currentTime = millis();

    if (particleSystem) {
        particleSystem->update(deltaTime);
        stats.particleCount = particleSystem->getActiveCount();
    }

    if (themeManager) {
        themeManager->update(currentTime);
    }

    if (animationFramework) {
        animationFramework->update(deltaTime);
        stats.animationCount = animationFramework->getActiveAnimationCount();
    }

    if (inputManager) {
        inputManager->update(currentTime);
    }

    if (audioHapticSystem) {
        audioHapticSystem->update(currentTime);
    }

    // Update current scene
    if (currentScene) {
        currentScene->update(deltaTime);
    }

    // Call update callbacks
    for (auto& callback : updateCallbacks) {
        if (callback) {
            callback();
        }
    }

    // Handle game state changes
    handleGameStateChange();
}

void GameEngine::render() {
    // Clear back buffer
    if (renderingUtils) {
        renderingUtils->clearBackBuffer();
    }

    // Render current scene
    if (currentScene) {
        currentScene->render();
    }

    // Render debug information if enabled
    if (config.performanceMonitoring) {
        renderDebugInfo();
    }

    // Swap buffers
    if (renderingUtils) {
        renderingUtils->swapBuffers();
    }

    stats.frameCount++;
}

void GameEngine::handleInput() {
    if (inputManager && currentScene) {
        currentScene->handleInput();
    }
}

// ============================================================================
// SYSTEM ACCESS
// ============================================================================

ParticleSystem* GameEngine::getParticleSystem() {
    return particleSystem.get();
}

ThemeManager* GameEngine::getThemeManager() {
    return themeManager.get();
}

AnimationFramework* GameEngine::getAnimationFramework() {
    return animationFramework.get();
}

InputManager* GameEngine::getInputManager() {
    return inputManager.get();
}

AudioHapticSystem* GameEngine::getAudioHapticSystem() {
    return audioHapticSystem.get();
}

RenderingUtils* GameEngine::getRenderingUtils() {
    return renderingUtils.get();
}

// ============================================================================
// GAME STATE MANAGEMENT
// ============================================================================

void GameEngine::setGameState(GameState state) {
    if (state == currentState) return;

    previousState = currentState;
    currentState = state;

    // Handle scene change
    changeScene(state);
}

GameState GameEngine::getGameState() const {
    return currentState;
}

void GameEngine::registerScene(GameState state, std::shared_ptr<Scene> scene) {
    if (state >= 0 && state <= STATE_QUITTING) {
        scenes[state] = scene;
    }
}

void GameEngine::changeScene(GameState state) {
    if (state >= 0 && state <= STATE_QUITTING && scenes[state]) {
        // Exit current scene
        if (currentScene) {
            currentScene->exit();
        }

        // Set new scene
        currentScene = scenes[state];
        currentSceneIndex = state;

        // Enter new scene
        if (currentScene) {
            currentScene->enter();
        }
    }
}

// ============================================================================
// ENGINE CONFIGURATION
// ============================================================================

void GameEngine::setTargetFPS(int fps) {
    if (fps > 0) {
        config.targetFPS = fps;
        targetFrameTime = 1000 / fps;
    }
}

int GameEngine::getTargetFPS() const {
    return config.targetFPS;
}

float GameEngine::getCurrentFPS() const {
    return stats.currentFPS;
}

void GameEngine::setPerformanceMonitoring(bool enabled) {
    config.performanceMonitoring = enabled;
}

const PerformanceStats& GameEngine::getPerformanceStats() const {
    return stats;
}

// ============================================================================
// CALLBACKS
// ============================================================================

void GameEngine::addUpdateCallback(UpdateCallback callback) {
    updateCallbacks.push_back(callback);
}

void GameEngine::addRenderCallback(RenderCallback callback) {
    renderCallbacks.push_back(callback);
}

void GameEngine::addInitCallback(InitCallback callback) {
    initCallbacks.push_back(callback);
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

void GameEngine::getScreenDimensions(int& width, int& height) const {
    width = config.screenWidth;
    height = config.screenHeight;
}

float GameEngine::getDeltaTime() const {
    return deltaTime;
}

float GameEngine::getElapsedTime() const {
    return elapsedTime;
}

void GameEngine::setPaused(bool paused) {
    this->paused = paused;
}

bool GameEngine::isPaused() const {
    return paused;
}

void GameEngine::collectGarbage() {
    // Force garbage collection by clearing unused resources
    if (particleSystem) {
        particleSystem->clear();
    }

    if (animationFramework) {
        animationFramework->stopAllAnimations();
    }

    // Clear any unused scenes
    for (auto& scene : scenes) {
        if (scene && scene != currentScene) {
            scene.reset();
        }
    }
}

EngineConfig GameEngine::getDefaultConfig() {
    EngineConfig config;
    config.screenWidth = 320;
    config.screenHeight = 240;
    config.doubleBuffering = true;
    config.enableParticles = true;
    config.enableThemes = true;
    config.enableAnimations = true;
    config.enableAudio = true;
    config.enableHaptics = true;
    config.enableGestures = true;
    config.targetFPS = 40;
    config.performanceMonitoring = true;
    return config;
}

// ============================================================================
// PRIVATE METHODS
// ============================================================================

bool GameEngine::initializeSystems() {
    // Initialize rendering utilities first
    if (config.doubleBuffering) {
        renderingUtils = std::make_unique<RenderingUtils>(config.screenWidth, config.screenHeight);
        if (!renderingUtils->begin(M5.Lcd)) {
            return false;
        }
    }

    // Initialize other systems based on config
    if (config.enableParticles) {
        particleSystem = std::make_unique<ParticleSystem>();
        particleSystem->begin();
    }

    if (config.enableThemes) {
        themeManager = std::make_unique<ThemeManager>();
        themeManager->begin();
    }

    if (config.enableAnimations) {
        animationFramework = std::make_unique<AnimationFramework>();
        animationFramework->begin();
    }

    inputManager = std::make_unique<InputManager>();
    inputManager->begin();

    if (config.enableAudio || config.enableHaptics) {
        audioHapticSystem = std::make_unique<AudioHapticSystem>();
        audioHapticSystem->begin(
            config.enableAudio ? AudioHapticSystem::getDefaultAudioConfig() : AudioConfig(),
            config.enableHaptics ? AudioHapticSystem::getDefaultHapticConfig() : HapticConfig()
        );
    }

    return true;
}

void GameEngine::updatePerformanceStats() {
    calculateFPS();

    // Update memory usage (simplified)
    stats.memoryUsage = sizeof(*this) +
                       (particleSystem ? particleSystem->getMaxParticles() * sizeof(Particle) : 0) +
                       (animationFramework ? animationFramework->getActiveAnimationCount() * sizeof(PropertyAnimation) : 0);

    // Update CPU usage (simplified estimation)
    stats.cpuUsage = (deltaTime > (1.0f / config.targetFPS * 1.5f)) ? 100.0f : 80.0f;
}

void GameEngine::calculateFPS() {
    unsigned long currentTime = millis();

    if (stats.lastFPSTime == 0) {
        stats.lastFPSTime = currentTime;
        return;
    }

    unsigned long elapsed = currentTime - stats.lastFPSTime;
    if (elapsed >= 1000) { // Update FPS every second
        stats.currentFPS = (stats.frameCount * 1000.0f) / elapsed;
        stats.averageFPS = (stats.averageFPS + stats.currentFPS) / 2.0f;
        stats.frameCount = 0;
        stats.lastFPSTime = currentTime;
        stats.dropFrames = (stats.currentFPS < config.targetFPS * 0.9f);
    }
}

void GameEngine::processFrameTiming() {
    unsigned long currentTime = millis();

    if (lastFrameTime == 0) {
        lastFrameTime = currentTime;
        return;
    }

    deltaTime = (currentTime - lastFrameTime) / 1000.0f;
    elapsedTime = (currentTime - stats.engineStartTime) / 1000.0f;

    // Cap delta time to prevent huge jumps
    if (deltaTime > 0.1f) {
        deltaTime = 0.1f;
        stats.dropFrames = true;
    }

    lastFrameTime = currentTime;
}

void GameEngine::handleGameStateChange() {
    // Handle specific state transitions
    if (currentState != previousState) {
        // State change logic can be added here
        previousState = currentState;
    }
}

void GameEngine::renderDebugInfo() {
    if (!renderingUtils) return;

    TFT_eSprite& sprite = renderingUtils->getBackBuffer();

    // Set text properties
    sprite.setTextColor(0xFFFF); // White
    sprite.setTextSize(1);

    // Render FPS
    sprite.drawString("FPS: " + String(stats.currentFPS, 1), 5, 5);

    // Render memory usage
    sprite.drawString("Mem: " + String(stats.memoryUsage) + "B", 5, 15);

    // Render particle count
    if (particleSystem) {
        sprite.drawString("Particles: " + String(stats.particleCount), 5, 25);
    }

    // Render animation count
    if (animationFramework) {
        sprite.drawString("Animations: " + String(stats.animationCount), 5, 35);
    }

    // Render game state
    sprite.drawString("State: " + String(currentState), 5, 45);
}

bool GameEngine::initializeHardware() {
    // Initialize M5Stack
    M5.begin();
    M5.Lcd.setRotation(1);
    M5.Lcd.fillScreen(TFT_BLACK);

    return true;
}