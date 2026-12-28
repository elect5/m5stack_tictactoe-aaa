/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        TILT MAZE GAME IMPLEMENTATION                         ║
 * ║              Advanced Physics Simulation & Hardware Integration              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "TiltMazeGame.h"
#include <algorithm>
#include <random>
#include <sstream>
#include <iomanip>

namespace HiveGames {

// ============================================================================
// CONSTRUCTOR/DESTRUCTOR
// ============================================================================

TiltMazeGame::TiltMazeGame()
    : gameState(TiltMazeState::MENU), currentLevelIndex(0), currentLevel(nullptr),
      physicsTimeStep(1.0f / 60.0f), gravity(0, 500.0f), levelCompleted(false),
      levelTimer(0), gameTimer(0), accelX(0), accelY(0), accelZ(0),
      tiltVector(0, 0), filteredTilt(0, 0), accelerometerCalibrated(false),
      screenShake(0), screenShakeDuration(0), celebrationTimer(0),
      fpsTimer(0), frameCount(0), currentFPS(0), lastUpdateTime(0),
      physicsTimer(0), physicsSteps(0), selectedObstacle(nullptr),
      editorMode(false), editingCustomLevel(false),
      calibrationMode(false), calibrationTimer(0) {

    // Initialize configuration
    config = TiltMazeConfig();
    calibration = config.calibration;

    // Initialize ball physics
    ball = Ball();
    ball.radius = 8.0f;
    ball.mass = 1.0f;
    ball.position = Position(50, 50);
    ball.material = Material::NORMAL;
    ball.physics = PhysicsMaterial(0.3f, 0.4f, 1.0f, 0.99f);

    // Initialize goal
    goal = Goal();
    goal.position = Position(270, 190);
    goal.radius = 15.0f;

    // Reserve memory for particles
    particles.reserve(config.maxParticles);
    ballTrail.reserve(config.trailLength);
    calibrationSamples.reserve(50);

    // Set default theme colors
    themeColors = {
        TFT_BLACK,     // background
        TFT_BLUE,      // ball
        TFT_CYAN,      // ballGlow
        TFT_WHITE,     // wall
        TFT_LIGHTGREY, // wallGlow
        TFT_GREEN,     // goal
        TFT_YELLOW,    // goalGlow
        TFT_DARKGREY,  // hole
        TFT_BLUE,      // trail
        TFT_ORANGE,    // particles
        TFT_WHITE,     // text
        TFT_LIGHTGREY  // ui
    };
}

TiltMazeGame::~TiltMazeGame() {
    cleanup();
}

// ============================================================================
// IGame INTERFACE IMPLEMENTATION
// ============================================================================

bool TiltMazeGame::initialize() {
    // Initialize engine components
    inputManager = std::make_unique<InputManager>();
    audioHaptic = std::make_unique<AudioHapticSystem>();
    particleSystem = std::make_unique<ParticleSystem>();
    themeManager = std::make_unique<ThemeManager>();

    // Initialize colors and systems
    initializeColors();
    initializePhysicsEngine();
    initializeInputHandlers();
    loadDefaultLevels();

    // Load saved progress
    loadProgress();
    loadHighScores();

    // Set initial state
    gameState = TiltMazeState::MENU;
    if (config.enableCalibration) {
        gameState = TiltMazeState::CALIBRATING;
    }

    lastUpdateTime = millis();
    return true;
}

void TiltMazeGame::update(float deltaTime) {
    // Update performance metrics
    updatePerformanceMetrics(deltaTime);

    switch (gameState) {
        case TiltMazeState::MENU:
            updateMenu(deltaTime);
            break;
        case TiltMazeState::CALIBRATING:
            updateCalibration(deltaTime);
            break;
        case TiltMazeState::PLAYING:
            updateGameplay(deltaTime);
            break;
        case TiltMazeState::PAUSED:
            updatePaused(deltaTime);
            break;
        case TiltMazeState::LEVEL_COMPLETE:
            updateLevelComplete(deltaTime);
            break;
        case TiltMazeState::GAME_OVER:
            updateGameOver(deltaTime);
            break;
        case TiltMazeState::LEVEL_EDITOR:
            updateLevelEditor();
            break;
        case TiltMazeState::HIGH_SCORES:
            updateHighScores(deltaTime);
            break;
    }

    // Update visual effects
    updateVisualEffects(deltaTime);
    updateScreenShake(deltaTime);
}

void TiltMazeGame::render() {
    // Clear screen
    M5.Lcd.fillScreen(themeColors.background);

    // Apply screen shake
    if (screenShake > 0) {
        int shakeX = random(-screenShake, screenShake);
        int shakeY = random(-screenShake, screenShake);
        M5.Lcd.setAddrWindow(shakeX, shakeY, 320, 240);
    }

    switch (gameState) {
        case TiltMazeState::MENU:
            renderMenu();
            break;
        case TiltMazeState::CALIBRATING:
            renderCalibration();
            break;
        case TiltMazeState::PLAYING:
            renderGame();
            break;
        case TiltMazeState::PAUSED:
            renderGame();
            renderPaused();
            break;
        case TiltMazeState::LEVEL_COMPLETE:
            renderGame();
            renderLevelComplete();
            break;
        case TiltMazeState::GAME_OVER:
            renderGameOver();
            break;
        case TiltMazeState::LEVEL_EDITOR:
            renderLevelEditor();
            break;
        case TiltMazeState::HIGH_SCORES:
            renderHighScores();
            break;
    }

    // Render particles and effects
    renderParticles();
    renderEffects();

    // Render UI overlay
    renderUI();

    // Show FPS if enabled
    if (config.showFPS) {
        M5.Lcd.setTextColor(TFT_WHITE);
        M5.Lcd.setTextSize(1);
        M5.Lcd.setCursor(2, 2);
        M5.Lcd.printf("FPS: %.1f", currentFPS);
    }
}

void TiltMazeGame::handleInput() {
    if (inputManager) {
        inputManager->update();
    }

    // Handle input based on current state
    switch (gameState) {
        case TiltMazeState::PLAYING:
            handleGameplayInput();
            break;
        case TiltMazeState::CALIBRATING:
            handleCalibrationInput();
            break;
        case TiltMazeState::LEVEL_EDITOR:
            handleEditorInput();
            break;
        default:
            handleMenuInput();
            break;
    }
}

void TiltMazeGame::pause() {
    if (gameState == TiltMazeState::PLAYING) {
        gameState = TiltMazeState::PAUSED;
        if (config.enableHaptics) {
            audioHaptic->triggerHaptic(50); // Short pulse
        }
    }
}

void TiltMazeGame::resume() {
    if (gameState == TiltMazeState::PAUSED) {
        gameState = TiltMazeState::PLAYING;
        if (config.enableHaptics) {
            audioHaptic->triggerHaptic(50); // Short pulse
        }
    }
    lastUpdateTime = millis();
}

void TiltMazeGame::cleanup() {
    // Save progress
    if (config.autoSave) {
        saveProgress();
        saveHighScores();
    }

    // Cleanup engine components
    particles.clear();
    ballTrail.clear();
    obstacles.clear();
    calibrationSamples.clear();

    // Reset pointers
    selectedObstacle = nullptr;
    currentLevel = nullptr;

    // Engine components will be cleaned up automatically via unique_ptr
}

HiveEngine::GameMetadata TiltMazeGame::getMetadata() const {
    HiveEngine::GameMetadata metadata;
    metadata.id = "tiltmaze";
    metadata.name = "Tilt Maze";
    metadata.description = "Physics-based maze game with accelerometer controls";
    metadata.version = "1.0.0";
    metadata.author = "Hive Games Studio";
    metadata.memoryRequirement = getMemoryUsage();
    metadata.requiresNetwork = false;
    metadata.dependencies = {"InputManager", "AudioHapticSystem", "ParticleSystem"};
    return metadata;
}

uint32_t TiltMazeGame::getMemoryUsage() const {
    uint32_t usage = sizeof(TiltMazeGame);
    usage += particles.capacity() * sizeof(EffectParticle);
    usage += ballTrail.capacity() * sizeof(Position);
    usage += obstacles.capacity() * sizeof(Obstacle);
    usage += levels.capacity() * sizeof(MazeLevel);
    usage += calibrationSamples.capacity() * sizeof(Vector2D);

    if (inputManager) usage += 1024;  // Estimated
    if (audioHaptic) usage += 1024;   // Estimated
    if (particleSystem) usage += 2048; // Estimated
    if (themeManager) usage += 1024;   // Estimated

    return usage;
}

void TiltMazeGame::applyConfig(const HiveEngine::GameConfig& config) {
    engineConfig = config;

    // Apply game-specific settings
    if (config.intSettings.count("tiltSensitivity")) {
        this->config.tiltSensitivity = config.intSettings.at("tiltSensitivity");
    }
    if (config.boolSettings.count("enableHaptics")) {
        this->config.enableHaptics = config.boolSettings.at("enableHaptics");
    }
    if (config.boolSettings.count("enableTrails")) {
        this->config.enableTrails = config.boolSettings.at("enableTrails");
    }
}

HiveEngine::GameConfig TiltMazeGame::getConfig() const {
    HiveEngine::GameConfig config = engineConfig;
    config.intSettings["tiltSensitivity"] = this->config.tiltSensitivity;
    config.boolSettings["enableHaptics"] = this->config.enableHaptics;
    config.boolSettings["enableTrails"] = this->config.enableTrails;
    return config;
}

// ============================================================================
// INITIALIZATION METHODS
// ============================================================================

void TiltMazeGame::initializeColors() {
    // Initialize theme colors based on current theme
    if (themeManager) {
        // Apply theme colors from theme manager
        themeColors.background = themeManager->getColor("background");
        themeColors.ball = themeManager->getColor("primary");
        themeColors.ballGlow = themeManager->getColor("primary_glow");
        themeColors.wall = themeManager->getColor("secondary");
        themeColors.goal = themeManager->getColor("accent");
        themeColors.particles = themeManager->getColor("highlight");
    }
}

void TiltMazeGame::initializePhysicsEngine() {
    // Set up physics parameters
    physicsTimeStep = 1.0f / 60.0f; // 60 Hz physics
    gravity = Vector2D(0, 500.0f * config.gravityStrength);

    // Initialize ball physics
    ball.radius = 8.0f;
    ball.mass = 1.0f;
    ball.physics = PhysicsMaterial(0.3f, 0.4f, 1.0f, 0.99f);
    ball.trailAlpha = 1.0f;
}

void TiltMazeGame::initializeInputHandlers() {
    if (!inputManager) return;

    // Register input event handlers
    inputManager->registerHandler(InputEvent::TOUCH_DOWN,
        [this](const InputEvent& event) { this->onTouchDown(event); });

    inputManager->registerHandler(InputEvent::TOUCH_UP,
        [this](const InputEvent& event) { this->onTouchUp(event); });

    inputManager->registerHandler(InputEvent::BUTTON_PRESSED,
        [this](const InputEvent& event) { this->onButtonPressed(event); });

    inputManager->registerHandler(InputEvent::LONG_PRESS,
        [this](const InputEvent& event) { this->onLongPress(event); });

    inputManager->registerHandler(InputEvent::DOUBLE_TAP,
        [this](const InputEvent& event) { this->onDoubleTap(event); });
}

void TiltMazeGame::loadDefaultLevels() {
    // Create default levels with increasing difficulty

    // Level 1 - Simple introduction
    MazeLevel level1;
    level1.levelNumber = 1;
    level1.levelName = "Getting Started";
    level1.ballStart = Position(50, 120);
    level1.goal = Position(270, 120);
    level1.timeLimit = 60.0f;
    level1.parTime = 20.0f;
    level1.difficulty = 1.0f;
    level1.hint = "Tilt the device to guide the ball to the green goal";

    // Add simple walls
    Obstacle wall1, wall2;
    wall1.position = Position(160, 60);
    wall1.size = Vector2D(80, 10);
    wall1.type = ObstacleType::WALL;
    wall1.material = Material::NORMAL;

    wall2.position = Position(160, 200);
    wall2.size = Vector2D(80, 10);
    wall2.type = ObstacleType::WALL;
    wall2.material = Material::NORMAL;

    level1.obstacles.push_back(wall1);
    level1.obstacles.push_back(wall2);
    levels.push_back(level1);

    // Level 2 - Maze with holes
    MazeLevel level2;
    level2.levelNumber = 2;
    level2.levelName = "Watch Your Step";
    level2.ballStart = Position(30, 30);
    level2.goal = Position(290, 210);
    level2.timeLimit = 90.0f;
    level2.parTime = 35.0f;
    level2.difficulty = 1.5f;
    level2.hint = "Avoid the dark holes - they will reset the ball!";

    // Create maze walls
    for (int i = 0; i < 5; i++) {
        Obstacle wall;
        wall.position = Position(80 + i * 40, 100);
        wall.size = Vector2D(10, 60);
        wall.type = ObstacleType::WALL;
        wall.material = Material::NORMAL;
        level2.obstacles.push_back(wall);
    }

    // Add holes
    for (int i = 0; i < 3; i++) {
        Obstacle hole;
        hole.position = Position(120 + i * 60, 180);
        hole.size = Vector2D(20, 20);
        hole.type = ObstacleType::HOLE;
        hole.color = TFT_DARKGREY;
        level2.obstacles.push_back(hole);
    }

    levels.push_back(level2);

    // Level 3 - Moving obstacles
    MazeLevel level3;
    level3.levelNumber = 3;
    level3.levelName = "Dynamic Challenge";
    level3.ballStart = Position(160, 220);
    level3.goal = Position(160, 20);
    level3.timeLimit = 120.0f;
    level3.parTime = 45.0f;
    level3.difficulty = 2.0f;
    level3.hint = "Time your moves carefully with the moving walls!";

    // Add moving walls
    Obstacle movingWall;
    movingWall.position = Position(100, 120);
    movingWall.size = Vector2D(60, 10);
    movingWall.type = ObstacleType::MOVING_WALL;
    movingWall.material = Material::NORMAL;
    movingWall.velocity = Vector2D(50, 0); // Move horizontally
    movingWall.animated = true;
    level3.obstacles.push_back(movingWall);

    // Add boosters
    Obstacle booster;
    booster.position = Position(160, 100);
    booster.size = Vector2D(30, 30);
    booster.type = ObstacleType::BOOSTER;
    booster.color = TFT_CYAN;
    booster.glowIntensity = 0.5f;
    level3.obstacles.push_back(booster);

    levels.push_back(level3);
}

// ============================================================================
// PHYSICS ENGINE
// ============================================================================

void TiltMazeGame::updatePhysics(float deltaTime) {
    // Fixed timestep physics with accumulator
    physicsTimer += deltaTime;

    while (physicsTimer >= physicsTimeStep) {
        // Run physics step
        updateBallPhysics(physicsTimeStep);
        updateObstacles(physicsTimeStep);
        detectCollisions();
        resolveCollisions();

        physicsTimer -= physicsTimeStep;
        physicsSteps++;
    }
}

void TiltMazeGame::updateBallPhysics(float deltaTime) {
    // Update accelerometer input
    updateAccelerometer();

    // Apply forces
    applyForces();

    // Integrate motion
    integrateMotion(deltaTime);

    // Apply material properties
    applyMaterialProperties();

    // Update ball trail
    if (config.enableTrails) {
        updateBallTrail();
    }
}

void TiltMazeGame::updateObstacles(float deltaTime) {
    for (auto& obstacle : obstacles) {
        if (!obstacle.active) continue;

        // Update moving obstacles
        if (obstacle.type == ObstacleType::MOVING_WALL) {
            obstacle.position.x += obstacle.velocity.x * deltaTime;
            obstacle.position.y += obstacle.velocity.y * deltaTime;

            // Bounce off screen edges
            if (obstacle.position.x <= obstacle.size.x/2 ||
                obstacle.position.x >= 320 - obstacle.size.x/2) {
                obstacle.velocity.x *= -1;
            }
            if (obstacle.position.y <= obstacle.size.y/2 ||
                obstacle.position.y >= 240 - obstacle.size.y/2) {
                obstacle.velocity.y *= -1;
            }
        }

        // Update animated effects
        if (obstacle.animated) {
            obstacle.glowIntensity = sin(millis() * 0.003f) * 0.5f + 0.5f;
        }

        // Update timers
        if (obstacle.timer > 0) {
            obstacle.timer -= deltaTime;
        }
    }
}

void TiltMazeGame::applyForces() {
    // Apply gravity based on tilt
    Vector2D tiltForce = tiltVector * config.gravityStrength * 100.0f;
    ball.acceleration = gravity + tiltForce;

    // Apply material-specific forces
    if (ball.material == Material::BOUNCY) {
        ball.acceleration = ball.acceleration * 1.2f;
    } else if (ball.material == Material::STICKY) {
        ball.acceleration = ball.acceleration * 0.7f;
    }
}

void TiltMazeGame::integrateMotion(float deltaTime) {
    // Verlet integration for more stable physics
    Vector2D newVelocity = ball.velocity + ball.acceleration * deltaTime;

    // Apply damping
    newVelocity = newVelocity * ball.physics.damping;

    // Limit maximum velocity
    if (newVelocity.magnitude() > config.maxBallVelocity) {
        newVelocity = newVelocity.normalized() * config.maxBallVelocity;
    }

    // Update position
    Position newPosition = Position(
        ball.position.x + newVelocity.x * deltaTime,
        ball.position.y + newVelocity.y * deltaTime
    );

    // Keep ball in bounds
    if (newPosition.x - ball.radius < 0) {
        newPosition.x = ball.radius;
        newVelocity.x *= -ball.physics.restitution;
        createImpactEffect(newPosition, abs(newVelocity.x) * 0.1f);
    }
    if (newPosition.x + ball.radius > 320) {
        newPosition.x = 320 - ball.radius;
        newVelocity.x *= -ball.physics.restitution;
        createImpactEffect(newPosition, abs(newVelocity.x) * 0.1f);
    }
    if (newPosition.y - ball.radius < 0) {
        newPosition.y = ball.radius;
        newVelocity.y *= -ball.physics.restitution;
        createImpactEffect(newPosition, abs(newVelocity.y) * 0.1f);
    }
    if (newPosition.y + ball.radius > 240) {
        newPosition.y = 240 - ball.radius;
        newVelocity.y *= -ball.physics.restitution;
        createImpactEffect(newPosition, abs(newVelocity.y) * 0.1f);
    }

    // Update ball state
    ball.velocity = newVelocity;
    ball.position = newPosition;

    // Update collision flag
    ball.justCollided = false;
}

void TiltMazeGame::detectCollisions() {
    // Check ball-obstacle collisions
    for (const auto& obstacle : obstacles) {
        if (!obstacle.active) continue;

        if (checkBallWallCollision(ball, obstacle)) {
            resolveBallWallCollision(ball, obstacle);
        }

        // Check special obstacle types
        if (obstacle.type == ObstacleType::HOLE) {
            float distance = ball.position.distanceTo(obstacle.position);
            if (distance < obstacle.size.x / 2) {
                // Ball fell into hole - reset position
                resetBall();
                score.ballCollisions++;
                applyScreenShake(5.0f, 0.3f);
                if (config.enableHaptics) {
                    triggerCollisionHaptic(1.0f);
                }
            }
        } else if (obstacle.type == ObstacleType::BOOSTER) {
            float distance = ball.position.distanceTo(obstacle.position);
            if (distance < obstacle.size.x / 2) {
                // Apply boost
                ball.velocity = ball.velocity * 1.5f;
                createGoalEffect(obstacle.position);
            }
        } else if (obstacle.type == ObstacleType::TELEPORTER) {
            float distance = ball.position.distanceTo(obstacle.position);
            if (distance < obstacle.size.x / 2) {
                // Teleport ball
                ball.position = obstacle.teleportTarget;
                createGoalEffect(ball.position);
                applyScreenShake(3.0f, 0.2f);
            }
        }
    }

    // Check ball-goal collision
    if (checkBallGoalCollision(ball, goal)) {
        goal.reached = true;
        levelCompleted = true;
        gameState = TiltMazeState::LEVEL_COMPLETE;
        createGoalEffect(goal.position);
        applyScreenShake(8.0f, 0.5f);

        if (config.enableHaptics) {
            triggerGoalHaptic();
        }
    }
}

void TiltMazeGame::resolveCollisions() {
    // Collision resolution is handled in detectCollisions()
    // This method can be used for more complex collision response
}

bool TiltMazeGame::checkBallWallCollision(const Ball& ball, const Obstacle& obstacle) {
    if (obstacle.type != ObstacleType::WALL && obstacle.type != ObstacleType::MOVING_WALL) {
        return false;
    }

    // AABB collision detection
    float ballLeft = ball.position.x - ball.radius;
    float ballRight = ball.position.x + ball.radius;
    float ballTop = ball.position.y - ball.radius;
    float ballBottom = ball.position.y + ball.radius;

    float wallLeft = obstacle.position.x - obstacle.size.x / 2;
    float wallRight = obstacle.position.x + obstacle.size.x / 2;
    float wallTop = obstacle.position.y - obstacle.size.y / 2;
    float wallBottom = obstacle.position.y + obstacle.size.y / 2;

    return !(ballLeft > wallRight || ballRight < wallLeft ||
             ballTop > wallBottom || ballBottom < wallTop);
}

bool TiltMazeGame::checkBallGoalCollision(const Ball& ball, const Goal& goal) {
    if (!goal.active) return false;

    float distance = ball.position.distanceTo(goal.position);
    return distance < (ball.radius + goal.radius);
}

void TiltMazeGame::resolveBallWallCollision(Ball& ball, const Obstacle& obstacle) {
    if (ball.justCollided) return; // Already resolved this frame

    // Calculate collision normal
    Vector2D normal = calculateCollisionNormal(ball, obstacle);

    // Calculate relative velocity
    float relativeVelocity = ball.velocity.dot(normal);

    // Don't resolve if velocities are separating
    if (relativeVelocity > 0) return;

    // Calculate impulse scalar
    float e = ball.physics.restitution;
    float impulse = -(1 + e) * relativeVelocity;

    // Apply impulse
    Vector2D impulseVector = normal * impulse;
    ball.velocity = ball.velocity + impulseVector;

    // Separate ball from obstacle
    float separation = calculateSeparationDistance(ball, obstacle);
    Position separationPos = Position(
        ball.position.x + normal.x * separation,
        ball.position.y + normal.y * separation
    );
    ball.position = separationPos;

    // Mark collision for effects
    ball.justCollided = true;
    ball.collisionNormal = normal;
    ball.collisionForce = abs(impulse);

    // Create impact effect
    createImpactEffect(ball.position, ball.collisionForce * 0.1f);

    // Update score
    score.ballCollisions++;

    // Apply haptic feedback
    if (config.enableHaptics) {
        triggerCollisionHaptic(ball.collisionForce * 0.01f);
    }
}

Vector2D TiltMazeGame::calculateCollisionNormal(const Ball& ball, const Obstacle& obstacle) {
    // Simple AABB normal calculation
    float ballLeft = ball.position.x - ball.radius;
    float ballRight = ball.position.x + ball.radius;
    float ballTop = ball.position.y - ball.radius;
    float ballBottom = ball.position.y + ball.radius;

    float wallLeft = obstacle.position.x - obstacle.size.x / 2;
    float wallRight = obstacle.position.x + obstacle.size.x / 2;
    float wallTop = obstacle.position.y - obstacle.size.y / 2;
    float wallBottom = obstacle.position.y + obstacle.size.y / 2;

    // Calculate overlap on each axis
    float overlapX = 0;
    float overlapY = 0;

    if (ballRight > wallLeft && ballLeft < wallRight) {
        if (ball.position.x < obstacle.position.x) {
            overlapX = ballRight - wallLeft;
        } else {
            overlapX = wallRight - ballLeft;
        }
    }

    if (ballBottom > wallTop && ballTop < wallBottom) {
        if (ball.position.y < obstacle.position.y) {
            overlapY = ballBottom - wallTop;
        } else {
            overlapY = wallBottom - ballTop;
        }
    }

    // Return normal of smallest overlap
    if (overlapX < overlapY) {
        return ball.position.x < obstacle.position.x ? Vector2D(-1, 0) : Vector2D(1, 0);
    } else {
        return ball.position.y < obstacle.position.y ? Vector2D(0, -1) : Vector2D(0, 1);
    }
}

float TiltMazeGame::calculateSeparationDistance(const Ball& ball, const Obstacle& obstacle) {
    Vector2D normal = calculateCollisionNormal(ball, obstacle);

    float ballLeft = ball.position.x - ball.radius;
    float ballRight = ball.position.x + ball.radius;
    float ballTop = ball.position.y - ball.radius;
    float ballBottom = ball.position.y + ball.radius;

    float wallLeft = obstacle.position.x - obstacle.size.x / 2;
    float wallRight = obstacle.position.x + obstacle.size.x / 2;
    float wallTop = obstacle.position.y - obstacle.size.y / 2;
    float wallBottom = obstacle.position.y + obstacle.size.y / 2;

    if (normal.x != 0) {
        return normal.x > 0 ? (wallRight - ballLeft) : (ballRight - wallLeft);
    } else {
        return normal.y > 0 ? (wallBottom - ballTop) : (ballBottom - wallTop);
    }
}

void TiltMazeGame::applyMaterialProperties() {
    // Apply material-specific physics modifications
    switch (ball.material) {
        case Material::ICE:
            ball.velocity = ball.velocity * 0.99f; // Low friction
            break;
        case Material::RUBBER:
            ball.velocity = ball.velocity * 0.95f; // High friction
            break;
        case Material::STICKY:
            ball.velocity = ball.velocity * 0.90f; // Very high friction
            break;
        case Material::BOUNCY:
            // Bounciness is handled in collision resolution
            break;
        default:
            // Normal physics
            break;
    }
}

// ============================================================================
// ACCELEROMETER AND TILT CONTROL
// ============================================================================

void TiltMazeGame::updateAccelerometer() {
    // Read accelerometer data from M5Stack IMU
    M5.IMU.getAccelData(&accelX, &accelY, &accelZ);

    // Filter accelerometer data
    Vector2D filtered = filterAccelerometerData(accelX, accelY, accelZ);

    // Calculate tilt vector
    tiltVector = calculateTiltVector(filtered.x, filtered.y, filtered.z);

    // Apply calibration
    tiltVector.x -= calibration.centerOffset.x;
    tiltVector.y -= calibration.centerOffset.y;

    // Apply sensitivity
    tiltVector.x *= calibration.sensitivity.x;
    tiltVector.y *= calibration.sensitivity.y;

    // Apply dead zone
    if (abs(tiltVector.x) < calibration.deadZone) {
        tiltVector.x = 0;
    }
    if (abs(tiltVector.y) < calibration.deadZone) {
        tiltVector.y = 0;
    }

    // Apply smoothing
    filteredTilt.x = filteredTilt.x * calibration.smoothingFactor +
                     tiltVector.x * (1.0f - calibration.smoothingFactor);
    filteredTilt.y = filteredTilt.y * calibration.smoothingFactor +
                     tiltVector.y * (1.0f - calibration.smoothingFactor);

    // Clamp to limits
    filteredTilt.x = constrain(filteredTilt.x, calibration.minTilt.x, calibration.maxTilt.x);
    filteredTilt.y = constrain(filteredTilt.y, calibration.minTilt.y, calibration.maxTilt.y);

    // Apply inversion
    if (calibration.invertedX) {
        filteredTilt.x *= -1;
    }
    if (calibration.invertedY) {
        filteredTilt.y *= -1;
    }

    // Use filtered tilt for physics
    tiltVector = filteredTilt;
}

Vector2D TiltMazeGame::filterAccelerometerData(float rawX, float rawY, float rawZ) {
    // Simple low-pass filter
    static float filteredX = 0, filteredY = 0, filteredZ = 0;
    float alpha = 0.8f; // Filter coefficient

    filteredX = alpha * filteredX + (1.0f - alpha) * rawX;
    filteredY = alpha * filteredY + (1.0f - alpha) * rawY;
    filteredZ = alpha * filteredZ + (1.0f - alpha) * rawZ;

    return Vector2D(filteredX, filteredY);
}

Vector2D TiltMazeGame::calculateTiltVector(float accelX, float accelY, float accelZ) {
    // Calculate tilt angles from accelerometer data
    // This assumes device is held in portrait orientation

    float tiltX = atan2(accelY, sqrt(accelX * accelX + accelZ * accelZ)) * 180.0f / M_PI;
    float tiltY = atan2(accelX, sqrt(accelY * accelY + accelZ * accelZ)) * 180.0f / M_PI;

    return Vector2D(tiltY, -tiltX); // Swap and invert for intuitive controls
}

void TiltMazeGame::calibrateTiltControls() {
    if (!accelerometerCalibrated && gameState == TiltMazeState::CALIBRATING) {
        calibrationTimer += getDeltaTime();

        // Collect samples
        Vector2D currentTilt = calculateTiltVector(accelX, accelY, accelZ);
        calibrationSamples.push_back(currentTilt);

        // Keep only recent samples
        if (calibrationSamples.size() > 50) {
            calibrationSamples.erase(calibrationSamples.begin());
        }

        // Calculate calibration after collecting enough samples
        if (calibrationSamples.size() >= 30) {
            float sumX = 0, sumY = 0;
            for (const auto& sample : calibrationSamples) {
                sumX += sample.x;
                sumY += sample.y;
            }

            calibration.centerOffset.x = sumX / calibrationSamples.size();
            calibration.centerOffset.y = sumY / calibrationSamples.size();

            // Calculate min/max ranges
            calibrationMin = calibrationSamples[0];
            calibrationMax = calibrationSamples[0];
            for (const auto& sample : calibrationSamples) {
                calibrationMin.x = min(calibrationMin.x, sample.x);
                calibrationMin.y = min(calibrationMin.y, sample.y);
                calibrationMax.x = max(calibrationMax.x, sample.x);
                calibrationMax.y = max(calibrationMax.y, sample.y);
            }

            accelerometerCalibrated = true;
            calibrationMode = false;

            // Apply calibration haptic feedback
            if (config.enableHaptics) {
                audioHaptic->triggerHaptic(200); // Success pulse
            }

            // Transition to menu
            gameState = TiltMazeState::MENU;
        }
    }
}

// ============================================================================
// VISUAL EFFECTS
// ============================================================================

void TiltMazeGame::updateVisualEffects(float deltaTime) {
    // Update particles
    updateParticles(deltaTime);

    // Update goal animation
    if (goal.active) {
        goal.pulsePhase += deltaTime * 2.0f;
        goal.glowIntensity = sin(goal.pulsePhase) * 0.5f + 0.5f;
    }

    // Update celebration timer
    if (celebrationTimer > 0) {
        celebrationTimer -= deltaTime;

        // Create celebration particles
        if (random(0, 10) == 0) {
            Vector2D particleVel = Vector2D(random(-100, 100), random(-200, -50));
            spawnParticle(goal.position, particleVel, 2.0f, themeColors.particles);
        }
    }
}

void TiltMazeGame::updateParticles(float deltaTime) {
    // Update and remove dead particles
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
            [deltaTime](EffectParticle& particle) {
                if (!particle.active) return true;

                // Update physics
                particle.position.x += particle.velocity.x * deltaTime;
                particle.position.y += particle.velocity.y * deltaTime;
                particle.velocity.y += 200.0f * deltaTime; // Gravity

                // Update lifetime
                particle.lifeTime -= deltaTime;
                particle.alpha = particle.lifeTime / particle.maxLifeTime;

                // Remove dead particles
                return particle.lifeTime <= 0;
            }),
        particles.end()
    );
}

void TiltMazeGame::updateBallTrail() {
    // Add current position to trail
    ballTrail.push_back(ball.position);

    // Limit trail length
    while (ballTrail.size() > config.trailLength) {
        ballTrail.pop_front();
    }
}

void TiltMazeGame::updateScreenShake(float deltaTime) {
    if (screenShakeDuration > 0) {
        screenShakeDuration -= deltaTime;
        screenShake = screenShakeDuration * 10.0f; // Shake intensity

        if (screenShakeDuration <= 0) {
            screenShake = 0;
        }
    }
}

void TiltMazeGame::createImpactEffect(const Position& position, float intensity) {
    if (!config.enableParticles) return;

    int particleCount = static_cast<int>(intensity * 5);
    for (int i = 0; i < particleCount; i++) {
        Vector2D velocity = Vector2D(
            random(-100, 100),
            random(-150, -50)
        );
        spawnParticle(position, velocity, 1.0f, themeColors.particles);
    }
}

void TiltMazeGame::createGoalEffect(const Position& position) {
    if (!config.enableParticles) return;

    // Create particle burst
    for (int i = 0; i < 20; i++) {
        float angle = (M_PI * 2 * i) / 20;
        Vector2D velocity = Vector2D(
            cos(angle) * 150,
            sin(angle) * 150
        );
        spawnParticle(position, velocity, 2.0f, themeColors.goal);
    }

    // Start celebration
    celebrationTimer = 3.0f;
}

void TiltMazeGame::createBallTrailEffect(const Position& position) {
    if (!config.enableTrails || ballTrail.size() < 2) return;

    // Create subtle trail particles
    for (int i = 0; i < 2; i++) {
        Vector2D velocity = Vector2D(
            random(-20, 20),
            random(-10, 10)
        );
        spawnParticle(position, velocity, 0.5f, themeColors.trail);
    }
}

void TiltMazeGame::spawnParticle(const Position& position, const Vector2D& velocity,
                                 float lifeTime, uint16_t color) {
    // Find inactive particle or create new one
    for (auto& particle : particles) {
        if (!particle.active) {
            particle.position = position;
            particle.velocity = velocity;
            particle.lifeTime = lifeTime;
            particle.maxLifeTime = lifeTime;
            particle.size = random(1, 4);
            particle.color = color;
            particle.alpha = 1.0f;
            particle.active = true;
            return;
        }
    }

    // Create new particle if under limit
    if (particles.size() < config.maxParticles) {
        EffectParticle particle;
        particle.position = position;
        particle.velocity = velocity;
        particle.lifeTime = lifeTime;
        particle.maxLifeTime = lifeTime;
        particle.size = random(1, 4);
        particle.color = color;
        particle.alpha = 1.0f;
        particle.active = true;
        particles.push_back(particle);
    }
}

// ============================================================================
// AUDIO/HAPTIC FEEDBACK
// ============================================================================

void TiltMazeGame::playCollisionSound(float intensity) {
    if (!config.enableSound || !audioHaptic) return;

    // Play collision sound with intensity-based pitch
    int frequency = 200 + static_cast<int>(intensity * 300);
    int duration = 50 + static_cast<int>(intensity * 100);

    audioHaptic->playTone(frequency, duration);
}

void TiltMazeGame::playGoalSound() {
    if (!config.enableSound || !audioHaptic) return;

    // Play ascending tone sequence for goal
    audioHaptic->playTone(523, 100); // C5
    delay(100);
    audioHaptic->playTone(659, 100); // E5
    delay(100);
    audioHaptic->playTone(784, 150); // G5
}

void TiltMazeGame::playLevelCompleteSound() {
    if (!config.enableSound || !audioHaptic) return;

    // Play fanfare
    audioHaptic->playTone(523, 100); // C5
    delay(80);
    audioHaptic->playTone(659, 100); // E5
    delay(80);
    audioHaptic->playTone(784, 100); // G5
    delay(80);
    audioHaptic->playTone(1047, 200); // C6
}

void TiltMazeGame::playBackgroundMusic() {
    // Background music implementation would go here
    // For now, this is a placeholder
}

void TiltMazeGame::triggerCollisionHaptic(float intensity) {
    if (!config.enableHaptics || !audioHaptic) return;

    // Haptic feedback based on collision intensity
    int duration = static_cast<int>(50 + intensity * 100);
    audioHaptic->triggerHaptic(duration);
}

void TiltMazeGame::triggerGoalHaptic() {
    if (!config.enableHaptics || !audioHaptic) return;

    // Triple pulse for goal
    audioHaptic->triggerHaptic(100);
    delay(100);
    audioHaptic->triggerHaptic(100);
    delay(100);
    audioHaptic->triggerHaptic(150);
}

void TiltMazeGame::triggerCalibrationHaptic() {
    if (!config.enableHaptics || !audioHaptic) return;

    // Gentle pulse for calibration feedback
    audioHaptic->triggerHaptic(30);
}

// ============================================================================
// LEVEL MANAGEMENT
// ============================================================================

void TiltMazeGame::loadLevel(int levelIndex) {
    if (levelIndex < 0 || levelIndex >= levels.size()) {
        return;
    }

    currentLevelIndex = levelIndex;
    currentLevel = &levels[levelIndex];

    // Reset ball position
    ball.position = currentLevel->ballStart;
    ball.velocity = Vector2D(0, 0);
    ball.acceleration = Vector2D(0, 0);

    // Reset goal
    goal.position = currentLevel->goal;
    goal.active = true;
    goal.reached = false;

    // Load obstacles
    obstacles = currentLevel->obstacles;

    // Reset score
    score.levelNumber = levelIndex + 1;
    score.levelTime = 0;
    score.ballCollisions = 0;
    score.totalDistance = 0;

    // Reset visual effects
    ballTrail.clear();
    particles.clear();
    levelCompleted = false;

    // Reset timers
    levelTimer = 0;
    celebrationTimer = 0;
}

void TiltMazeGame::resetBall() {
    if (currentLevel) {
        ball.position = currentLevel->ballStart;
        ball.velocity = Vector2D(0, 0);
        ball.acceleration = Vector2D(0, 0);
        ballTrail.clear();
    }
}

// ============================================================================
// RENDERING METHODS
// ============================================================================

void TiltMazeGame::renderGame() {
    // Render game elements in order
    renderObstacles();
    renderGoal();
    renderBall();
    renderBallTrail();
}

void TiltMazeGame::renderBall() {
    // Render ball with glow effect
    if (config.enableGlowEffects) {
        // Draw glow
        M5.Lcd.fillCircle(ball.position.x, ball.position.y, ball.radius + 4,
                         themeColors.ballGlow);
    }

    // Draw ball
    M5.Lcd.fillCircle(ball.position.x, ball.position.y, ball.radius,
                     themeColors.ball);

    // Draw highlight for 3D effect
    M5.Lcd.fillCircle(ball.position.x - ball.radius/3, ball.position.y - ball.radius/3,
                     ball.radius/3, TFT_WHITE);
}

void TiltMazeGame::renderGoal() {
    if (!goal.active) return;

    // Render goal with pulsing effect
    if (goal.glowIntensity > 0) {
        int glowSize = static_cast<int>(goal.radius + 10 * goal.glowIntensity);
        uint16_t glowColor = interpolateColor(themeColors.background,
                                            themeColors.goalGlow,
                                            goal.glowIntensity);
        M5.Lcd.fillCircle(goal.position.x, goal.position.y, glowSize, glowColor);
    }

    // Draw goal circle
    M5.Lcd.drawCircle(goal.position.x, goal.position.y, goal.radius,
                     themeColors.goal);
    M5.Lcd.drawCircle(goal.position.x, goal.position.y, goal.radius - 2,
                     themeColors.goal);

    // Draw star symbol in center
    int starSize = goal.radius / 2;
    M5.Lcd.drawPixel(goal.position.x, goal.position.y - starSize, themeColors.goal);
    M5.Lcd.drawPixel(goal.position.x + starSize/2, goal.position.y + starSize/2, themeColors.goal);
    M5.Lcd.drawPixel(goal.position.x - starSize/2, goal.position.y + starSize/2, themeColors.goal);
    M5.Lcd.drawPixel(goal.position.x - starSize, goal.position.y, themeColors.goal);
    M5.Lcd.drawPixel(goal.position.x + starSize, goal.position.y, themeColors.goal);
}

void TiltMazeGame::renderObstacles() {
    for (const auto& obstacle : obstacles) {
        if (!obstacle.active) continue;

        int x = obstacle.position.x - obstacle.size.x / 2;
        int y = obstacle.position.y - obstacle.size.y / 2;
        int w = obstacle.size.x;
        int h = obstacle.size.y;

        switch (obstacle.type) {
            case ObstacleType::WALL:
            case ObstacleType::MOVING_WALL:
                // Draw wall with glow if animated
                if (obstacle.glowIntensity > 0) {
                    M5.Lcd.fillRect(x - 2, y - 2, w + 4, h + 4, themeColors.wallGlow);
                }
                M5.Lcd.fillRect(x, y, w, h, themeColors.wall);
                break;

            case ObstacleType::HOLE:
                // Draw hole as dark circle
                M5.Lcd.fillCircle(obstacle.position.x, obstacle.position.y,
                                 obstacle.size.x / 2, obstacle.color);
                // Draw danger stripes
                for (int i = -obstacle.size.x/2; i < obstacle.size.x/2; i += 4) {
                    M5.Lcd.drawLine(obstacle.position.x + i, obstacle.position.y - obstacle.size.y/2,
                                   obstacle.position.x + i + 2, obstacle.position.y + obstacle.size.y/2,
                                   TFT_RED);
                }
                break;

            case ObstacleType::BOOSTER:
                // Draw booster with arrows
                M5.Lcd.fillCircle(obstacle.position.x, obstacle.position.y,
                                 obstacle.size.x / 2, obstacle.color);
                // Draw up arrows
                M5.Lcd.drawLine(obstacle.position.x, obstacle.position.y + 5,
                               obstacle.position.x, obstacle.position.y - 5, TFT_WHITE);
                M5.Lcd.drawLine(obstacle.position.x - 3, obstacle.position.y + 2,
                               obstacle.position.x, obstacle.position.y - 5, TFT_WHITE);
                M5.Lcd.drawLine(obstacle.position.x + 3, obstacle.position.y + 2,
                               obstacle.position.x, obstacle.position.y - 5, TFT_WHITE);
                break;

            case ObstacleType::TELEPORTER:
                // Draw teleporter as spiral
                M5.Lcd.drawCircle(obstacle.position.x, obstacle.position.y,
                                 obstacle.size.x / 2, obstacle.color);
                M5.Lcd.drawCircle(obstacle.position.x, obstacle.position.y,
                                 obstacle.size.x / 3, obstacle.color);
                M5.Lcd.drawCircle(obstacle.position.x, obstacle.position.y,
                                 obstacle.size.x / 4, obstacle.color);
                break;

            case ObstacleType::TRIGGER:
                // Draw trigger as button
                M5.Lcd.drawRoundRect(x, y, w, h, 5, obstacle.color);
                if (obstacle.triggered) {
                    M5.Lcd.fillRoundRect(x + 2, y + 2, w - 4, h - 4, 3,
                                       interpolateColor(obstacle.color, TFT_WHITE, 0.5f));
                }
                break;
        }
    }
}

void TiltMazeGame::renderBallTrail() {
    if (!config.enableTrails || ballTrail.size() < 2) return;

    auto it = ballTrail.begin();
    Position prevPos = *it;
    ++it;

    while (it != ballTrail.end()) {
        const Position& currPos = *it;

        // Calculate alpha based on position in trail
        float alpha = static_cast<float>(std::distance(ballTrail.begin(), it)) /
                     ballTrail.size();

        // Draw trail segment
        uint16_t trailColor = interpolateColor(themeColors.background,
                                             themeColors.trail,
                                             alpha * 0.3f);
        M5.Lcd.drawLine(prevPos.x, prevPos.y, currPos.x, currPos.y, trailColor);

        prevPos = currPos;
        ++it;
    }
}

void TiltMazeGame::renderParticles() {
    for (const auto& particle : particles) {
        if (!particle.active) continue;

        // Calculate color with alpha
        uint16_t color = interpolateColor(themeColors.background,
                                        particle.color,
                                        particle.alpha);

        // Draw particle
        M5.Lcd.fillCircle(particle.position.x, particle.position.y,
                         particle.size, color);
    }
}

void TiltMazeGame::renderEffects() {
    // Additional visual effects can be rendered here
    // Currently handled by particle system
}

void TiltMazeGame::renderUI() {
    // Render based on current state
    switch (gameState) {
        case TiltMazeState::PLAYING:
            renderGameUI();
            break;
        case TiltMazeState::PAUSED:
            renderPausedUI();
            break;
        case TiltMazeState::MENU:
            renderMenuUI();
            break;
        default:
            break;
    }
}

void TiltMazeGame::renderGameUI() {
    if (!config.showScore && !config.showTimer) return;

    M5.Lcd.setTextColor(themeColors.text);
    M5.Lcd.setTextSize(1);

    // Draw score
    if (config.showScore) {
        M5.Lcd.setCursor(2, 20);
        M5.Lcd.printf("Level: %d", score.levelNumber);
        M5.Lcd.setCursor(2, 30);
        M5.Lcd.printf("Score: %d", score.totalScore);
        M5.Lcd.setCursor(2, 40);
        M5.Lcd.printf("Hits: %d", score.ballCollisions);
    }

    // Draw timer
    if (config.showTimer && currentLevel) {
        float timeRemaining = currentLevel->timeLimit - levelTimer;
        M5.Lcd.setCursor(250, 20);
        M5.Lcd.printf("Time: %.1f", max(0.0f, timeRemaining));

        // Draw timer bar
        int barWidth = 60;
        int barHeight = 8;
        int barX = 260;
        int barY = 35;

        M5.Lcd.drawRect(barX, barY, barWidth, barHeight, themeColors.ui);

        if (timeRemaining > 0) {
            int fillWidth = static_cast<int>((timeRemaining / currentLevel->timeLimit) * barWidth);
            uint16_t barColor = (timeRemaining > 10) ? TFT_GREEN :
                              (timeRemaining > 5) ? TFT_YELLOW : TFT_RED;
            M5.Lcd.fillRect(barX + 1, barY + 1, fillWidth - 2, barHeight - 2, barColor);
        }
    }

    // Draw level hint
    if (currentLevel && !currentLevel->hint.empty()) {
        M5.Lcd.setCursor(160 - currentLevel->hint.length() * 3, 230);
        M5.Lcd.printf("%s", currentLevel->hint.c_str());
    }
}

// ============================================================================
// STATE MANAGEMENT
// ============================================================================

void TiltMazeGame::startNewGame() {
    gameState = TiltMazeState::PLAYING;
    loadLevel(0);
    score.totalScore = 0;
    gameTimer = 0;

    if (config.enableSound) {
        audioHaptic->playTone(440, 100);
    }
}

void TiltMazeGame::startLevel() {
    gameState = TiltMazeState::PLAYING;
    levelTimer = 0;

    if (config.enableSound) {
        audioHaptic->playTone(523, 100);
    }
}

void TiltMazeGame::completeLevel() {
    gameState = TiltMazeState::LEVEL_COMPLETE;
    celebrationTimer = 3.0f;

    // Calculate score
    float timeBonus = calculateBonusPoints(
        currentLevel->timeLimit - levelTimer,
        score.ballCollisions
    );
    score.totalScore += static_cast<int>(timeBonus);

    // Update high score
    if (score.totalScore > score.highScore) {
        score.highScore = score.totalScore;
        saveHighScores();
    }

    // Play completion sound
    if (config.enableSound) {
        playLevelCompleteSound();
    }

    // Apply screen shake
    applyScreenShake(8.0f, 0.5f);
}

void TiltMazeGame::gameOver() {
    gameState = TiltMazeState::GAME_OVER;

    if (config.enableSound) {
        // Play game over sound
        audioHaptic->playTone(200, 500);
    }
}

void TiltMazeGame::pauseGame() {
    gameState = TiltMazeState::PAUSED;

    if (config.enableHaptics) {
        audioHaptic->triggerHaptic(50);
    }
}

void TiltMazeGame::resumeGame() {
    gameState = TiltMazeState::PLAYING;
    lastUpdateTime = millis();

    if (config.enableHaptics) {
        audioHaptic->triggerHaptic(50);
    }
}

void TiltMazeGame::returnToMenu() {
    gameState = TiltMazeState::MENU;

    if (config.autoSave) {
        saveProgress();
    }
}

// ============================================================================
// UTILITY METHODS
// ============================================================================

float TiltMazeGame::calculateBonusPoints(float timeRemaining, int collisions) {
    float timeScore = timeRemaining * 10; // 10 points per second
    float collisionPenalty = collisions * 50; // 50 points per collision
    float difficultyBonus = currentLevel ? currentLevel->difficulty * 100 : 0;

    return max(0.0f, timeScore - collisionPenalty + difficultyBonus);
}

void TiltMazeGame::applyScreenShake(float intensity, float duration) {
    screenShake = intensity;
    screenShakeDuration = duration;
}

uint16_t TiltMazeGame::interpolateColor(uint16_t color1, uint16_t color2, float t) {
    // Extract RGB components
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

    // Combine
    return (r << 11) | (g << 5) | b;
}

float TiltMazeGame::smoothStep(float edge0, float edge1, float x) {
    float t = constrain((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

void TiltMazeGame::updatePerformanceMetrics(float deltaTime) {
    frameCount++;
    fpsTimer += deltaTime;

    if (fpsTimer >= 1.0f) {
        currentFPS = frameCount / fpsTimer;
        frameCount = 0;
        fpsTimer = 0;
    }
}

float TiltMazeGame::getDeltaTime() {
    unsigned long currentTime = millis();
    float deltaTime = (currentTime - lastUpdateTime) / 1000.0f;
    lastUpdateTime = currentTime;

    // Clamp deltaTime to prevent large jumps
    return constrain(deltaTime, 0.001f, 0.1f);
}

// ============================================================================
// INPUT EVENT HANDLERS
// ============================================================================

void TiltMazeGame::onTouchDown(const InputEvent& event) {
    // Handle touch events based on current state
}

void TiltMazeGame::onTouchUp(const InputEvent& event) {
    // Handle touch events based on current state
}

void TiltMazeGame::onButtonPressed(const InputEvent& event) {
    // Handle button press based on current game state
    switch (gameState) {
        case TiltMazeState::MENU:
            // Handle menu navigation
            if (event.button == InputButton::A) {
                startNewGame();
            } else if (event.button == InputButton::C) {
                toggleLevelEditor();
            }
            break;

        case TiltMazeState::PLAYING:
            // Handle gameplay controls
            if (event.button == InputButton::B) {
                pauseGame();
            } else if (event.button == InputButton::A) {
                resetBall();
            }
            break;

        case TiltMazeState::PAUSED:
            // Handle pause menu
            if (event.button == InputButton::B) {
                resumeGame();
            } else if (event.button == InputButton::C) {
                returnToMenu();
            }
            break;

        case TiltMazeState::LEVEL_COMPLETE:
            // Handle level completion
            if (event.button == InputButton::A) {
                // Load next level
                if (currentLevelIndex < levels.size() - 1) {
                    loadLevel(currentLevelIndex + 1);
                    startLevel();
                } else {
                    returnToMenu();
                }
            }
            break;
    }
}

void TiltMazeGame::onLongPress(const InputEvent& event) {
    // Handle long press for special actions
    if (gameState == TiltMazeState::PLAYING) {
        if (event.button == InputButton::C) {
            // Skip level (for testing)
            completeLevel();
        }
    }
}

void TiltMazeGame::onDoubleTap(const InputEvent& event) {
    // Handle double tap gestures
    if (gameState == TiltMazeState::PLAYING) {
        // Reset calibration on double tap
        calibrateControls();
    }
}

// ============================================================================
// LEVEL EDITOR
// ============================================================================

void TiltMazeGame::startLevelEditor() {
    if (!config.enableLevelEditor) return;

    gameState = TiltMazeState::LEVEL_EDITOR;
    editorMode = true;
    editingCustomLevel = true;

    // Create new custom level
    currentCustomLevel = MazeLevel();
    currentCustomLevel.levelNumber = levels.size();
    currentCustomLevel.levelName = "Custom Level";
    currentCustomLevel.isCustom = true;
    currentCustomLevel.author = "Player";
    currentCustomLevel.createdDate = time(nullptr);

    // Clear existing obstacles
    obstacles.clear();
    currentLevel = &currentCustomLevel;

    // Set initial positions
    ball.position = Position(50, 120);
    goal.position = Position(270, 120);
}

void TiltMazeGame::updateLevelEditor() {
    // Update editor logic
    if (inputManager) {
        InputEvent touchEvent = inputManager->getTouchInput();
        if (touchEvent.type == InputEventType::TOUCH_DOWN) {
            editorCursor = Position(touchEvent.touchX, touchEvent.touchY);

            // Place obstacle at cursor position
            placeObstacle(editorCursor, currentObstacleType);
        }
    }
}

void TiltMazeGame::renderLevelEditor() {
    // Render grid
    M5.Lcd.setTextColor(TFT_LIGHTGREY);
    M5.Lcd.setTextSize(1);

    for (int x = 0; x < 320; x += 20) {
        M5.Lcd.drawLine(x, 0, x, 240, TFT_DARKGREY);
    }
    for (int y = 0; y < 240; y += 20) {
        M5.Lcd.drawLine(0, y, 320, y, TFT_DARKGREY);
    }

    // Render editor elements
    renderGame();

    // Render cursor
    M5.Lcd.drawCircle(editorCursor.x, editorCursor.y, 5, TFT_YELLOW);

    // Render UI
    M5.Lcd.fillRect(0, 200, 320, 40, themeColors.ui);
    M5.Lcd.setTextColor(themeColors.text);
    M5.Lcd.setCursor(5, 210);
    M5.Lcd.printf("Editor: %s", currentCustomLevel.levelName.c_str());
    M5.Lcd.setCursor(5, 225);
    M5.Lcd.printf("Obstacles: %d", obstacles.size());

    // Render instructions
    M5.Lcd.setCursor(160, 210);
    M5.Lcd.printf("A:Save B:Test C:Menu");
}

void TiltMazeGame::placeObstacle(const Position& position, ObstacleType type) {
    Obstacle obstacle;
    obstacle.position = position;
    obstacle.type = type;
    obstacle.material = Material::NORMAL;

    switch (type) {
        case ObstacleType::WALL:
        case ObstacleType::MOVING_WALL:
            obstacle.size = Vector2D(40, 10);
            obstacle.color = themeColors.wall;
            break;
        case ObstacleType::HOLE:
            obstacle.size = Vector2D(20, 20);
            obstacle.color = TFT_DARKGREY;
            break;
        case ObstacleType::BOOSTER:
            obstacle.size = Vector2D(30, 30);
            obstacle.color = TFT_CYAN;
            break;
        case ObstacleType::TELEPORTER:
            obstacle.size = Vector2D(25, 25);
            obstacle.color = TFT_MAGENTA;
            break;
        default:
            obstacle.size = Vector2D(20, 20);
            obstacle.color = TFT_WHITE;
            break;
    }

    obstacles.push_back(obstacle);
}

// ============================================================================
// CALIBRATION
// ============================================================================

void TiltMazeGame::startCalibration() {
    gameState = TiltMazeState::CALIBRATING;
    calibrationMode = true;
    calibrationTimer = 0;
    accelerometerCalibrated = false;
    calibrationSamples.clear();

    // Reset calibration data
    calibration = TiltCalibration();
}

void TiltMazeGame::renderCalibration() {
    M5.Lcd.fillScreen(TFT_BLACK);
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.setTextSize(2);

    M5.Lcd.setCursor(60, 50);
    M5.Lcd.printf("CALIBRATING");

    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(20, 100);
    M5.Lcd.printf("Hold the device flat and still");
    M5.Lcd.setCursor(40, 120);
    M5.Lcd.printf("Collecting samples...");

    // Show progress
    float progress = static_cast<float>(calibrationSamples.size()) / 30.0f;
    M5.Lcd.setCursor(60, 160);
    M5.Lcd.printf("Progress: %d%%", static_cast<int>(progress * 100));

    // Draw progress bar
    int barWidth = 200;
    int barHeight = 20;
    int barX = 60;
    int barY = 180;

    M5.Lcd.drawRect(barX, barY, barWidth, barHeight, TFT_WHITE);
    M5.Lcd.fillRect(barX + 2, barY + 2, static_cast<int>((barWidth - 4) * progress), barHeight - 4, TFT_GREEN);

    // Show current readings
    M5.Lcd.setCursor(20, 220);
    M5.Lcd.printf("X:%.2f Y:%.2f Z:%.2f", accelX, accelY, accelZ);
}

// ============================================================================
// FILE I/O AND PERSISTENCE
// ============================================================================

void TiltMazeGame::saveProgress() {
    // Save current game progress
    // Implementation would use SPIFFS or SD card
}

void TiltMazeGame::loadProgress() {
    // Load saved game progress
    // Implementation would use SPIFFS or SD card
}

void TiltMazeGame::saveHighScores() {
    // Save high scores to persistent storage
    // Implementation would use SPIFFS or SD card
}

void TiltMazeGame::loadHighScores() {
    // Load high scores from persistent storage
    // Implementation would use SPIFFS or SD card
}

// ============================================================================
// PUBLIC API METHODS
// ============================================================================

void TiltMazeGame::setPhysicsEnabled(bool enabled) {
    config.enableRealisticPhysics = enabled;
}

void TiltMazeGame::setCalibrationMode(bool enabled) {
    if (enabled) {
        startCalibration();
    }
}

void TiltMazeGame::setTiltSensitivity(float sensitivity) {
    config.tiltSensitivity = constrain(sensitivity, 0.1f, 3.0f);
    calibration.sensitivity.x = config.tiltSensitivity;
    calibration.sensitivity.y = config.tiltSensitivity;
}

void TiltMazeGame::resetLevel() {
    if (currentLevel) {
        loadLevel(currentLevelIndex);
        startLevel();
    }
}

void TiltMazeGame::skipLevel() {
    completeLevel();
}

void TiltMazeGame::toggleLevelEditor() {
    if (config.enableLevelEditor) {
        if (gameState != TiltMazeState::LEVEL_EDITOR) {
            startLevelEditor();
        } else {
            returnToMenu();
        }
    }
}

std::string TiltMazeGame::getPerformanceInfo() const {
    std::ostringstream info;
    info << "FPS: " << std::fixed << std::setprecision(1) << currentFPS;
    info << " | Particles: " << particles.size();
    info << " | Physics Steps: " << physicsSteps;
    info << " | Memory: " << getMemoryUsage() / 1024 << "KB";
    return info.str();
}

} // namespace HiveGames