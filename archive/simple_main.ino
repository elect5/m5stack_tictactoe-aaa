/*
 * M5Stack AAA Multi-Game Platform - Standalone Test Version
 * This version can be compiled with standard C++ for testing
 */

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

// Simulated screen dimensions
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

// Simulated colors (using console colors)
#define BLACK   30
#define WHITE   37
#define BLUE    34
#define GREEN   32
#define RED     31
#define YELLOW  33
#define CYAN    36
#define MAGENTA 35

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

// Snake game state (simplified)
int snakeScore = 0;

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
    auto touch = M5.Touch.getDetail();
    int boardX = 80;
    int boardY = 60;
    int boardSize = 60;

    // Check if touch is within board
    if (touch.point.x >= boardX && touch.point.x <= boardX + 3 * boardSize &&
        touch.point.y >= boardY && touch.point.y <= boardY + 3 * boardSize) {

      int col = (touch.point.x - boardX) / boardSize;
      int row = (touch.point.y - boardY) / boardSize;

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

// Tetris functions (placeholder)
void renderTetris() {
  M5.Lcd.fillScreen(BLACK);

  M5.Lcd.setTextColor(GREEN);
  M5.Lcd.setTextSize(3);
  M5.Lcd.setCursor(80, 80);
  M5.Lcd.println("TETRIS");

  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(100, 150);
  M5.Lcd.print("Score: ");
  M5.Lcd.println(tetrisScore);
  M5.Lcd.setCursor(100, 170);
  M5.Lcd.print("Lines: ");
  M5.Lcd.println(tetrisLines);

  M5.Lcd.setCursor(10, SCREEN_HEIGHT - 25);
  M5.Lcd.println("A: Play  C: Menu");
}

void handleTetrisInput() {
  if (M5.BtnC.wasPressed()) {
    currentState = MENU;
    renderMenu();
  }

  if (M5.BtnA.wasPressed()) {
    tetrisScore += 10;
    tetrisLines += 1;
    renderTetris();
  }
}

// Snake functions (placeholder)
void renderSnake() {
  M5.Lcd.fillScreen(BLACK);

  M5.Lcd.setTextColor(GREEN);
  M5.Lcd.setTextSize(3);
  M5.Lcd.setCursor(80, 80);
  M5.Lcd.println("SNAKE");

  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(100, 150);
  M5.Lcd.print("Score: ");
  M5.Lcd.println(snakeScore);

  M5.Lcd.setCursor(10, SCREEN_HEIGHT - 25);
  M5.Lcd.println("A: Play  C: Menu");
}

void handleSnakeInput() {
  if (M5.BtnC.wasPressed()) {
    currentState = MENU;
    renderMenu();
  }

  if (M5.BtnA.wasPressed()) {
    snakeScore += 5;
    renderSnake();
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