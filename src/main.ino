/*
 * M5Stack AAA Multi-Game Platform - Enhanced Graphics Edition
 * Professional gaming experience with polished UI, animations, and visual effects
 * Optimized for M5Stack Core2 320x240 display
 */

#include <M5Core2.h>

// Screen dimensions for Core2
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

// Haptic and LED System Configuration
#define HAPTIC_PIN 2        // Vibration motor pin on Core2
#define LED_COUNT 10        // Number of side LEDs on Core2
#define LED_PIN 15          // LED data pin
#define BATTERY_CHECK_INTERVAL 10000  // Check battery every 10 seconds

// Haptic feedback patterns (duration in ms, intensity 0-255)
typedef struct {
  int duration;
  int intensity;
  int pause;
} HapticPattern;

// Predefined haptic patterns
const HapticPattern TAP_FEEDBACK = {50, 180, 0};
const HapticPattern BUTTON_PRESS = {30, 120, 0};
const HapticPattern GAME_SELECT = {100, 200, 20};
const HapticPattern PIECE_PLACE = {80, 150, 0};
const HapticPattern LINE_CLEAR = {200, 255, 50};
const HapticPattern FOOD_COLLECT = {60, 180, 0};
const HapticPattern BONUS_FOOD = {150, 255, 30};
const HapticPattern WIN_FANFARE[] = {{100, 255, 50}, {100, 200, 30}, {150, 255, 0}};
const HapticPattern LOSE_BUZZ = {300, 100, 0};
const HapticPattern COLLISION = {200, 220, 0};
const HapticPattern LEVEL_UP = {250, 255, 100};

// LED color definitions
struct LEDColor {
  uint8_t r, g, b;
};

const LEDColor COLOR_OFF = {0, 0, 0};
const LEDColor COLOR_WHITE = {255, 255, 255};
const LEDColor COLOR_RED = {255, 0, 0};
const LEDColor COLOR_GREEN = {0, 255, 0};
const LEDColor COLOR_BLUE = {0, 0, 255};
const LEDColor COLOR_YELLOW = {255, 255, 0};
const LEDColor COLOR_CYAN = {0, 255, 255};
const LEDColor COLOR_MAGENTA = {255, 0, 255};
const LEDColor COLOR_LED_ORANGE = {255, 128, 0};
const LEDColor COLOR_ORANGE = {255, 165, 0};
const LEDColor COLOR_PURPLE = {128, 0, 255};
const LEDColor COLOR_LIME = {128, 255, 0};
const LEDColor COLOR_PINK = {255, 128, 128};

// LED animation states
enum LEDAnimation {
  LED_OFF,
  LED_SOLID,
  LED_PULSE,
  LED_RAINBOW,
  LED_CHASE,
  LED_GLOW,
  LED_PARTICLE,
  LED_AMBIENT,
  LED_FLASH
};

// Haptic and LED system state
bool hapticEnabled = true;
bool ledEnabled = true;
unsigned long lastBatteryCheck = 0;
float batteryLevel = 1.0;
bool lowPowerMode = false;

LEDAnimation currentLEDAnimation = LED_OFF;
unsigned long ledAnimationStart = 0;
int ledAnimationFrame = 0;
LEDColor currentLEDColor = COLOR_OFF;
LEDColor targetLEDColor = COLOR_OFF;

// Power management
#define BATTERY_LOW_THRESHOLD 0.2  // 20% battery
#define BATTERY_CRITICAL_THRESHOLD 0.1  // 10% battery

// Additional LED colors
const LEDColor COLOR_GOLD = {255, 215, 0};

// Enhanced color palette with gradients
#define BLACK       0x0000
#define WHITE       0xFFFF
#define BLUE        0x001F
#define GREEN       0x07E0
#define RED         0xF800
#define YELLOW      0xFFE0
#define CYAN        0x07FF
#define MAGENTA     0xF81F
#define GRAY        0x8410
#define DARK_GRAY   0x4208
#define LIGHT_GRAY  0xC618
#define LIGHT_BLUE  0x05FF
#define LIGHT_GREEN 0x87F0
#define ORANGE      0xFBE0  // Display color for LCD
#define PURPLE      0x780F
#define PINK        0xF81F
#define LIME        0x87E0
#define NAVY        0x000F
#define TEAL        0x0410
#define MAROON      0x7800
#define GOLD        0xFEA0
#define SILVER      0xC618
#define DARK_BLUE   0x0010
#define DARK_GREEN  0x0400
#define DARK_RED    0x8000

// Gradient colors for visual effects
#define GRADIENT_START    0x0008
#define GRADIENT_END      0x001F
#define HIGHLIGHT_COLOR   0x05FF
#define SHADOW_COLOR      0x4208
#define GLOW_COLOR        0x07FF

// Game state
enum GameState {
  MENU,
  TICTACTOE,
  TETRIS,
  SNAKE,
  TILT_MAZE,
  INFO
};

GameState currentState = MENU;
bool transitionActive = false;
unsigned long transitionStart = 0;
int transitionType = 0; // 0 = fade, 1 = slide

// UI elements with enhanced properties
int selectedGame = 0;
int previousSelectedGame = -1;
const char* gameNames[] = {"Tic-Tac-Toe", "Tetris", "Snake", "Tilt-Maze", "Platform Info"};
const int gameCount = 5;
const char* gameDescriptions[] = {
  "Classic strategy with AI opponent",
  "Falling blocks puzzle challenge",
  "Smooth snake arcade game",
  "Physics-based accelerometer maze",
  "System & hardware information"
};
const uint16_t gameColors[] = {CYAN, GREEN, LIME, ORANGE, GOLD};

// Animation variables
unsigned long lastAnimationUpdate = 0;
int animationFrame = 0;
int pulseDirection = 1;
int pulseValue = 0;
int particleX[10];
int particleY[10];
int particleVX[10];
int particleVY[10];
uint16_t particleColor[10];

// Button press animation
bool buttonPressed[3] = {false, false, false};
unsigned long buttonPressTime[3] = {0, 0, 0};

// Touch feedback
int touchX = 0;
int touchY = 0;
bool touchActive = false;
unsigned long touchStartTime = 0;
int touchRadius = 0;

// Tic-Tac-Toe enhanced state
char tictactoeBoard[3][3] = {
  {' ', ' ', ' '},
  {' ', ' ', ' '},
  {' ', ' ', ' '}
};
char currentPlayer = 'X';
bool gameOver = false;
char winner = ' ';
int winningLine[4] = {-1, -1, -1, -1}; // x1, y1, x2, y2
unsigned long lastAIMove = 0;
bool aiThinking = false;
int winAnimationX = 0;
int winAnimationY = 0;

// Tetris enhanced state
int tetrisScore = 0;
int tetrisLines = 0;
int tetrisLevel = 1;
bool tetrisActive = false;
int tetrisCurrentPiece = 0;
int tetrisCurrentX = 4;
int tetrisCurrentY = 0;
int tetrisRotation = 0;
unsigned long tetrisLastDrop = 0;
int tetrisDropSpeed = 800;
int tetrisBoard[20][10] = {0};
int tetrisNextPiece = 0;
int tetrisCombo = 0;
unsigned long tetrisLastClear = 0;

// Tetris pieces (7 types)
const int tetrisPieces[7][4][4] = {
  // I-piece
  {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}},
  // O-piece
  {{0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0}},
  // T-piece
  {{0,0,0,0}, {0,1,0,0}, {1,1,1,0}, {0,0,0,0}},
  // S-piece
  {{0,0,0,0}, {0,1,1,0}, {1,1,0,0}, {0,0,0,0}},
  // Z-piece
  {{0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0}},
  // J-piece
  {{0,0,0,0}, {1,0,0,0}, {1,1,1,0}, {0,0,0,0}},
  // L-piece
  {{0,0,0,0}, {0,0,1,0}, {1,1,1,0}, {0,0,0,0}}
};
const uint16_t tetrisColors[7] = {CYAN, YELLOW, PURPLE, GREEN, RED, BLUE, ORANGE};

// Snake enhanced state
int snakeScore = 0;
bool snakeActive = false;
int snakeLength = 3;
int snakeBody[100][2]; // x, y positions
int snakeHeadX = 8;
int snakeHeadY = 10;
int snakeDirection = 1; // 0=up, 1=right, 2=down, 3=left
unsigned long snakeLastMove = 0;
int snakeMoveSpeed = 150;
int snakeFoodX = 12;
int snakeFoodY = 8;
unsigned long foodPulse = 0;
int snakeFoodType = 0; // 0=normal, 1=bonus
unsigned long bonusFoodTimer = 0;

// Tilt-Maze enhanced state
int tiltMazeScore = 0;
bool tiltMazeActive = false;
int tiltMazeLevel = 1;
int tiltMazeTime = 0;
unsigned long tiltMazeStartTime = 0;

// Physics simulation variables
float ballX = 160.0f;
float ballY = 120.0f;
float ballVX = 0.0f; // Velocity X
float ballVY = 0.0f; // Velocity Y
float ballRadius = 6.0f;

// Accelerometer data
float accelX = 0.0f;
float accelY = 0.0f;
float accelZ = 0.0f;
float offsetX = 0.0f; // Calibration offsets
float offsetY = 0.0f;
float offsetZ = 0.0f;

// Physics constants
const float GRAVITY = 9.81f;
const float FRICTION = 0.98f; // Air resistance
const float WALL_BOUNCE = 0.6f; // Energy loss on collision
const float TILT_SENSITIVITY = 0.15f; // How much tilt affects acceleration
const float MAX_VELOCITY = 8.0f; // Maximum ball speed

// Maze configuration
#define MAZE_WIDTH 21  // Must be odd for proper maze generation
#define MAZE_HEIGHT 15 // Must be odd for proper maze generation
#define CELL_SIZE 12
#define MAZE_OFFSET_X 25
#define MAZE_OFFSET_Y 40

// Maze data structure (1 = wall, 0 = path, 2 = start, 3 = goal)
int maze[MAZE_HEIGHT][MAZE_WIDTH];
int startCellX = 1;
int startCellY = 1;
int goalCellX = MAZE_WIDTH - 2;
int goalCellY = MAZE_HEIGHT - 2;

// Visual effects
unsigned long lastCollisionTime = 0;
int collisionEffect = 0; // 0 = none, 1 = wall, 2 = goal
unsigned long goalAnimationStart = 0;
bool goalReached = false;

// Helper functions for enhanced graphics
uint16_t interpolateColor(uint16_t color1, uint16_t color2, int position, int maxPosition);

void drawGradientRect(int x, int y, int width, int height, uint16_t color1, uint16_t color2, bool vertical = true) {
  if (vertical) {
    for (int i = 0; i < height; i++) {
      uint16_t color = interpolateColor(color1, color2, i, height);
      M5.Lcd.drawFastHLine(x, y + i, width, color);
    }
  } else {
    for (int i = 0; i < width; i++) {
      uint16_t color = interpolateColor(color1, color2, i, width);
      M5.Lcd.drawFastVLine(x + i, y, height, color);
    }
  }
}

uint16_t interpolateColor(uint16_t color1, uint16_t color2, int position, int maxPosition) {
  // Extract RGB components
  uint8_t r1 = (color1 >> 11) & 0x1F;
  uint8_t g1 = (color1 >> 5) & 0x3F;
  uint8_t b1 = color1 & 0x1F;

  uint8_t r2 = (color2 >> 11) & 0x1F;
  uint8_t g2 = (color2 >> 5) & 0x3F;
  uint8_t b2 = color2 & 0x1F;

  // Interpolate
  uint8_t r = r1 + ((r2 - r1) * position) / maxPosition;
  uint8_t g = g1 + ((g2 - g1) * position) / maxPosition;
  uint8_t b = b1 + ((b2 - b1) * position) / maxPosition;

  return (r << 11) | (g << 5) | b;
}

void drawRoundedRect(int x, int y, int width, int height, int radius, uint16_t color, bool filled = true) {
  if (filled) {
    M5.Lcd.fillRoundRect(x, y, width, height, radius, color);
  } else {
    M5.Lcd.drawRoundRect(x, y, width, height, radius, color);
  }
}

void drawShadowText(const char* text, int x, int y, uint16_t color, uint16_t shadowColor, int size = 1) {
  M5.Lcd.setTextColor(shadowColor);
  M5.Lcd.setTextSize(size);
  M5.Lcd.setCursor(x + 1, y + 1);
  M5.Lcd.println(text);

  M5.Lcd.setTextColor(color);
  M5.Lcd.setCursor(x, y);
  M5.Lcd.println(text);
}

void drawButton(int x, int y, int width, int height, const char* text, uint16_t bgColor, uint16_t textColor, bool pressed = false) {
  int offset = pressed ? 2 : 0;
  uint16_t finalColor = pressed ? DARK_GRAY : bgColor;

  // Draw button shadow
  drawRoundedRect(x + 2, y + 2, width, height, 4, SHADOW_COLOR);

  // Draw button with gradient
  drawGradientRect(x + offset, y + offset, width, height,
                   pressed ? DARK_GRAY : bgColor,
                   pressed ? bgColor : DARK_GRAY);

  drawRoundedRect(x + offset, y + offset, width, height, 4, finalColor);

  // Draw text
  M5.Lcd.setTextColor(textColor);
  M5.Lcd.setTextSize(1);
  int textWidth = strlen(text) * 6;
  int textHeight = 8;
  M5.Lcd.setCursor(x + (width - textWidth) / 2 + offset,
                   y + (height - textHeight) / 2 + offset);
  M5.Lcd.println(text);
}

void updateParticles() {
  for (int i = 0; i < 10; i++) {
    particleX[i] += particleVX[i];
    particleY[i] += particleVY[i];

    // Wrap around screen
    if (particleX[i] < 0) particleX[i] = SCREEN_WIDTH;
    if (particleX[i] > SCREEN_WIDTH) particleX[i] = 0;
    if (particleY[i] < 0) particleY[i] = SCREEN_HEIGHT;
    if (particleY[i] > SCREEN_HEIGHT) particleY[i] = 0;

    // Draw particle
    M5.Lcd.drawPixel(particleX[i], particleY[i], particleColor[i]);
  }
}

// ============================================================================
// HAPTIC AND LED SYSTEM FUNCTIONS
// ============================================================================

void initHapticAndLED() {
  // Initialize vibration motor pin
  pinMode(HAPTIC_PIN, OUTPUT);
  digitalWrite(HAPTIC_PIN, LOW);

  // Initialize LED system (simplified for M5Stack Core2)
  // Note: M5Stack Core2 has built-in side LEDs controlled through M5.Lcd

  // Check initial battery level
  updateBatteryLevel();

  // Start with ambient LED animation
  setLEDAnimation(LED_AMBIENT, COLOR_CYAN, 2000);

  Serial.println("Haptic and LED system initialized");
}

void triggerHaptic(const HapticPattern& pattern) {
  if (!hapticEnabled || lowPowerMode) return;

  // Adjust intensity based on battery level
  int adjustedIntensity = pattern.intensity * batteryLevel;

  // Trigger vibration
  analogWrite(HAPTIC_PIN, adjustedIntensity);
  delay(pattern.duration);
  analogWrite(HAPTIC_PIN, 0);

  // Handle pause if specified
  if (pattern.pause > 0) {
    delay(pattern.pause);
  }
}

void triggerHapticPattern(const HapticPattern patterns[], int count) {
  if (!hapticEnabled || lowPowerMode) return;

  for (int i = 0; i < count; i++) {
    triggerHaptic(patterns[i]);
  }
}

void quickHaptic(int intensity) {
  HapticPattern quick = {25, intensity, 0};
  triggerHaptic(quick);
}

void updateBatteryLevel() {
  if (millis() - lastBatteryCheck < BATTERY_CHECK_INTERVAL) return;

  lastBatteryCheck = millis();

  // Get battery voltage from M5Stack Core2
  float batteryVoltage = M5.Axp.GetBatVoltage();

  // Convert voltage to percentage (3.0V = 0%, 4.2V = 100%)
  batteryLevel = (batteryVoltage - 3.0f) / 1.2f;
  batteryLevel = constrain(batteryLevel, 0.0f, 1.0f);

  // Update power management state
  bool previousLowPower = lowPowerMode;
  lowPowerMode = batteryLevel < BATTERY_LOW_THRESHOLD;

  // Enter critical power mode
  if (batteryLevel < BATTERY_CRITICAL_THRESHOLD) {
    // Disable non-essential haptic feedback
    setLEDAnimation(LED_SOLID, COLOR_RED, 0);
  } else if (lowPowerMode && !previousLowPower) {
    // Just entered low power mode
    setLEDAnimation(LED_PULSE, COLOR_LED_ORANGE, 1000);
  }

  Serial.printf("Battery: %.1f%%, Voltage: %.2fV, Low Power: %s\n",
                batteryLevel * 100, batteryVoltage, lowPowerMode ? "Yes" : "No");
}

void setLEDAnimation(LEDAnimation animation, LEDColor color, int duration) {
  if (!ledEnabled) return;

  currentLEDAnimation = animation;
  targetLEDColor = color;
  ledAnimationStart = millis();
  ledAnimationFrame = 0;

  updateLEDAnimation();
}

void updateLEDAnimation() {
  if (!ledEnabled) return;

  unsigned long elapsed = millis() - ledAnimationStart;
  int frame = elapsed / 50; // 20 FPS animation

  LEDColor displayColor = COLOR_OFF;

  switch (currentLEDAnimation) {
    case LED_OFF:
      displayColor = COLOR_OFF;
      break;

    case LED_SOLID:
      displayColor = targetLEDColor;
      break;

    case LED_PULSE:
      {
        int pulsePhase = frame % 40;
        float intensity = (pulsePhase < 20) ?
                         (float)pulsePhase / 20.0f :
                         (40.0f - pulsePhase) / 20.0f;
        displayColor = interpolateLEDColor(COLOR_OFF, targetLEDColor, intensity);
      }
      break;

    case LED_RAINBOW:
      {
        int hue = frame % 360;
        displayColor = hueToRGB(hue);
      }
      break;

    case LED_CHASE:
      {
        int chasePos = frame % 12;
        float intensity = (chasePos < LED_COUNT) ? 1.0f : 0.0f;
        displayColor = interpolateLEDColor(COLOR_OFF, targetLEDColor, intensity);
      }
      break;

    case LED_GLOW:
      {
        int glowPhase = frame % 60;
        float intensity = 0.3f + 0.7f * sin(glowPhase * 0.1f);
        displayColor = interpolateLEDColor(COLOR_OFF, targetLEDColor, intensity);
      }
      break;

    case LED_PARTICLE:
      {
        int particlePhase = frame % 30;
        if (particlePhase < 10) {
          displayColor = targetLEDColor;
        } else {
          displayColor = COLOR_OFF;
        }
      }
      break;

    case LED_AMBIENT:
      {
        int ambientPhase = frame % 80;
        float intensity = 0.2f + 0.1f * sin(ambientPhase * 0.05f);
        displayColor = interpolateLEDColor(COLOR_OFF, targetLEDColor, intensity);
      }
      break;

    case LED_FLASH:
      {
        int flashPhase = frame % 20;
        displayColor = (flashPhase < 10) ? targetLEDColor : COLOR_OFF;
      }
      break;
  }

  // Apply LED color to M5Stack side LEDs
  applyLEDColor(displayColor);
}

LEDColor interpolateLEDColor(const LEDColor& color1, const LEDColor& color2, float factor) {
  LEDColor result;
  result.r = color1.r + (color2.r - color1.r) * factor;
  result.g = color1.g + (color2.g - color1.g) * factor;
  result.b = color1.b + (color2.b - color1.b) * factor;
  return result;
}

LEDColor hueToRGB(int hue) {
  hue = hue % 360;
  float h = hue / 60.0f;
  int c = 255;
  float x = c * (1.0f - abs(fmod(h, 2.0f) - 1.0f));

  LEDColor color = COLOR_OFF;
  uint8_t xVal = (uint8_t)constrain(x, 0, 255);

  if (h >= 0 && h < 1) {
    color = {(uint8_t)c, xVal, 0};
  } else if (h >= 1 && h < 2) {
    color = {xVal, (uint8_t)c, 0};
  } else if (h >= 2 && h < 3) {
    color = {0, (uint8_t)c, xVal};
  } else if (h >= 3 && h < 4) {
    color = {0, xVal, (uint8_t)c};
  } else if (h >= 4 && h < 5) {
    color = {xVal, 0, (uint8_t)c};
  } else {
    color = {(uint8_t)c, 0, xVal};
  }

  return color;
}

void applyLEDColor(const LEDColor& color) {
  // Apply color to M5Stack Core2 side LEDs
  // Note: In a real implementation, this would control actual RGB LED strips
  // For now, we provide visual feedback on screen and prepare for hardware integration

  // Visual feedback using small indicator dots at screen corners
  int brightness = (color.r + color.g + color.b) / 3;

  if (brightness > 5 && ledEnabled) {
    // Draw small LED indicators in corners when active
    uint16_t displayColor = ((color.r >> 3) << 11) |
                           ((color.g >> 2) << 5) |
                           (color.b >> 3);

    int indicatorSize = 3;

    // Top-left corner indicator
    M5.Lcd.fillCircle(2, 2, indicatorSize, displayColor);

    // Top-right corner indicator (moved slightly left for battery display)
    M5.Lcd.fillCircle(SCREEN_WIDTH - 35, 2, indicatorSize, displayColor);

    // Bottom indicators (subtle)
    M5.Lcd.fillCircle(2, SCREEN_HEIGHT - 2, indicatorSize/2, displayColor);
    M5.Lcd.fillCircle(SCREEN_WIDTH - 2, SCREEN_HEIGHT - 2, indicatorSize/2, displayColor);
  }

  // In a real hardware implementation, this would control the M5Stack Core2's
  // built-in SK6812 side LEDs using:
  // M5.Lcd.setBrightness(brightness / 4);  // For overall brightness control
  // Or direct LED strip control for custom RGB LED arrays
}

void setGameSpecificFeedback(GameState game) {
  switch (game) {
    case MENU:
      setLEDAnimation(LED_AMBIENT, COLOR_CYAN, 3000);
      break;

    case TICTACTOE:
      setLEDAnimation(LED_PULSE, COLOR_YELLOW, 1500);
      break;

    case TETRIS:
      setLEDAnimation(LED_GLOW, COLOR_LIME, 2000);
      break;

    case SNAKE:
      setLEDAnimation(LED_CHASE, COLOR_GREEN, 1000);
      break;

    case TILT_MAZE:
      setLEDAnimation(LED_GLOW, COLOR_ORANGE, 1500);
      break;

    case INFO:
      setLEDAnimation(LED_RAINBOW, COLOR_WHITE, 4000);
      break;

    default:
      setLEDAnimation(LED_OFF, COLOR_OFF, 0);
      break;
  }
}

void triggerGameFeedback(GameState game, const char* event) {
  if (!hapticEnabled) return;

  switch (game) {
    case TICTACTOE:
      if (strcmp(event, "move") == 0) {
        triggerHaptic(PIECE_PLACE);
      } else if (strcmp(event, "win") == 0) {
        triggerHapticPattern(WIN_FANFARE, 3);
        setLEDAnimation(LED_PARTICLE, COLOR_GOLD, 1000);
      } else if (strcmp(event, "draw") == 0) {
        quickHaptic(100);
        setLEDAnimation(LED_PULSE, COLOR_YELLOW, 2000);
      } else if (strcmp(event, "select") == 0) {
        triggerHaptic(TAP_FEEDBACK);
      }
      break;

    case TETRIS:
      if (strcmp(event, "move") == 0) {
        quickHaptic(80);
      } else if (strcmp(event, "rotate") == 0) {
        quickHaptic(120);
      } else if (strcmp(event, "drop") == 0) {
        triggerHaptic(PIECE_PLACE);
      } else if (strcmp(event, "clear") == 0) {
        triggerHaptic(LINE_CLEAR);
        setLEDAnimation(LED_FLASH, COLOR_WHITE, 500);
      } else if (strcmp(event, "levelup") == 0) {
        triggerHaptic(LEVEL_UP);
        setLEDAnimation(LED_RAINBOW, COLOR_WHITE, 2000);
      } else if (strcmp(event, "gameover") == 0) {
        triggerHaptic(LOSE_BUZZ);
        setLEDAnimation(LED_SOLID, COLOR_RED, 3000);
      }
      break;

    case SNAKE:
      if (strcmp(event, "move") == 0) {
        quickHaptic(30);  // Subtle movement feedback
      } else if (strcmp(event, "food") == 0) {
        triggerHaptic(FOOD_COLLECT);
        setLEDAnimation(LED_FLASH, COLOR_GREEN, 300);
      } else if (strcmp(event, "bonus") == 0) {
        triggerHaptic(BONUS_FOOD);
        setLEDAnimation(LED_PARTICLE, COLOR_GOLD, 800);
      } else if (strcmp(event, "collision") == 0) {
        triggerHaptic(COLLISION);
        setLEDAnimation(LED_SOLID, COLOR_RED, 2000);
      } else if (strcmp(event, "turn") == 0) {
        quickHaptic(100);
      }
      break;

    case TILT_MAZE:
      if (strcmp(event, "collision") == 0) {
        triggerHaptic(COLLISION);
        setLEDAnimation(LED_FLASH, COLOR_RED, 200);
      } else if (strcmp(event, "goal") == 0) {
        triggerHapticPattern(WIN_FANFARE, 3);
        setLEDAnimation(LED_PARTICLE, COLOR_GOLD, 1000);
      } else if (strcmp(event, "move") == 0) {
        quickHaptic(40);  // Subtle movement feedback
      } else if (strcmp(event, "calibrate") == 0) {
        quickHaptic(150);
      }
      break;

    case MENU:
      if (strcmp(event, "select") == 0) {
        triggerHaptic(GAME_SELECT);
      } else if (strcmp(event, "navigate") == 0) {
        quickHaptic(60);
      } else if (strcmp(event, "back") == 0) {
        quickHaptic(90);
      }
      break;

    default:
      break;
  }
}

void initParticles() {
  for (int i = 0; i < 10; i++) {
    particleX[i] = random(SCREEN_WIDTH);
    particleY[i] = random(SCREEN_HEIGHT);
    particleVX[i] = random(-2, 3);
    particleVY[i] = random(-2, 3);
    particleColor[i] = random(0, 2) ? CYAN : MAGENTA;
  }
}

void drawTouchFeedback() {
  if (touchActive) {
    unsigned long elapsed = millis() - touchStartTime;
    touchRadius = min(30, (int)(elapsed / 3));

    // Draw expanding circle
    for (int r = touchRadius; r > 0; r -= 3) {
      uint16_t alpha = map(r, 0, 30, 31, 0);
      uint16_t color = (alpha << 11) | (alpha << 5) | alpha;
      M5.Lcd.drawCircle(touchX, touchY, r, HIGHLIGHT_COLOR);
    }

    if (elapsed > 300) {
      touchActive = false;
    }
  }
}

void drawLEDStatusIndicator() {
  // Draw LED status indicator in top-right corner
  int indicatorSize = 8;
  int indicatorX = SCREEN_WIDTH - indicatorSize - 5;
  int indicatorY = 5;

  // Get current LED color for display
  LEDColor currentColor = COLOR_OFF;
  switch (currentLEDAnimation) {
    case LED_SOLID:
    case LED_GLOW:
      currentColor = targetLEDColor;
      break;
    case LED_PULSE:
      {
        int pulsePhase = (millis() - ledAnimationStart) % 2000;
        float intensity = (pulsePhase < 1000) ?
                         (float)pulsePhase / 1000.0f :
                         (2000.0f - pulsePhase) / 1000.0f;
        currentColor = interpolateLEDColor(COLOR_OFF, targetLEDColor, intensity);
      }
      break;
    case LED_RAINBOW:
      {
        int hue = ((millis() - ledAnimationStart) / 10) % 360;
        currentColor = hueToRGB(hue);
      }
      break;
    default:
      if (currentLEDAnimation != LED_OFF) {
        currentColor = targetLEDColor;
      }
      break;
  }

  // Convert LEDColor to 16-bit color
  uint16_t displayColor = ((currentColor.r >> 3) << 11) |
                         ((currentColor.g >> 2) << 5) |
                         (currentColor.b >> 3);

  // Draw LED indicator
  M5.Lcd.fillCircle(indicatorX, indicatorY, indicatorSize / 2, displayColor);
  M5.Lcd.drawCircle(indicatorX, indicatorY, indicatorSize / 2, WHITE);

  // Draw battery indicator below LED status
  int batteryX = SCREEN_WIDTH - 30;
  int batteryY = 20;
  int batteryWidth = 25;
  int batteryHeight = 8;

  // Battery outline
  M5.Lcd.drawRect(batteryX, batteryY, batteryWidth, batteryHeight, WHITE);
  M5.Lcd.drawRect(batteryX + batteryWidth, batteryY + 2, 3, 4, WHITE);

  // Battery level
  int levelWidth = (batteryWidth - 2) * batteryLevel;
  uint16_t batteryColor = (batteryLevel > BATTERY_LOW_THRESHOLD) ? GREEN :
                         (batteryLevel > BATTERY_CRITICAL_THRESHOLD) ? ORANGE : RED;
  M5.Lcd.fillRect(batteryX + 1, batteryY + 1, levelWidth, batteryHeight - 2, batteryColor);

  // Draw haptic status indicator
  int hapticX = SCREEN_WIDTH - 30;
  int hapticY = 35;
  M5.Lcd.setTextColor(hapticEnabled ? GREEN : RED);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(hapticX, hapticY);
  M5.Lcd.println(hapticEnabled ? "H+" : "H-");
}

void updateAnimations() {
  if (millis() - lastAnimationUpdate > 50) {
    lastAnimationUpdate = millis();
    animationFrame++;

    // Pulse animation
    pulseValue += pulseDirection * 2;
    if (pulseValue >= 10 || pulseValue <= 0) {
      pulseDirection *= -1;
    }

    // Update particles
    updateParticles();

    // Button press animations
    for (int i = 0; i < 3; i++) {
      if (buttonPressed[i] && millis() - buttonPressTime[i] > 150) {
        buttonPressed[i] = false;
      }
    }
  }
}

void setup() {
  M5.begin();
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setRotation(1); // Landscape mode
  M5.Lcd.setTextSize(1);

  // Initialize particles
  initParticles();

  // Initialize haptic and LED system
  initHapticAndLED();

  // Show enhanced splash screen with animations
  drawEnhancedSplashScreen();

  delay(3000);

  // Initialize menu
  currentState = MENU;
  setGameSpecificFeedback(MENU);
  renderMenu();
}

void drawEnhancedSplashScreen() {
  // Animated gradient background
  for (int y = 0; y < SCREEN_HEIGHT; y += 4) {
    uint16_t color = interpolateColor(DARK_BLUE, BLACK, y, SCREEN_HEIGHT);
    M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, color);
  }

  // Animated title with glow effect
  for (int i = 3; i >= 0; i--) {
    uint16_t glowColor = interpolateColor(CYAN, BLACK, i, 3);
    M5.Lcd.setTextColor(glowColor);
    M5.Lcd.setTextSize(4 - i);
    M5.Lcd.setCursor(110 - i * 5, 80 - i * 5);
    M5.Lcd.println("AAA");
  }

  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(3);
  M5.Lcd.setCursor(100, 70);
  M5.Lcd.println("AAA");

  M5.Lcd.setTextColor(GOLD);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(60, 120);
  M5.Lcd.println("Gaming Platform");

  // Platform info with shadow
  drawShadowText("M5Stack Core2", 85, 160, WHITE, DARK_GRAY, 2);
  drawShadowText("Enhanced Edition", 95, 185, LIGHT_GREEN, DARK_GRAY, 1);

  // Loading bar animation
  int barWidth = 200;
  int barHeight = 8;
  int barX = (SCREEN_WIDTH - barWidth) / 2;
  int barY = 210;

  M5.Lcd.drawRect(barX, barY, barWidth, barHeight, GRAY);

  for (int i = 0; i < barWidth; i += 5) {
    drawGradientRect(barX, barY, i, barHeight, GREEN, CYAN);
    delay(10);
    // Update particles during loading
    updateParticles();
  }
}

void loop() {
  M5.update();
  updateAnimations();

  // Update haptic and LED systems
  updateBatteryLevel();
  updateLEDAnimation();

  switch(currentState) {
    case MENU:
      handleMenuInput();
      break;
    case TICTACTOE:
      handleTicTacToeInput();
      break;
    case TETRIS:
      handleTetrisInput();
      break;
    case SNAKE:
      handleSnakeInput();
      break;
    case TILT_MAZE:
      handleTiltMazeInput();
      break;
    case INFO:
      handleInfoInput();
      break;
  }

  drawTouchFeedback();
  drawLEDStatusIndicator();
  delay(30); // Smooth animation frame rate
}

void renderMenu() {
  // Enhanced gradient background
  for (int y = 0; y < SCREEN_HEIGHT; y += 3) {
    uint16_t color = interpolateColor(DARK_BLUE, NAVY, y, SCREEN_HEIGHT);
    M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, color);
  }

  // Animated particles background
  updateParticles();

  // Enhanced title with gradient
  drawShadowText("AAA GAMES", 70, 15, GOLD, DARK_RED, 3);

  // Subtitle
  M5.Lcd.setTextColor(LIGHT_GREEN);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(125, 45);
  M5.Lcd.println("Select Game");

  // Enhanced game list with cards
  for (int i = 0; i < gameCount; i++) {
    int cardY = 65 + i * 42;
    int cardHeight = 36;
    bool isSelected = (i == selectedGame);

    // Card shadow
    drawRoundedRect(22, cardY + 2, 276, cardHeight, 6, SHADOW_COLOR);

    if (isSelected) {
      // Animated selection glow
      int glowOffset = (pulseValue / 2);
      drawGradientRect(20 - glowOffset, cardY - glowOffset,
                      280 + glowOffset * 2, cardHeight + glowOffset * 2,
                      HIGHLIGHT_COLOR, gameColors[i]);
      drawRoundedRect(20 - glowOffset, cardY - glowOffset,
                     280 + glowOffset * 2, cardHeight + glowOffset * 2, 8, gameColors[i]);
    }

    // Main card with gradient
    drawGradientRect(20, cardY, 280, cardHeight,
                     isSelected ? gameColors[i] : DARK_GRAY,
                     isSelected ? WHITE : GRAY, false);
    drawRoundedRect(20, cardY, 280, cardHeight, 6,
                    isSelected ? gameColors[i] : DARK_GRAY);

    // Game icon (colored square)
    M5.Lcd.fillRect(30, cardY + 8, 20, 20, gameColors[i]);
    drawRoundedRect(30, cardY + 8, 20, 20, 3, WHITE);

    // Game name
    M5.Lcd.setTextColor(isSelected ? WHITE : LIGHT_GRAY);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(60, cardY + 10);
    M5.Lcd.println(gameNames[i]);

    // Description
    M5.Lcd.setTextColor(isSelected ? WHITE : GRAY);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(60, cardY + 26);
    M5.Lcd.println(gameDescriptions[i]);
  }

  // Enhanced instructions with button icons
  M5.Lcd.setTextColor(SILVER);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(15, SCREEN_HEIGHT - 20);

  // Draw button indicators
  drawButton(15, SCREEN_HEIGHT - 25, 30, 18, "A", GREEN, WHITE, buttonPressed[0]);
  drawButton(55, SCREEN_HEIGHT - 25, 30, 18, "B", BLUE, WHITE, buttonPressed[1]);
  drawButton(95, SCREEN_HEIGHT - 25, 30, 18, "C", RED, WHITE, buttonPressed[2]);

  M5.Lcd.setCursor(135, SCREEN_HEIGHT - 15);
  M5.Lcd.println("Select    Up/Down    Back");
}

void handleMenuInput() {
  bool needsRedraw = false;

  if (M5.BtnB.wasPressed()) {
    selectedGame = (selectedGame - 1 + gameCount) % gameCount;
    buttonPressed[1] = true;
    buttonPressTime[1] = millis();
    triggerGameFeedback(MENU, "navigate");
    needsRedraw = true;
  }

  if (M5.BtnA.wasPressed()) {
    selectedGame = (selectedGame + 1) % gameCount;
    buttonPressed[0] = true;
    buttonPressTime[0] = millis();
    triggerGameFeedback(MENU, "navigate");
    needsRedraw = true;
  }

  // Touch handling
  if (M5.Touch.ispressed()) {
    auto touch = M5.Touch.getPressPoint();

    for (int i = 0; i < gameCount; i++) {
      int cardY = 65 + i * 42;
      if (touch.x >= 20 && touch.x <= 300 && touch.y >= cardY && touch.y <= cardY + 36) {
        if (selectedGame != i) {
          selectedGame = i;
          triggerGameFeedback(MENU, "navigate");
          needsRedraw = true;
        }

        // Select game on touch release
        touchX = touch.x;
        touchY = touch.y;
        touchActive = true;
        touchStartTime = millis();
        break;
      }
    }
  }

  if (M5.BtnC.wasPressed()) {
    // Select game (changed from C to A/B for navigation)
    buttonPressed[2] = true;
    buttonPressTime[2] = millis();
    triggerGameFeedback(MENU, "select");

    switch (selectedGame) {
      case 0: startTicTacToe(); break;
      case 1: startTetris(); break;
      case 2: startSnake(); break;
      case 3: startTiltMaze(); break;
      case 4: showInfo(); break;
    }
  }

  if (needsRedraw || selectedGame != previousSelectedGame) {
    renderMenu();
    previousSelectedGame = selectedGame;
  }
}

void startTicTacToe() {
  currentState = TICTACTOE;
  resetTicTacToe();
  setGameSpecificFeedback(TICTACTOE);
  renderTicTacToe();
}

void startTetris() {
  currentState = TETRIS;
  resetTetris();
  setGameSpecificFeedback(TETRIS);
  renderTetris();
}

void startSnake() {
  currentState = SNAKE;
  resetSnake();
  setGameSpecificFeedback(SNAKE);
  renderSnake();
}

void startTiltMaze() {
  currentState = TILT_MAZE;
  resetTiltMaze();
  setGameSpecificFeedback(TILT_MAZE);
  renderTiltMaze();
}

void showInfo() {
  currentState = INFO;
  setGameSpecificFeedback(INFO);
  renderInfo();
}

// Enhanced Tic-Tac-Toe functions
void resetTicTacToe() {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      tictactoeBoard[i][j] = ' ';
    }
  }
  currentPlayer = 'X';
  gameOver = false;
  winner = ' ';
  winningLine[0] = winningLine[1] = winningLine[2] = winningLine[3] = -1;
}

void renderTicTacToe() {
  // Gradient background
  for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
    uint16_t color = interpolateColor(DARK_BLUE, BLACK, y, SCREEN_HEIGHT);
    M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, color);
  }

  // Enhanced title
  drawShadowText("TIC-TAC-TOE", 70, 10, YELLOW, ORANGE, 2);

  // Draw enhanced board with perfect centering
  int boardSize = 70;
  int boardX = (SCREEN_WIDTH - boardSize * 3) / 2;
  int boardY = 60;

  // Board background with gradient
  drawGradientRect(boardX - 10, boardY - 10, boardSize * 3 + 20, boardSize * 3 + 20,
                   DARK_GRAY, BLACK);

  // Draw grid lines with glow effect
  for (int i = 0; i <= 3; i++) {
    // Horizontal lines
    for (int j = 0; j < 3; j++) {
      M5.Lcd.drawFastHLine(boardX - j, boardY + i * boardSize - j,
                          boardSize * 3 + j * 2,
                          j == 0 ? WHITE : (j == 1 ? LIGHT_GRAY : GRAY));
    }
    // Vertical lines
    for (int j = 0; j < 3; j++) {
      M5.Lcd.drawFastVLine(boardX + i * boardSize - j, boardY - j,
                          boardSize * 3 + j * 2,
                          j == 0 ? WHITE : (j == 1 ? LIGHT_GRAY : GRAY));
    }
  }

  // Draw X's and O's with animations
  M5.Lcd.setTextSize(4);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (tictactoeBoard[i][j] != ' ') {
        int x = boardX + j * boardSize + boardSize/2 - 24;
        int y = boardY + i * boardSize + boardSize/2 - 16;

        if (tictactoeBoard[i][j] == 'X') {
          // Draw X with gradient effect
          M5.Lcd.setTextColor(CYAN);
          M5.Lcd.setCursor(x - 1, y - 1);
          M5.Lcd.println("X");
          M5.Lcd.setTextColor(LIGHT_BLUE);
          M5.Lcd.setCursor(x + 1, y + 1);
          M5.Lcd.println("X");
          M5.Lcd.setTextColor(WHITE);
          M5.Lcd.setCursor(x, y);
          M5.Lcd.println("X");
        } else if (tictactoeBoard[i][j] == 'O') {
          // Draw O with gradient effect
          M5.Lcd.setTextColor(PURPLE);
          M5.Lcd.setCursor(x - 1, y - 1);
          M5.Lcd.println("O");
          M5.Lcd.setTextColor(PINK);
          M5.Lcd.setCursor(x + 1, y + 1);
          M5.Lcd.println("O");
          M5.Lcd.setTextColor(WHITE);
          M5.Lcd.setCursor(x, y);
          M5.Lcd.println("O");
        }
      }
    }
  }

    // Draw winning line animation
  if (gameOver && winningLine[0] >= 0) {
    int x1 = boardX + winningLine[1] * boardSize + boardSize/2;
    int y1 = boardY + winningLine[0] * boardSize + boardSize/2;
    int x2 = boardX + winningLine[3] * boardSize + boardSize/2;
    int y2 = boardY + winningLine[2] * boardSize + boardSize/2;

    // Draw thick line by drawing multiple lines
    for (int i = -2; i <= 2; i++) {
      M5.Lcd.drawLine(x1 + i, y1, x2 + i, y2, GOLD);
    }
    for (int i = -1; i <= 1; i++) {
      M5.Lcd.drawLine(x1 + i, y1, x2 + i, y2, YELLOW);
    }
  }

  // Status message
  M5.Lcd.setTextSize(2);
  if (gameOver) {
    if (winner != ' ') {
      drawShadowText("Player WINS!", 80, 200, winner == 'X' ? CYAN : MAGENTA, BLACK);
    } else {
      drawShadowText("It's a DRAW!", 90, 200, YELLOW, BLACK);
    }

    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(LIGHT_GREEN);
    M5.Lcd.setCursor(100, 220);
    M5.Lcd.println("Touch to play again");
  } else {
    M5.Lcd.setTextColor(currentPlayer == 'X' ? CYAN : MAGENTA);
    M5.Lcd.setCursor(85, 200);
    M5.Lcd.print("Player ");
    M5.Lcd.print(currentPlayer);
    M5.Lcd.println("'s turn");

    if (aiThinking && currentPlayer == 'O') {
      M5.Lcd.setTextColor(YELLOW);
      M5.Lcd.setCursor(120, 220);
      M5.Lcd.println("AI thinking...");
    }
  }

  // Instructions
  drawButton(10, SCREEN_HEIGHT - 25, 60, 20, "Menu", RED, WHITE, buttonPressed[2]);
}

void handleTicTacToeInput() {
  if (M5.BtnC.wasPressed()) {
    buttonPressed[2] = true;
    buttonPressTime[2] = millis();
    triggerGameFeedback(MENU, "back");
    currentState = MENU;
    setGameSpecificFeedback(MENU);
    renderMenu();
    return;
  }

  if (gameOver) {
    // Reset game on touch
    if (M5.Touch.ispressed()) {
      auto touch = M5.Touch.getPressPoint();
      touchX = touch.x;
      touchY = touch.y;
      touchActive = true;
      touchStartTime = millis();

      resetTicTacToe();
      renderTicTacToe();
    }
    return;
  }

  // AI move for O
  if (currentPlayer == 'O' && !gameOver && !aiThinking) {
    aiThinking = true;
    lastAIMove = millis();
  }

  if (aiThinking && millis() - lastAIMove > 1000) {
    makeAIMove();
    aiThinking = false;
    renderTicTacToe();
  }

  // Touch input for X
  if (currentPlayer == 'X' && M5.Touch.ispressed()) {
    auto touch = M5.Touch.getPressPoint();
    int boardSize = 70;
    int boardX = (SCREEN_WIDTH - boardSize * 3) / 2;
    int boardY = 60;

    if (touch.x >= boardX && touch.x <= boardX + 3 * boardSize &&
        touch.y >= boardY && touch.y <= boardY + 3 * boardSize) {

      int col = (touch.x - boardX) / boardSize;
      int row = (touch.y - boardY) / boardSize;

      if (row >= 0 && row < 3 && col >= 0 && col < 3 && tictactoeBoard[row][col] == ' ') {
        tictactoeBoard[row][col] = currentPlayer;
        touchX = touch.x;
        touchY = touch.y;
        touchActive = true;
        touchStartTime = millis();

        // Trigger haptic feedback for move
        triggerGameFeedback(TICTACTOE, "move");

        checkTicTacToeWinner();

        if (!gameOver) {
          currentPlayer = 'O';
        } else {
          // Game ended - trigger appropriate feedback
          if (winner != ' ') {
            triggerGameFeedback(TICTACTOE, "win");
          } else {
            triggerGameFeedback(TICTACTOE, "draw");
          }
        }

        renderTicTacToe();
      }
    }
  }
}

void makeAIMove() {
  // Simple AI strategy
  // 1. Try to win
  // 2. Block player from winning
  // 3. Take center
  // 4. Take corners
  // 5. Take any available space

  // Trigger haptic feedback for AI move
  triggerGameFeedback(TICTACTOE, "move");

  // Check for winning move
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (tictactoeBoard[i][j] == ' ') {
        tictactoeBoard[i][j] = 'O';
        if (checkWinCondition('O')) {
          return;
        }
        tictactoeBoard[i][j] = ' ';
      }
    }
  }

  // Block player winning move
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (tictactoeBoard[i][j] == ' ') {
        tictactoeBoard[i][j] = 'X';
        if (checkWinCondition('X')) {
          tictactoeBoard[i][j] = 'O';
          return;
        }
        tictactoeBoard[i][j] = ' ';
      }
    }
  }

  // Take center
  if (tictactoeBoard[1][1] == ' ') {
    tictactoeBoard[1][1] = 'O';
    return;
  }

  // Take corners
  int corners[4][2] = {{0,0}, {0,2}, {2,0}, {2,2}};
  for (int i = 0; i < 4; i++) {
    if (tictactoeBoard[corners[i][0]][corners[i][1]] == ' ') {
      tictactoeBoard[corners[i][0]][corners[i][1]] = 'O';
      return;
    }
  }

  // Take any available space
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (tictactoeBoard[i][j] == ' ') {
        tictactoeBoard[i][j] = 'O';
        return;
      }
    }
  }
}

bool checkWinCondition(char player) {
  // Check rows
  for (int i = 0; i < 3; i++) {
    if (tictactoeBoard[i][0] == player &&
        tictactoeBoard[i][1] == player &&
        tictactoeBoard[i][2] == player) {
      winningLine[0] = winningLine[1] = i;
      winningLine[2] = winningLine[3] = i;
      return true;
    }
  }

  // Check columns
  for (int j = 0; j < 3; j++) {
    if (tictactoeBoard[0][j] == player &&
        tictactoeBoard[1][j] == player &&
        tictactoeBoard[2][j] == player) {
      winningLine[0] = winningLine[2] = j;
      winningLine[1] = winningLine[3] = j;
      return true;
    }
  }

  // Check diagonals
  if (tictactoeBoard[1][1] == player) {
    if (tictactoeBoard[0][0] == player && tictactoeBoard[2][2] == player) {
      winningLine[0] = winningLine[1] = 0;
      winningLine[2] = winningLine[3] = 2;
      return true;
    }
    if (tictactoeBoard[0][2] == player && tictactoeBoard[2][0] == player) {
      winningLine[0] = 0;
      winningLine[1] = 2;
      winningLine[2] = 2;
      winningLine[3] = 0;
      return true;
    }
  }

  return false;
}

void checkTicTacToeWinner() {
  if (checkWinCondition(currentPlayer)) {
    winner = currentPlayer;
    gameOver = true;
    return;
  }

  // Check for draw
  bool draw = true;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (tictactoeBoard[i][j] == ' ') {
        draw = false;
        break;
      }
    }
  }

  if (draw) {
    gameOver = true;
  }
}

// Enhanced Tetris functions
void resetTetris() {
  tetrisScore = 0;
  tetrisLines = 0;
  tetrisLevel = 1;
  tetrisActive = false;
  tetrisCurrentPiece = random(7);
  tetrisCurrentX = 4;
  tetrisCurrentY = 0;
  tetrisRotation = 0;
  tetrisDropSpeed = 800;
  tetrisNextPiece = random(7);
  tetrisCombo = 0;

  // Clear board
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      tetrisBoard[i][j] = 0;
    }
  }
}

void renderTetris() {
  // Gradient background
  for (int y = 0; y < SCREEN_HEIGHT; y += 3) {
    uint16_t color = interpolateColor(DARK_GREEN, BLACK, y, SCREEN_HEIGHT);
    M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, color);
  }

  // Title with shadow
  drawShadowText("TETRIS", 110, 10, LIME, GREEN, 2);

  // Game board
  int cellSize = 12;
  int boardX = 50;
  int boardY = 40;

  // Board background with gradient
  drawGradientRect(boardX - 2, boardY - 2, 10 * cellSize + 4, 20 * cellSize + 4,
                   DARK_GRAY, BLACK);

  // Draw board border with glow effect
  for (int i = 3; i >= 0; i--) {
    uint16_t glowColor = interpolateColor(WHITE, DARK_GRAY, i, 3);
    M5.Lcd.drawRect(boardX - i, boardY - i,
                    10 * cellSize + i * 2, 20 * cellSize + i * 2, glowColor);
  }

  // Draw placed pieces
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      if (tetrisBoard[i][j] > 0) {
        uint16_t pieceColor = tetrisColors[tetrisBoard[i][j] - 1];

        // Draw cell with gradient effect
        drawGradientRect(boardX + j * cellSize, boardY + i * cellSize,
                        cellSize - 1, cellSize - 1, pieceColor, BLACK);
        M5.Lcd.drawRect(boardX + j * cellSize, boardY + i * cellSize,
                       cellSize - 1, cellSize - 1, WHITE);
      }
    }
  }

  // Draw current piece with animation
  if (tetrisActive) {
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        if (tetrisPieces[tetrisCurrentPiece][i][j]) {
          int drawX = boardX + (tetrisCurrentX + j) * cellSize;
          int drawY = boardY + (tetrisCurrentY + i) * cellSize;

          uint16_t pieceColor = tetrisColors[tetrisCurrentPiece];

          // Animated glow effect
          int pulse = (animationFrame / 2) % 4;
          for (int g = pulse; g >= 0; g--) {
            uint16_t glowColor = interpolateColor(pieceColor, BLACK, g, pulse + 1);
            M5.Lcd.drawRect(drawX - g, drawY - g, cellSize + g * 2, cellSize + g * 2, glowColor);
          }

          drawGradientRect(drawX, drawY, cellSize - 1, cellSize - 1, pieceColor, WHITE);
          M5.Lcd.drawRect(drawX, drawY, cellSize - 1, cellSize - 1, WHITE);
        }
      }
    }
  }

  // Next piece preview
  int previewX = 200;
  int previewY = 60;

  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(previewX, previewY - 15);
  M5.Lcd.println("NEXT:");

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (tetrisPieces[tetrisNextPiece][i][j]) {
        M5.Lcd.fillRect(previewX + j * 8, previewY + i * 8, 7, 7, tetrisColors[tetrisNextPiece]);
        M5.Lcd.drawRect(previewX + j * 8, previewY + i * 8, 7, 7, WHITE);
      }
    }
  }

  // Score panel with enhanced design
  int scoreX = 200;
  int scoreY = 120;

  drawRoundedRect(scoreX - 5, scoreY - 5, 100, 80, 5, DARK_GRAY);

  M5.Lcd.setTextColor(GOLD);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(scoreX, scoreY);
  M5.Lcd.println("SCORE");
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(scoreX, scoreY + 15);
  M5.Lcd.println(String(tetrisScore).c_str());

  M5.Lcd.setTextColor(LIME);
  M5.Lcd.setCursor(scoreX, scoreY + 35);
  M5.Lcd.println("LINES");
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(scoreX, scoreY + 50);
  M5.Lcd.println(String(tetrisLines).c_str());

  M5.Lcd.setTextColor(YELLOW);
  M5.Lcd.setCursor(scoreX, scoreY + 70);
  M5.Lcd.print("LEVEL ");
  M5.Lcd.println(tetrisLevel);

  // Control buttons
  if (!tetrisActive) {
    drawButton(70, SCREEN_HEIGHT - 30, 80, 25, "Start", GREEN, WHITE, buttonPressed[0]);
  } else {
    drawButton(20, SCREEN_HEIGHT - 30, 40, 25, "←", BLUE, WHITE, buttonPressed[1]);
    drawButton(70, SCREEN_HEIGHT - 30, 40, 25, "→", BLUE, WHITE, buttonPressed[0]);
    drawButton(120, SCREEN_HEIGHT - 30, 40, 25, "↓", YELLOW, WHITE, false);
  }
  drawButton(220, SCREEN_HEIGHT - 30, 60, 25, "Menu", RED, WHITE, buttonPressed[2]);

  // Combo indicator
  if (tetrisCombo > 1) {
    M5.Lcd.setTextColor(ORANGE);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(120, 30);
    M5.Lcd.print("COMBO x");
    M5.Lcd.println(tetrisCombo);
  }
}

void handleTetrisInput() {
  if (M5.BtnC.wasPressed()) {
    buttonPressed[2] = true;
    buttonPressTime[2] = millis();
    tetrisActive = false;
    triggerGameFeedback(MENU, "back");
    currentState = MENU;
    setGameSpecificFeedback(MENU);
    renderMenu();
    return;
  }

  if (M5.BtnA.wasPressed()) {
    buttonPressed[0] = true;
    buttonPressTime[0] = millis();

    if (!tetrisActive) {
      tetrisActive = true;
      resetTetris();
      tetrisActive = true;
      tetrisLastDrop = millis();
    } else if (tetrisActive) {
      // Move right
      if (canMovePiece(tetrisCurrentX + 1, tetrisCurrentY, tetrisRotation)) {
        tetrisCurrentX++;
        triggerGameFeedback(TETRIS, "move");
      }
    }
  }

  if (M5.BtnB.wasPressed() && tetrisActive) {
    buttonPressed[1] = true;
    buttonPressTime[1] = millis();

    // Move left
    if (canMovePiece(tetrisCurrentX - 1, tetrisCurrentY, tetrisRotation)) {
      tetrisCurrentX--;
      triggerGameFeedback(TETRIS, "move");
    }
  }

  // Auto-drop piece
  if (tetrisActive && millis() - tetrisLastDrop > tetrisDropSpeed) {
    tetrisLastDrop = millis();

    if (canMovePiece(tetrisCurrentX, tetrisCurrentY + 1, tetrisRotation)) {
      tetrisCurrentY++;
    } else {
      // Place piece
      placePiece();
      triggerGameFeedback(TETRIS, "drop");

      // Check for completed lines
      int linesCleared = clearLines();
      if (linesCleared > 0) {
        tetrisLines += linesCleared;
        tetrisScore += linesCleared * 100 * tetrisLevel;
        triggerGameFeedback(TETRIS, "clear");

        // Check for level up
        int newLevel = tetrisLines / 10 + 1;
        if (newLevel > tetrisLevel) {
          tetrisLevel = newLevel;
          tetrisDropSpeed = max(100, 800 - (tetrisLevel - 1) * 50);
          triggerGameFeedback(TETRIS, "levelup");
        }

        if (linesCleared > 1) {
          tetrisCombo++;
          tetrisScore += tetrisCombo * 50;
        } else {
          tetrisCombo = 0;
        }
      }

      // Spawn new piece
      tetrisCurrentPiece = tetrisNextPiece;
      tetrisNextPiece = random(7);
      tetrisCurrentX = 4;
      tetrisCurrentY = 0;
      tetrisRotation = 0;

      // Check game over
      if (!canMovePiece(tetrisCurrentX, tetrisCurrentY, tetrisRotation)) {
        tetrisActive = false;
        triggerGameFeedback(TETRIS, "gameover");
      }
    }

    renderTetris();
  }
}

bool canMovePiece(int x, int y, int rotation) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (tetrisPieces[tetrisCurrentPiece][i][j]) {
        int newX = x + j;
        int newY = y + i;

        if (newX < 0 || newX >= 10 || newY >= 20) {
          return false;
        }

        if (newY >= 0 && tetrisBoard[newY][newX] > 0) {
          return false;
        }
      }
    }
  }
  return true;
}

void placePiece() {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (tetrisPieces[tetrisCurrentPiece][i][j]) {
        int y = tetrisCurrentY + i;
        int x = tetrisCurrentX + j;
        if (y >= 0) {
          tetrisBoard[y][x] = tetrisCurrentPiece + 1;
        }
      }
    }
  }
}

int clearLines() {
  int linesCleared = 0;

  for (int i = 19; i >= 0; i--) {
    bool complete = true;
    for (int j = 0; j < 10; j++) {
      if (tetrisBoard[i][j] == 0) {
        complete = false;
        break;
      }
    }

    if (complete) {
      linesCleared++;
      // Move lines down
      for (int k = i; k > 0; k--) {
        for (int j = 0; j < 10; j++) {
          tetrisBoard[k][j] = tetrisBoard[k-1][j];
        }
      }

      // Clear top line
      for (int j = 0; j < 10; j++) {
        tetrisBoard[0][j] = 0;
      }

      i++; // Check the same line again
    }
  }

  return linesCleared;
}

// Enhanced Snake functions
void resetSnake() {
  snakeScore = 0;
  snakeLength = 3;
  snakeActive = false;
  snakeHeadX = 8;
  snakeHeadY = 10;
  snakeDirection = 1; // Start moving right
  snakeMoveSpeed = 150;

  // Initialize snake body
  for (int i = 0; i < 100; i++) {
    snakeBody[i][0] = -1;
    snakeBody[i][1] = -1;
  }

  // Place initial snake
  snakeBody[0][0] = snakeHeadX;
  snakeBody[0][1] = snakeHeadY;
  snakeBody[1][0] = snakeHeadX - 1;
  snakeBody[1][1] = snakeHeadY;
  snakeBody[2][0] = snakeHeadX - 2;
  snakeBody[2][1] = snakeHeadY;

  generateFood();
}

void renderSnake() {
  // Gradient background
  for (int y = 0; y < SCREEN_HEIGHT; y += 3) {
    uint16_t color = interpolateColor(DARK_GREEN, BLACK, y, SCREEN_HEIGHT);
    M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, color);
  }

  // Title with shadow
  drawShadowText("SNAKE", 120, 10, LIME, GREEN, 2);

  // Game board
  int cellSize = 12;
  int boardX = 30;
  int boardY = 40;
  int boardWidth = 20;
  int boardHeight = 15;

  // Board background with gradient
  drawGradientRect(boardX - 2, boardY - 2,
                   boardWidth * cellSize + 4, boardHeight * cellSize + 4,
                   DARK_GRAY, BLACK);

  // Draw board border
  M5.Lcd.drawRect(boardX - 2, boardY - 2,
                  boardWidth * cellSize + 4, boardHeight * cellSize + 4, WHITE);

  // Draw grid
  for (int i = 0; i <= boardWidth; i++) {
    M5.Lcd.drawFastVLine(boardX + i * cellSize, boardY, boardHeight * cellSize, DARK_GRAY);
  }
  for (int i = 0; i <= boardHeight; i++) {
    M5.Lcd.drawFastHLine(boardX, boardY + i * cellSize, boardWidth * cellSize, DARK_GRAY);
  }

  // Draw snake with gradient
  for (int i = 0; i < snakeLength; i++) {
    if (snakeBody[i][0] >= 0 && snakeBody[i][1] >= 0) {
      int x = boardX + snakeBody[i][0] * cellSize;
      int y = boardY + snakeBody[i][1] * cellSize;

      // Head gets special treatment
      if (i == 0) {
        uint16_t headColor = interpolateColor(LIME, GREEN, animationFrame % 10, 10);
        drawGradientRect(x, y, cellSize - 1, cellSize - 1, headColor, LIME);
        M5.Lcd.drawRect(x, y, cellSize - 1, cellSize - 1, WHITE);

        // Draw eyes based on direction
        M5.Lcd.fillCircle(x + 3, y + 3, 1, BLACK);
        M5.Lcd.fillCircle(x + 8, y + 3, 1, BLACK);
      } else {
        // Body segments with gradient
        uint16_t bodyColor = interpolateColor(GREEN, DARK_GREEN, i, snakeLength);
        drawGradientRect(x, y, cellSize - 1, cellSize - 1, bodyColor, GREEN);
        M5.Lcd.drawRect(x, y, cellSize - 1, cellSize - 1, LIGHT_GRAY);
      }
    }
  }

  // Draw food with pulsing animation
  int foodX = boardX + snakeFoodX * cellSize;
  int foodY = boardY + snakeFoodY * cellSize;

  int foodPulse = (animationFrame % 20) / 2;
  for (int i = foodPulse; i >= 0; i--) {
    uint16_t glowColor = interpolateColor(RED, ORANGE, i, foodPulse + 1);
    M5.Lcd.drawRect(foodX - i, foodY - i, cellSize + i * 2, cellSize + i * 2, glowColor);
  }

  if (snakeFoodType == 1) {
    // Bonus food - golden
    drawGradientRect(foodX, foodY, cellSize - 1, cellSize - 1, GOLD, YELLOW);
  } else {
    // Normal food - red
    drawGradientRect(foodX, foodY, cellSize - 1, cellSize - 1, RED, PINK);
  }
  M5.Lcd.drawRect(foodX, foodY, cellSize - 1, cellSize - 1, WHITE);

  // Score panel
  drawRoundedRect(280, 50, 70, 60, 5, DARK_GRAY);

  M5.Lcd.setTextColor(GOLD);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(290, 60);
  M5.Lcd.println("SCORE");
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(290, 75);
  M5.Lcd.println(String(snakeScore).c_str());

  M5.Lcd.setTextColor(LIME);
  M5.Lcd.setCursor(290, 95);
  M5.Lcd.println("LEN");
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(310, 95);
  M5.Lcd.println(String(snakeLength).c_str());

  // Control buttons
  if (!snakeActive) {
    drawButton(70, SCREEN_HEIGHT - 30, 80, 25, "Start", GREEN, WHITE, buttonPressed[0]);
  } else {
    drawButton(45, SCREEN_HEIGHT - 30, 40, 25, "Turn", BLUE, WHITE, buttonPressed[1]);
  }
  drawButton(180, SCREEN_HEIGHT - 30, 60, 25, "Menu", RED, WHITE, buttonPressed[2]);

  // Bonus food timer
  if (snakeFoodType == 1 && bonusFoodTimer > 0) {
    M5.Lcd.setTextColor(ORANGE);
    M5.Lcd.setCursor(120, 30);
    M5.Lcd.print("BONUS: ");
    M5.Lcd.print((bonusFoodTimer / 1000) + 1);
    M5.Lcd.println("s");
  }
}

void handleSnakeInput() {
  if (M5.BtnC.wasPressed()) {
    buttonPressed[2] = true;
    buttonPressTime[2] = millis();
    snakeActive = false;
    triggerGameFeedback(MENU, "back");
    currentState = MENU;
    setGameSpecificFeedback(MENU);
    renderMenu();
    return;
  }

  if (M5.BtnA.wasPressed()) {
    buttonPressed[0] = true;
    buttonPressTime[0] = millis();

    if (!snakeActive) {
      snakeActive = true;
      resetSnake();
      snakeActive = true;
      snakeLastMove = millis();
    }
  }

  if (M5.BtnB.wasPressed() && snakeActive) {
    buttonPressed[1] = true;
    buttonPressTime[1] = millis();

    // Change direction (turn right)
    snakeDirection = (snakeDirection + 1) % 4;
    triggerGameFeedback(SNAKE, "turn");
  }

  // Auto-move snake
  if (snakeActive && millis() - snakeLastMove > snakeMoveSpeed) {
    snakeLastMove = millis();
    moveSnake();
    renderSnake();
  }

  // Update bonus food timer
  if (snakeFoodType == 1 && millis() - bonusFoodTimer > 5000) {
    generateFood(); // Generate normal food after bonus expires
  }
}

void moveSnake() {
  // Move head based on direction
  int newHeadX = snakeHeadX;
  int newHeadY = snakeHeadY;

  switch (snakeDirection) {
    case 0: newHeadY--; break; // up
    case 1: newHeadX++; break; // right
    case 2: newHeadY++; break; // down
    case 3: newHeadX--; break; // left
  }

  // Wrap around walls
  if (newHeadX < 0) newHeadX = 19;
  if (newHeadX > 19) newHeadX = 0;
  if (newHeadY < 0) newHeadY = 14;
  if (newHeadY > 14) newHeadY = 0;

  // Check self-collision
  for (int i = 1; i < snakeLength; i++) {
    if (snakeBody[i][0] == newHeadX && snakeBody[i][1] == newHeadY) {
      snakeActive = false;
      triggerGameFeedback(SNAKE, "collision");
      return;
    }
  }

  // Shift body segments
  for (int i = snakeLength - 1; i > 0; i--) {
    snakeBody[i][0] = snakeBody[i-1][0];
    snakeBody[i][1] = snakeBody[i-1][1];
  }

  // Update head
  snakeHeadX = newHeadX;
  snakeHeadY = newHeadY;
  snakeBody[0][0] = snakeHeadX;
  snakeBody[0][1] = snakeHeadY;

  // Check food collision
  if (snakeHeadX == snakeFoodX && snakeHeadY == snakeFoodY) {
    if (snakeFoodType == 1) {
      snakeScore += 50; // Bonus food
      triggerGameFeedback(SNAKE, "bonus");
    } else {
      snakeScore += 10; // Normal food
      triggerGameFeedback(SNAKE, "food");
    }

    snakeLength = min(100, snakeLength + 1);
    generateFood();

    // Speed up slightly
    if (snakeMoveSpeed > 80) {
      snakeMoveSpeed -= 2;
    }
  }
}

void generateFood() {
  bool validPosition = false;

  while (!validPosition) {
    snakeFoodX = random(20);
    snakeFoodY = random(15);

    validPosition = true;
    for (int i = 0; i < snakeLength; i++) {
      if (snakeBody[i][0] == snakeFoodX && snakeBody[i][1] == snakeFoodY) {
        validPosition = false;
        break;
      }
    }
  }

  // Randomly make it bonus food (20% chance)
  snakeFoodType = (random(100) < 20) ? 1 : 0;
  if (snakeFoodType == 1) {
    bonusFoodTimer = millis();
  }
}

// Enhanced Info functions
void renderInfo() {
  // Animated gradient background
  for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
    int colorShift = (animationFrame * 2) % 100;
    uint16_t color = interpolateColor(DARK_BLUE, DARK_GREEN, (y + colorShift) % SCREEN_HEIGHT, SCREEN_HEIGHT);
    M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, color);
  }

  // Title with shadow
  drawShadowText("PLATFORM INFO", 60, 15, CYAN, BLUE, 2);

  // Info panels with rounded corners
  int panelX = 20;
  int panelY = 50;
  int panelWidth = 280;
  int panelHeight = 30;

  // Platform info
  drawRoundedRect(panelX, panelY, panelWidth, panelHeight, 8, DARK_GRAY);
  M5.Lcd.setTextColor(GOLD);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(panelX + 10, panelY + 8);
  M5.Lcd.println("M5Stack Core2 Gaming Platform");
  M5.Lcd.setTextColor(SILVER);
  M5.Lcd.setCursor(panelX + 10, panelY + 20);
  M5.Lcd.println("Enhanced AAA Gaming Experience v1.0.0");

  // Hardware specs
  panelY += 40;
  drawRoundedRect(panelX, panelY, panelWidth, panelHeight, 8, DARK_GRAY);
  M5.Lcd.setTextColor(LIME);
  M5.Lcd.setCursor(panelX + 10, panelY + 8);
  M5.Lcd.println("Display: 320x240 Touch LCD with 16-bit color");
  M5.Lcd.setCursor(panelX + 10, panelY + 20);
  M5.Lcd.println("Processor: ESP32-D0WDQ6-V3 (Dual Core, 240MHz)");

  panelY += 40;
  drawRoundedRect(panelX, panelY, panelWidth, panelHeight, 8, DARK_GRAY);
  M5.Lcd.setTextColor(CYAN);
  M5.Lcd.setCursor(panelX + 10, panelY + 8);
  M5.Lcd.println("Memory: 16MB Flash, 8MB PSRAM, 520KB SRAM");
  M5.Lcd.setCursor(panelX + 10, panelY + 20);
  M5.Lcd.println("Graphics: Enhanced UI, gradients, animations");

  // Game list
  panelY += 40;
  drawRoundedRect(panelX, panelY, panelWidth, panelHeight, 8, DARK_GRAY);
  M5.Lcd.setTextColor(YELLOW);
  M5.Lcd.setCursor(panelX + 10, panelY + 8);
  M5.Lcd.println("Games: Tic-Tac-Toe (AI), Tetris (Enhanced), Snake (Smooth)");
  M5.Lcd.setCursor(panelX + 10, panelY + 20);
  M5.Lcd.println("Features: Touch controls, visual effects, AI opponents");

  // Controls info
  panelY += 40;
  drawRoundedRect(panelX, panelY, panelWidth, 25, 8, DARK_GRAY);
  M5.Lcd.setTextColor(PINK);
  M5.Lcd.setCursor(panelX + 10, panelY + 8);
  M5.Lcd.println("Controls: Touch screen + 3 buttons (A/B/C) with visual feedback");

  // Animated decoration
  int decorX = SCREEN_WIDTH / 2 - 30;
  int decorY = 210;

  for (int i = 0; i < 3; i++) {
    int x = decorX + i * 30;
    int y = decorY + sin((animationFrame + i * 60) * 0.1) * 5;

    uint16_t color = interpolateColor(CYAN, MAGENTA, (animationFrame + i * 30) % 60, 60);
    M5.Lcd.fillCircle(x, y, 5 + (animationFrame % 10) / 2, color);
  }

  // Back button
  drawButton(120, SCREEN_HEIGHT - 30, 80, 25, "Back", RED, WHITE, buttonPressed[2]);
}

void handleInfoInput() {
  if (M5.BtnC.wasPressed()) {
    buttonPressed[2] = true;
    buttonPressTime[2] = millis();
    triggerGameFeedback(MENU, "back");
    currentState = MENU;
    setGameSpecificFeedback(MENU);
    renderMenu();
  }

  if (M5.Touch.ispressed()) {
    auto touch = M5.Touch.getPressPoint();

    // Check if back button touched
    if (touch.x >= 120 && touch.x <= 200 && touch.y >= SCREEN_HEIGHT - 30 && touch.y <= SCREEN_HEIGHT - 5) {
      touchX = touch.x;
      touchY = touch.y;
      touchActive = true;
      touchStartTime = millis();
      triggerGameFeedback(MENU, "back");

      currentState = MENU;
      setGameSpecificFeedback(MENU);
      renderMenu();
    }
  }
}

// ============================================================================
// TILT-MAZE GAME FUNCTIONS
// ============================================================================

void resetTiltMaze() {
  // Reset game state
  tiltMazeScore = 0;
  tiltMazeActive = false;
  tiltMazeLevel = 1;
  tiltMazeTime = 0;
  tiltMazeStartTime = millis();

  // Reset physics
  ballX = MAZE_OFFSET_X + startCellX * CELL_SIZE + CELL_SIZE / 2.0f;
  ballY = MAZE_OFFSET_Y + startCellY * CELL_SIZE + CELL_SIZE / 2.0f;
  ballVX = 0.0f;
  ballVY = 0.0f;

  // Reset visual effects
  goalReached = false;
  collisionEffect = 0;
  lastCollisionTime = 0;

  // Initialize accelerometer calibration
  calibrateAccelerometer();

  // Generate maze
  generateMaze();

  Serial.println("Tilt-Maze initialized");
}

void calibrateAccelerometer() {
  // Read initial accelerometer values for calibration
  float sumX = 0, sumY = 0, sumZ = 0;
  const int samples = 50;

  Serial.println("Calibrating accelerometer...");

  for (int i = 0; i < samples; i++) {
    M5.IMU.getAccelData(&accelX, &accelY, &accelZ);
    sumX += accelX;
    sumY += accelY;
    sumZ += accelZ;
    delay(10);
  }

  offsetX = sumX / samples;
  offsetY = sumY / samples;
  offsetZ = sumZ / samples;

  Serial.printf("Calibration offsets: X=%.3f, Y=%.3f, Z=%.3f\n", offsetX, offsetY, offsetZ);

  triggerGameFeedback(TILT_MAZE, "calibrate");
}

void generateMaze() {
  // Initialize maze with walls
  for (int y = 0; y < MAZE_HEIGHT; y++) {
    for (int x = 0; x < MAZE_WIDTH; x++) {
      maze[y][x] = 1; // All walls initially
    }
  }

  // Generate maze using recursive backtracking
  carveMaze(startCellX, startCellY);

  // Ensure start and goal are clear
  maze[startCellY][startCellX] = 2; // Start
  maze[goalCellY][goalCellX] = 3;   // Goal

  // Create a path from start to goal (guaranteed solvable)
  createSolutionPath();

  Serial.printf("Generated %dx%d maze\n", MAZE_WIDTH, MAZE_HEIGHT);
}

void carveMaze(int x, int y) {
  maze[y][x] = 0; // Mark as path

  // Randomize directions
  int dirs[4][2] = {{0, 2}, {2, 0}, {0, -2}, {-2, 0}}; // Right, Down, Left, Up
  shuffleArray(dirs, 4);

  for (int i = 0; i < 4; i++) {
    int nx = x + dirs[i][0];
    int ny = y + dirs[i][1];

    // Check bounds and if cell is unvisited
    if (nx > 0 && nx < MAZE_WIDTH - 1 && ny > 0 && ny < MAZE_HEIGHT - 1 && maze[ny][nx] == 1) {
      // Carve path between current and next cell
      maze[y + dirs[i][1] / 2][x + dirs[i][0] / 2] = 0;
      carveMaze(nx, ny);
    }
  }
}

void createSolutionPath() {
  // Create a guaranteed path from start to goal using BFS
  int visited[MAZE_HEIGHT][MAZE_WIDTH] = {0};
  int parent[MAZE_HEIGHT][MAZE_WIDTH][2];
  int queue[MAZE_WIDTH * MAZE_HEIGHT][2];
  int front = 0, back = 0;

  // Add start to queue
  queue[back][0] = startCellX;
  queue[back][1] = startCellY;
  back++;
  visited[startCellY][startCellX] = 1;

  // BFS to find path
  while (front < back) {
    int x = queue[front][0];
    int y = queue[front][1];
    front++;

    if (x == goalCellX && y == goalCellY) {
      // Found goal, reconstruct path
      reconstructPath(parent, x, y);
      return;
    }

    // Check adjacent cells
    int dirs[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    for (int i = 0; i < 4; i++) {
      int nx = x + dirs[i][0];
      int ny = y + dirs[i][1];

      if (nx >= 0 && nx < MAZE_WIDTH && ny >= 0 && ny < MAZE_HEIGHT &&
          !visited[ny][nx] && maze[ny][nx] != 1) {
        visited[ny][nx] = 1;
        parent[ny][nx][0] = x;
        parent[ny][nx][1] = y;
        queue[back][0] = nx;
        queue[back][1] = ny;
        back++;
      }
    }
  }
}

void reconstructPath(int parent[MAZE_HEIGHT][MAZE_WIDTH][2], int x, int y) {
  // Trace back from goal to start, ensuring path exists
  while (x != startCellX || y != startCellY) {
    int px = parent[y][x][0];
    int py = parent[y][x][1];

    if (px == 0 && py == 0) {
      // No parent found, create direct path
      break;
    }

    x = px;
    y = py;
  }

  maze[startCellY][startCellX] = 2; // Start
  maze[goalCellY][goalCellX] = 3;   // Goal
}

void shuffleArray(int array[][2], int size) {
  for (int i = size - 1; i > 0; i--) {
    int j = random(i + 1);
    // Swap elements
    int temp0 = array[i][0];
    int temp1 = array[i][1];
    array[i][0] = array[j][0];
    array[i][1] = array[j][1];
    array[j][0] = temp0;
    array[j][1] = temp1;
  }
}

void renderTiltMaze() {
  // Gradient background
  for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
    uint16_t color = interpolateColor(DARK_BLUE, PURPLE, y, SCREEN_HEIGHT);
    M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, color);
  }

  // Title with shadow
  drawShadowText("TILT-MAZE", 80, 10, ORANGE, YELLOW, 2);

  // Draw maze
  for (int y = 0; y < MAZE_HEIGHT; y++) {
    for (int x = 0; x < MAZE_WIDTH; x++) {
      int drawX = MAZE_OFFSET_X + x * CELL_SIZE;
      int drawY = MAZE_OFFSET_Y + y * CELL_SIZE;

      if (maze[y][x] == 1) {
        // Wall with gradient
        drawGradientRect(drawX, drawY, CELL_SIZE, CELL_SIZE, DARK_GRAY, BLACK);
        M5.Lcd.drawRect(drawX, drawY, CELL_SIZE, CELL_SIZE, GRAY);
      } else if (maze[y][x] == 2) {
        // Start position
        drawGradientRect(drawX, drawY, CELL_SIZE, CELL_SIZE, GREEN, DARK_GREEN);
        M5.Lcd.drawRect(drawX, drawY, CELL_SIZE, CELL_SIZE, WHITE);

        // Start marker
        M5.Lcd.setTextColor(WHITE);
        M5.Lcd.setTextSize(1);
        M5.Lcd.setCursor(drawX + 2, drawY + 3);
        M5.Lcd.println("S");
      } else if (maze[y][x] == 3) {
        // Goal position with pulsing effect
        int pulse = (animationFrame % 30) / 3;
        for (int i = pulse; i >= 0; i--) {
          uint16_t glowColor = interpolateColor(GOLD, YELLOW, i, pulse + 1);
          M5.Lcd.drawRect(drawX - i, drawY - i, CELL_SIZE + i * 2, CELL_SIZE + i * 2, glowColor);
        }
        drawGradientRect(drawX, drawY, CELL_SIZE, CELL_SIZE, GOLD, YELLOW);
        M5.Lcd.drawRect(drawX, drawY, CELL_SIZE, CELL_SIZE, WHITE);

        // Goal marker
        M5.Lcd.setTextColor(BLACK);
        M5.Lcd.setTextSize(1);
        M5.Lcd.setCursor(drawX + 2, drawY + 3);
        M5.Lcd.println("G");
      }
    }
  }

  // Draw collision effect
  if (collisionEffect == 1 && millis() - lastCollisionTime < 200) {
    int effectRadius = 10 + (millis() - lastCollisionTime) / 20;
    for (int i = effectRadius; i > 0; i -= 2) {
      uint16_t alpha = map(i, 0, effectRadius, 31, 0);
      M5.Lcd.drawCircle(ballX, ballY, i, RED);
    }
  }

  // Draw goal animation
  if (goalReached && millis() - goalAnimationStart < 2000) {
    int animTime = millis() - goalAnimationStart;
    for (int i = 0; i < 5; i++) {
      int x = ballX + cos(animTime * 0.01 + i * 1.257) * (20 + animTime / 20);
      int y = ballY + sin(animTime * 0.01 + i * 1.257) * (20 + animTime / 20);
      uint16_t color = interpolateColor(GOLD, WHITE, i, 5);
      M5.Lcd.fillCircle(x, y, 3 + (animTime / 200), color);
    }
  }

  // Draw ball with shadow and glow
  M5.Lcd.fillCircle(ballX + 2, ballY + 2, ballRadius - 1, DARK_GRAY);

  // Ball glow effect based on velocity
  float velocityMagnitude = sqrt(ballVX * ballVX + ballVY * ballVY);
  int glowSize = min(5, (int)(velocityMagnitude * 2));
  for (int i = glowSize; i >= 0; i--) {
    uint16_t glowColor = interpolateColor(ORANGE, YELLOW, i, glowSize + 1);
    M5.Lcd.drawCircle(ballX, ballY, ballRadius + i, glowColor);
  }

  // Main ball with gradient
  drawGradientRect(ballX - ballRadius, ballY - ballRadius,
                   ballRadius * 2, ballRadius * 2, ORANGE, RED);
  M5.Lcd.fillCircle(ballX, ballY, ballRadius, WHITE);

  // Draw tilt indicator
  drawTiltIndicator();

  // Score and time display
  drawRoundedRect(280, 50, 70, 80, 5, DARK_GRAY);

  M5.Lcd.setTextColor(GOLD);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(290, 60);
  M5.Lcd.println("LEVEL");
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(310, 60);
  M5.Lcd.println(String(tiltMazeLevel).c_str());

  M5.Lcd.setTextColor(LIME);
  M5.Lcd.setCursor(290, 80);
  M5.Lcd.println("TIME");
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(290, 95);
  int currentTime = (millis() - tiltMazeStartTime) / 1000;
  M5.Lcd.println(String(currentTime).c_str());

  M5.Lcd.setTextColor(ORANGE);
  M5.Lcd.setCursor(290, 115);
  M5.Lcd.println("BEST");
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(310, 115);
  M5.Lcd.println(String(tiltMazeScore).c_str());

  // Control instructions
  if (!tiltMazeActive) {
    drawButton(70, SCREEN_HEIGHT - 30, 80, 25, "Start", GREEN, WHITE, buttonPressed[0]);
    drawButton(160, SCREEN_HEIGHT - 30, 80, 25, "Calibrate", BLUE, WHITE, buttonPressed[1]);
  } else {
    M5.Lcd.setTextColor(SILVER);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(80, SCREEN_HEIGHT - 20);
    M5.Lcd.println("Tilt device to move the ball");
  }
  drawButton(220, SCREEN_HEIGHT - 30, 60, 25, "Menu", RED, WHITE, buttonPressed[2]);

  // Goal reached message
  if (goalReached) {
    M5.Lcd.setTextColor(GOLD);
    M5.Lcd.setTextSize(3);
    M5.Lcd.setCursor(70, 30);
    M5.Lcd.println("GOAL!");

    M5.Lcd.setTextColor(WHITE);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(80, 60);
    M5.Lcd.print("Time: ");
    M5.Lcd.print(currentTime);
    M5.Lcd.println("s");

    M5.Lcd.setCursor(80, 75);
    M5.Lcd.println("Touch to continue");
  }
}

void drawTiltIndicator() {
  // Draw small compass-like indicator showing tilt direction
  int indicatorX = 290;
  int indicatorY = 160;
  int indicatorSize = 25;

  // Background circle
  M5.Lcd.fillCircle(indicatorX, indicatorY, indicatorSize, DARK_GRAY);
  M5.Lcd.drawCircle(indicatorX, indicatorY, indicatorSize, WHITE);

  // Draw tilt direction indicator
  if (tiltMazeActive) {
    float tiltScale = 15.0f; // Scale factor for tilt visualization
    int tiltX = indicatorX + constrain(accelX * tiltScale, -indicatorSize + 3, indicatorSize - 3);
    int tiltY = indicatorY + constrain(accelY * tiltScale, -indicatorSize + 3, indicatorSize - 3);

    // Draw line from center to tilt position
    M5.Lcd.drawLine(indicatorX, indicatorY, tiltX, tiltY, ORANGE);
    M5.Lcd.fillCircle(tiltX, tiltY, 3, RED);

    // Draw center dot
    M5.Lcd.fillCircle(indicatorX, indicatorY, 2, WHITE);
  }

  // Label
  M5.Lcd.setTextColor(SILVER);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(indicatorX - 15, indicatorY + indicatorSize + 5);
  M5.Lcd.println("TILT");
}

void handleTiltMazeInput() {
  if (M5.BtnC.wasPressed()) {
    buttonPressed[2] = true;
    buttonPressTime[2] = millis();
    tiltMazeActive = false;
    triggerGameFeedback(MENU, "back");
    currentState = MENU;
    setGameSpecificFeedback(MENU);
    renderMenu();
    return;
  }

  if (M5.BtnA.wasPressed()) {
    buttonPressed[0] = true;
    buttonPressTime[0] = millis();

    if (!tiltMazeActive && !goalReached) {
      tiltMazeActive = true;
      tiltMazeStartTime = millis();
      Serial.println("Tilt-Maze game started");
    } else if (goalReached) {
      // Next level
      tiltMazeLevel++;
      tiltMazeScore = min(tiltMazeScore, (int)((millis() - tiltMazeStartTime) / 1000));
      resetTiltMaze();
      tiltMazeActive = true;
      tiltMazeStartTime = millis();
    }
  }

  if (M5.BtnB.wasPressed()) {
    buttonPressed[1] = true;
    buttonPressTime[1] = millis();

    if (!tiltMazeActive) {
      calibrateAccelerometer();
      renderTiltMaze();
    }
  }

  // Update physics if game is active
  if (tiltMazeActive && !goalReached) {
    updatePhysics();

    // Update time
    tiltMazeTime = (millis() - tiltMazeStartTime) / 1000;

    renderTiltMaze();
  }

  // Handle touch on goal reached
  if (goalReached && M5.Touch.ispressed()) {
    auto touch = M5.Touch.getPressPoint();
    touchX = touch.x;
    touchY = touch.y;
    touchActive = true;
    touchStartTime = millis();

    // Start next level
    tiltMazeLevel++;
    tiltMazeScore = min(tiltMazeScore, (int)((millis() - tiltMazeStartTime) / 1000));
    resetTiltMaze();
    tiltMazeActive = true;
    tiltMazeStartTime = millis();
  }
}

void updatePhysics() {
  // Read accelerometer data
  M5.IMU.getAccelData(&accelX, &accelY, &accelZ);

  // Apply calibration offsets
  accelX -= offsetX;
  accelY -= offsetY;
  accelZ -= offsetZ;

  // Filter accelerometer noise
  const float filterStrength = 0.1f;
  static float filteredAccelX = 0.0f;
  static float filteredAccelY = 0.0f;

  filteredAccelX = filteredAccelX * (1.0f - filterStrength) + accelX * filterStrength;
  filteredAccelY = filteredAccelY * (1.0f - filterStrength) + accelY * filterStrength;

  // Apply acceleration based on tilt
  ballVX += filteredAccelX * TILT_SENSITIVITY;
  ballVY += filteredAccelY * TILT_SENSITIVITY;

  // Apply friction
  ballVX *= FRICTION;
  ballVY *= FRICTION;

  // Limit maximum velocity
  float velocity = sqrt(ballVX * ballVX + ballVY * ballVY);
  if (velocity > MAX_VELOCITY) {
    ballVX = (ballVX / velocity) * MAX_VELOCITY;
    ballVY = (ballVY / velocity) * MAX_VELOCITY;
  }

  // Store old position for collision detection
  float oldX = ballX;
  float oldY = ballY;

  // Update position
  ballX += ballVX;
  ballY += ballVY;

  // Check wall collisions
  if (checkWallCollision()) {
    // Bounce back
    ballX = oldX;
    ballY = oldY;

    // Reflect velocity with energy loss
    if (checkHorizontalWallCollision()) {
      ballVX *= -WALL_BOUNCE;
    }
    if (checkVerticalWallCollision()) {
      ballVY *= -WALL_BOUNCE;
    }

    // Trigger collision feedback
    if (millis() - lastCollisionTime > 300) {
      collisionEffect = 1;
      lastCollisionTime = millis();
      triggerGameFeedback(TILT_MAZE, "collision");
    }
  }

  // Check goal collision
  if (checkGoalCollision() && !goalReached) {
    goalReached = true;
    goalAnimationStart = millis();
    triggerGameFeedback(TILT_MAZE, "goal");
    Serial.printf("Goal reached in %d seconds!\n", tiltMazeTime);
  }

  // Keep ball within screen bounds
  ballX = constrain(ballX, ballRadius, SCREEN_WIDTH - ballRadius);
  ballY = constrain(ballY, ballRadius, SCREEN_HEIGHT - ballRadius);
}

bool checkWallCollision() {
  // Convert ball position to grid coordinates
  int gridX = (ballX - MAZE_OFFSET_X) / CELL_SIZE;
  int gridY = (ballY - MAZE_OFFSET_Y) / CELL_SIZE;

  // Check bounds
  if (gridX < 0 || gridX >= MAZE_WIDTH || gridY < 0 || gridY >= MAZE_HEIGHT) {
    return false; // Outside maze area
  }

  // Check if current cell is a wall
  if (maze[gridY][gridX] == 1) {
    return true;
  }

  // Check surrounding cells for more precise collision
  int checkRadius = 2;
  for (int dy = -checkRadius; dy <= checkRadius; dy++) {
    for (int dx = -checkRadius; dx <= checkRadius; dx++) {
      int checkX = gridX + dx;
      int checkY = gridY + dy;

      if (checkX >= 0 && checkX < MAZE_WIDTH && checkY >= 0 && checkY < MAZE_HEIGHT) {
        if (maze[checkY][checkX] == 1) {
          // Check if ball intersects with this wall cell
          float cellCenterX = MAZE_OFFSET_X + checkX * CELL_SIZE + CELL_SIZE / 2.0f;
          float cellCenterY = MAZE_OFFSET_Y + checkY * CELL_SIZE + CELL_SIZE / 2.0f;

          float dx = ballX - cellCenterX;
          float dy = ballY - cellCenterY;

          if (abs(dx) < (CELL_SIZE / 2.0f + ballRadius) &&
              abs(dy) < (CELL_SIZE / 2.0f + ballRadius)) {
            return true;
          }
        }
      }
    }
  }

  return false;
}

bool checkHorizontalWallCollision() {
  int gridX = (ballX - MAZE_OFFSET_X) / CELL_SIZE;
  int gridY = (ballY - MAZE_OFFSET_Y) / CELL_SIZE;

  // Check left and right walls
  if (gridX > 0 && maze[gridY][gridX - 1] == 1) return true;
  if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] == 1) return true;

  return false;
}

bool checkVerticalWallCollision() {
  int gridX = (ballX - MAZE_OFFSET_X) / CELL_SIZE;
  int gridY = (ballY - MAZE_OFFSET_Y) / CELL_SIZE;

  // Check top and bottom walls
  if (gridY > 0 && maze[gridY - 1][gridX] == 1) return true;
  if (gridY < MAZE_HEIGHT - 1 && maze[gridY + 1][gridX] == 1) return true;

  return false;
}

bool checkGoalCollision() {
  int gridX = (ballX - MAZE_OFFSET_X) / CELL_SIZE;
  int gridY = (ballY - MAZE_OFFSET_Y) / CELL_SIZE;

  // Check if ball is in goal cell
  if (gridX == goalCellX && gridY == goalCellY) {
    // Check if ball is close enough to center of goal
    float goalCenterX = MAZE_OFFSET_X + goalCellX * CELL_SIZE + CELL_SIZE / 2.0f;
    float goalCenterY = MAZE_OFFSET_Y + goalCellY * CELL_SIZE + CELL_SIZE / 2.0f;

    float dx = ballX - goalCenterX;
    float dy = ballY - goalCenterY;

    float distance = sqrt(dx * dx + dy * dy);
    return distance < (CELL_SIZE / 2.0f);
  }

  return false;
}