/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    TIC TAC TOE GAME - ENGINE INTEGRATION                  ║
 * ║                     IGame-Compliant Implementation                         ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation of TicTacToeGame using unified engine components           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "games/TicTacToeGame.h"
#include <algorithm>
#include <cmath>

// Static constants for difficulty names
static const char* DIFFICULTY_NAMES[] = {"2P", "EASY", "MED", "HARD"};

// ============================================================================
// CONSTRUCTOR / DESTRUCTOR
// ============================================================================

TicTacToeGame::TicTacToeGame()
    : particleSystem(nullptr)
    , themeManager(nullptr)
    , animationFramework(nullptr)
    , renderBuffer(nullptr)
    , currentPlayer(PLAYER_X)
    , gameState(STATE_SPLASH)
    , difficulty(AI_OFF)
    , splashTimer(0.0f)
    , gridPulse(0.0f)
    , celebrationTimer(0.0f)
    , lastFrameTime(0)
    , deltaTime(0.0f)
    , winAnimationId(-1)
    , soundEnabled(true)
    , hapticEnabled(true) {

    // Initialize board
    resetBoard();

    // Initialize animation IDs
    for (int i = 0; i < 9; i++) {
        pieceAnimations[i] = -1;
    }
    splashAnimations[0] = splashAnimations[1] = -1;

    // Initialize win line
    for (int i = 0; i < 3; i++) {
        winLine[i][0] = -1;
        winLine[i][1] = -1;
    }
}

TicTacToeGame::~TicTacToeGame() {
    cleanup();
}

// ============================================================================
// IGame INTERFACE IMPLEMENTATION
// ============================================================================

bool TicTacToeGame::initialize() {
    try {
        // Initialize engine components
        initializeEngineComponents();

        // Apply default configuration
        soundEnabled = gameConfig.boolSettings.count("soundEnabled") ?
                      gameConfig.boolSettings.at("soundEnabled") : true;
        hapticEnabled = gameConfig.boolSettings.count("hapticEnabled") ?
                       gameConfig.boolSettings.at("hapticEnabled") : true;

        // Apply theme
        applyCurrentTheme();

        // Start splash animations
        startSplashAnimations();

        lastFrameTime = millis();

        return true;
    } catch (...) {
        return false;
    }
}

void TicTacToeGame::update(float deltaTime) {
    // Update internal delta time
    this->deltaTime = deltaTime;

    // Update timers
    gridPulse += deltaTime * 2.0f;
    if (gridPulse > 6.28f) gridPulse -= 6.28f;

    if (gameState == STATE_SPLASH) {
        splashTimer += deltaTime;
    }

    if (gameState == STATE_WIN || gameState == STATE_DRAW) {
        celebrationTimer += deltaTime;
    }

    // Update engine components
    if (particleSystem) {
        particleSystem->update(deltaTime);
    }

    if (themeManager) {
        themeManager->update(millis());
    }

    if (animationFramework) {
        animationFramework->update(deltaTime);
    }

    // Handle AI moves
    if (gameState == STATE_PLAYING && difficulty != AI_OFF && currentPlayer == PLAYER_O) {
        static float aiDelay = 0.0f;
        aiDelay += deltaTime;
        if (aiDelay >= 0.4f) { // 400ms delay
            aiMove();
            aiDelay = 0.0f;
        }
    }
}

void TicTacToeGame::render() {
    if (!renderBuffer) return;

    // Render based on game state
    if (gameState == STATE_SPLASH) {
        drawSplash();
    } else {
        renderFrame();
    }

    // Push buffer to display
    renderBuffer->pushSprite(0, 0);
}

void TicTacToeGame::handleInput() {
    handleButtonInput();
    handleTouchInput();
}

void TicTacToeGame::pause() {
    // Pause all animations
    if (animationFramework) {
        for (int i = 0; i < 9; i++) {
            if (pieceAnimations[i] >= 0) {
                animationFramework->pauseAnimation(pieceAnimations[i]);
            }
        }
        if (winAnimationId >= 0) {
            animationFramework->pauseAnimation(winAnimationId);
        }
    }
}

void TicTacToeGame::resume() {
    // Resume all animations
    if (animationFramework) {
        for (int i = 0; i < 9; i++) {
            if (pieceAnimations[i] >= 0) {
                animationFramework->resumeAnimation(pieceAnimations[i]);
            }
        }
        if (winAnimationId >= 0) {
            animationFramework->resumeAnimation(winAnimationId);
        }
    }
}

void TicTacToeGame::cleanup() {
    // Stop all animations
    stopAllAnimations();

    // Clean up engine components
    particleSystem.reset();
    themeManager.reset();
    animationFramework.reset();
    renderBuffer.reset();
}

HiveEngine::GameMetadata TicTacToeGame::getMetadata() const {
    HiveEngine::GameMetadata meta;
    meta.id = "tictactoe-aaa";
    meta.name = "Tic-Tac-Toe AAA Edition";
    meta.description = "Premium Tic-Tac-Toe with particle effects, themes, and AI";
    meta.version = "1.0.0";
    meta.author = "Hive Engine Studios";
    meta.memoryRequirement = getMemoryUsage();
    meta.requiresNetwork = false;
    meta.dependencies = {};
    return meta;
}

uint32_t TicTacToeGame::getMemoryUsage() const {
    uint32_t usage = sizeof(*this);
    if (particleSystem) usage += particleSystem->getMaxParticles() * sizeof(Particle);
    if (renderBuffer) usage += DisplayConfig::SCREEN_WIDTH * DisplayConfig::SCREEN_HEIGHT * 2; // RGB565
    return usage;
}

void TicTacToeGame::applyConfig(const HiveEngine::GameConfig& config) {
    gameConfig = config;

    // Apply settings
    if (config.boolSettings.count("soundEnabled")) {
        soundEnabled = config.boolSettings.at("soundEnabled");
    }
    if (config.boolSettings.count("hapticEnabled")) {
        hapticEnabled = config.boolSettings.at("hapticEnabled");
    }
}

HiveEngine::GameConfig TicTacToeGame::getConfig() const {
    HiveEngine::GameConfig config = gameConfig;
    config.boolSettings["soundEnabled"] = soundEnabled;
    config.boolSettings["hapticEnabled"] = hapticEnabled;
    config.gameId = "tictactoe-aaa";
    return config;
}

// ============================================================================
// CORE GAME LOGIC
// ============================================================================

void TicTacToeGame::initializeEngineComponents() {
    // Initialize render buffer
    renderBuffer = std::make_unique<TFT_eSprite>(&M5.Lcd);
    renderBuffer->createSprite(DisplayConfig::SCREEN_WIDTH, DisplayConfig::SCREEN_HEIGHT);
    renderBuffer->setSwapBytes(true);

    // Initialize engine components
    particleSystem = std::make_unique<ParticleSystem>(80);
    particleSystem->begin();

    themeManager = std::make_unique<ThemeManager>();
    themeManager->begin();
    themeManager->setTheme(ThemeManager::THEME_NEON);

    animationFramework = std::make_unique<AnimationFramework>();
    animationFramework->begin();
}

void TicTacToeGame::resetBoard() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = EMPTY;
        }
    }

    for (int i = 0; i < 3; i++) {
        winLine[i][0] = -1;
        winLine[i][1] = -1;
    }

    currentPlayer = PLAYER_X;
    celebrationTimer = 0.0f;

    // Clear animations
    stopAllAnimations();
}

bool TicTacToeGame::makeMove(int row, int col) {
    if (board[row][col] != EMPTY || gameState != STATE_PLAYING) {
        return false;
    }

    board[row][col] = currentPlayer;

    // Start animation
    startPieceAnimation(row, col, currentPlayer);

    // Spawn effects
    spawnMoveEffect(row, col);

    // Play feedback
    if (hapticEnabled) hapticBump();
    if (soundEnabled) playPlaceSound();

    // Check for winner
    int result = checkWinner();

    if (result == 1) {
        stats.scoreX++;
        stats.gamesPlayed++;
        gameState = STATE_WIN;
        startWinAnimation();
        if (hapticEnabled) hapticWin();
        if (soundEnabled) playWinSound();
        return true;
    } else if (result == 2) {
        stats.scoreO++;
        stats.gamesPlayed++;
        gameState = STATE_WIN;
        startWinAnimation();
        if (hapticEnabled) hapticWin();
        if (soundEnabled) playWinSound();
        return true;
    } else if (isBoardFull()) {
        stats.draws++;
        stats.gamesPlayed++;
        gameState = STATE_DRAW;
        celebrationTimer = 0.0f;
        return true;
    }

    // Switch player
    currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;

    return true;
}

int TicTacToeGame::checkWinner() {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != EMPTY &&
            board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            winLine[0][0] = i; winLine[0][1] = 0;
            winLine[1][0] = i; winLine[1][1] = 1;
            winLine[2][0] = i; winLine[2][1] = 2;
            return board[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] != EMPTY &&
            board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            winLine[0][0] = 0; winLine[0][1] = j;
            winLine[1][0] = 1; winLine[1][1] = j;
            winLine[2][0] = 2; winLine[2][1] = j;
            return board[0][j];
        }
    }

    // Check diagonals
    if (board[0][0] != EMPTY &&
        board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        winLine[0][0] = 0; winLine[0][1] = 0;
        winLine[1][0] = 1; winLine[1][1] = 1;
        winLine[2][0] = 2; winLine[2][1] = 2;
        return board[0][0];
    }

    if (board[0][2] != EMPTY &&
        board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        winLine[0][0] = 0; winLine[0][1] = 2;
        winLine[1][0] = 1; winLine[1][1] = 1;
        winLine[2][0] = 2; winLine[2][1] = 0;
        return board[0][2];
    }

    return 0;
}

bool TicTacToeGame::isBoardFull() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) return false;
        }
    }
    return true;
}

// ============================================================================
// RENDERING SYSTEM
// ============================================================================

void TicTacToeGame::renderFrame() {
    drawBackground();
    drawGrid();
    drawPieces();

    if (particleSystem) {
        particleSystem->render(*renderBuffer, getCurrentTheme().bgTop);
    }

    if (gameState == STATE_WIN) {
        drawCelebration();
    }

    drawUI();
}

void TicTacToeGame::drawBackground() {
    const ThemePalette& theme = getCurrentTheme();

    // Gradient background
    for (int y = 0; y < DisplayConfig::SCREEN_HEIGHT; y++) {
        float ratio = (float)y / DisplayConfig::SCREEN_HEIGHT;
        uint16_t color = ThemeManager::blendColors(theme.bgTop, theme.bgBottom, ratio);
        renderBuffer->drawFastHLine(0, y, DisplayConfig::SCREEN_WIDTH, color);
    }
}

void TicTacToeGame::drawGrid() {
    const ThemePalette& theme = getCurrentTheme();

    float pulse = (sin(gridPulse) + 1.0f) / 2.0f; // 0 to 1
    uint16_t gridColor = ThemeManager::blendColors(theme.gridColor, theme.gridGlow, pulse * 0.3f);

    // Draw vertical lines
    for (int i = 1; i < 3; i++) {
        int x = DisplayConfig::GRID_OFFSET_X + i * DisplayConfig::CELL_SIZE;

        // Glow effect
        for (int g = 3; g >= 0; g--) {
            uint16_t glowColor = ThemeManager::blendColors(theme.bgTop, theme.gridGlow, (3 - g) * 0.1f * pulse);
            renderBuffer->drawLine(x - g, DisplayConfig::GRID_OFFSET_Y,
                                  x - g, DisplayConfig::GRID_OFFSET_Y + DisplayConfig::GRID_SIZE, glowColor);
            renderBuffer->drawLine(x + g, DisplayConfig::GRID_OFFSET_Y,
                                  x + g, DisplayConfig::GRID_OFFSET_Y + DisplayConfig::GRID_SIZE, glowColor);
        }

        // Core line
        renderBuffer->drawLine(x, DisplayConfig::GRID_OFFSET_Y,
                              x, DisplayConfig::GRID_OFFSET_Y + DisplayConfig::GRID_SIZE, gridColor);
    }

    // Draw horizontal lines
    for (int i = 1; i < 3; i++) {
        int y = DisplayConfig::GRID_OFFSET_Y + i * DisplayConfig::CELL_SIZE;

        // Glow effect
        for (int g = 3; g >= 0; g--) {
            uint16_t glowColor = ThemeManager::blendColors(theme.bgTop, theme.gridGlow, (3 - g) * 0.1f * pulse);
            renderBuffer->drawLine(DisplayConfig::GRID_OFFSET_X, y - g,
                                  DisplayConfig::GRID_OFFSET_X + DisplayConfig::GRID_SIZE, y - g, glowColor);
            renderBuffer->drawLine(DisplayConfig::GRID_OFFSET_X, y + g,
                                  DisplayConfig::GRID_OFFSET_X + DisplayConfig::GRID_SIZE, y + g, glowColor);
        }

        // Core line
        renderBuffer->drawLine(DisplayConfig::GRID_OFFSET_X, y,
                              DisplayConfig::GRID_OFFSET_X + DisplayConfig::GRID_SIZE, y, gridColor);
    }
}

void TicTacToeGame::drawPieces() {
    const ThemePalette& theme = getCurrentTheme();

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (board[row][col] == EMPTY) continue;

            int cx = DisplayConfig::GRID_OFFSET_X + col * DisplayConfig::CELL_SIZE + DisplayConfig::CELL_SIZE / 2;
            int cy = DisplayConfig::GRID_OFFSET_Y + row * DisplayConfig::CELL_SIZE + DisplayConfig::CELL_SIZE / 2;
            int size = DisplayConfig::CELL_SIZE / 2 - 8;

            // Get animation scale if active
            float scale = 1.0f;
            int animIndex = row * 3 + col;
            if (pieceAnimations[animIndex] >= 0 && animationFramework) {
                float progress = animationFramework->getAnimationProgress(pieceAnimations[animIndex]);
                if (progress >= 0.0f && progress <= 1.0f) {
                    scale = easeOutBack(progress);
                }
            }

            // Check if this is a winning piece
            bool isWinningPiece = false;
            if (gameState == STATE_WIN) {
                for (int w = 0; w < 3; w++) {
                    if (winLine[w][0] == row && winLine[w][1] == col) {
                        isWinningPiece = true;
                        break;
                    }
                }
            }

            int scaledSize = (int)(size * scale);

            if (board[row][col] == PLAYER_X) {
                uint16_t color = isWinningPiece ? theme.winColor : theme.xColor;
                uint16_t glow = isWinningPiece ? theme.winColor : theme.xGlow;
                float intensity = isWinningPiece ? (0.8f + sin(gridPulse * 3) * 0.2f) : 1.0f;
                drawGlowX(cx, cy, scaledSize, color, glow, intensity);
            } else {
                uint16_t color = isWinningPiece ? theme.winColor : theme.oColor;
                uint16_t glow = isWinningPiece ? theme.winColor : theme.oGlow;
                float intensity = isWinningPiece ? (0.8f + sin(gridPulse * 3) * 0.2f) : 1.0f;
                drawGlowO(cx, cy, scaledSize, color, glow, intensity);
            }
        }
    }
}

void TicTacToeGame::drawGlowX(int cx, int cy, int size, uint16_t color, uint16_t glow, float intensity) {
    const ThemePalette& theme = getCurrentTheme();

    // Draw glow layers
    for (int g = 6; g >= 0; g--) {
        float glowAlpha = (6 - g) / 6.0f * 0.3f * intensity;
        uint16_t glowColor = ThemeManager::blendColors(theme.bgTop, glow, glowAlpha);

        int offset = size + g * 2;
        renderBuffer->drawLine(cx - offset, cy - offset, cx + offset, cy + offset, glowColor);
        renderBuffer->drawLine(cx + offset, cy - offset, cx - offset, cy + offset, glowColor);
    }

    // Draw main X
    for (int w = -2; w <= 2; w++) {
        renderBuffer->drawLine(cx - size + w, cy - size, cx + size + w, cy + size, color);
        renderBuffer->drawLine(cx + size + w, cy - size, cx - size + w, cy + size, color);
    }
}

void TicTacToeGame::drawGlowO(int cx, int cy, int size, uint16_t color, uint16_t glow, float intensity) {
    const ThemePalette& theme = getCurrentTheme();

    // Draw glow layers
    for (int g = 6; g >= 0; g--) {
        float glowAlpha = (6 - g) / 6.0f * 0.25f * intensity;
        uint16_t glowColor = ThemeManager::blendColors(theme.bgTop, glow, glowAlpha);
        renderBuffer->drawCircle(cx, cy, size + g * 2, glowColor);
    }

    // Draw main O with thickness
    for (int r = size - 3; r <= size + 3; r++) {
        renderBuffer->drawCircle(cx, cy, r, color);
    }
}

void TicTacToeGame::drawUI() {
    const ThemePalette& theme = getCurrentTheme();

    // Status bar background
    renderBuffer->fillRect(0, 0, DisplayConfig::SCREEN_WIDTH, DisplayConfig::STATUS_HEIGHT - 5,
                          ThemeManager::blendColors(theme.bgTop, TFT_BLACK, 0.3f));

    // Current player / Status
    String status;
    uint16_t statusColor = theme.textColor;

    if (gameState == STATE_PLAYING) {
        if (currentPlayer == PLAYER_X) {
            status = "X's TURN";
            statusColor = theme.xColor;
        } else {
            if (difficulty == AI_OFF) {
                status = "O's TURN";
            } else {
                status = "AI THINKING";
            }
            statusColor = theme.oColor;
        }
    } else if (gameState == STATE_WIN) {
        CellState winner = board[winLine[0][0]][winLine[0][1]];
        if (winner == PLAYER_X) {
            status = "X WINS!";
        } else {
            status = (difficulty != AI_OFF) ? "AI WINS!" : "O WINS!";
        }
        statusColor = theme.winColor;
    } else if (gameState == STATE_DRAW) {
        status = "DRAW!";
        statusColor = theme.accentColor;
    }

    // Pulsing effect for status
    float pulse = (sin(gridPulse * 2) + 1.0f) / 2.0f;
    statusColor = ThemeManager::blendColors(statusColor, theme.textColor, pulse * 0.2f);

    renderBuffer->setTextColor(statusColor);
    renderBuffer->setTextSize(2);
    int statusWidth = status.length() * 12;
    renderBuffer->drawString(status, (DisplayConfig::SCREEN_WIDTH - statusWidth) / 2, 8);

    // Score display
    renderBuffer->setTextSize(1);
    renderBuffer->setTextColor(theme.xColor);
    renderBuffer->drawString("X:" + String(stats.scoreX), 10, 12);

    renderBuffer->setTextColor(theme.oColor);
    renderBuffer->drawString("O:" + String(stats.scoreO), DisplayConfig::SCREEN_WIDTH - 40, 12);

    // Footer - Button labels
    int footerY = DisplayConfig::SCREEN_HEIGHT - DisplayConfig::FOOTER_HEIGHT + 5;
    renderBuffer->fillRect(0, DisplayConfig::SCREEN_HEIGHT - DisplayConfig::FOOTER_HEIGHT,
                          DisplayConfig::SCREEN_WIDTH, DisplayConfig::FOOTER_HEIGHT,
                          ThemeManager::blendColors(theme.bgBottom, TFT_BLACK, 0.3f));

    renderBuffer->setTextSize(1);
    renderBuffer->setTextColor(theme.accentColor);

    // Button A
    renderBuffer->drawString("RESET", 40, footerY);

    // Button B - Difficulty with color
    uint16_t diffColors[] = {theme.textColor, TFT_GREEN, TFT_YELLOW, TFT_RED};
    renderBuffer->setTextColor(diffColors[difficulty]);
    renderBuffer->drawString(DIFFICULTY_NAMES[difficulty], 145, footerY);

    // Button C - Theme
    renderBuffer->setTextColor(theme.accentColor);
    renderBuffer->drawString(theme.name, 235, footerY);
}

void TicTacToeGame::drawSplash() {
    const ThemePalette& theme = getCurrentTheme();

    // Animated background
    drawBackground();

    // Title with glow effect
    float pulse = (sin(splashTimer * 3) + 1.0f) / 2.0f;

    // Draw animated X and O using animation framework
    float bounceX = easeOutElastic(std::min(splashTimer / 1.5f, 1.0f));
    float bounceO = easeOutElastic(std::min((splashTimer - 0.2f) / 1.5f, 1.0f));

    int xPos = 100;
    int oPos = 220;
    int yPos = 100;
    int size = (int)(30 * std::max(bounceX, bounceO));

    drawGlowX(xPos, yPos, (int)(size * bounceX), theme.xColor, theme.xGlow, pulse);
    drawGlowO(oPos, yPos, (int)(size * bounceO), theme.oColor, theme.oGlow, pulse);

    // Title text
    renderBuffer->setTextColor(theme.textColor);
    renderBuffer->setTextSize(2);
    renderBuffer->drawString("TIC TAC TOE", 75, 150);

    renderBuffer->setTextSize(1);
    renderBuffer->setTextColor(ThemeManager::blendColors(theme.textColor, theme.bgTop, 0.3f));
    renderBuffer->drawString("AAA EDITION", 115, 175);

    // Tap to start (fade in)
    if (splashTimer > 1.5f) {
        float alpha = std::min((splashTimer - 1.5f) / 0.5f, 1.0f);
        uint16_t textColor = ThemeManager::blendColors(theme.bgTop, theme.accentColor, alpha * pulse);
        renderBuffer->setTextColor(textColor);
        renderBuffer->drawString("TAP TO START", 110, 200);
    }

    // Spawn particles during splash
    if (random(100) < 10 && particleSystem) {
        int x = random(DisplayConfig::SCREEN_WIDTH);
        int y = random(DisplayConfig::SCREEN_HEIGHT);
        ParticleConfig trailConfig = ParticleSystem::getDefaultTrailConfig();
        trailConfig.color = theme.accentColor;
        particleSystem->spawnTrail(x, y, trailConfig, 1);
    }

    if (particleSystem) {
        particleSystem->render(*renderBuffer, theme.bgTop);
    }
}

void TicTacToeGame::drawCelebration() {
    const ThemePalette& theme = getCurrentTheme();

    // Spawn celebration particles
    if (celebrationTimer < 2.0f && random(100) < 30 && particleSystem) {
        int x = random(DisplayConfig::GRID_OFFSET_X, DisplayConfig::GRID_OFFSET_X + DisplayConfig::GRID_SIZE);
        int y = random(DisplayConfig::GRID_OFFSET_Y, DisplayConfig::GRID_OFFSET_Y + DisplayConfig::GRID_SIZE);
        ParticleConfig explosionConfig = ParticleSystem::getDefaultExplosionConfig();
        explosionConfig.color = theme.winColor;
        particleSystem->spawnExplosion(x, y, explosionConfig, 5);
    }
}

// ============================================================================
// INPUT HANDLING
// ============================================================================

void TicTacToeGame::handleInput() {
    // This method is required by IGame interface but actual handling is done in specific methods
    handleButtonInput();
    handleTouchInput();
}

void TicTacToeGame::handleButtonInput() {
    M5.update();

    // Button A: Reset / Back
    if (M5.BtnA.wasPressed()) {
        if (hapticEnabled) hapticBump();
        if (soundEnabled) playClickSound();

        if (gameState == STATE_WIN || gameState == STATE_DRAW) {
            resetBoard();
            gameState = STATE_PLAYING;
        } else if (gameState == STATE_PLAYING) {
            resetBoard();
        } else if (gameState == STATE_SPLASH) {
            gameState = STATE_PLAYING;
            resetBoard();
        }
    }

    // Button B: Cycle AI difficulty
    if (M5.BtnB.wasPressed()) {
        if (hapticEnabled) hapticBump();
        if (soundEnabled) playClickSound();

        difficulty = (Difficulty)((difficulty + 1) % 4);
        if (gameState == STATE_SPLASH) {
            gameState = STATE_PLAYING;
            resetBoard();
        }
    }

    // Button C: Cycle theme
    if (M5.BtnC.wasPressed()) {
        if (hapticEnabled) hapticBump();
        if (soundEnabled) playClickSound();

        if (themeManager) {
            themeManager->nextTheme(true);
        }
    }
}

void TicTacToeGame::handleTouchInput() {
    // Touch handling for game moves
    if (M5.Touch.ispressed() && gameState == STATE_PLAYING) {
        TouchPoint_t pos = M5.Touch.getPressPoint();

        // Check if touch is within grid
        if (pos.x >= DisplayConfig::GRID_OFFSET_X &&
            pos.x < DisplayConfig::GRID_OFFSET_X + DisplayConfig::GRID_SIZE &&
            pos.y >= DisplayConfig::GRID_OFFSET_Y &&
            pos.y < DisplayConfig::GRID_OFFSET_Y + DisplayConfig::GRID_SIZE) {

            int col = (pos.x - DisplayConfig::GRID_OFFSET_X) / DisplayConfig::CELL_SIZE;
            int row = (pos.y - DisplayConfig::GRID_OFFSET_Y) / DisplayConfig::CELL_SIZE;

            row = constrain(row, 0, 2);
            col = constrain(col, 0, 2);

            if (board[row][col] == EMPTY) {
                if (makeMove(row, col)) {
                    delay(200); // Debounce
                }
            }
        }
    }

    // Tap to continue after splash
    if (gameState == STATE_SPLASH && splashTimer > 1.5f && M5.Touch.ispressed()) {
        gameState = STATE_PLAYING;
        resetBoard();
        delay(200);
    }

    // Tap to restart after game end
    if ((gameState == STATE_WIN || gameState == STATE_DRAW) && celebrationTimer > 2.0f) {
        if (M5.Touch.ispressed()) {
            resetBoard();
            gameState = STATE_PLAYING;
            delay(200);
        }
    }
}

// ============================================================================
// AI SYSTEM
// ============================================================================

void TicTacToeGame::aiMove() {
    switch (difficulty) {
        case AI_EASY:
            aiMoveEasy();
            break;
        case AI_MEDIUM:
            aiMoveMedium();
            break;
        case AI_HARD:
            aiMoveHard();
            break;
        default:
            break;
    }
}

void TicTacToeGame::aiMoveEasy() {
    // Random move
    int emptyCells[9][2];
    int count = 0;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                emptyCells[count][0] = i;
                emptyCells[count][1] = j;
                count++;
            }
        }
    }

    if (count > 0) {
        int idx = random(count);
        makeMove(emptyCells[idx][0], emptyCells[idx][1]);
    }
}

void TicTacToeGame::aiMoveMedium() {
    int emptyCells[9][2];
    int count = 0;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                emptyCells[count][0] = i;
                emptyCells[count][1] = j;
                count++;
            }
        }
    }

    if (count == 0) return;

    // Check for winning move
    for (int i = 0; i < count; i++) {
        int r = emptyCells[i][0];
        int c = emptyCells[i][1];
        board[r][c] = PLAYER_O;
        if (checkWinner() == PLAYER_O) {
            // Reset check state
            for (int w = 0; w < 3; w++) { winLine[w][0] = -1; winLine[w][1] = -1; }
            board[r][c] = EMPTY;
            makeMove(r, c);
            return;
        }
        for (int w = 0; w < 3; w++) { winLine[w][0] = -1; winLine[w][1] = -1; }
        board[r][c] = EMPTY;
    }

    // Check for blocking move
    for (int i = 0; i < count; i++) {
        int r = emptyCells[i][0];
        int c = emptyCells[i][1];
        board[r][c] = PLAYER_X;
        if (checkWinner() == PLAYER_X) {
            for (int w = 0; w < 3; w++) { winLine[w][0] = -1; winLine[w][1] = -1; }
            board[r][c] = EMPTY;
            makeMove(r, c);
            return;
        }
        for (int w = 0; w < 3; w++) { winLine[w][0] = -1; winLine[w][1] = -1; }
        board[r][c] = EMPTY;
    }

    // 60% random, 40% optimal
    if (random(100) < 60) {
        int idx = random(count);
        makeMove(emptyCells[idx][0], emptyCells[idx][1]);
    } else {
        aiMoveHard();
    }
}

void TicTacToeGame::aiMoveHard() {
    int bestScore = -1000;
    int bestRow = -1;
    int bestCol = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER_O;
                int score = minimax(false, 0);
                board[i][j] = EMPTY;

                if (score > bestScore) {
                    bestScore = score;
                    bestRow = i;
                    bestCol = j;
                }
            }
        }
    }

    if (bestRow >= 0 && bestCol >= 0) {
        makeMove(bestRow, bestCol);
    }
}

int TicTacToeGame::minimax(bool isMaximizing, int depth) {
    int result = checkWinner();
    for (int w = 0; w < 3; w++) { winLine[w][0] = -1; winLine[w][1] = -1; }

    if (result == PLAYER_O) return 10 - depth;
    if (result == PLAYER_X) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_O;
                    int score = minimax(false, depth + 1);
                    board[i][j] = EMPTY;
                    bestScore = std::max(bestScore, score);
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_X;
                    int score = minimax(true, depth + 1);
                    board[i][j] = EMPTY;
                    bestScore = std::min(bestScore, score);
                }
            }
        }
        return bestScore;
    }
}

// ============================================================================
// EFFECTS AND FEEDBACK
// ============================================================================

void TicTacToeGame::spawnMoveEffect(int row, int col) {
    if (!particleSystem) return;

    int cx = DisplayConfig::GRID_OFFSET_X + col * DisplayConfig::CELL_SIZE + DisplayConfig::CELL_SIZE / 2;
    int cy = DisplayConfig::GRID_OFFSET_Y + row * DisplayConfig::CELL_SIZE + DisplayConfig::CELL_SIZE / 2;

    const ThemePalette& theme = getCurrentTheme();
    uint16_t color = (currentPlayer == PLAYER_X) ? theme.xColor : theme.oColor;

    ParticleConfig explosionConfig = ParticleSystem::getDefaultExplosionConfig();
    explosionConfig.color = color;
    particleSystem->spawnExplosion(cx, cy, explosionConfig, 15);
}

void TicTacToeGame::spawnWinEffect() {
    if (!particleSystem) return;

    const ThemePalette& theme = getCurrentTheme();

    // Big explosion on each winning cell
    for (int i = 0; i < 3; i++) {
        int row = winLine[i][0];
        int col = winLine[i][1];
        if (row >= 0 && col >= 0) {
            int cx = DisplayConfig::GRID_OFFSET_X + col * DisplayConfig::CELL_SIZE + DisplayConfig::CELL_SIZE / 2;
            int cy = DisplayConfig::GRID_OFFSET_Y + row * DisplayConfig::CELL_SIZE + DisplayConfig::CELL_SIZE / 2;

            ParticleConfig explosionConfig = ParticleSystem::getDefaultExplosionConfig();
            explosionConfig.color = theme.winColor;
            particleSystem->spawnExplosion(cx, cy, explosionConfig, 20);
        }
    }
}

void TicTacToeGame::playPlaceSound() {
    // Sound implementation would go here
    // Currently stubbed for compatibility
}

void TicTacToeGame::playWinSound() {
    // Sound implementation would go here
    // Currently stubbed for compatibility
}

void TicTacToeGame::playClickSound() {
    // Sound implementation would go here
    // Currently stubbed for compatibility
}

void TicTacToeGame::hapticBump() {
    if (hapticEnabled) {
        M5.Axp.SetLDOEnable(3, true);
        delay(30);
        M5.Axp.SetLDOEnable(3, false);
    }
}

void TicTacToeGame::hapticWin() {
    if (hapticEnabled) {
        for (int i = 0; i < 3; i++) {
            M5.Axp.SetLDOEnable(3, true);
            delay(50);
            M5.Axp.SetLDOEnable(3, false);
            delay(50);
        }
    }
}

// ============================================================================
// ANIMATION SYSTEM
// ============================================================================

void TicTacToeGame::startPieceAnimation(int row, int col, CellState type) {
    if (!animationFramework) return;

    int animIndex = row * 3 + col;

    // Stop existing animation if any
    if (pieceAnimations[animIndex] >= 0) {
        animationFramework->stopAnimation(pieceAnimations[animIndex]);
    }

    int cx = DisplayConfig::GRID_OFFSET_X + col * DisplayConfig::CELL_SIZE + DisplayConfig::CELL_SIZE / 2;
    int cy = DisplayConfig::GRID_OFFSET_Y + row * DisplayConfig::CELL_SIZE + DisplayConfig::CELL_SIZE / 2;
    int baseSize = DisplayConfig::CELL_SIZE / 2 - 8;

    // Create scale animation with ease-out-back
    pieceAnimations[animIndex] = animationFramework->animateTransform(
        cx, cy,                    // from position
        cx, cy,                    // to position (same)
        0.0f, 1.0f,               // from scale to scale
        0, 0,                     // no rotation
        0, 0,                     // no color change
        0.5f,                     // duration
        AnimationFramework::backOut(),
        [this, baseSize, row, col, type](float progress) {
            // Animation update callback
            int cellIndex = row * 3 + col;
            if (cellIndex >= 0 && cellIndex < 9) {
                // The actual drawing is handled in drawPieces()
            }
        },
        nullptr,                  // no completion callback
        0,                        // no loops
        false                     // no yoyo
    );
}

void TicTacToeGame::startWinAnimation() {
    if (!animationFramework) return;

    // Stop existing win animation
    if (winAnimationId >= 0) {
        animationFramework->stopAnimation(winAnimationId);
    }

    // Spawn win effects
    spawnWinEffect();

    // Create pulsing glow animation for winning pieces
    winAnimationId = animationFramework->animateProperty(
        0.0f, 1.0f,
        2.0f,
        AnimationFramework::sineInOut(),
        [this](float progress) {
            // Glow intensity update - handled in drawPieces()
        },
        nullptr,
        -1,  // infinite loops
        true // yoyo effect
    );
}

void TicTacToeGame::startSplashAnimations() {
    if (!animationFramework) return;

    // Stop existing animations
    for (int i = 0; i < 2; i++) {
        if (splashAnimations[i] >= 0) {
            animationFramework->stopAnimation(splashAnimations[i]);
        }
    }

    // X animation
    splashAnimations[0] = animationFramework->animateTransform(
        100, 100, 100, 100,
        0.0f, 1.0f,
        0, 360,
        0, 0,
        1.5f,
        AnimationFramework::elasticOut(),
        nullptr, nullptr, 0, false
    );

    // O animation (slightly delayed)
    splashAnimations[1] = animationFramework->animateTransform(
        220, 100, 220, 100,
        0.0f, 1.0f,
        0, 360,
        0, 0,
        1.5f,
        AnimationFramework::elasticOut(),
        nullptr, nullptr, 0, false
    );
}

void TicTacToeGame::stopAllAnimations() {
    if (!animationFramework) return;

    // Stop piece animations
    for (int i = 0; i < 9; i++) {
        if (pieceAnimations[i] >= 0) {
            animationFramework->stopAnimation(pieceAnimations[i]);
            pieceAnimations[i] = -1;
        }
    }

    // Stop win animation
    if (winAnimationId >= 0) {
        animationFramework->stopAnimation(winAnimationId);
        winAnimationId = -1;
    }

    // Stop splash animations
    for (int i = 0; i < 2; i++) {
        if (splashAnimations[i] >= 0) {
            animationFramework->stopAnimation(splashAnimations[i]);
            splashAnimations[i] = -1;
        }
    }
}

// ============================================================================
// UTILITY METHODS
// ============================================================================

uint16_t TicTacToeGame::blendColors(uint16_t c1, uint16_t c2, float t) {
    return ThemeManager::blendColors(c1, c2, t);
}

float TicTacToeGame::easeOutBack(float t) {
    const float c1 = 1.70158f;
    const float c3 = c1 + 1;
    return 1 + c3 * pow(t - 1, 3) + c1 * pow(t - 1, 2);
}

float TicTacToeGame::easeOutElastic(float t) {
    if (t == 0) return 0;
    if (t == 1) return 1;

    const float c4 = (2 * PI) / 3;
    return pow(2, -10 * t) * sin((t * 10 - 0.75f) * c4) + 1;
}

void TicTacToeGame::updateDelta() {
    unsigned long currentTime = millis();
    deltaTime = (currentTime - lastFrameTime) / 1000.0f;
    lastFrameTime = currentTime;

    // Cap delta time to prevent huge jumps
    if (deltaTime > 0.1f) deltaTime = 0.1f;
}

void TicTacToeGame::applyCurrentTheme() {
    if (themeManager) {
        themeManager->setTheme(ThemeManager::THEME_NEON, false);
    }
}

void TicTacToeGame::cycleTheme() {
    if (themeManager) {
        themeManager->nextTheme(true);
    }
}

const ThemePalette& TicTacToeGame::getCurrentTheme() const {
    if (themeManager) {
        return themeManager->getCurrentTheme();
    }

    // Fallback theme if themeManager is not available
    static ThemePalette fallbackTheme = {
        0x0A051E, 0x05000F, 0x643296, 0xB464FF,
        0x00FFFF, 0x0096C8, 0xFF0096, 0xC80064,
        0x00FF64, 0xFFFFFF, 0xFFC800,
        0x808080, 0x404040, 0x202020,
        "NEON", "Cyberpunk Theme"
    };
    return fallbackTheme;
}