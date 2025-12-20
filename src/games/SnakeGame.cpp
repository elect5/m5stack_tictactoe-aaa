/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          SNAKE GAME IMPLEMENTATION                         ║
 * ║              Gesture Recognition & Input Capabilities Showcase              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "SnakeGame.h"
#include <algorithm>
#include <random>
#include <cstring>
#include <cmath>

namespace HiveGames {

// Static constants for game balance
namespace {
    constexpr float DEFAULT_INTERPOLATION_SPEED = 12.0f;
    constexpr float GESTURE_DEADZONE = 0.3f;
    constexpr float TILT_SENSITIVITY = 0.5f;
    constexpr int PARTICLE_COUNT_PER_EAT = 8;
    constexpr float SCREEN_SHAKE_DURATION = 0.3f;
    constexpr float SCREEN_SHAKE_INTENSITY = 5.0f;
    constexpr float SPEED_INCREMENT_MULTIPLIER = 1.02f;
}

SnakeGame::SnakeGame()
    : gameState(SnakeGameState::MENU)
    , currentDirection(SnakeDirection::RIGHT)
    , nextDirection(SnakeDirection::RIGHT)
    , moveTimer(0.0f)
    , currentSpeed(2.0f)
    , snakeLength(3)
    , score(0)
    , highScore(0)
    , foodEaten(0)
    , cellSize(12.0f)
    , gridOffsetX(0.0f)
    , gridOffsetY(0.0f)
    , shakeIntensity(0.0f)
    , shakeDuration(0.0f)
    , gestureProcessed(false)
    , lastGestureTime(0)
    , accelX(0.0f)
    , accelY(0.0f)
    , accelZ(0.0f)
    , accelBaselineX(0.0f)
    , accelBaselineY(0.0f)
    , accelCalibrated(false)
    , fpsTimer(0.0f)
    , frameCount(0)
    , currentFPS(60.0f)
    , gameStartTime(0)
    , lastUpdateTime(0) {

    // Initialize engine components
    inputManager = std::make_unique<InputManager>();
    audioHaptic = std::make_unique<AudioHapticSystem>();
    particleSystem = std::make_unique<ParticleSystem>();
    themeManager = std::make_unique<ThemeManager>();

    // Set default configuration
    config = SnakeGameConfig();
    lastGesture = InputEvent();
    lastGesture.type = INPUT_NONE;

    // Initialize theme colors
    initializeColors();
}

SnakeGame::~SnakeGame() {
    cleanup();
}

bool SnakeGame::initialize() {
    // Initialize engine components
    if (!inputManager || !audioHaptic || !particleSystem || !themeManager) {
        return false;
    }

    // Start input manager with gesture recognition enabled
    InputConfig inputConfig = InputManager::getDefaultConfig();
    inputConfig.enableGestures = config.enableGestures;
    inputConfig.enableMultiTouch = false; // We only need single touch
    inputConfig.tapThreshold = 15;
    inputConfig.swipeThreshold = 30;
    inputConfig.longPressTime = 800;
    inputManager->begin(inputConfig);

    // Initialize audio/haptic system
    AudioConfig audioConfig = AudioHapticSystem::getDefaultAudioConfig();
    HapticConfig hapticConfig = AudioHapticSystem::getDefaultHapticConfig();
    audioConfig.enabled = config.enableSound;
    hapticConfig.enabled = config.enableHaptics;
    audioHaptic->begin(audioConfig, hapticConfig);

    // Initialize particle system
    particleSystem->initialize(50); // Max 50 particles

    // Initialize theme manager
    themeManager->initialize();
    applyTheme(config.theme);

    // Set up input handlers for gesture recognition
    initializeInputHandlers();

    // Calculate grid dimensions and positioning
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();
    HiveEngine::ScreenRect displayBounds = gameManager.getDisplayBounds();

    cellSize = std::min(displayBounds.width / config.gridWidth,
                       displayBounds.height / config.gridHeight);

    gridOffsetX = (displayBounds.width - (config.gridWidth * cellSize)) / 2.0f;
    gridOffsetY = (displayBounds.height - (config.gridHeight * cellSize)) / 2.0f;

    // Initialize snake
    snakeBody.clear();
    for (int i = 0; i < snakeLength; ++i) {
        SmoothPosition segment;
        segment.setGridPosition(Position(config.gridWidth / 2 - i, config.gridHeight / 2), cellSize);
        snakeBody.push_back(segment);
    }

    // Load high score
    loadHighScore();

    // Calibrate accelerometer if using tilt controls
    if (config.controlScheme == ControlScheme::TILT_ACCELEROMETER ||
        config.controlScheme == ControlScheme::HYBRID) {
        calibrateAccelerometer();
    }

    // Spawn initial food
    spawnFood();

    // Set initial state
    gameState = SnakeGameState::MENU;
    gameStartTime = millis();

    // Store initialization in collective memory
    mcp__claude-flow__memory_usage(
        "store",
        "hive/implementation/snake-game/initialized",
        "{ \"status\": \"success\", \"features\": \"gesture_recognition, tilt_controls, haptic_feedback, particle_effects\", \"timestamp\": \"" + String(millis()) + "\" }"
    );

    return true;
}

void SnakeGame::update(float deltaTime) {
    if (gameState != SnakeGameState::PLAYING && gameState != SnakeGameState::PAUSED) {
        return;
    }

    // Update performance tracking
    updatePerformanceMetrics(deltaTime);

    if (gameState == SnakeGameState::PLAYING) {
        // Update input processing
        handleInput();

        // Process different control schemes
        switch (config.controlScheme) {
            case ControlScheme::SWIPE_GESTURES:
                handleSwipeControls();
                break;
            case ControlScheme::TILT_ACCELEROMETER:
                handleTiltControls();
                break;
            case ControlScheme::BUTTON_CONTROLS:
                handleButtonControls();
                break;
            case ControlScheme::HYBRID:
                handleSwipeControls();
                handleTiltControls();
                handleButtonControls();
                break;
        }

        // Update snake movement
        updateSnakeMovement(deltaTime);

        // Update visual effects
        updateParticles(deltaTime);
        updateScreenShake(deltaTime);

        // Update engine components
        unsigned long currentTime = millis();
        inputManager->update(currentTime);
        audioHaptic->update(currentTime);
        particleSystem->update(deltaTime);
    }
}

void SnakeGame::render() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();
    gameManager.clearScreen(themeColors.background);

    // Apply screen shake effect
    if (shakeIntensity > 0.1f) {
        float shakeX = (random(1000) / 500.0f - 1.0f) * shakeIntensity;
        float shakeY = (random(1000) / 500.0f - 1.0f) * shakeIntensity;
        gameManager.drawRect(shakeX, shakeY, 320, 240, themeColors.background);
    }

    switch (gameState) {
        case SnakeGameState::MENU:
            renderMenu();
            break;
        case SnakeGameState::PLAYING:
            drawGrid();
            drawFood();
            drawSnake();
            drawParticles();
            drawUI();
            break;
        case SnakeGameState::PAUSED:
            drawGrid();
            drawFood();
            drawSnake();
            drawParticles();
            drawUI();
            renderPauseOverlay();
            break;
        case SnakeGameState::GAME_OVER:
            renderGameOver();
            break;
        case SnakeGameState::HIGH_SCORE:
            renderHighScore();
            break;
    }

    // Show FPS if enabled
    if (config.showFPS) {
        gameManager.drawText(5, 5, "FPS: " + String((int)currentFPS), TFT_WHITE, 1);
    }
}

void SnakeGame::handleInput() {
    // Input is handled in update() based on control scheme
    processGestures();
}

void SnakeGame::pause() {
    if (gameState == SnakeGameState::PLAYING) {
        gameState = SnakeGameState::PAUSED;
        // Store pause state in collective memory
        mcp__claude-flow__memory_usage(
            "store",
            "hive/implementation/snake-game/game-state",
            "{ \"state\": \"paused\", \"score\": " + String(score) + ", \"timestamp\": \"" + String(millis()) + "\" }"
        );
    }
}

void SnakeGame::resume() {
    if (gameState == SnakeGameState::PAUSED) {
        gameState = SnakeGameState::PLAYING;
        lastUpdateTime = millis();
    }
}

void SnakeGame::cleanup() {
    // Clean up engine components
    if (inputManager) inputManager.reset();
    if (audioHaptic) audioHaptic.reset();
    if (particleSystem) particleSystem.reset();
    if (themeManager) themeManager.reset();

    // Clear game data
    snakeBody.clear();
    particles.clear();
    foodEffects.clear();

    // Store cleanup in collective memory
    mcp__claude-flow__memory_usage(
        "store",
        "hive/implementation/snake-game/cleanup",
        "{ \"status\": \"completed\", \"timestamp\": \"" + String(millis()) + "\" }"
    );
}

HiveEngine::GameMetadata SnakeGame::getMetadata() const {
    HiveEngine::GameMetadata metadata;
    metadata.id = "snake_game";
    metadata.name = "Snake Game";
    metadata.description = "Classic Snake with gesture recognition showcase";
    metadata.version = "1.0.0";
    metadata.author = "Hive Games Studio";
    metadata.memoryRequirement = getMemoryUsage();
    metadata.requiresNetwork = false;
    metadata.dependencies = {};
    return metadata;
}

uint32_t SnakeGame::getMemoryUsage() const {
    uint32_t usage = sizeof(*this);
    usage += snakeBody.size() * sizeof(SmoothPosition);
    usage += particles.size() * sizeof(FoodParticle);
    usage += foodEffects.size() * sizeof(Position);
    usage += 1024; // Estimated for engine components
    return usage;
}

void SnakeGame::applyConfig(const HiveEngine::GameConfig& config) {
    engineConfig = config;

    // Apply configuration settings
    if (config.boolSettings.count("soundEnabled")) {
        this->config.enableSound = config.boolSettings.at("soundEnabled");
        audioHaptic->setAudioEnabled(this->config.enableSound);
    }

    if (config.boolSettings.count("hapticsEnabled")) {
        this->config.enableHaptics = config.boolSettings.at("hapticsEnabled");
        audioHaptic->setHapticEnabled(this->config.enableHaptics);
    }

    if (config.boolSettings.count("particlesEnabled")) {
        this->config.enableParticles = config.boolSettings.at("particlesEnabled");
    }

    if (config.intSettings.count("gridWidth")) {
        this->config.gridWidth = config.intSettings.at("gridWidth");
    }

    if (config.intSettings.count("gridHeight")) {
        this->config.gridHeight = config.intSettings.at("gridHeight");
    }
}

HiveEngine::GameConfig SnakeGame::getConfig() const {
    HiveEngine::GameConfig config = engineConfig;
    config.gameId = "snake_game";
    config.boolSettings["soundEnabled"] = this->config.enableSound;
    config.boolSettings["hapticsEnabled"] = this->config.enableHaptics;
    config.boolSettings["particlesEnabled"] = this->config.enableParticles;
    config.intSettings["gridWidth"] = this->config.gridWidth;
    config.intSettings["gridHeight"] = this->config.gridHeight;
    config.floatSettings["gameSpeed"] = currentSpeed;
    return config;
}

// Core game mechanics implementation
void SnakeGame::updateSnakeMovement(float deltaTime) {
    moveTimer += deltaTime * currentSpeed;

    if (moveTimer >= 1.0f) {
        moveTimer = 0.0f;
        moveSnake();
    }

    // Update smooth interpolation for all segments
    for (auto& segment : snakeBody) {
        segment.update(deltaTime);
    }
}

void SnakeGame::moveSnake() {
    if (nextDirection != SnakeDirection::NONE) {
        currentDirection = nextDirection;
    }

    Position headPos = snakeBody.front().gridPos;
    Position movement = directionToVector(currentDirection);
    Position newHeadPos(headPos.x + movement.x, headPos.y + movement.y);

    // Check wall collisions
    if (!isPositionInBounds(newHeadPos)) {
        gameOver();
        return;
    }

    // Check self-collision
    if (isPositionOccupied(newHeadPos)) {
        gameOver();
        return;
    }

    // Add new head
    SmoothPosition newHead;
    newHead.setGridPosition(newHeadPos, cellSize);
    newHead.setInterpolationSpeed(DEFAULT_INTERPOLATION_SPEED * (currentSpeed / 2.0f));
    snakeBody.push_front(newHead);

    // Check if food eaten
    if (newHeadPos == foodPosition) {
        eatFood();
    } else {
        // Remove tail if no food eaten
        snakeBody.pop_back();
    }
}

void SnakeGame::eatFood() {
    // Grow snake
    growSnake();

    // Update score
    score += 10 + (foodEaten * 2); // Bonus points for consecutive foods
    foodEaten++;

    // Play effects
    playEatSound();
    triggerEatHaptic();
    createEatEffect(foodPosition);

    // Spawn new food
    spawnFood();

    // Increase difficulty
    updateDifficulty();

    // Create particle effects
    if (config.enableParticles) {
        for (int i = 0; i < PARTICLE_COUNT_PER_EAT; ++i) {
            createFoodParticles(foodPosition);
        }
    }

    // Store food eaten event in collective memory
    mcp__claude-flow__memory_usage(
        "store",
        "hive/implementation/snake-game/food-eaten",
        "{ \"score\": " + String(score) + ", \"snake_length\": " + String(snakeBody.size()) + ", \"speed\": " + String(currentSpeed) + " }"
    );
}

void SnakeGame::growSnake() {
    // Snake already grows when food is eaten by not removing tail
    // This method exists for future expansion (power-ups, etc.)
    snakeLength = snakeBody.size();
}

void SnakeGame::spawnFood() {
    foodPosition = getRandomEmptyPosition();
}

void SnakeGame::checkCollisions() {
    // Collision checking is done in moveSnake()
}

void SnakeGame::updateDifficulty() {
    // Increase speed gradually
    currentSpeed = std::min(currentSpeed * SPEED_INCREMENT_MULTIPLIER, config.maxSpeed);
}

// Control schemes implementation
void SnakeGame::handleSwipeControls() {
    if (!config.enableGestures) return;

    InputEvent lastEvent = inputManager->getLastEvent();

    switch (lastEvent.type) {
        case INPUT_SWIPE_UP:
            if (currentDirection != SnakeDirection::DOWN) {
                nextDirection = SnakeDirection::UP;
                playMoveSound();
            }
            break;
        case INPUT_SWIPE_DOWN:
            if (currentDirection != SnakeDirection::UP) {
                nextDirection = SnakeDirection::DOWN;
                playMoveSound();
            }
            break;
        case INPUT_SWIPE_LEFT:
            if (currentDirection != SnakeDirection::RIGHT) {
                nextDirection = SnakeDirection::LEFT;
                playMoveSound();
            }
            break;
        case INPUT_SWIPE_RIGHT:
            if (currentDirection != SnakeDirection::LEFT) {
                nextDirection = SnakeDirection::RIGHT;
                playMoveSound();
            }
            break;
    }

    // Clear processed gesture
    if (lastEvent.type != INPUT_NONE && lastEvent.type != INPUT_TOUCH_MOVE) {
        inputManager->clearEvents();
    }
}

void SnakeGame::handleTiltControls() {
    if (!accelCalibrated) return;

    updateAccelerometer();

    // Calculate tilt angle
    float tiltX = accelX - accelBaselineX;
    float tiltY = accelY - accelBaselineY;

    // Apply sensitivity and deadzone
    if (abs(tiltX) > GESTURE_DEADZONE * TILT_SENSITIVITY) {
        if (tiltX > 0 && currentDirection != SnakeDirection::LEFT) {
            nextDirection = SnakeDirection::RIGHT;
            playMoveSound();
        } else if (tiltX < 0 && currentDirection != SnakeDirection::RIGHT) {
            nextDirection = SnakeDirection::LEFT;
            playMoveSound();
        }
    }

    if (abs(tiltY) > GESTURE_DEADZONE * TILT_SENSITIVITY) {
        if (tiltY > 0 && currentDirection != SnakeDirection::UP) {
            nextDirection = SnakeDirection::DOWN;
            playMoveSound();
        } else if (tiltY < 0 && currentDirection != SnakeDirection::DOWN) {
            nextDirection = SnakeDirection::UP;
            playMoveSound();
        }
    }
}

void SnakeGame::handleButtonControls() {
    // Button controls for M5Stack
    if (inputManager->wasButtonClicked(BUTTON_A)) {
        // Pause/Resume
        togglePause();
    }

    if (inputManager->wasButtonClicked(BUTTON_B)) {
        // Direction change based on current direction
        switch (currentDirection) {
            case SnakeDirection::UP:
                nextDirection = SnakeDirection::RIGHT;
                break;
            case SnakeDirection::RIGHT:
                nextDirection = SnakeDirection::DOWN;
                break;
            case SnakeDirection::DOWN:
                nextDirection = SnakeDirection::LEFT;
                break;
            case SnakeDirection::LEFT:
                nextDirection = SnakeDirection::UP;
                break;
        }
        playMoveSound();
    }

    if (inputManager->wasButtonClicked(BUTTON_C)) {
        // Quick restart or menu
        if (gameState == SnakeGameState::PLAYING) {
            pauseGame();
        }
    }
}

void SnakeGame::processGestures() {
    // Process gesture recognition
    InputEvent currentEvent = inputManager->getLastEvent();

    if (currentEvent.type != INPUT_NONE && currentEvent.type != INPUT_TOUCH_MOVE) {
        if (!gestureProcessed || (millis() - lastGestureTime) > 100) {
            lastGesture = currentEvent;
            lastGestureTime = millis();
            gestureProcessed = true;

            // Store recognized gesture in collective memory
            mcp__claude-flow__memory_usage(
                "store",
                "hive/implementation/snake-game/last-gesture",
                "{ \"type\": " + String(currentEvent.type) + ", \"velocity\": " + String(currentEvent.velocity) + " }"
            );
        }
    } else {
        gestureProcessed = false;
    }
}

void SnakeGame::updateAccelerometer() {
    // Read accelerometer data from M5Stack
    float accX = M5.Imu.readAccelX();
    float accY = M5.Imu.readAccelY();
    float accZ = M5.Imu.readAccelZ();

    // Simple low-pass filter for smoothing
    accelX = accelX * 0.8f + accX * 0.2f;
    accelY = accelY * 0.8f + accY * 0.2f;
    accelZ = accelZ * 0.8f + accZ * 0.2f;
}

// Visual effects implementation
void SnakeGame::updateParticles(float deltaTime) {
    for (auto it = particles.begin(); it != particles.end(); ) {
        FoodParticle& particle = *it;

        // Update particle
        particle.position.x += particle.velocityX * deltaTime;
        particle.position.y += particle.velocityY * deltaTime;
        particle.lifetime -= deltaTime;
        particle.size *= 0.98f; // Gradual size reduction

        // Remove dead particles
        if (particle.lifetime <= 0.0f || particle.size < 0.5f) {
            it = particles.erase(it);
        } else {
            ++it;
        }
    }
}

void SnakeGame::createFoodParticles(const Position& pos) {
    FoodParticle particle;
    particle.position = pos;
    particle.size = random(2, 6);
    particle.lifetime = random(300, 800) / 1000.0f; // 0.3 to 0.8 seconds

    // Random velocity
    float angle = random(0, 360) * M_PI / 180.0f;
    float speed = random(20, 60) / 10.0f;
    particle.velocityX = cos(angle) * speed;
    particle.velocityY = sin(angle) * speed;

    // Random color from theme
    particle.color = themeColors.particle;

    particles.push_back(particle);
}

void SnakeGame::createEatEffect(const Position& pos) {
    // Screen shake effect
    shakeIntensity = SCREEN_SHAKE_INTENSITY;
    shakeDuration = SCREEN_SHAKE_DURATION;

    // Add to food effects list for visual feedback
    foodEffects.push_back(pos);

    // Limit effects list size
    if (foodEffects.size() > 10) {
        foodEffects.erase(foodEffects.begin());
    }
}

void SnakeGame::updateScreenShake(float deltaTime) {
    if (shakeDuration > 0.0f) {
        shakeDuration -= deltaTime;
        shakeIntensity = SCREEN_SHAKE_INTENSITY * (shakeDuration / SCREEN_SHAKE_DURATION);

        if (shakeDuration <= 0.0f) {
            shakeIntensity = 0.0f;
        }
    }
}

// Drawing implementation
void SnakeGame::drawGrid() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();

    // Draw grid lines
    for (int x = 0; x <= config.gridWidth; ++x) {
        int screenX = gridOffsetX + (x * cellSize);
        gameManager.drawLine(screenX, gridOffsetY, screenX, gridOffsetY + (config.gridHeight * cellSize), themeColors.grid);
    }

    for (int y = 0; y <= config.gridHeight; ++y) {
        int screenY = gridOffsetY + (y * cellSize);
        gameManager.drawLine(gridOffsetX, screenY, gridOffsetX + (config.gridWidth * cellSize), screenY, themeColors.grid);
    }
}

void SnakeGame::drawSnake() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();

    if (snakeBody.empty()) return;

    // Draw snake body with gradient effect
    for (size_t i = 0; i < snakeBody.size(); ++i) {
        const SmoothPosition& segment = snakeBody[i];

        // Calculate color interpolation from head to tail
        float t = (float)i / (float)snakeBody.size();
        uint16_t color;

        if (i == 0) {
            color = themeColors.snakeHead; // Head color
        } else {
            // Interpolate between body and tail colors
            color = interpolateColor(themeColors.snakeBody, themeColors.snakeTail, t);
        }

        // Draw segment with smooth position
        int x = (int)segment.displayX + gridOffsetX;
        int y = (int)segment.displayY + gridOffsetY;
        int size = (int)(cellSize * 0.9f); // Slightly smaller than grid cell

        gameManager.fillRect(x, y, size, size, color);

        // Add highlight for head
        if (i == 0) {
            gameManager.drawRect(x, y, size, size, TFT_WHITE);
        }
    }
}

void SnakeGame::drawFood() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();

    // Draw food with pulsing effect
    float pulse = sin(millis() * 0.005f) * 0.2f + 0.8f; // Pulsing between 0.6 and 1.0
    int size = (int)(cellSize * pulse * 0.7f);
    int x = gridOffsetX + (foodPosition.x * cellSize) + (cellSize - size) / 2;
    int y = gridOffsetY + (foodPosition.y * cellSize) + (cellSize - size) / 2;

    // Draw food as a circle approximation
    gameManager.fillRect(x, y, size, size, themeColors.food);
    gameManager.drawRect(x, y, size, size, TFT_WHITE);
}

void SnakeGame::drawParticles() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();

    for (const auto& particle : particles) {
        int x = gridOffsetX + (particle.position.x * cellSize);
        int y = gridOffsetY + (particle.position.y * cellSize);
        int size = (int)particle.size;

        gameManager.fillRect(x, y, size, size, particle.color);
    }
}

void SnakeGame::drawUI() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();

    // Draw score
    gameManager.drawText(5, 220, "Score: " + String(score), themeColors.text, 1);

    // Draw high score
    gameManager.drawText(320 - 80, 220, "Best: " + String(highScore), themeColors.text, 1);

    // Draw speed indicator
    gameManager.drawText(160 - 20, 5, "Speed: " + String((int)currentSpeed), themeColors.text, 1);

    // Draw control scheme indicator
    std::string controlName = getControlSchemeName(config.controlScheme);
    gameManager.drawText(5, 15, controlName.c_str(), themeColors.text, 1);
}

// Audio/haptic feedback implementation
void SnakeGame::playEatSound() {
    if (!config.enableSound) return;
    audioHaptic->playSound(SOUND_POWER_UP);
}

void SnakeGame::playGameOverSound() {
    if (!config.enableSound) return;
    audioHaptic->playSound(SOUND_LOSE);
}

void SnakeGame::playMoveSound() {
    if (!config.enableSound) return;
    // Play subtle click sound for direction change
    audioHaptic->playCustomSound(400, 50, 0.3f, false);
}

void SnakeGame::triggerEatHaptic() {
    if (!config.enableHaptics) return;
    audioHaptic->triggerHaptic(HAPTIC_PULSE);
}

void SnakeGame::triggerGameOverHaptic() {
    if (!config.enableHaptics) return;
    audioHaptic->triggerHaptic(HAPTIC_RUMBLE);
}

// Utility methods implementation
void SnakeGame::initializeColors() {
    // Default classic theme colors
    themeColors = {
        .snakeHead = TFT_GREEN,
        .snakeBody = TFT_DARKGREEN,
        .snakeTail = TFT_OLIVE,
        .food = TFT_RED,
        .background = TFT_BLACK,
        .grid = 0x4228, // Dark gray
        .text = TFT_WHITE,
        .particle = TFT_YELLOW
    };
}

void SnakeGame::initializeInputHandlers() {
    // Register gesture callbacks for demonstration
    inputManager->registerCallback(INPUT_SWIPE_LEFT,
        [this](const InputEvent& event) { onSwipeLeft(event); });
    inputManager->registerCallback(INPUT_SWIPE_RIGHT,
        [this](const InputEvent& event) { onSwipeRight(event); });
    inputManager->registerCallback(INPUT_SWIPE_UP,
        [this](const InputEvent& event) { onSwipeUp(event); });
    inputManager->registerCallback(INPUT_SWIPE_DOWN,
        [this](const InputEvent& event) { onSwipeDown(event); });
    inputManager->registerCallback(INPUT_BUTTON_CLICKED,
        [this](const InputEvent& event) { onButtonPressed(event); });
    inputManager->registerCallback(INPUT_LONG_PRESS,
        [this](const InputEvent& event) { onLongPress(event); });
}

void SnakeGame::calibrateAccelerometer() {
    // Take initial accelerometer readings as baseline
    updateAccelerometer();
    accelBaselineX = accelX;
    accelBaselineY = accelY;
    accelCalibrated = true;
}

Position SnakeGame::getRandomEmptyPosition() {
    std::vector<Position> emptyPositions;

    // Find all empty positions
    for (int x = 0; x < config.gridWidth; ++x) {
        for (int y = 0; y < config.gridHeight; ++y) {
            Position pos(x, y);
            if (!isPositionOccupied(pos)) {
                emptyPositions.push_back(pos);
            }
        }
    }

    // Select random position
    if (!emptyPositions.empty()) {
        int index = random(0, emptyPositions.size());
        return emptyPositions[index];
    }

    // Fallback (should not happen in normal play)
    return Position(0, 0);
}

bool SnakeGame::isPositionOccupied(const Position& pos) {
    // Check if position is occupied by snake
    for (const auto& segment : snakeBody) {
        if (segment.gridPos == pos) {
            return true;
        }
    }

    // Check if position is food
    if (pos == foodPosition) {
        return true;
    }

    return false;
}

bool SnakeGame::isPositionInBounds(const Position& pos) {
    return pos.x >= 0 && pos.x < config.gridWidth &&
           pos.y >= 0 && pos.y < config.gridHeight;
}

float SnakeGame::lerp(float start, float end, float t) {
    return start + (end - start) * t;
}

Position SnakeGame::directionToVector(SnakeDirection dir) {
    switch (dir) {
        case SnakeDirection::UP:    return Position(0, -1);
        case SnakeDirection::DOWN:  return Position(0, 1);
        case SnakeDirection::LEFT:  return Position(-1, 0);
        case SnakeDirection::RIGHT: return Position(1, 0);
        default:                    return Position(0, 0);
    }
}

uint16_t SnakeGame::interpolateColor(uint16_t color1, uint16_t color2, float t) {
    // Extract RGB components from 565 format
    uint8_t r1 = (color1 >> 11) & 0x1F;
    uint8_t g1 = (color1 >> 5) & 0x3F;
    uint8_t b1 = color1 & 0x1F;

    uint8_t r2 = (color2 >> 11) & 0x1F;
    uint8_t g2 = (color2 >> 5) & 0x3F;
    uint8_t b2 = color2 & 0x1F;

    // Interpolate
    uint8_t r = r1 + (r2 - r1) * t;
    uint8_t g = g1 + (g2 - g1) * t;
    uint8_t b = b1 + (b2 - b1) * t;

    // Convert back to 565 format
    return (r << 11) | (g << 5) | b;
}

// Input event handlers
void SnakeGame::onTouchDown(const InputEvent& event) {
    // Handle touch down events
}

void SnakeGame::onTouchUp(const InputEvent& event) {
    // Handle touch up events
}

void SnakeGame::onSwipeLeft(const InputEvent& event) {
    lastGesture = event;
}

void SnakeGame::onSwipeRight(const InputEvent& event) {
    lastGesture = event;
}

void SnakeGame::onSwipeUp(const InputEvent& event) {
    lastGesture = event;
}

void SnakeGame::onSwipeDown(const InputEvent& event) {
    lastGesture = event;
}

void SnakeGame::onButtonPressed(const InputEvent& event) {
    // Handle button press events
}

void SnakeGame::onLongPress(const InputEvent& event) {
    // Handle long press events - could be used for special abilities
}

// Snake game specific methods
void SnakeGame::setControlScheme(ControlScheme scheme) {
    config.controlScheme = scheme;

    if (scheme == ControlScheme::TILT_ACCELEROMETER || scheme == ControlScheme::HYBRID) {
        calibrateAccelerometer();
    }
}

void SnakeGame::setTheme(SnakeTheme theme) {
    config.theme = theme;
    applyTheme(theme);
}

void SnakeGame::resetGame() {
    // Reset game state
    gameState = SnakeGameState::PLAYING;
    currentDirection = SnakeDirection::RIGHT;
    nextDirection = SnakeDirection::RIGHT;
    currentSpeed = config.initialSpeed;
    score = 0;
    foodEaten = 0;
    moveTimer = 0.0f;

    // Clear snake and recreate
    snakeBody.clear();
    for (int i = 0; i < snakeLength; ++i) {
        SmoothPosition segment;
        segment.setGridPosition(Position(config.gridWidth / 2 - i, config.gridHeight / 2), cellSize);
        snakeBody.push_back(segment);
    }

    // Clear effects
    particles.clear();
    foodEffects.clear();
    shakeIntensity = 0.0f;
    shakeDuration = 0.0f;

    // Spawn new food
    spawnFood();

    // Reset time
    lastUpdateTime = millis();
}

void SnakeGame::togglePause() {
    if (gameState == SnakeGameState::PLAYING) {
        pauseGame();
    } else if (gameState == SnakeGameState::PAUSED) {
        resumeGame();
    }
}

void SnakeGame::startNewGame() {
    resetGame();
    gameState = SnakeGameState::PLAYING;
}

void SnakeGame::pauseGame() {
    gameState = SnakeGameState::PAUSED;
}

void SnakeGame::resumeGame() {
    gameState = SnakeGameState::PLAYING;
    lastUpdateTime = millis();
}

void SnakeGame::gameOver() {
    gameState = SnakeGameState::GAME_OVER;
    playGameOverSound();
    triggerGameOverHaptic();

    // Update high score
    if (score > highScore) {
        highScore = score;
        saveHighScore();
    }

    // Store game over event in collective memory
    mcp__claude-flow__memory_usage(
        "store",
        "hive/implementation/snake-game/game-over",
        "{ \"score\": " + String(score) + ", \"high_score\": " + String(highScore) + ", \"food_eaten\": " + String(foodEaten) + " }"
    );
}

void SnakeGame::returnToMenu() {
    gameState = SnakeGameState::MENU;
}

// High score management
void SnakeGame::loadHighScore() {
    // Load high score from Hive Engine's memory system
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();
    std::string highScoreStr = gameManager.getSharedMemory("snake_high_score");

    if (!highScoreStr.empty()) {
        highScore = std::atoi(highScoreStr.c_str());
    }
}

void SnakeGame::saveHighScore() {
    // Save high score to Hive Engine's memory system
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();
    gameManager.setSharedMemory("snake_high_score", std::to_string(highScore), "snake_game");
}

// Performance tracking
void SnakeGame::updatePerformanceMetrics(float deltaTime) {
    frameCount++;
    fpsTimer += deltaTime;

    if (fpsTimer >= 1.0f) {
        currentFPS = frameCount / fpsTimer;
        frameCount = 0;
        fpsTimer = 0.0f;
    }
}

unsigned long SnakeGame::getGameTime() const {
    if (gameStartTime > 0) {
        return millis() - gameStartTime;
    }
    return 0;
}

std::string SnakeGame::getPerformanceInfo() const {
    return "FPS: " + std::to_string(currentFPS) +
           ", Memory: " + std::to_string(getMemoryUsage()) + " bytes" +
           ", GameTime: " + std::to_string(getGameTime()) + "ms";
}

// Theme management
void SnakeGame::applyTheme(SnakeTheme theme) {
    config.theme = theme;

    switch (theme) {
        case SnakeTheme::CLASSIC:
            themeColors = { TFT_GREEN, TFT_DARKGREEN, TFT_OLIVE, TFT_RED,
                           TFT_BLACK, 0x4228, TFT_WHITE, TFT_YELLOW };
            break;
        case SnakeTheme::NEON:
            themeColors = { 0xF81F, 0x07FF, 0x001F, 0xFBE0,
                           TFT_BLACK, 0x4208, 0xF81F, 0x07E0 };
            break;
        case SnakeTheme::RAINBOW:
            themeColors = { 0xF800, 0x07E0, 0x001F, TFT_MAGENTA,
                           TFT_BLACK, 0x8410, TFT_WHITE, 0xFFE0 };
            break;
        case SnakeTheme::MONOCHROME:
            themeColors = { TFT_WHITE, 0xC618, 0x8410, TFT_BLACK,
                           TFT_WHITE, 0x4208, TFT_BLACK, TFT_WHITE };
            break;
        case SnakeTheme::FIRE:
            themeColors = { 0xF800, 0xFA20, 0xFC00, 0xFFE0,
                           TFT_BLACK, 0x8200, TFT_WHITE, 0xFA60 };
            break;
        case SnakeTheme::OCEAN:
            themeColors = { 0x001F, 0x041F, 0x021F, 0x07FF,
                           TFT_BLACK, 0x0010, TFT_WHITE, 0x07FF };
            break;
        case SnakeTheme::NATURE:
            themeColors = { 0x07E0, 0x0560, 0x0340, 0x7800,
                           TFT_BLACK, 0x02C0, TFT_WHITE, 0x8400 };
            break;
    }
}

std::vector<SnakeTheme> SnakeGame::getAvailableThemes() const {
    return {
        SnakeTheme::CLASSIC,
        SnakeTheme::NEON,
        SnakeTheme::RAINBOW,
        SnakeTheme::MONOCHROME,
        SnakeTheme::FIRE,
        SnakeTheme::OCEAN,
        SnakeTheme::NATURE
    };
}

// Control scheme info
std::vector<ControlScheme> SnakeGame::getAvailableControlSchemes() const {
    return {
        ControlScheme::SWIPE_GESTURES,
        ControlScheme::TILT_ACCELEROMETER,
        ControlScheme::BUTTON_CONTROLS,
        ControlScheme::HYBRID
    };
}

std::string SnakeGame::getControlSchemeName(ControlScheme scheme) const {
    switch (scheme) {
        case ControlScheme::SWIPE_GESTURES: return "Swipe";
        case ControlScheme::TILT_ACCELEROMETER: return "Tilt";
        case ControlScheme::BUTTON_CONTROLS: return "Buttons";
        case ControlScheme::HYBRID: return "Hybrid";
        default: return "Unknown";
    }
}

// Gesture recognition showcase methods
void SnakeGame::enableGestureShowcase(bool enabled) {
    config.enableGestures = enabled;
    InputConfig inputConfig = inputManager->getConfig();
    inputConfig.enableGestures = enabled;
    inputManager->setConfig(inputConfig);
}

void SnakeGame::demonstrateGestures() {
    // Demonstration mode for showcasing gesture recognition
    gameState = SnakeGameState::MENU;

    // Store demonstration in collective memory
    mcp__claude-flow__memory_usage(
        "store",
        "hive/implementation/snake-game/gesture-demo",
        "{ \"status\": \"active\", \"gestures\": \"swipe, tap, long_press\", \"capabilities\": \"direction_control, speed_control\" }"
    );
}

// Render menu screens
void SnakeGame::renderMenu() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();

    // Title
    gameManager.drawText(80, 50, "SNAKE GAME", TFT_GREEN, 2);

    // Subtitle
    gameManager.drawText(70, 80, "Gesture Showcase", TFT_WHITE, 1);

    // Instructions
    gameManager.drawText(20, 120, "Swipe to control snake", TFT_WHITE, 1);
    gameManager.drawText(20, 140, "A: Start/Resume", TFT_WHITE, 1);
    gameManager.drawText(20, 160, "B: Change Direction", TFT_WHITE, 1);
    gameManager.drawText(20, 180, "C: Pause Menu", TFT_WHITE, 1);

    // High score
    gameManager.drawText(100, 210, "Best: " + String(highScore), TFT_YELLOW, 1);
}

void SnakeGame::renderPauseOverlay() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();

    // Semi-transparent overlay
    gameManager.fillRect(0, 0, 320, 240, 0x0000);

    // Pause text
    gameManager.drawText(120, 100, "PAUSED", TFT_WHITE, 2);
    gameManager.drawText(60, 140, "Press A to Resume", TFT_WHITE, 1);
    gameManager.drawText(60, 160, "Press C for Menu", TFT_WHITE, 1);
}

void SnakeGame::renderGameOver() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();

    // Game Over text
    gameManager.drawText(80, 80, "GAME OVER", TFT_RED, 2);

    // Final score
    gameManager.drawText(100, 120, "Score: " + String(score), TFT_WHITE, 1);

    // High score
    if (score >= highScore) {
        gameManager.drawText(70, 140, "NEW HIGH SCORE!", TFT_YELLOW, 1);
    } else {
        gameManager.drawText(100, 140, "Best: " + String(highScore), TFT_WHITE, 1);
    }

    // Instructions
    gameManager.drawText(60, 180, "Press A to Play Again", TFT_WHITE, 1);
    gameManager.drawText(80, 200, "Press C for Menu", TFT_WHITE, 1);
}

void SnakeGame::renderHighScore() {
    HiveEngine::GameManager& gameManager = HiveEngine::GameManager::getInstance();

    gameManager.drawText(80, 60, "HIGH SCORES", TFT_YELLOW, 2);
    gameManager.drawText(100, 120, "Best: " + String(highScore), TFT_WHITE, 1);
    gameManager.drawText(70, 160, "Press C for Menu", TFT_WHITE, 1);
}

// SmoothPosition implementation
void SmoothPosition::setGridPosition(const Position& pos, float cellSize) {
    gridPos = pos;
    targetX = pos.x * cellSize;
    targetY = pos.y * cellSize;

    // Initialize display position if not set
    if (displayX == 0.0f && displayY == 0.0f) {
        displayX = targetX;
        displayY = targetY;
    }
}

void SmoothPosition::update(float deltaTime) {
    // Smooth interpolation towards target position
    displayX += (targetX - displayX) * interpolationSpeed * deltaTime;
    displayY += (targetY - displayY) * interpolationSpeed * deltaTime;
}

} // namespace HiveGames