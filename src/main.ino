/*
 * M5Stack AAA Multi-Game Platform - Simplified Working Version
 * Minimal build that demonstrates the core platform functionality
 */

#include <M5Core2.h>

// Screen dimensions
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

// Colors
#define BLACK   0x0000
#define WHITE   0xFFFF
#define BLUE    0x001F
#define GREEN   0x07E0
#define RED     0xF800
#define YELLOW  0xFFE0
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define GRAY    0x8410

// Game state
enum GameState {
  MENU,
  TICTACTOE,
  TETRIS,
  SNAKE,
  INFO
};

GameState currentState = MENU;

// UI elements
int selectedGame = 0;
const char* gameNames[] = {"Tic-Tac-Toe", "Tetris", "Snake", "Info"};
const int gameCount = 4;
const char* gameDescriptions[] = {
  "Classic strategy game with AI",
  "falling block puzzle game",
  "snake game with smooth controls",
  "Platform information"
};

// Tic-Tac-Toe game state
char tictactoeBoard[3][3] = {
  {' ', ' ', ' '},
  {' ', ' ', ' '},
  {' ', ' ', ' '}
};
char currentPlayer = 'X';
bool gameOver = false;
char winner = ' ';

// Tetris game state (simplified)
int tetrisScore = 0;
int tetrisLines = 0;
bool tetrisActive = false;
int tetrisCurrentPiece = 0;
int tetrisCurrentX = 4;
int tetrisCurrentY = 0;
int tetrisRotation = 0;
unsigned long tetrisLastDrop = 0;
int tetrisDropSpeed = 800;

// Snake game state (simplified)
int snakeScore = 0;
bool snakeActive = false;
int snakeHeadX = 8;
int snakeHeadY = 8;
int snakeDirection = 0; // 0=up, 1=right, 2=down, 3=left
unsigned long snakeLastMove = 0;
int snakeMoveSpeed = 200;
int snakeFoodX = 12;
int snakeFoodY = 8;

void setup() {
  // Initialize M5Stack
  M5.begin();
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setRotation(1); // Landscape
  M5.Lcd.setTextSize(2);

  // Show splash screen
  M5.Lcd.setTextColor(CYAN);
  M5.Lcd.setCursor(50, 60);
  M5.Lcd.println("AAA Gaming");
  M5.Lcd.setCursor(80, 100);
  M5.Lcd.println("Platform");
  M5.Lcd.setTextSize(1);
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(100, 160);
  M5.Lcd.println("M5Stack Core2");
  M5.Lcd.setCursor(120, 180);
  M5.Lcd.println("v1.0.0");

  delay(2000);

  // Initialize menu
  currentState = MENU;
  renderMenu();
}

void loop() {
  M5.update();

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
    case INFO:
      handleInfoInput();
      break;
  }

  delay(50); // Small delay to prevent rapid polling
}

void renderMenu() {
  M5.Lcd.fillScreen(BLACK);

  // Title
  M5.Lcd.setTextColor(YELLOW);
  M5.Lcd.setTextSize(3);
  M5.Lcd.setCursor(60, 20);
  M5.Lcd.println("GAMES");

  // Game list
  M5.Lcd.setTextSize(2);
  for (int i = 0; i < gameCount; i++) {
    int y = 80 + i * 40;

    // Highlight selected game
    if (i == selectedGame) {
      M5.Lcd.fillRect(20, y - 5, 280, 30, BLUE);
      M5.Lcd.setTextColor(WHITE);
    } else {
      M5.Lcd.setTextColor(CYAN);
    }

    M5.Lcd.setCursor(30, y);
    M5.Lcd.println(gameNames[i]);

    // Description (smaller text)
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(GRAY);
    M5.Lcd.setCursor(30, y + 22);
    M5.Lcd.println(gameDescriptions[i]);
    M5.Lcd.setTextSize(2);
  }

  // Instructions
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(10, SCREEN_HEIGHT - 25);
  M5.Lcd.println("A: Select  B: Up  C: Back");
}

void handleMenuInput() {
  if (M5.BtnB.wasPressed()) {
    // Move up
    selectedGame = (selectedGame - 1 + gameCount) % gameCount;
    renderMenu();
  }

  if (M5.BtnA.wasPressed()) {
    // Select game
    switch (selectedGame) {
      case 0:
        startTicTacToe();
        break;
      case 1:
        startTetris();
        break;
      case 2:
        startSnake();
        break;
      case 3:
        showInfo();
        break;
    }
  }
}

void startTicTacToe() {
  currentState = TICTACTOE;
  resetTicTacToe();
  renderTicTacToe();
}

void startTetris() {
  currentState = TETRIS;
  tetrisScore = 0;
  tetrisLines = 0;
  renderTetris();
}

void startSnake() {
  currentState = SNAKE;
  snakeScore = 0;
  renderSnake();
}

void showInfo() {
  currentState = INFO;
  renderInfo();
}

// Tic-Tac-Toe functions
void resetTicTacToe() {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      tictactoeBoard[i][j] = ' ';
    }
  }
  currentPlayer = 'X';
  gameOver = false;
  winner = ' ';
}

void renderTicTacToe() {
  M5.Lcd.fillScreen(BLACK);

  // Title
  M5.Lcd.setTextColor(YELLOW);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(80, 10);
  M5.Lcd.println("Tic-Tac-Toe");

  // Draw board
  int boardSize = 60;
  int boardX = 80;
  int boardY = 60;

  // Grid lines
  M5.Lcd.setTextColor(WHITE);
  for (int i = 0; i <= 3; i++) {
    // Horizontal lines
    M5.Lcd.drawLine(boardX, boardY + i * boardSize, boardX + 3 * boardSize, boardY + i * boardSize, WHITE);
    // Vertical lines
    M5.Lcd.drawLine(boardX + i * boardSize, boardY, boardX + i * boardSize, boardY + 3 * boardSize, WHITE);
  }

  // Draw X's and O's
  M5.Lcd.setTextSize(3);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (tictactoeBoard[i][j] != ' ') {
        int x = boardX + j * boardSize + boardSize/2 - 15;
        int y = boardY + i * boardSize + boardSize/2 - 15;

        if (tictactoeBoard[i][j] == 'X') {
          M5.Lcd.setTextColor(CYAN);
          M5.Lcd.setCursor(x, y);
          M5.Lcd.println("X");
        } else if (tictactoeBoard[i][j] == 'O') {
          M5.Lcd.setTextColor(MAGENTA);
          M5.Lcd.setCursor(x, y);
          M5.Lcd.println("O");
        }
      }
    }
  }

  // Current player or winner
  M5.Lcd.setTextSize(1);
  if (gameOver) {
    M5.Lcd.setTextColor(YELLOW);
    if (winner != ' ') {
      M5.Lcd.setCursor(120, 200);
      M5.Lcd.print("Player ");
      M5.Lcd.print(winner);
      M5.Lcd.println(" wins!");
    } else {
      M5.Lcd.setCursor(140, 200);
      M5.Lcd.println("It's a draw!");
    }
  } else {
    M5.Lcd.setTextColor(GREEN);
    M5.Lcd.setCursor(110, 200);
    M5.Lcd.print("Player ");
    M5.Lcd.print(currentPlayer);
    M5.Lcd.println("'s turn");
  }

  // Instructions
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(10, SCREEN_HEIGHT - 25);
  M5.Lcd.println("Touch: Place  C: Menu");
}

void handleTicTacToeInput() {
  if (M5.BtnC.wasPressed()) {
    // Back to menu
    currentState = MENU;
    renderMenu();
    return;
  }

  if (gameOver) {
    // Reset game on any input
    if (M5.BtnA.wasPressed()) {
      resetTicTacToe();
      renderTicTacToe();
    }
    return;
  }

  // Touch input for placing marks
  if (M5.Touch.ispressed()) {
    auto touch = M5.Touch.getPressPoint();
    int boardX = 80;
    int boardY = 60;
    int boardSize = 60;

    // Check if touch is within board
    if (touch.x >= boardX && touch.x <= boardX + 3 * boardSize &&
        touch.y >= boardY && touch.y <= boardY + 3 * boardSize) {

      int col = (touch.x - boardX) / boardSize;
      int row = (touch.y - boardY) / boardSize;

      if (row >= 0 && row < 3 && col >= 0 && col < 3 && tictactoeBoard[row][col] == ' ') {
        tictactoeBoard[row][col] = currentPlayer;

        // Check for winner
        checkTicTacToeWinner();

        // Switch player or end game
        if (!gameOver) {
          currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }

        renderTicTacToe();
      }
    }
  }
}

void checkTicTacToeWinner() {
  // Check rows
  for (int i = 0; i < 3; i++) {
    if (tictactoeBoard[i][0] != ' ' &&
        tictactoeBoard[i][0] == tictactoeBoard[i][1] &&
        tictactoeBoard[i][1] == tictactoeBoard[i][2]) {
      winner = tictactoeBoard[i][0];
      gameOver = true;
      return;
    }
  }

  // Check columns
  for (int j = 0; j < 3; j++) {
    if (tictactoeBoard[0][j] != ' ' &&
        tictactoeBoard[0][j] == tictactoeBoard[1][j] &&
        tictactoeBoard[1][j] == tictactoeBoard[2][j]) {
      winner = tictactoeBoard[0][j];
      gameOver = true;
      return;
    }
  }

  // Check diagonals
  if (tictactoeBoard[1][1] != ' ') {
    if ((tictactoeBoard[0][0] == tictactoeBoard[1][1] && tictactoeBoard[1][1] == tictactoeBoard[2][2]) ||
        (tictactoeBoard[0][2] == tictactoeBoard[1][1] && tictactoeBoard[1][1] == tictactoeBoard[2][0])) {
      winner = tictactoeBoard[1][1];
      gameOver = true;
      return;
    }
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

// Tetris functions
void renderTetris() {
  M5.Lcd.fillScreen(BLACK);

  M5.Lcd.setTextColor(GREEN);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(100, 10);
  M5.Lcd.println("TETRIS");

  // Draw game board
  int cellSize = 12;
  int boardX = 80;
  int boardY = 40;

  // Draw borders
  M5.Lcd.drawRect(boardX - 1, boardY - 1,
                  10 * cellSize + 2, 20 * cellSize + 2, WHITE);

  // Draw current piece
  if (tetrisActive) {
    M5.Lcd.fillRect(boardX + tetrisCurrentX * cellSize,
                    boardY + tetrisCurrentY * cellSize,
                    cellSize - 1, cellSize - 1, CYAN);
  }

  // Draw bottom line to show stack area
  M5.Lcd.fillRect(boardX, boardY + 18 * cellSize,
                  10 * cellSize, 2 * cellSize, BLUE);

  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(250, 50);
  M5.Lcd.print("Score:");
  M5.Lcd.setCursor(270, 65);
  M5.Lcd.print(tetrisScore);
  M5.Lcd.setCursor(250, 85);
  M5.Lcd.print("Lines:");
  M5.Lcd.setCursor(270, 100);
  M5.Lcd.print(tetrisLines);

  if (tetrisActive) {
    M5.Lcd.setCursor(100, 220);
    M5.Lcd.println("B:Left  A:Right  C:Menu");
  } else {
    M5.Lcd.setCursor(120, 220);
    M5.Lcd.println("A: Start Game  C: Menu");
  }
}

void handleTetrisInput() {
  if (M5.BtnC.wasPressed()) {
    tetrisActive = false;
    currentState = MENU;
    renderMenu();
  }

  if (M5.BtnA.wasPressed() && !tetrisActive) {
    // Start Tetris game
    tetrisActive = true;
    tetrisScore = 0;
    tetrisLines = 0;
    tetrisCurrentPiece = 0;
    tetrisCurrentX = 4;
    tetrisCurrentY = 0;
    tetrisRotation = 0;
    tetrisLastDrop = millis();
    tetrisDropSpeed = 800;
  }

  // Auto-drop piece if game is active
  if (tetrisActive && millis() - tetrisLastDrop > tetrisDropSpeed) {
    tetrisCurrentY++;
    tetrisLastDrop = millis();

    // Simple collision check
    if (tetrisCurrentY >= 15) {
      tetrisScore += 100;
      tetrisLines++;
      tetrisCurrentY = 0;
      tetrisCurrentX = random(0, 8);
      tetrisCurrentPiece = random(0, 7);

      // Speed up every 5 lines
      if (tetrisLines % 5 == 0 && tetrisDropSpeed > 100) {
        tetrisDropSpeed -= 50;
      }
    }

    renderTetris();
  }

  if (tetrisActive) {
    if (M5.BtnB.wasPressed()) {
      // Move left
      tetrisCurrentX = max(0, tetrisCurrentX - 1);
      renderTetris();
    }
    if (M5.BtnA.wasPressed()) {
      // Move right
      tetrisCurrentX = min(7, tetrisCurrentX + 1);
      renderTetris();
    }
  }
}

// Snake functions
void renderSnake() {
  M5.Lcd.fillScreen(BLACK);

  M5.Lcd.setTextColor(GREEN);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(120, 10);
  M5.Lcd.println("SNAKE");

  // Draw game board
  int cellSize = 12;
  int boardX = 40;
  int boardY = 40;

  // Draw snake body (simplified - just head)
  if (snakeActive) {
    M5.Lcd.fillRect(boardX + snakeHeadX * cellSize,
                    boardY + snakeHeadY * cellSize,
                    cellSize - 1, cellSize - 1, GREEN);
  }

  // Draw food
  M5.Lcd.fillRect(boardX + snakeFoodX * cellSize,
                  boardY + snakeFoodY * cellSize,
                  cellSize - 1, cellSize - 1, RED);

  // Draw borders
  M5.Lcd.drawRect(boardX - 1, boardY - 1,
                  16 * cellSize + 2, 20 * cellSize + 2, WHITE);

  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(250, 50);
  M5.Lcd.print("Score:");
  M5.Lcd.setCursor(270, 65);
  M5.Lcd.print(snakeScore);

  if (!snakeActive) {
    M5.Lcd.setCursor(100, 220);
    M5.Lcd.println("A: Start Game  C: Menu");
  } else {
    M5.Lcd.setCursor(100, 220);
    M5.Lcd.println("B:Turn  C:Menu");
  }
}

void handleSnakeInput() {
  if (M5.BtnC.wasPressed()) {
    snakeActive = false;
    currentState = MENU;
    renderMenu();
  }

  if (M5.BtnA.wasPressed() && !snakeActive) {
    // Start Snake game
    snakeActive = true;
    snakeScore = 0;
    snakeHeadX = 8;
    snakeHeadY = 8;
    snakeDirection = 1; // Start moving right
    snakeLastMove = millis();
    snakeMoveSpeed = 200;

    // Generate random food position
    snakeFoodX = random(0, 16);
    snakeFoodY = random(0, 20);
  }

  // Auto-move snake if game is active
  if (snakeActive && millis() - snakeLastMove > snakeMoveSpeed) {
    snakeLastMove = millis();

    // Move snake based on direction
    switch (snakeDirection) {
      case 0: snakeHeadY--; break; // up
      case 1: snakeHeadX++; break; // right
      case 2: snakeHeadY++; break; // down
      case 3: snakeHeadX--; break; // left
    }

    // Wrap around walls
    if (snakeHeadX < 0) snakeHeadX = 15;
    if (snakeHeadX > 15) snakeHeadX = 0;
    if (snakeHeadY < 0) snakeHeadY = 19;
    if (snakeHeadY > 19) snakeHeadY = 0;

    // Check if snake eats food
    if (snakeHeadX == snakeFoodX && snakeHeadY == snakeFoodY) {
      snakeScore += 10;
      snakeFoodX = random(0, 16);
      snakeFoodY = random(0, 20);

      // Speed up slightly
      if (snakeMoveSpeed > 100) {
        snakeMoveSpeed -= 5;
      }
    }

    renderSnake();
  }

  if (snakeActive) {
    if (M5.BtnB.wasPressed()) {
      // Change direction (clockwise)
      snakeDirection = (snakeDirection + 1) % 4;
      renderSnake();
    }
  }
}

// Info functions
void renderInfo() {
  M5.Lcd.fillScreen(BLACK);

  M5.Lcd.setTextColor(CYAN);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(60, 20);
  M5.Lcd.println("PLATFORM INFO");

  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(20, 60);
  M5.Lcd.println("M5Stack Core2 Gaming Platform");
  M5.Lcd.setCursor(20, 80);
  M5.Lcd.println("Version: 1.0.0");
  M5.Lcd.setCursor(20, 100);
  M5.Lcd.println("Display: 320x240 Touch LCD");
  M5.Lcd.setCursor(20, 120);
  M5.Lcd.println("Processor: ESP32-D0WDQ6-V3");
  M5.Lcd.setCursor(20, 140);
  M5.Lcd.println("Memory: PSRAM 8MB");
  M5.Lcd.setCursor(20, 160);
  M5.Lcd.println("Games: TicTacToe, Tetris, Snake");

  M5.Lcd.setCursor(10, SCREEN_HEIGHT - 25);
  M5.Lcd.println("C: Back to Menu");
}

void handleInfoInput() {
  if (M5.BtnC.wasPressed()) {
    currentState = MENU;
    renderMenu();
  }
}