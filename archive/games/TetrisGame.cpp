/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           TETRIS GAME IMPLEMENTATION                         ║
 * ║              Complete Tetris Implementation with Engine Integration           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "TetrisGame.h"
#include <M5Core2.h>
#include <Arduino.h>
#include <algorithm>
#include <cmath>

namespace HiveGames {

// Static tetromino shape definitions
const std::array<std::array<int, 4>, 4> TetrisGame::SHAPES[7] = {{
    // I-piece
    {{0, 0, 0, 0},
     {1, 1, 1, 1},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    // O-piece
    {{1, 1, 0, 0},
     {1, 1, 0, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    // T-piece
    {{0, 1, 0, 0},
     {1, 1, 1, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    // S-piece
    {{0, 1, 1, 0},
     {1, 1, 0, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    // Z-piece
    {{1, 1, 0, 0},
     {0, 1, 1, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    // J-piece
    {{1, 0, 0, 0},
     {1, 1, 1, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    // L-piece
    {{0, 0, 1, 0},
     {1, 1, 1, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}}
}};

// Default piece colors
const uint16_t TetrisGame::DEFAULT_COLORS[7] = {
    0x07FF, // I - Cyan
    0xFFE0, // O - Yellow
    0xF81F, // T - Magenta
    0x07E0, // S - Green
    0xF800, // Z - Red
    0x001F, // J - Blue
    0xFBE0  // L - Orange
};

// Static constants
const char* TetrisGame::HIGH_SCORE_KEY = "tetris_high_score";
const char* TetrisGame::CONFIG_KEY = "tetris_config";

// ========================================================================
// CONSTRUCTOR AND DESTRUCTOR
// ========================================================================

TetrisGame::TetrisGame()
    : gameState(TetrisGameState::MENU)
    , gameOver(false)
    , hasHeldPiece(false)
    , canHoldThisTurn(true)
    , isAnimating(false)
    , inputProcessed(false)
    , lastInputTime(0)
    , touchStartX(0)
    , touchStartY(0)
    , touchStartTime(0)
    , isDragging(false)
    , dragThreshold(15.0f)
    , fpsTimer(0.0f)
    , frameCount(0)
    , currentFPS(0.0f)
    , gameStartTime(0)
    , dropTimer(0.0f)
    , currentDropSpeed(1.0f)
    , levelUpAnimation(0.0f)
    , debugEnabled(false)
    , rng(rd())
    , pieceDist(0, 6) {

    // Initialize board to empty
    board.fill({});

    // Calculate board positioning
    boardOffsetX = 40.0f;
    boardOffsetY = 20.0f;
    cellSize = 12.0f;
}

TetrisGame::~TetrisGame() {
    cleanup();
}

// ========================================================================
// IGame INTERFACE IMPLEMENTATION
// ========================================================================

bool TetrisGame::initialize() {
    try {
        // Store implementation in collective memory
        auto& gameManager = HiveEngine::GameManager::getInstance();
        gameManager.setSharedMemory("hive/implementation/tetris-game",
                                   "Complete Tetris implementation with all features",
                                   "tetris");

        // Initialize engine components
        inputManager = std::make_unique<InputManager>();
        audioHaptic = std::make_unique<AudioHapticSystem>();
        particleSystem = std::make_unique<ParticleSystem>(60);
        themeManager = std::make_unique<ThemeManager>();
        animationFramework = std::make_unique<AnimationFramework>();

        // Initialize input handlers
        initializeInputHandlers();

        // Initialize colors and theme
        initializeColors();

        // Reset game state
        resetGame();

        // Initialize systems
        particleSystem->begin();

        gameStartTime = millis();

        return true;

    } catch (const std::exception& e) {
        return false;
    }
}

void TetrisGame::update(float deltaTime) {
    // Update FPS counter
    frameCount++;
    fpsTimer += deltaTime;
    if (fpsTimer >= 1.0f) {
        currentFPS = frameCount / fpsTimer;
        frameCount = 0;
        fpsTimer = 0.0f;
    }

    // Update based on game state
    switch (gameState) {
        case TetrisGameState::PLAYING:
            updateGameplay(deltaTime);
            break;

        case TetrisGameState::LINE_CLEAR:
            updateAnimations(deltaTime);
            if (lineClearAnim.isComplete()) {
                gameState = TetrisGameState::PLAYING;
                applyLineClear(lineClearAnim.lines);
            }
            break;

        case TetrisGameState::LEVEL_UP:
            updateAnimations(deltaTime);
            levelUpAnimation -= deltaTime;
            if (levelUpAnimation <= 0.0f) {
                gameState = TetrisGameState::PLAYING;
            }
            break;

        case TetrisGameState::MENU:
        case TetrisGameState::PAUSED:
        case TetrisGameState::GAME_OVER:
            // Handle input in these states
            break;
    }

    // Update particle system
    if (particleSystem) {
        particleSystem->update(deltaTime);
    }

    // Update animation framework
    if (animationFramework) {
        animationFramework->update(deltaTime);
    }

    // Update piece animations
    updatePieceAnimation(deltaTime);
}

void TetrisGame::render() {
    // Clear screen with theme background
    uint16_t bgColor = themeColors.background;
    M5.Lcd.fillScreen(bgColor);

    switch (gameState) {
        case TetrisGameState::PLAYING:
        case TetrisGameState::PAUSED:
            renderGame();
            break;

        case TetrisGameState::LINE_CLEAR:
            renderGame();
            renderAnimations();
            break;

        case TetrisGameState::LEVEL_UP:
            renderGame();
            renderAnimations();
            break;

        case TetrisGameState::MENU:
            renderMenu();
            break;

        case TetrisGameState::GAME_OVER:
            renderGame();
            renderGameOver();
            break;
    }

    // Render particles
    if (particleSystem) {
        TFT_eSprite sprite(&M5.Lcd);
        sprite.createSprite(320, 240);
        sprite.fillSprite(bgColor);
        particleSystem->render(sprite, bgColor);
        sprite.pushSprite(0, 0);
        sprite.deleteSprite();
    }

    // Render debug information if enabled
    if (debugEnabled) {
        renderDebugInfo();
    }
}

void TetrisGame::handleInput() {
    // Update M5Stack
    M5.update();

    // Get input events
    if (inputManager) {
        inputManager->update();

        const auto& events = inputManager->getEvents();
        for (const auto& event : events) {
            if (!inputProcessed || (millis() - lastInputTime > 100)) {
                processInputEvent(event);
            }
        }
    }

    // Handle direct M5Stack input for fallback
    if (M5.BtnA.wasPressed()) {
        onButtonA();
    }
    if (M5.BtnB.wasPressed()) {
        onButtonB();
    }
    if (M5.BtnC.wasPressed()) {
        onButtonC();
    }

    // Handle touch input
    if (M5.Touch.ispressed()) {
        handleTouchInput();
    }
}

void TetrisGame::pause() {
    if (gameState == TetrisGameState::PLAYING) {
        gameState = TetrisGameState::PAUSED;
    }
}

void TetrisGame::resume() {
    if (gameState == TetrisGameState::PAUSED) {
        gameState = TetrisGameState::PLAYING;
    }
}

void TetrisGame::cleanup() {
    // Clean up engine components
    inputManager.reset();
    audioHaptic.reset();
    particleSystem.reset();
    themeManager.reset();
    animationFramework.reset();
}

HiveEngine::GameMetadata TetrisGame::getMetadata() const {
    HiveEngine::GameMetadata metadata;
    metadata.id = "tetris";
    metadata.name = "Tetris";
    metadata.description = "Classic Tetris game with touch controls and particle effects";
    metadata.version = "1.0.0";
    metadata.author = "Hive Games";
    metadata.memoryRequirement = 4096; // 4KB estimated
    metadata.requiresNetwork = false;
    metadata.dependencies = {};
    return metadata;
}

uint32_t TetrisGame::getMemoryUsage() const {
    uint32_t total = sizeof(*this);

    // Add component memory
    if (particleSystem) total += 1024;  // Estimated
    if (animationFramework) total += 512; // Estimated
    if (themeManager) total += 256;      // Estimated

    return total;
}

void TetrisGame::applyConfig(const HiveEngine::GameConfig& config) {
    engineConfig = config;

    // Apply configuration settings
    if (config.intSettings.find("brightness") != config.intSettings.end()) {
        M5.Lcd.setBrightness(config.intSettings.at("brightness"));
    }

    if (config.boolSettings.find("sound") != config.boolSettings.end()) {
        config.soundEnabled = config.boolSettings.at("sound");
    }

    if (config.boolSettings.find("particles") != config.boolSettings.end()) {
        config.particlesEnabled = config.boolSettings.at("particles");
    }
}

HiveEngine::GameConfig TetrisGame::getConfig() const {
    HiveEngine::GameConfig config = engineConfig;
    config.gameId = "tetris";

    // Add current settings
    config.boolSettings["sound"] = config.soundEnabled;
    config.boolSettings["particles"] = config.particlesEnabled;
    config.boolSettings["ghost_piece"] = config.ghostPieceEnabled;
    config.intSettings["brightness"] = M5.Lcd.getBrightness();

    return config;
}

// ========================================================================
// INITIALIZATION METHODS
// ========================================================================

void TetrisGame::initializeGame() {
    // Reset board
    for (auto& row : board) {
        row.fill(0);
    }

    // Reset game state
    currentPiece = createPiece(getRandomPieceType());
    nextPiece = createPiece(getRandomPieceType());
    heldPiece = Tetromino();
    hasHeldPiece = false;
    canHoldThisTurn = true;

    // Reset scoring
    scoreData = ScoreData();

    // Reset positioning
    currentPiece.position = Position(config.boardWidth / 2 - 2, 0);
    currentPiecePos.setGridPosition(currentPiece.position, cellSize);

    // Reset timers
    dropTimer = 0.0f;
    currentDropSpeed = scoreData.getCurrentDropSpeed();

    gameOver = false;
    gameState = TetrisGameState::PLAYING;
}

void TetrisGame::initializeColors() {
    loadThemeColors();
}

void TetrisGame::initializeInputHandlers() {
    if (inputManager) {
        // Register touch event handlers
        inputManager->registerTouchDownHandler([this](const InputEvent& event) {
            processTouchDown(event);
        });

        inputManager->registerTouchUpHandler([this](const InputEvent& event) {
            processTouchUp(event);
        });

        inputManager->registerTouchMoveHandler([this](const InputEvent& event) {
            processTouchMove(event);
        });

        // Register gesture handlers
        inputManager->registerSwipeHandler([this](const InputEvent& event) {
            processSwipeGesture(event);
        });

        inputManager->registerLongPressHandler([this](const InputEvent& event) {
            processLongPress(event);
        });
    }
}

void TetrisGame::resetGame() {
    initializeGame();
}

// ========================================================================
// CORE GAME MECHANICS
// ========================================================================

void TetrisGame::updateGameplay(float deltaTime) {
    if (gameOver) {
        gameState = TetrisGameState::GAME_OVER;
        return;
    }

    // Update drop timer
    updateDropTimer(deltaTime);

    // Check for automatic drop
    if (dropTimer >= currentDropSpeed) {
        if (!isValidMove(currentPiece, 0, 1)) {
            lockPiece();
        } else {
            movePiece(0, 1);
        }
        dropTimer = 0.0f;
    }

    // Check for line clears
    auto completedLines = getCompletedLines();
    if (!completedLines.empty()) {
        startLineClearAnimation(completedLines);
        updateScore(completedLines.size());
    }

    // Reset hold allowance after piece locks
    if (canHoldThisTurn) {
        canHoldThisTurn = true;
    }
}

void TetrisGame::updateDropTimer(float deltaTime) {
    dropTimer += deltaTime;
}

void TetrisGame::movePiece(int deltaX, int deltaY) {
    if (isValidMove(currentPiece, deltaX, deltaY)) {
        currentPiece.position.x += deltaX;
        currentPiece.position.y += deltaY;
        currentPiecePos.setGridPosition(currentPiece.position, cellSize);

        if (audioHaptic && config.soundEnabled) {
            playMoveSound();
        }
        if (audioHaptic && config.hapticEnabled) {
            triggerMoveHaptic();
        }
    }
}

void TetrisGame::rotatePiece(bool clockwise) {
    if (canRotate(currentPiece, clockwise)) {
        currentPiece.rotate();

        if (audioHaptic && config.soundEnabled) {
            playRotateSound();
        }
        if (audioHaptic && config.hapticEnabled) {
            triggerRotateHaptic();
        }
    }
}

void TetrisGame::hardDrop() {
    int dropDistance = 0;
    while (isValidMove(currentPiece, 0, dropDistance + 1)) {
        dropDistance++;
    }

    if (dropDistance > 0) {
        currentPiece.position.y += dropDistance;
        currentPiecePos.setGridPosition(currentPiece.position, cellSize);
        lockPiece();

        if (audioHaptic && config.soundEnabled) {
            playLandSound();
        }
        if (audioHaptic && config.hapticEnabled) {
            triggerLandHaptic();
        }
    }
}

void TetrisGame::holdPiece() {
    if (!canHoldThisTurn) return;

    if (hasHeldPiece) {
        // Swap current piece with held piece
        std::swap(currentPiece, heldPiece);
    } else {
        // Store current piece and spawn new one
        heldPiece = currentPiece;
        currentPiece = nextPiece;
        nextPiece = createPiece(getRandomPieceType());
        hasHeldPiece = true;
    }

    // Reset current piece position
    currentPiece.position = Position(config.boardWidth / 2 - 2, 0);
    currentPiecePos.setGridPosition(currentPiece.position, cellSize);
    canHoldThisTurn = false;

    if (audioHaptic && config.soundEnabled) {
        playRotateSound();
    }
}

bool TetrisGame::isValidMove(const Tetromino& piece, int deltaX, int deltaY) {
    Position newPos(piece.position.x + deltaX, piece.position.y + deltaY);
    return isValidMove(piece, piece.rotation, newPos);
}

bool TetrisGame::isValidMove(const Tetromino& piece, int rotation, const Position& pos) {
    auto shape = piece.getRotatedShape();

    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (shape[y][x]) {
                int boardX = pos.x + x;
                int boardY = pos.y + y;

                // Check boundaries
                if (boardX < 0 || boardX >= config.boardWidth ||
                    boardY < 0 || boardY >= config.boardHeight) {
                    return false;
                }

                // Check collision with existing pieces
                if (boardY >= 0 && board[boardY][boardX]) {
                    return false;
                }
            }
        }
    }

    return true;
}

void TetrisGame::lockPiece() {
    // Add piece to board
    auto shape = currentPiece.getRotatedShape();
    int pieceType = static_cast<int>(currentPiece.type) + 1;

    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (shape[y][x]) {
                int boardX = currentPiece.position.x + x;
                int boardY = currentPiece.position.y + y;

                if (boardY >= 0 && boardX >= 0 &&
                    boardY < config.boardHeight && boardX < config.boardWidth) {
                    board[boardY][boardX] = pieceType;
                }
            }
        }
    }

    // Play land sound
    if (audioHaptic && config.soundEnabled) {
        playLandSound();
    }
    if (audioHaptic && config.hapticEnabled) {
        triggerLandHaptic();
    }

    // Spawn new piece
    currentPiece = nextPiece;
    nextPiece = createPiece(getRandomPieceType());
    currentPiece.position = Position(config.boardWidth / 2 - 2, 0);
    currentPiecePos.setGridPosition(currentPiece.position, cellSize);

    // Reset hold allowance
    canHoldThisTurn = true;

    // Check game over
    if (!isValidMove(currentPiece, 0, 0)) {
        gameOver = true;
        if (audioHaptic && config.soundEnabled) {
            playGameOverSound();
        }
        if (audioHaptic && config.hapticEnabled) {
            triggerGameOverHaptic();
        }
        saveHighScore();
    }
}

void TetrisGame::clearLines() {
    auto completedLines = getCompletedLines();
    if (!completedLines.empty()) {
        applyLineClear(completedLines);
        updateScore(completedLines.size());
    }
}

std::vector<int> TetrisGame::getCompletedLines() {
    std::vector<int> completedLines;

    for (int y = 0; y < config.boardHeight; y++) {
        bool complete = true;
        for (int x = 0; x < config.boardWidth; x++) {
            if (board[y][x] == 0) {
                complete = false;
                break;
            }
        }
        if (complete) {
            completedLines.push_back(y);
        }
    }

    return completedLines;
}

void TetrisGame::applyLineClear(const std::vector<int>& lines) {
    // Remove completed lines and shift down
    for (int line : lines) {
        // Shift all lines above down
        for (int y = line; y > 0; y--) {
            board[y] = board[y - 1];
        }
        // Clear top line
        board[0].fill(0);
    }
}

void TetrisGame::updateLevel() {
    int newLevel = (scoreData.lines / scoreData.linesPerLevel) + 1;
    if (newLevel > scoreData.level) {
        scoreData.level = newLevel;
        updateDropSpeed();
        startLevelUpAnimation();

        if (audioHaptic && config.soundEnabled) {
            playLevelUpSound();
        }
    }
}

void TetrisGame::updateDropSpeed() {
    currentDropSpeed = scoreData.getCurrentDropSpeed();
}

// ========================================================================
// INPUT HANDLING
// ========================================================================

void TetrisGame::handleTouchInput() {
    auto touch = M5.Touch.getDetail();

    if (touch.state == m5::touch::TOUCH_BEGIN) {
        touchStartX = touch.point.x;
        touchStartY = touch.point.y;
        touchStartTime = millis();
        isDragging = false;

    } else if (touch.state == m5::touch::TOUCH_MOVE) {
        if (!isDragging) {
            float deltaX = abs(touch.point.x - touchStartX);
            float deltaY = abs(touch.point.y - touchStartY);

            if (deltaX > dragThreshold || deltaY > dragThreshold) {
                isDragging = true;
            }
        }

        if (isDragging && config.dragToMove) {
            processDrag(touch);
        }

    } else if (touch.state == m5::touch::TOUCH_END) {
        if (!isDragging && config.tapToMove) {
            // Handle tap
            unsigned long touchDuration = millis() - touchStartTime;

            if (touchDuration < 200) {
                // Quick tap - move left or right based on position
                int boardX = static_cast<int>((touch.point.x - boardOffsetX) / cellSize);
                int pieceCenterX = currentPiece.position.x + 2;

                if (boardX < pieceCenterX) {
                    movePiece(-1, 0); // Move left
                } else if (boardX > pieceCenterX) {
                    movePiece(1, 0);  // Move right
                }
            }
        }
    }
}

void TetrisGame::processTouchDown(const InputEvent& event) {
    touchStartX = event.touchX;
    touchStartY = event.touchY;
    touchStartTime = millis();
    isDragging = false;
    inputProcessed = false;
    lastInputTime = millis();
}

void TetrisGame::processTouchUp(const InputEvent& event) {
    if (!inputProcessed) {
        unsigned long touchDuration = millis() - touchStartTime;

        if (touchDuration < 200) {
            // Quick tap
            if (gameState == TetrisGameState::PLAYING) {
                // Move based on tap position
                int boardX = static_cast<int>((event.touchX - boardOffsetX) / cellSize);
                int pieceCenterX = currentPiece.position.x + 2;

                if (boardX < pieceCenterX) {
                    movePiece(-1, 0);
                } else if (boardX > pieceCenterX) {
                    movePiece(1, 0);
                }
            }
        }
    }
}

void TetrisGame::processTouchMove(const InputEvent& event) {
    if (!isDragging) {
        float deltaX = abs(event.touchX - touchStartX);
        float deltaY = abs(event.touchY - touchStartY);

        if (deltaX > dragThreshold || deltaY > dragThreshold) {
            isDragging = true;
        }
    }

    if (isDragging && config.dragToMove) {
        processDrag(event);
    }
}

void TetrisGame::processButtonPress(const InputEvent& event) {
    if (gameState == TetrisGameState::PLAYING) {
        switch (event.button) {
            case InputButton::A:
                movePiece(-1, 0); // Move left
                break;
            case InputButton::B:
                rotatePiece(true); // Rotate
                break;
            case InputButton::C:
                movePiece(0, 1); // Soft drop
                break;
        }
    }
}

void TetrisGame::processSwipeGesture(const InputEvent& event) {
    if (gameState != TetrisGameState::PLAYING) return;

    if (config.swipeToRotate) {
        switch (event.swipeDirection) {
            case SwipeDirection::LEFT:
                movePiece(-1, 0);
                break;
            case SwipeDirection::RIGHT:
                movePiece(1, 0);
                break;
            case SwipeDirection::UP:
                rotatePiece(true);
                break;
            case SwipeDirection::DOWN:
                movePiece(0, 1);
                break;
        }
    }
}

void TetrisGame::processLongPress(const InputEvent& event) {
    if (gameState == TetrisGameState::PLAYING) {
        hardDrop();
    }
}

void TetrisGame::processDrag(const InputEvent& event) {
    if (gameState != TetrisGameState::PLAYING) return;

    float deltaX = event.touchX - touchStartX;
    float deltaY = event.touchY - touchStartY;

    // Convert drag to movement
    if (abs(deltaX) > cellSize) {
        int moveX = static_cast<int>(deltaX / cellSize);
        if (moveX != 0) {
            movePiece(moveX, 0);
            touchStartX = event.touchX;
        }
    }

    if (deltaY > cellSize) {
        int moveY = static_cast<int>(deltaY / cellSize);
        if (moveY > 0) {
            movePiece(0, moveY);
            touchStartY = event.touchY;
        }
    }
}

// ========================================================================
// ANIMATION SYSTEM
// ========================================================================

void TetrisGame::updateAnimations(float deltaTime) {
    if (gameState == TetrisGameState::LINE_CLEAR) {
        lineClearAnim.update(deltaTime);
    }

    if (gameState == TetrisGameState::LEVEL_UP) {
        levelUpAnimation -= deltaTime;
        if (levelUpAnimation <= 0.0f) {
            gameState = TetrisGameState::PLAYING;
        }
    }
}

void TetrisGame::startLineClearAnimation(const std::vector<int>& lines) {
    lineClearAnim.lines = lines;
    lineClearAnim.progress = 0.0f;
    gameState = TetrisGameState::LINE_CLEAR;

    if (config.particlesEnabled && particleSystem) {
        createLineClearParticles(lines);
    }

    if (audioHaptic && config.soundEnabled) {
        playLineClearSound(lines.size());
    }
    if (audioHaptic && config.hapticEnabled) {
        triggerLineClearHaptic(lines.size());
    }
}

void TetrisGame::startLevelUpAnimation() {
    levelUpAnimation = 1.0f;
    gameState = TetrisGameState::LEVEL_UP;

    if (config.particlesEnabled && particleSystem) {
        createLevelUpParticles();
    }

    if (audioHaptic && config.soundEnabled) {
        playLevelUpSound();
    }
}

void TetrisGame::createLineClearParticles(const std::vector<int>& lines) {
    if (!particleSystem) return;

    ParticleConfig config;
    config.color = themeColors.lineClearParticle;
    config.minLife = 0.5f;
    config.maxLife = 1.5f;
    config.minSpeed = 50.0f;
    config.maxSpeed = 150.0f;
    config.minSize = 2.0f;
    config.maxSize = 4.0f;
    config.gravity = 0.3f;
    config.fadeRate = 0.8f;
    config.spreadAngle = 360;

    for (int line : lines) {
        for (int x = 0; x < config.boardWidth; x++) {
            int screenX, screenY;
            gridToScreen(x, line, screenX, screenY);

            particleSystem->spawnExplosion(
                screenX + cellSize/2,
                screenY + cellSize/2,
                config,
                3
            );
        }
    }
}

void TetrisGame::createLevelUpParticles() {
    if (!particleSystem) return;

    ParticleConfig config;
    config.color = themeColors.levelUpParticle;
    config.minLife = 1.0f;
    config.maxLife = 2.0f;
    config.minSpeed = 100.0f;
    config.maxSpeed = 200.0f;
    config.minSize = 3.0f;
    config.maxSize = 6.0f;
    config.gravity = 0.1f;
    config.fadeRate = 0.5f;
    config.spreadAngle = 360;
    config.upwardBias = -50.0f;

    // Create burst from center
    int centerX = 160;
    int centerY = 120;

    particleSystem->spawnBurst(centerX, centerY, config, 30);
}

void TetrisGame::updatePieceAnimation(float deltaTime) {
    currentPiecePos.update(deltaTime);
}

// ========================================================================
// VISUAL RENDERING
// ========================================================================

void TetrisGame::renderGame() {
    renderBoard();
    renderCurrentPiece();

    if (config.ghostPieceEnabled) {
        renderGhostPiece();
    }

    if (config.nextPieceEnabled) {
        renderNextPiece();
    }

    if (config.holdEnabled) {
        renderHeldPiece();
    }

    renderUI();

    if (gameState == TetrisGameState::PAUSED) {
        renderPausedOverlay();
    }
}

void TetrisGame::renderBoard() {
    // Draw board background
    M5.Lcd.fillRect(boardOffsetX - 2, boardOffsetY - 2,
                    config.boardWidth * cellSize + 4,
                    config.boardHeight * cellSize + 4,
                    themeColors.border);

    M5.Lcd.fillRect(boardOffsetX, boardOffsetY,
                    config.boardWidth * cellSize,
                    config.boardHeight * cellSize,
                    themeColors.background);

    // Draw grid
    if (themeColors.grid != themeColors.background) {
        renderGrid();
    }

    // Draw locked pieces
    for (int y = 0; y < config.boardHeight; y++) {
        for (int x = 0; x < config.boardWidth; x++) {
            if (board[y][x]) {
                uint16_t color = DEFAULT_COLORS[board[y][x] - 1];
                drawCell(x, y, color);
            }
        }
    }
}

void TetrisGame::renderCurrentPiece() {
    drawPiece(currentPiece, boardOffsetX, boardOffsetY,
              DEFAULT_COLORS[static_cast<int>(currentPiece.type)]);
}

void TetrisGame::renderGhostPiece() {
    Position ghostPos = getGhostPiecePosition();
    Tetromino ghostPiece = currentPiece;
    ghostPiece.position = ghostPos;

    drawGhostPiece(ghostPiece, boardOffsetX, boardOffsetY);
}

void TetrisGame::renderNextPiece() {
    // Next piece box
    int nextBoxX = boardOffsetX + config.boardWidth * cellSize + 20;
    int nextBoxY = boardOffsetY + 20;
    int boxSize = 4 * cellSize + 10;

    M5.Lcd.drawRect(nextBoxX, nextBoxY, boxSize, boxSize, themeColors.uiBorder);
    M5.Lcd.fillRect(nextBoxX + 1, nextBoxY + 1, boxSize - 2, boxSize - 2, themeColors.uiBackground);

    // "NEXT" label
    M5.Lcd.setTextColor(themeColors.text);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(nextBoxX + 5, nextBoxY - 10);
    M5.Lcd.print("NEXT");

    // Draw next piece centered in box
    if (nextPiece.type != TetrominoType::NONE) {
        int offsetX = nextBoxX + 5;
        int offsetY = nextBoxY + 5;

        auto shape = nextPiece.getRotatedShape();
        uint16_t color = DEFAULT_COLORS[static_cast<int>(nextPiece.type)];

        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                if (shape[y][x]) {
                    M5.Lcd.fillRect(offsetX + x * cellSize,
                                  offsetY + y * cellSize,
                                  cellSize - 1, cellSize - 1, color);
                }
            }
        }
    }
}

void TetrisGame::renderHeldPiece() {
    // Held piece box
    int holdBoxX = boardOffsetX - 80;
    int holdBoxY = boardOffsetY + 20;
    int boxSize = 4 * cellSize + 10;

    M5.Lcd.drawRect(holdBoxX, holdBoxY, boxSize, boxSize, themeColors.uiBorder);
    M5.Lcd.fillRect(holdBoxX + 1, holdBoxY + 1, boxSize - 2, boxSize - 2, themeColors.uiBackground);

    // "HOLD" label
    M5.Lcd.setTextColor(themeColors.text);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(holdBoxX + 2, holdBoxY - 10);
    M5.Lcd.print("HOLD");

    // Draw held piece if available
    if (hasHeldPiece && heldPiece.type != TetrominoType::NONE) {
        int offsetX = holdBoxX + 5;
        int offsetY = holdBoxY + 5;

        auto shape = heldPiece.getRotatedShape();
        uint16_t color = DEFAULT_COLORS[static_cast<int>(heldPiece.type)];

        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                if (shape[y][x]) {
                    M5.Lcd.fillRect(offsetX + x * cellSize,
                                  offsetY + y * cellSize,
                                  cellSize - 1, cellSize - 1, color);
                }
            }
        }
    }
}

void TetrisGame::renderUI() {
    M5.Lcd.setTextColor(themeColors.text);
    M5.Lcd.setTextSize(1);

    // Score
    M5.Lcd.setCursor(boardOffsetX, 5);
    M5.Lcd.print("SCORE: " + String(scoreData.score));

    // Level
    M5.Lcd.setCursor(boardOffsetX + 120, 5);
    M5.Lcd.print("LVL: " + String(scoreData.level));

    // Lines
    M5.Lcd.setCursor(boardOffsetX + 180, 5);
    M5.Lcd.print("LINES: " + String(scoreData.lines));

    // Controls hint
    M5.Lcd.setCursor(5, 220);
    M5.Lcd.setTextColor(themeColors.text);
    M5.Lcd.print("A:Left B:Rotate C:Down | Touch/Btn:Move");
}

void TetrisGame::renderParticles() {
    // Particles are rendered in main render() method
}

void TetrisGame::renderAnimations() {
    if (gameState == TetrisGameState::LINE_CLEAR) {
        // Flash effect for cleared lines
        for (int line : lineClearAnim.lines) {
            int screenX = boardOffsetX;
            int screenY = boardOffsetY + line * cellSize;

            // Create flashing effect
            uint16_t flashColor = (fmod(lineClearAnim.progress * 10, 2) < 1) ?
                                 themeColors.lineClearParticle : themeColors.background;

            M5.Lcd.fillRect(screenX, screenY, config.boardWidth * cellSize, cellSize, flashColor);
        }
    }

    if (gameState == TetrisGameState::LEVEL_UP) {
        // Level up celebration effect
        M5.Lcd.setTextColor(TFT_YELLOW);
        M5.Lcd.setTextSize(2);
        M5.Lcd.setCursor(100, 100);
        M5.Lcd.print("LEVEL UP!");

        if (levelUpAnimation > 0.5f) {
            M5.Lcd.setCursor(90, 130);
            M5.Lcd.setTextSize(1);
            M5.Lcd.print("Level " + String(scoreData.level));
        }
    }
}

void TetrisGame::renderGrid() {
    for (int x = 0; x <= config.boardWidth; x++) {
        int screenX = boardOffsetX + x * cellSize;
        M5.Lcd.drawLine(screenX, boardOffsetY, screenX,
                       boardOffsetY + config.boardHeight * cellSize, themeColors.grid);
    }

    for (int y = 0; y <= config.boardHeight; y++) {
        int screenY = boardOffsetY + y * cellSize;
        M5.Lcd.drawLine(boardOffsetX, screenY,
                       boardOffsetX + config.boardWidth * cellSize, screenY, themeColors.grid);
    }
}

void TetrisGame::drawCell(int x, int y, uint16_t color, bool filled) {
    int screenX = boardOffsetX + x * cellSize;
    int screenY = boardOffsetY + y * cellSize;

    if (filled) {
        M5.Lcd.fillRect(screenX, screenY, cellSize - 1, cellSize - 1, color);
    } else {
        M5.Lcd.drawRect(screenX, screenY, cellSize - 1, cellSize - 1, color);
    }
}

void TetrisGame::drawPiece(const Tetromino& piece, float offsetX, float offsetY,
                          uint16_t color, float alpha) {
    auto shape = piece.getRotatedShape();

    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (shape[y][x]) {
                int screenX = static_cast<int>(offsetX + (piece.position.x + x) * cellSize);
                int screenY = static_cast<int>(offsetY + (piece.position.y + y) * cellSize);

                uint16_t drawColor = (alpha < 1.0f) ?
                                   interpolateColor(themeColors.background, color, alpha) : color;

                M5.Lcd.fillRect(screenX, screenY, cellSize - 1, cellSize - 1, drawColor);
            }
        }
    }
}

void TetrisGame::drawGhostPiece(const Tetromino& piece, float offsetX, float offsetY) {
    auto shape = piece.getRotatedShape();
    uint16_t ghostColor = themeColors.ghost;

    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (shape[y][x]) {
                int screenX = static_cast<int>(offsetX + (piece.position.x + x) * cellSize);
                int screenY = static_cast<int>(offsetY + (piece.position.y + y) * cellSize);

                // Draw ghost piece outline
                M5.Lcd.drawRect(screenX, screenY, cellSize - 1, cellSize - 1, ghostColor);
            }
        }
    }
}

void TetrisGame::renderMenu() {
    M5.Lcd.setTextColor(themeColors.text);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(80, 50);
    M5.Lcd.print("TETRIS");

    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(60, 100);
    M5.Lcd.print("Press any button to start");

    M5.Lcd.setCursor(40, 140);
    M5.Lcd.print("Controls:");
    M5.Lcd.setCursor(40, 160);
    M5.Lcd.print("Btn A: Move Left");
    M5.Lcd.setCursor(40, 180);
    M5.Lcd.print("Btn B: Rotate");
    M5.Lcd.setCursor(40, 200);
    M5.Lcd.print("Btn C: Soft Drop");
    M5.Lcd.setCursor(200, 160);
    M5.Lcd.print("Touch: Move");
    M5.Lcd.setCursor(200, 180);
    M5.Lcd.print("Swipe: Rotate");
    M5.Lcd.setCursor(200, 200);
    M5.Lcd.print("Long Press: Hard Drop");
}

void TetrisGame::renderGameOver() {
    // Semi-transparent overlay
    M5.Lcd.fillRect(0, 0, 320, 240, 0x0000);

    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.setTextSize(3);
    M5.Lcd.setCursor(70, 80);
    M5.Lcd.print("GAME OVER");

    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(60, 130);
    M5.Lcd.print("Score: " + String(scoreData.score));

    if (isNewHighScore()) {
        M5.Lcd.setTextColor(TFT_YELLOW);
        M5.Lcd.setCursor(50, 160);
        M5.Lcd.print("NEW HIGH SCORE!");
        M5.Lcd.setTextColor(TFT_WHITE);
    }

    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(50, 190);
    M5.Lcd.print("Press any button to continue");
}

void TetrisGame::renderPausedOverlay() {
    M5.Lcd.fillRect(50, 90, 220, 60, 0x0000);
    M5.Lcd.drawRect(50, 90, 220, 60, TFT_WHITE);

    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(110, 115);
    M5.Lcd.print("PAUSED");
}

void TetrisGame::renderDebugInfo() {
    M5.Lcd.setTextColor(TFT_GREEN);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(5, 5);

    String debugInfo = "FPS: " + String(currentFPS, 1) +
                      " MEM: " + String(getMemoryUsage()) +
                      " State: " + String(static_cast<int>(gameState));
    M5.Lcd.print(debugInfo);
}

// ========================================================================
// AUDIO AND HAPTIC FEEDBACK
// ========================================================================

void TetrisGame::playMoveSound() {
    if (audioHaptic && config.soundEnabled) {
        audioHaptic->playTone(200, 50);
    }
}

void TetrisGame::playRotateSound() {
    if (audioHaptic && config.soundEnabled) {
        audioHaptic->playTone(300, 50);
    }
}

void TetrisGame::playLandSound() {
    if (audioHaptic && config.soundEnabled) {
        audioHaptic->playTone(150, 100);
    }
}

void TetrisGame::playLineClearSound(int lineCount) {
    if (audioHaptic && config.soundEnabled) {
        int frequency = 400 + (lineCount * 100);
        audioHaptic->playTone(frequency, 200);
    }
}

void TetrisGame::playGameOverSound() {
    if (audioHaptic && config.soundEnabled) {
        audioHaptic->playTone(100, 500);
    }
}

void TetrisGame::playLevelUpSound() {
    if (audioHaptic && config.soundEnabled) {
        audioHaptic->playTone(600, 100);
        delay(50);
        audioHaptic->playTone(800, 100);
    }
}

void TetrisGame::triggerMoveHaptic() {
    if (audioHaptic && config.hapticEnabled) {
        audioHaptic->vibrate(10);
    }
}

void TetrisGame::triggerRotateHaptic() {
    if (audioHaptic && config.hapticEnabled) {
        audioHaptic->vibrate(20);
    }
}

void TetrisGame::triggerLandHaptic() {
    if (audioHaptic && config.hapticEnabled) {
        audioHaptic->vibrate(50);
    }
}

void TetrisGame::triggerLineClearHaptic(int lineCount) {
    if (audioHaptic && config.hapticEnabled) {
        for (int i = 0; i < lineCount; i++) {
            audioHaptic->vibrate(30);
            delay(50);
        }
    }
}

void TetrisGame::triggerGameOverHaptic() {
    if (audioHaptic && config.hapticEnabled) {
        audioHaptic->vibrate(200);
    }
}

// ========================================================================
// THEME MANAGEMENT
// ========================================================================

void TetrisGame::applyTheme(TetrisTheme theme) {
    config.theme = theme;
    loadThemeColors();
}

void TetrisGame::loadThemeColors() {
    themeColors = getThemeColors(config.theme);
}

ThemeColors TetrisGame::getThemeColors(TetrisTheme theme) const {
    ThemeColors colors;

    switch (theme) {
        case TetrisTheme::CLASSIC:
            colors.background = TFT_BLACK;
            colors.grid = 0x2104;
            colors.border = TFT_WHITE;
            colors.text = TFT_WHITE;
            colors.ghost = 0x4210;
            colors.pieceI = 0x07FF;
            colors.pieceO = 0xFFE0;
            colors.pieceT = 0xF81F;
            colors.pieceS = 0x07E0;
            colors.pieceZ = 0xF800;
            colors.pieceJ = 0x001F;
            colors.pieceL = 0xFBE0;
            colors.uiBackground = 0x0000;
            colors.uiBorder = TFT_WHITE;
            colors.scoreText = TFT_WHITE;
            colors.levelText = TFT_WHITE;
            colors.lineClearParticle = 0xFFFF;
            colors.levelUpParticle = 0xFFE0;
            break;

        case TetrisTheme::NEON:
            colors.background = 0x0000;
            colors.grid = 0x0808;
            colors.border = 0xF81F;
            colors.text = 0xF81F;
            colors.ghost = 0x4A10;
            colors.pieceI = 0x07FF;
            colors.pieceO = 0xFFE0;
            colors.pieceT = 0xF81F;
            colors.pieceS = 0x07E0;
            colors.pieceZ = 0xF800;
            colors.pieceJ = 0x001F;
            colors.pieceL = 0xFBE0;
            colors.uiBackground = 0x0000;
            colors.uiBorder = 0xF81F;
            colors.scoreText = 0x07FF;
            colors.levelText = 0xF81F;
            colors.lineClearParticle = 0xF81F;
            colors.levelUpParticle = 0xFFE0;
            break;

        case TetrisTheme::PASTEL:
            colors.background = 0xEFF5;
            colors.grid = 0xCE79;
            colors.border = 0x8410;
            colors.text = 0x8410;
            colors.ghost = 0xDEDB;
            colors.pieceI = 0xDEFB;
            colors.pieceO = 0xFEF9;
            colors.pieceT = 0xEBCD;
            colors.pieceS = 0xDEFB;
            colors.pieceZ = 0xFBE0;
            colors.pieceJ = 0xADEF;
            colors.pieceL = 0xFBE0;
            colors.uiBackground = 0xEFF5;
            colors.uiBorder = 0x8410;
            colors.scoreText = 0x8410;
            colors.levelText = 0x8410;
            colors.lineClearParticle = 0xEBCD;
            colors.levelUpParticle = 0xFEF9;
            break;

        default:
            // Default to classic theme
            return getThemeColors(TetrisTheme::CLASSIC);
    }

    return colors;
}

// ========================================================================
// UTILITY METHODS
// ========================================================================

TetrominoType TetrisGame::getRandomPieceType() {
    int random = pieceDist(rng);
    return static_cast<TetrominoType>(random);
}

Tetromino TetrisGame::createPiece(TetrominoType type) {
    Tetromino piece;
    piece.type = type;
    piece.shape = SHAPES[static_cast<int>(type)];
    piece.position = Position(config.boardWidth / 2 - 2, 0);
    piece.rotation = 0;
    piece.color = DEFAULT_COLORS[static_cast<int>(type)];

    return piece;
}

Position TetrisGame::getGhostPiecePosition() const {
    Position ghostPos = currentPiece.position;

    while (isValidMove(currentPiece, ghostPos.x, ghostPos.y + 1)) {
        ghostPos.y++;
    }

    return ghostPos;
}

bool TetrisGame::canRotate(const Tetromino& piece, bool clockwise) {
    Tetromino tempPiece = piece;
    tempPiece.rotate();
    return isValidMove(tempPiece, 0, 0);
}

void TetrisGame::updateScore(int linesCleared) {
    int points = calculateScore(linesCleared, scoreData.level);
    scoreData.score += points;
    scoreData.lines += linesCleared;

    // Track line clear types
    switch (linesCleared) {
        case 1: scoreData.singles++; break;
        case 2: scoreData.doubles++; break;
        case 3: scoreData.triples++; break;
        case 4: scoreData.tetris++; break;
    }

    updateLevel();
}

int TetrisGame::calculateScore(int linesCleared, int level) {
    const int baseScores[] = {0, 100, 300, 500, 800};
    return baseScores[linesCleared] * level;
}

void TetrisGame::saveHighScore() {
    if (isNewHighScore()) {
        // Store high score in game manager
        auto& gameManager = HiveEngine::GameManager::getInstance();
        gameManager.setSharedMemory(HIGH_SCORE_KEY,
                                   String(scoreData.score).c_str(),
                                   "tetris");
    }
}

int TetrisGame::getHighScore() const {
    auto& gameManager = HiveEngine::GameManager::getInstance();
    String highScoreStr = gameManager.getSharedMemory(HIGH_SCORE_KEY).c_str();
    return highScoreStr.toInt();
}

bool TetrisGame::isNewHighScore() const {
    return scoreData.score > getHighScore();
}

float TetrisGame::lerp(float start, float end, float t) {
    return start + (end - start) * t;
}

uint16_t TetrisGame::interpolateColor(uint16_t color1, uint16_t color2, float t) {
    // Extract RGB565 components
    uint8_t r1 = (color1 >> 11) & 0x1F;
    uint8_t g1 = (color1 >> 5) & 0x3F;
    uint8_t b1 = color1 & 0x1F;

    uint8_t r2 = (color2 >> 11) & 0x1F;
    uint8_t g2 = (color2 >> 5) & 0x3F;
    uint8_t b2 = color2 & 0x1F;

    // Interpolate
    uint8_t r = static_cast<uint8_t>(r1 + (r2 - r1) * t);
    uint8_t g = static_cast<uint8_t>(g1 + (g2 - g1) * t);
    uint8_t b = static_cast<uint8_t>(b1 + (b2 - b1) * t);

    // Recombine
    return (r << 11) | (g << 5) | b;
}

Position TetrisGame::screenToGrid(int screenX, int screenY) const {
    int gridX = static_cast<int>((screenX - boardOffsetX) / cellSize);
    int gridY = static_cast<int>((screenY - boardOffsetY) / cellSize);

    return Position(gridX, gridY);
}

void TetrisGame::gridToScreen(int gridX, int gridY, int& screenX, int& screenY) const {
    screenX = static_cast<int>(boardOffsetX + gridX * cellSize);
    screenY = static_cast<int>(boardOffsetY + gridY * cellSize);
}

// ========================================================================
// TETROMINO METHODS
// ========================================================================

void Tetromino::rotate() {
    rotation = (rotation + 1) % 4;
}

std::array<std::array<int, 4>, 4> Tetromino::getRotatedShape() const {
    std::array<std::array<int, 4>, 4> result = shape;

    for (int i = 0; i < rotation; i++) {
        std::array<std::array<int, 4>, 4> temp = result;

        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                result[x][3 - y] = temp[y][x];
            }
        }
    }

    return result;
}

// ========================================================================
// SMOOTH POSITION METHODS
// ========================================================================

void SmoothPosition::setGridPosition(const Position& pos, float cellSize) {
    gridPos = pos;
    targetX = pos.x * cellSize;
    targetY = pos.y * cellSize;

    if (displayX == 0 && displayY == 0) {
        displayX = targetX;
        displayY = targetY;
    }

    isAnimating = (abs(displayX - targetX) > 0.1f || abs(displayY - targetY) > 0.1f);
}

void SmoothPosition::update(float deltaTime) {
    if (!isAnimating) return;

    float speed = interpolationSpeed * deltaTime;

    if (abs(displayX - targetX) > speed) {
        displayX += (targetX > displayX) ? speed : -speed;
    } else {
        displayX = targetX;
    }

    if (abs(displayY - targetY) > speed) {
        displayY += (targetY > displayY) ? speed : -speed;
    } else {
        displayY = targetY;
    }

    isAnimating = (abs(displayX - targetX) > 0.1f || abs(displayY - targetY) > 0.1f);
}

void SmoothPosition::snapToTarget() {
    displayX = targetX;
    displayY = targetY;
    isAnimating = false;
}

// ========================================================================
// SCORE DATA METHODS
// ========================================================================

void ScoreData::addLines(int lineCount) {
    lines += lineCount;
    updateLevel();
}

void ScoreData::updateLevel() {
    level = (lines / linesPerLevel) + 1;
}

float ScoreData::getCurrentDropSpeed() const {
    return std::max(0.1f, dropSpeed - (level - 1) * speedIncrement);
}

// ========================================================================
// ANIMATION METHODS
// ========================================================================

void LineClearAnimation::update(float deltaTime) {
    progress += deltaTime / duration;
    if (progress > 1.0f) {
        progress = 1.0f;
    }
}

// ========================================================================
// PUBLIC TETRIS-SPECIFIC METHODS
// ========================================================================

void TetrisGame::setControlScheme(TetrisControlScheme scheme) {
    config.controlScheme = scheme;
}

void TetrisGame::setTheme(TetrisTheme theme) {
    applyTheme(theme);
}

void TetrisGame::togglePause() {
    if (gameState == TetrisGameState::PLAYING) {
        gameState = TetrisGameState::PAUSED;
    } else if (gameState == TetrisGameState::PAUSED) {
        gameState = TetrisGameState::PLAYING;
    }
}

void TetrisGame::startNewGame() {
    resetGame();
    gameState = TetrisGameState::PLAYING;
    gameStartTime = millis();
}

std::vector<TetrisTheme> TetrisGame::getAvailableThemes() const {
    return {
        TetrisTheme::CLASSIC,
        TetrisTheme::NEON,
        TetrisTheme::PASTEL,
        TetrisTheme::MONOCHROME,
        TetrisTheme::RETRO,
        TetrisTheme::OCEAN,
        TetrisTheme::FIRE,
        TetrisTheme::GALAXY
    };
}

std::string TetrisGame::getThemeName(TetrisTheme theme) const {
    switch (theme) {
        case TetrisTheme::CLASSIC: return "Classic";
        case TetrisTheme::NEON: return "Neon";
        case TetrisTheme::PASTEL: return "Pastel";
        case TetrisTheme::MONOCHROME: return "Monochrome";
        case TetrisTheme::RETRO: return "Retro";
        case TetrisTheme::OCEAN: return "Ocean";
        case TetrisTheme::FIRE: return "Fire";
        case TetrisTheme::GALAXY: return "Galaxy";
        default: return "Unknown";
    }
}

std::vector<TetrisControlScheme> TetrisGame::getAvailableControlSchemes() const {
    return {
        TetrisControlScheme::TOUCH_PRIMARY,
        TetrisControlScheme::BUTTONS_PRIMARY,
        TetrisControlScheme::HYBRID,
        TetrisControlScheme::GESTURE_HEAVY
    };
}

std::string TetrisGame::getControlSchemeName(TetrisControlScheme scheme) const {
    switch (scheme) {
        case TetrisControlScheme::TOUCH_PRIMARY: return "Touch Primary";
        case TetrisControlScheme::BUTTONS_PRIMARY: return "Buttons Primary";
        case TetrisControlScheme::HYBRID: return "Hybrid";
        case TetrisControlScheme::GESTURE_HEAVY: return "Gesture Heavy";
        default: return "Unknown";
    }
}

std::string TetrisGame::getPerformanceInfo() const {
    return "FPS: " + String(currentFPS, 1) +
           " | Memory: " + String(getMemoryUsage()) +
           " | State: " + String(static_cast<int>(gameState));
}

void TetrisGame::setDebugEnabled(bool enabled) {
    debugEnabled = enabled;
}

// ========================================================================
// BUTTON HANDLERS
// ========================================================================

void TetrisGame::onButtonA() {
    if (gameState == TetrisGameState::PLAYING) {
        movePiece(-1, 0); // Move left
    } else if (gameState == TetrisGameState::MENU ||
               gameState == TetrisGameState::GAME_OVER) {
        startNewGame();
    } else if (gameState == TetrisGameState::PAUSED) {
        togglePause();
    }
}

void TetrisGame::onButtonB() {
    if (gameState == TetrisGameState::PLAYING) {
        rotatePiece(true); // Rotate
    } else if (gameState == TetrisGameState::MENU ||
               gameState == TetrisGameState::GAME_OVER) {
        startNewGame();
    } else if (gameState == TetrisGameState::PAUSED) {
        togglePause();
    }
}

void TetrisGame::onButtonC() {
    if (gameState == TetrisGameState::PLAYING) {
        movePiece(0, 1); // Soft drop
    } else if (gameState == TetrisGameState::MENU ||
               gameState == TetrisGameState::GAME_OVER) {
        startNewGame();
    } else if (gameState == TetrisGameState::PAUSED) {
        togglePause();
    }
}

void TetrisGame::processInputEvent(const InputEvent& event) {
    lastInputEvent = event;
    inputProcessed = false;
    lastInputTime = millis();

    switch (event.type) {
        case InputEventType::TOUCH_DOWN:
            processTouchDown(event);
            break;

        case InputEventType::TOUCH_UP:
            processTouchUp(event);
            break;

        case InputEventType::TOUCH_MOVE:
            processTouchMove(event);
            break;

        case InputEventType::SWIPE:
            processSwipeGesture(event);
            break;

        case InputEventType::LONG_PRESS:
            processLongPress(event);
            break;

        case InputEventType::BUTTON_PRESS:
            processButtonPress(event);
            break;

        default:
            break;
    }
}

} // namespace HiveGames