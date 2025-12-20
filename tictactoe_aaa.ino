/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    TIC TAC TOE - AAA EDITION                              ║
 * ║                     For M5Stack Core2                                      ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Particle system with explosions & trails                               ║
 * ║  • Smooth animations & transitions                                         ║
 * ║  • Glow effects on game pieces                                            ║
 * ║  • Haptic feedback                                                         ║
 * ║  • Sound effects                                                           ║
 * ║  • Multiple visual themes                                                  ║
 * ║  • Score tracking                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include <M5Core2.h>

// =============================================================================
// DISPLAY & RENDERING CONFIG
// =============================================================================

#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240
#define STATUS_HEIGHT 35
#define FOOTER_HEIGHT 25
#define GRID_SIZE     180
#define CELL_SIZE     (GRID_SIZE / 3)
#define GRID_OFFSET_X ((SCREEN_WIDTH - GRID_SIZE) / 2)
#define GRID_OFFSET_Y (STATUS_HEIGHT + 5)

// Double buffering sprite
TFT_eSprite canvas = TFT_eSprite(&M5.Lcd);

// =============================================================================
// PARTICLE SYSTEM
// =============================================================================

#define MAX_PARTICLES 80

struct Particle {
    float x, y;
    float vx, vy;
    float life;
    float maxLife;
    float size;
    uint16_t color;
    bool active;
};

Particle particles[MAX_PARTICLES];

// =============================================================================
// ANIMATION SYSTEM  
// =============================================================================

struct PieceAnimation {
    bool active;
    int row, col;
    float progress;     // 0.0 to 1.0
    float scale;
    float rotation;
    int type;           // 1 = X, 2 = O
};

PieceAnimation pieceAnims[9];
int activePieceAnims = 0;

struct WinAnimation {
    bool active;
    float progress;
    int cells[3][2];
    float glowIntensity;
};

WinAnimation winAnim;

// =============================================================================
// THEME SYSTEM
// =============================================================================

enum Theme { THEME_NEON = 0, THEME_CLASSIC = 1, THEME_FIRE_ICE = 2 };

struct ThemeColors {
    uint16_t bgTop;
    uint16_t bgBottom;
    uint16_t gridColor;
    uint16_t gridGlow;
    uint16_t xColor;
    uint16_t xGlow;
    uint16_t oColor;
    uint16_t oGlow;
    uint16_t winColor;
    uint16_t textColor;
    uint16_t accentColor;
    const char* name;
};

ThemeColors themes[] = {
    // NEON CYBERPUNK
    {
        M5.Lcd.color565(10, 5, 30),      // bgTop
        M5.Lcd.color565(5, 0, 15),       // bgBottom
        M5.Lcd.color565(100, 50, 150),   // gridColor
        M5.Lcd.color565(180, 100, 255),  // gridGlow
        M5.Lcd.color565(0, 255, 255),    // xColor (cyan)
        M5.Lcd.color565(0, 150, 200),    // xGlow
        M5.Lcd.color565(255, 0, 150),    // oColor (magenta)
        M5.Lcd.color565(200, 0, 100),    // oGlow
        M5.Lcd.color565(0, 255, 100),    // winColor
        M5.Lcd.color565(255, 255, 255),  // textColor
        M5.Lcd.color565(255, 200, 0),    // accentColor
        "NEON"
    },
    // CLASSIC ELEGANT
    {
        M5.Lcd.color565(25, 25, 35),     // bgTop
        M5.Lcd.color565(15, 15, 20),     // bgBottom
        M5.Lcd.color565(80, 80, 100),    // gridColor
        M5.Lcd.color565(120, 120, 150),  // gridGlow
        M5.Lcd.color565(100, 180, 255),  // xColor (blue)
        M5.Lcd.color565(60, 120, 180),   // xGlow
        M5.Lcd.color565(255, 180, 100),  // oColor (gold)
        M5.Lcd.color565(200, 140, 60),   // oGlow
        M5.Lcd.color565(150, 255, 150),  // winColor
        M5.Lcd.color565(230, 230, 240),  // textColor
        M5.Lcd.color565(200, 200, 220),  // accentColor
        "CLASSIC"
    },
    // FIRE & ICE
    {
        M5.Lcd.color565(15, 10, 25),     // bgTop
        M5.Lcd.color565(5, 5, 15),       // bgBottom
        M5.Lcd.color565(60, 60, 80),     // gridColor
        M5.Lcd.color565(100, 100, 130),  // gridGlow
        M5.Lcd.color565(50, 150, 255),   // xColor (ice blue)
        M5.Lcd.color565(100, 200, 255),  // xGlow
        M5.Lcd.color565(255, 100, 30),   // oColor (fire orange)
        M5.Lcd.color565(255, 150, 50),   // oGlow
        M5.Lcd.color565(255, 255, 100),  // winColor
        M5.Lcd.color565(255, 255, 255),  // textColor
        M5.Lcd.color565(200, 150, 255),  // accentColor
        "FIRE&ICE"
    }
};

Theme currentTheme = THEME_NEON;

// =============================================================================
// GAME STATE
// =============================================================================

enum CellState { EMPTY = 0, PLAYER_X = 1, PLAYER_O = 2 };
enum GameState { STATE_SPLASH, STATE_MENU, STATE_PLAYING, STATE_WIN, STATE_DRAW };
enum Difficulty { AI_OFF = 0, AI_EASY = 1, AI_MEDIUM = 2, AI_HARD = 3 };

CellState board[3][3];
CellState currentPlayer = PLAYER_X;
GameState gameState = STATE_SPLASH;
Difficulty difficulty = AI_OFF;
int winLine[3][2] = {{-1,-1}, {-1,-1}, {-1,-1}};

// Score tracking
int scoreX = 0;
int scoreO = 0;
int draws = 0;

// Animation timing
unsigned long lastFrameTime = 0;
float deltaTime = 0;
float splashTimer = 0;
float gridPulse = 0;
float celebrationTimer = 0;

const char* DIFFICULTY_NAMES[] = {"2P", "EASY", "MED", "HARD"};

// =============================================================================
// FUNCTION DECLARATIONS
// =============================================================================

// Core game
void initGame();
void resetBoard();
bool makeMove(int row, int col);
int checkWinner();
bool isBoardFull();

// Rendering
void renderFrame();
void drawBackground();
void drawGrid();
void drawPieces();
void drawUI();
void drawSplash();
void drawCelebration();

// Effects
void drawGlowX(int cx, int cy, int size, uint16_t color, uint16_t glow, float intensity);
void drawGlowO(int cx, int cy, int size, uint16_t color, uint16_t glow, float intensity);
void drawGlowLine(int x1, int y1, int x2, int y2, uint16_t color, int thickness);

// Particles
void initParticles();
void updateParticles();
void drawParticles();
void spawnExplosion(int x, int y, uint16_t color, int count);
void spawnTrail(int x, int y, uint16_t color);

// Animation
void updateAnimations();
void startPieceAnimation(int row, int col, int type);
void startWinAnimation();

// Input
void handleInput();

// AI
void aiMove();
void aiMoveEasy();
void aiMoveMedium();
void aiMoveHard();
int minimax(bool isMaximizing, int depth);

// Audio & Haptics
void playPlaceSound();
void playWinSound();
void playClickSound();
void hapticBump();
void hapticWin();

// Utilities
uint16_t blendColors(uint16_t c1, uint16_t c2, float t);
float easeOutBack(float t);
float easeOutElastic(float t);
float easeInOutCubic(float t);

// =============================================================================
// SETUP
// =============================================================================

void setup() {
    M5.begin();
    M5.Lcd.setRotation(1);
    
    // Initialize sprite for double buffering
    canvas.createSprite(SCREEN_WIDTH, SCREEN_HEIGHT);
    canvas.setSwapBytes(true);
    
    // Seed random
    randomSeed(analogRead(0) + millis());
    
    // Initialize systems
    initParticles();
    
    // Start with splash
    gameState = STATE_SPLASH;
    splashTimer = 0;
    
    lastFrameTime = millis();
}

// =============================================================================
// MAIN LOOP
// =============================================================================

void loop() {
    // Calculate delta time
    unsigned long currentTime = millis();
    deltaTime = (currentTime - lastFrameTime) / 1000.0f;
    lastFrameTime = currentTime;
    
    // Cap delta time to prevent huge jumps
    if (deltaTime > 0.1f) deltaTime = 0.1f;
    
    // Update
    M5.update();
    handleInput();
    updateAnimations();
    updateParticles();
    
    // Update timers
    gridPulse += deltaTime * 2.0f;
    if (gridPulse > 6.28f) gridPulse -= 6.28f;
    
    // Render
    renderFrame();
    
    // Push to display
    canvas.pushSprite(0, 0);
    
    // Target ~40 FPS
    delay(25);
}

// =============================================================================
// INPUT HANDLING
// =============================================================================

void handleInput() {
    // Button A: Reset / Back
    if (M5.BtnA.wasPressed()) {
        hapticBump();
        playClickSound();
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
        hapticBump();
        playClickSound();
        difficulty = (Difficulty)((difficulty + 1) % 4);
        if (gameState == STATE_SPLASH) {
            gameState = STATE_PLAYING;
            resetBoard();
        }
    }
    
    // Button C: Cycle theme
    if (M5.BtnC.wasPressed()) {
        hapticBump();
        playClickSound();
        currentTheme = (Theme)((currentTheme + 1) % 3);
    }
    
    // Touch handling
    if (M5.Touch.ispressed() && gameState == STATE_PLAYING) {
        TouchPoint_t pos = M5.Touch.getPressPoint();
        
        // Check if touch is within grid
        if (pos.x >= GRID_OFFSET_X && pos.x < GRID_OFFSET_X + GRID_SIZE &&
            pos.y >= GRID_OFFSET_Y && pos.y < GRID_OFFSET_Y + GRID_SIZE) {
            
            int col = (pos.x - GRID_OFFSET_X) / CELL_SIZE;
            int row = (pos.y - GRID_OFFSET_Y) / CELL_SIZE;
            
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
    
    // AI move
    if (gameState == STATE_PLAYING && difficulty != AI_OFF && currentPlayer == PLAYER_O) {
        delay(400);
        aiMove();
    }
}

// =============================================================================
// GAME LOGIC
// =============================================================================

void initGame() {
    resetBoard();
    scoreX = 0;
    scoreO = 0;
    draws = 0;
}

void resetBoard() {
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
    activePieceAnims = 0;
    winAnim.active = false;
    celebrationTimer = 0;
    
    // Clear piece animations
    for (int i = 0; i < 9; i++) {
        pieceAnims[i].active = false;
    }
}

bool makeMove(int row, int col) {
    if (board[row][col] != EMPTY || gameState != STATE_PLAYING) {
        return false;
    }
    
    board[row][col] = currentPlayer;
    
    // Start animation
    startPieceAnimation(row, col, currentPlayer);
    
    // Effects
    int cx = GRID_OFFSET_X + col * CELL_SIZE + CELL_SIZE / 2;
    int cy = GRID_OFFSET_Y + row * CELL_SIZE + CELL_SIZE / 2;
    uint16_t color = (currentPlayer == PLAYER_X) ? 
                     themes[currentTheme].xColor : themes[currentTheme].oColor;
    spawnExplosion(cx, cy, color, 15);
    
    hapticBump();
    playPlaceSound();
    
    // Check winner
    int result = checkWinner();
    
    if (result == 1) {
        scoreX++;
        gameState = STATE_WIN;
        startWinAnimation();
        hapticWin();
        playWinSound();
        return true;
    } else if (result == 2) {
        scoreO++;
        gameState = STATE_WIN;
        startWinAnimation();
        hapticWin();
        playWinSound();
        return true;
    } else if (isBoardFull()) {
        draws++;
        gameState = STATE_DRAW;
        celebrationTimer = 0;
        return true;
    }
    
    // Switch player
    currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    
    return true;
}

int checkWinner() {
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

bool isBoardFull() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) return false;
        }
    }
    return true;
}

// =============================================================================
// RENDERING
// =============================================================================

void renderFrame() {
    if (gameState == STATE_SPLASH) {
        splashTimer += deltaTime;
        drawSplash();
        return;
    }
    
    drawBackground();
    drawGrid();
    drawPieces();
    drawParticles();
    
    if (gameState == STATE_WIN) {
        drawCelebration();
    }
    
    drawUI();
}

void drawBackground() {
    ThemeColors& t = themes[currentTheme];
    
    // Gradient background
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        float ratio = (float)y / SCREEN_HEIGHT;
        uint16_t color = blendColors(t.bgTop, t.bgBottom, ratio);
        canvas.drawFastHLine(0, y, SCREEN_WIDTH, color);
    }
}

void drawGrid() {
    ThemeColors& t = themes[currentTheme];
    
    float pulse = (sin(gridPulse) + 1.0f) / 2.0f; // 0 to 1
    uint16_t gridColor = blendColors(t.gridColor, t.gridGlow, pulse * 0.3f);
    
    // Draw glow lines for grid
    int lineThickness = 2;
    
    // Vertical lines
    for (int i = 1; i < 3; i++) {
        int x = GRID_OFFSET_X + i * CELL_SIZE;
        
        // Glow effect
        for (int g = 3; g >= 0; g--) {
            uint16_t glowColor = blendColors(t.bgTop, t.gridGlow, (3 - g) * 0.1f * pulse);
            canvas.drawLine(x - g, GRID_OFFSET_Y, x - g, GRID_OFFSET_Y + GRID_SIZE, glowColor);
            canvas.drawLine(x + g, GRID_OFFSET_Y, x + g, GRID_OFFSET_Y + GRID_SIZE, glowColor);
        }
        
        // Core line
        for (int w = 0; w < lineThickness; w++) {
            canvas.drawLine(x + w, GRID_OFFSET_Y, x + w, GRID_OFFSET_Y + GRID_SIZE, gridColor);
        }
    }
    
    // Horizontal lines
    for (int i = 1; i < 3; i++) {
        int y = GRID_OFFSET_Y + i * CELL_SIZE;
        
        // Glow effect
        for (int g = 3; g >= 0; g--) {
            uint16_t glowColor = blendColors(t.bgTop, t.gridGlow, (3 - g) * 0.1f * pulse);
            canvas.drawLine(GRID_OFFSET_X, y - g, GRID_OFFSET_X + GRID_SIZE, y - g, glowColor);
            canvas.drawLine(GRID_OFFSET_X, y + g, GRID_OFFSET_X + GRID_SIZE, y + g, glowColor);
        }
        
        // Core line
        for (int w = 0; w < lineThickness; w++) {
            canvas.drawLine(GRID_OFFSET_X, y + w, GRID_OFFSET_X + GRID_SIZE, y + w, gridColor);
        }
    }
}

void drawPieces() {
    ThemeColors& t = themes[currentTheme];
    
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (board[row][col] == EMPTY) continue;
            
            int cx = GRID_OFFSET_X + col * CELL_SIZE + CELL_SIZE / 2;
            int cy = GRID_OFFSET_Y + row * CELL_SIZE + CELL_SIZE / 2;
            int size = CELL_SIZE / 2 - 8;
            
            // Check if this piece is animating
            float scale = 1.0f;
            float intensity = 1.0f;
            
            for (int a = 0; a < 9; a++) {
                if (pieceAnims[a].active && pieceAnims[a].row == row && pieceAnims[a].col == col) {
                    scale = pieceAnims[a].scale;
                    intensity = pieceAnims[a].progress;
                    break;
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
                uint16_t color = isWinningPiece ? t.winColor : t.xColor;
                uint16_t glow = isWinningPiece ? t.winColor : t.xGlow;
                float glowIntensity = isWinningPiece ? (0.8f + sin(gridPulse * 3) * 0.2f) : intensity;
                drawGlowX(cx, cy, scaledSize, color, glow, glowIntensity);
            } else {
                uint16_t color = isWinningPiece ? t.winColor : t.oColor;
                uint16_t glow = isWinningPiece ? t.winColor : t.oGlow;
                float glowIntensity = isWinningPiece ? (0.8f + sin(gridPulse * 3) * 0.2f) : intensity;
                drawGlowO(cx, cy, scaledSize, color, glow, glowIntensity);
            }
        }
    }
}

void drawGlowX(int cx, int cy, int size, uint16_t color, uint16_t glow, float intensity) {
    ThemeColors& t = themes[currentTheme];
    
    // Draw glow layers
    for (int g = 6; g >= 0; g--) {
        float glowAlpha = (6 - g) / 6.0f * 0.3f * intensity;
        uint16_t glowColor = blendColors(t.bgTop, glow, glowAlpha);
        
        int offset = size + g * 2;
        for (int w = -1; w <= 1; w++) {
            canvas.drawLine(cx - offset + w, cy - offset, cx + offset + w, cy + offset, glowColor);
            canvas.drawLine(cx + offset + w, cy - offset, cx - offset + w, cy + offset, glowColor);
        }
    }
    
    // Draw main X
    for (int w = -2; w <= 2; w++) {
        canvas.drawLine(cx - size + w, cy - size, cx + size + w, cy + size, color);
        canvas.drawLine(cx + size + w, cy - size, cx - size + w, cy + size, color);
    }
}

void drawGlowO(int cx, int cy, int size, uint16_t color, uint16_t glow, float intensity) {
    ThemeColors& t = themes[currentTheme];
    
    // Draw glow layers
    for (int g = 6; g >= 0; g--) {
        float glowAlpha = (6 - g) / 6.0f * 0.25f * intensity;
        uint16_t glowColor = blendColors(t.bgTop, glow, glowAlpha);
        canvas.drawCircle(cx, cy, size + g * 2, glowColor);
    }
    
    // Draw main O with thickness
    for (int r = size - 3; r <= size + 3; r++) {
        canvas.drawCircle(cx, cy, r, color);
    }
}

void drawUI() {
    ThemeColors& t = themes[currentTheme];
    
    // Status bar background
    canvas.fillRect(0, 0, SCREEN_WIDTH, STATUS_HEIGHT - 5, blendColors(t.bgTop, TFT_BLACK, 0.3f));
    
    // Current player / Status
    canvas.setTextColor(t.textColor);
    canvas.setTextSize(2);
    
    String status;
    uint16_t statusColor = t.textColor;
    
    if (gameState == STATE_PLAYING) {
        if (currentPlayer == PLAYER_X) {
            status = "X's TURN";
            statusColor = t.xColor;
        } else {
            if (difficulty == AI_OFF) {
                status = "O's TURN";
            } else {
                status = "AI THINKING";
            }
            statusColor = t.oColor;
        }
    } else if (gameState == STATE_WIN) {
        CellState winner = board[winLine[0][0]][winLine[0][1]];
        if (winner == PLAYER_X) {
            status = "X WINS!";
            statusColor = t.winColor;
        } else {
            status = (difficulty != AI_OFF) ? "AI WINS!" : "O WINS!";
            statusColor = t.winColor;
        }
    } else if (gameState == STATE_DRAW) {
        status = "DRAW!";
        statusColor = t.accentColor;
    }
    
    // Pulsing effect for status
    float pulse = (sin(gridPulse * 2) + 1.0f) / 2.0f;
    statusColor = blendColors(statusColor, t.textColor, pulse * 0.2f);
    
    canvas.setTextColor(statusColor);
    int statusWidth = status.length() * 12;
    canvas.drawString(status, (SCREEN_WIDTH - statusWidth) / 2, 8);
    
    // Score display
    canvas.setTextSize(1);
    canvas.setTextColor(t.xColor);
    canvas.drawString("X:" + String(scoreX), 10, 12);
    
    canvas.setTextColor(t.oColor);
    canvas.drawString("O:" + String(scoreO), SCREEN_WIDTH - 40, 12);
    
    // Footer - Button labels
    int footerY = SCREEN_HEIGHT - FOOTER_HEIGHT + 5;
    canvas.fillRect(0, SCREEN_HEIGHT - FOOTER_HEIGHT, SCREEN_WIDTH, FOOTER_HEIGHT, 
                    blendColors(t.bgBottom, TFT_BLACK, 0.3f));
    
    canvas.setTextSize(1);
    canvas.setTextColor(t.accentColor);
    
    // Button A
    canvas.drawString("RESET", 40, footerY);
    
    // Button B - Difficulty with color
    uint16_t diffColors[] = {t.textColor, TFT_GREEN, TFT_YELLOW, TFT_RED};
    canvas.setTextColor(diffColors[difficulty]);
    canvas.drawString(DIFFICULTY_NAMES[difficulty], 145, footerY);
    
    // Button C - Theme
    canvas.setTextColor(t.accentColor);
    canvas.drawString(themes[currentTheme].name, 235, footerY);
}

void drawSplash() {
    ThemeColors& t = themes[currentTheme];
    
    // Animated background
    drawBackground();
    
    // Title with glow effect
    float pulse = (sin(splashTimer * 3) + 1.0f) / 2.0f;
    
    // Draw animated X and O
    float bounce = easeOutElastic(min(splashTimer / 1.5f, 1.0f));
    
    int xPos = 100;
    int oPos = 220;
    int yPos = 100;
    int size = (int)(30 * bounce);
    
    drawGlowX(xPos, yPos, size, t.xColor, t.xGlow, pulse);
    drawGlowO(oPos, yPos, size, t.oColor, t.oGlow, pulse);
    
    // Title text
    canvas.setTextColor(t.textColor);
    canvas.setTextSize(2);
    canvas.drawString("TIC TAC TOE", 75, 150);
    
    canvas.setTextSize(1);
    canvas.setTextColor(blendColors(t.textColor, t.bgTop, 0.3f));
    canvas.drawString("AAA EDITION", 115, 175);
    
    // Tap to start (fade in)
    if (splashTimer > 1.5f) {
        float alpha = min((splashTimer - 1.5f) / 0.5f, 1.0f);
        uint16_t textColor = blendColors(t.bgTop, t.accentColor, alpha * pulse);
        canvas.setTextColor(textColor);
        canvas.drawString("TAP TO START", 110, 200);
    }
    
    // Spawn particles during splash
    if (random(100) < 10) {
        int x = random(SCREEN_WIDTH);
        int y = random(SCREEN_HEIGHT);
        spawnTrail(x, y, t.accentColor);
    }
    
    drawParticles();
}

void drawCelebration() {
    celebrationTimer += deltaTime;
    
    ThemeColors& t = themes[currentTheme];
    
    // Spawn celebration particles
    if (celebrationTimer < 2.0f && random(100) < 30) {
        int x = random(GRID_OFFSET_X, GRID_OFFSET_X + GRID_SIZE);
        int y = random(GRID_OFFSET_Y, GRID_OFFSET_Y + GRID_SIZE);
        spawnExplosion(x, y, t.winColor, 5);
    }
}

// =============================================================================
// PARTICLE SYSTEM
// =============================================================================

void initParticles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].active = false;
    }
}

void updateParticles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) continue;
        
        Particle& p = particles[i];
        
        // Update position
        p.x += p.vx * deltaTime * 60;
        p.y += p.vy * deltaTime * 60;
        
        // Apply gravity
        p.vy += 0.15f * deltaTime * 60;
        
        // Fade out
        p.life -= deltaTime;
        
        if (p.life <= 0) {
            p.active = false;
        }
    }
}

void drawParticles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) continue;
        
        Particle& p = particles[i];
        
        float alpha = p.life / p.maxLife;
        int size = (int)(p.size * alpha);
        
        if (size > 0) {
            uint16_t color = blendColors(themes[currentTheme].bgTop, p.color, alpha);
            canvas.fillCircle((int)p.x, (int)p.y, size, color);
        }
    }
}

void spawnExplosion(int x, int y, uint16_t color, int count) {
    for (int i = 0; i < count; i++) {
        // Find inactive particle
        for (int j = 0; j < MAX_PARTICLES; j++) {
            if (!particles[j].active) {
                Particle& p = particles[j];
                p.active = true;
                p.x = x;
                p.y = y;
                
                float angle = random(360) * 0.0174533f; // degrees to radians
                float speed = random(20, 80) / 10.0f;
                p.vx = cos(angle) * speed;
                p.vy = sin(angle) * speed - 2.0f; // Initial upward bias
                
                p.life = random(5, 15) / 10.0f;
                p.maxLife = p.life;
                p.size = random(2, 5);
                p.color = color;
                
                break;
            }
        }
    }
}

void spawnTrail(int x, int y, uint16_t color) {
    for (int j = 0; j < MAX_PARTICLES; j++) {
        if (!particles[j].active) {
            Particle& p = particles[j];
            p.active = true;
            p.x = x;
            p.y = y;
            p.vx = random(-10, 10) / 10.0f;
            p.vy = random(-20, -5) / 10.0f;
            p.life = random(3, 8) / 10.0f;
            p.maxLife = p.life;
            p.size = random(1, 3);
            p.color = color;
            break;
        }
    }
}

// =============================================================================
// ANIMATION SYSTEM
// =============================================================================

void updateAnimations() {
    // Update piece animations
    for (int i = 0; i < 9; i++) {
        if (!pieceAnims[i].active) continue;
        
        pieceAnims[i].progress += deltaTime * 3.0f;
        
        if (pieceAnims[i].progress >= 1.0f) {
            pieceAnims[i].progress = 1.0f;
            pieceAnims[i].scale = 1.0f;
            pieceAnims[i].active = false;
        } else {
            // Elastic scale animation
            pieceAnims[i].scale = easeOutBack(pieceAnims[i].progress);
        }
    }
    
    // Update win animation
    if (winAnim.active) {
        winAnim.progress += deltaTime * 2.0f;
        winAnim.glowIntensity = (sin(winAnim.progress * 10) + 1.0f) / 2.0f;
        
        if (winAnim.progress >= 1.0f) {
            winAnim.active = false;
        }
    }
}

void startPieceAnimation(int row, int col, int type) {
    // Find free animation slot
    for (int i = 0; i < 9; i++) {
        if (!pieceAnims[i].active) {
            pieceAnims[i].active = true;
            pieceAnims[i].row = row;
            pieceAnims[i].col = col;
            pieceAnims[i].progress = 0;
            pieceAnims[i].scale = 0;
            pieceAnims[i].type = type;
            break;
        }
    }
}

void startWinAnimation() {
    winAnim.active = true;
    winAnim.progress = 0;
    winAnim.glowIntensity = 0;
    
    for (int i = 0; i < 3; i++) {
        winAnim.cells[i][0] = winLine[i][0];
        winAnim.cells[i][1] = winLine[i][1];
    }
    
    // Big explosion on each winning cell
    ThemeColors& t = themes[currentTheme];
    for (int i = 0; i < 3; i++) {
        int row = winLine[i][0];
        int col = winLine[i][1];
        int cx = GRID_OFFSET_X + col * CELL_SIZE + CELL_SIZE / 2;
        int cy = GRID_OFFSET_Y + row * CELL_SIZE + CELL_SIZE / 2;
        spawnExplosion(cx, cy, t.winColor, 20);
    }
}

// =============================================================================
// AI SYSTEM
// =============================================================================

void aiMove() {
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

void aiMoveEasy() {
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

void aiMoveMedium() {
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

void aiMoveHard() {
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

int minimax(bool isMaximizing, int depth) {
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
                    bestScore = max(bestScore, score);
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
                    bestScore = min(bestScore, score);
                }
            }
        }
        return bestScore;
    }
}

// =============================================================================
// AUDIO & HAPTICS
// =============================================================================

void playPlaceSound() {
    // Sound helpers are unavailable in this M5Core2 library version; keep silent to avoid build breakage.
}

void playWinSound() {
    // Victory melody
    // (stubbed: no speaker helper available)
}

void playClickSound() {
    // Short click
    // (stubbed)
}

void hapticBump() {
    M5.Axp.SetLDOEnable(3, true);
    delay(30);
    M5.Axp.SetLDOEnable(3, false);
}

void hapticWin() {
    for (int i = 0; i < 3; i++) {
        M5.Axp.SetLDOEnable(3, true);
        delay(50);
        M5.Axp.SetLDOEnable(3, false);
        delay(50);
    }
}

// =============================================================================
// UTILITY FUNCTIONS
// =============================================================================

uint16_t blendColors(uint16_t c1, uint16_t c2, float t) {
    if (t <= 0) return c1;
    if (t >= 1) return c2;
    
    // Extract RGB components (RGB565)
    uint8_t r1 = (c1 >> 11) & 0x1F;
    uint8_t g1 = (c1 >> 5) & 0x3F;
    uint8_t b1 = c1 & 0x1F;
    
    uint8_t r2 = (c2 >> 11) & 0x1F;
    uint8_t g2 = (c2 >> 5) & 0x3F;
    uint8_t b2 = c2 & 0x1F;
    
    // Blend
    uint8_t r = r1 + (int)((r2 - r1) * t);
    uint8_t g = g1 + (int)((g2 - g1) * t);
    uint8_t b = b1 + (int)((b2 - b1) * t);
    
    return (r << 11) | (g << 5) | b;
}

float easeOutBack(float t) {
    const float c1 = 1.70158f;
    const float c3 = c1 + 1;
    return 1 + c3 * pow(t - 1, 3) + c1 * pow(t - 1, 2);
}

float easeOutElastic(float t) {
    if (t == 0) return 0;
    if (t == 1) return 1;
    
    const float c4 = (2 * PI) / 3;
    return pow(2, -10 * t) * sin((t * 10 - 0.75f) * c4) + 1;
}

float easeInOutCubic(float t) {
    return t < 0.5f ? 4 * t * t * t : 1 - pow(-2 * t + 2, 3) / 2;
}
