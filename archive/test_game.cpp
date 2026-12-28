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

// Function declarations
void renderMenu();
void startTicTacToe();
void startTetris();
void startSnake();
void showInfo();
void resetTicTacToe();
void renderTicTacToe();
void checkTicTacToeWinner();
void renderTetris();
void renderSnake();
void renderInfo();

// Console colors
void setColor(int color) {
  std::cout << "\033[" << color << "m";
}

void resetColor() {
  std::cout << "\033[0m";
}

void clearScreen() {
  std::cout << "\033[2J\033[H";
}

void setup() {
  // Initialize random seed
  std::srand(std::time(0));

  // Show splash screen
  clearScreen();
  setColor(CYAN);
  std::cout << "\n\n\n\n";
  std::cout << "    ╔════════════════════════════════════╗\n";
  std::cout << "    ║        AAA GAMING PLATFORM        ║\n";
  std::cout << "    ╚════════════════════════════════════╝\n\n";

  setColor(WHITE);
  std::cout << "           M5Stack Core2\n";
  std::cout << "                v1.0.0\n\n";

  resetColor();
  std::cout << "\nPress Enter to continue...";
  std::cin.get();

  // Initialize menu
  currentState = MENU;
  renderMenu();
}

void renderMenu() {
  clearScreen();

  setColor(YELLOW);
  std::cout << "\n\n\n              🎮 GAMES 🎮\n\n";

  for (int i = 0; i < gameCount; i++) {
    if (i == selectedGame) {
      setColor(BLUE);
      std::cout << "    👉 ";
    } else {
      setColor(CYAN);
      std::cout << "      ";
    }

    std::cout << gameNames[i];

    if (i == selectedGame) {
      std::cout << " ← SELECTED";
    }
    std::cout << "\n";

    setColor(GREEN);
    std::cout << "         " << gameDescriptions[i] << "\n\n";
  }

  resetColor();
  std::cout << "\nControls:\n";
  std::cout << "  1/3: Navigate Up/Down\n";
  std::cout << "  Enter: Select Game\n";
  std::cout << "  Q: Quit\n\n";
  std::cout << "Choice: ";
}

void handleMenuInput() {
  std::string input;
  std::getline(std::cin, input);

  if (input == "1") {
    selectedGame = (selectedGame - 1 + gameCount) % gameCount;
    renderMenu();
  }
  else if (input == "3") {
    selectedGame = (selectedGame + 1) % gameCount;
    renderMenu();
  }
  else if (input == "q" || input == "Q") {
    std::cout << "\n👋 Thanks for playing AAA Gaming Platform!\n";
    exit(0);
  }
  else if (input.empty()) {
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
  else {
    renderMenu();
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
  clearScreen();

  setColor(YELLOW);
  std::cout << "\n\n\n          🎯 TIC-TAC-TOE 🎯\n\n";

  // Draw board
  setColor(WHITE);
  std::cout << "             1   2   3\n";
  std::cout << "           ┌───┬───┬───┐\n";

  for (int i = 0; i < 3; i++) {
    std::cout << "         " << (i+1) << " │";
    for (int j = 0; j < 3; j++) {
      if (tictactoeBoard[i][j] == 'X') {
        setColor(CYAN);
        std::cout << " X ";
      } else if (tictactoeBoard[i][j] == 'O') {
        setColor(MAGENTA);
        std::cout << " O ";
      } else {
        setColor(WHITE);
        std::cout << "   ";
      }
      setColor(WHITE);
      std::cout << "│";
    }
    std::cout << "\n";
    if (i < 2) {
      std::cout << "           ├───┼───┼───┤\n";
    }
  }
  std::cout << "           └───┴───┴───┘\n\n";

  // Game status
  if (gameOver) {
    setColor(YELLOW);
    if (winner != ' ') {
      std::cout << "          🏆 Player " << winner << " wins!\n";
    } else {
      std::cout << "          🤝 It's a draw!\n";
    }
    setColor(GREEN);
    std::cout << "\n    Press Enter to play again or Q for menu";
  } else {
    setColor(GREEN);
    std::cout << "          Player " << currentPlayer << "'s turn\n\n";
    std::cout << "    Enter move (row,col) or Q for menu: ";
  }

  resetColor();
}

void handleTicTacToeInput() {
  if (gameOver) {
    std::string input;
    std::getline(std::cin, input);

    if (input.empty()) {
      resetTicTacToe();
      renderTicTacToe();
    } else if (input == "q" || input == "Q") {
      currentState = MENU;
      renderMenu();
    }
    return;
  }

  std::string input;
  std::getline(std::cin, input);

  if (input == "q" || input == "Q") {
    currentState = MENU;
    renderMenu();
    return;
  }

  // Parse input like "1,2" or "12"
  int row = -1, col = -1;

  if (input.length() >= 2) {
    if (input.find(',') != std::string::npos) {
      sscanf(input.c_str(), "%d,%d", &row, &col);
    } else {
      row = input[0] - '0';
      col = input[1] - '0';
    }
  }

  row--; col--; // Convert to 0-based indexing

  if (row >= 0 && row < 3 && col >= 0 && col < 3 && tictactoeBoard[row][col] == ' ') {
    tictactoeBoard[row][col] = currentPlayer;

    // Check for winner
    checkTicTacToeWinner();

    // Switch player or end game
    if (!gameOver) {
      currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    renderTicTacToe();
  } else {
    setColor(RED);
    std::cout << "\n    ❌ Invalid move! Try again.\n";
    resetColor();
    renderTicTacToe();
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
  clearScreen();

  setColor(GREEN);
  std::cout << "\n\n\n          🧱 TETRIS 🧱\n\n";

  setColor(WHITE);
  std::cout << "          ╔═════════════╗\n";
  std::cout << "          ║           ║\n";
  std::cout << "          ║  🟦🟦🟦🟦   ║\n";
  std::cout << "          ║    🟦      ║\n";
  std::cout << "          ║           ║\n";
  std::cout << "          ║           ║\n";
  std::cout << "          ╚═════════════╝\n\n";

  setColor(YELLOW);
  std::cout << "          Score: " << tetrisScore << "\n";
  std::cout << "          Lines: " << tetrisLines << "\n\n";

  setColor(CYAN);
  std::cout << "    Press Enter to play or Q for menu";
  resetColor();
}

void handleTetrisInput() {
  std::string input;
  std::getline(std::cin, input);

  if (input.empty()) {
    tetrisScore += 10;
    tetrisLines += 1;
    renderTetris();
  } else if (input == "q" || input == "Q") {
    currentState = MENU;
    renderMenu();
  }
}

// Snake functions (placeholder)
void renderSnake() {
  clearScreen();

  setColor(GREEN);
  std::cout << "\n\n\n          🐍 SNAKE 🐍\n\n";

  setColor(WHITE);
  std::cout << "          ╔═════════════╗\n";
  std::cout << "          ║ 🐍●        ║\n";
  std::cout << "          ║ ●          ║\n";
  std::cout << "          ║           ║\n";
  std::cout << "          ║        🍎  ║\n";
  std::cout << "          ║           ║\n";
  std::cout << "          ╚═════════════╝\n\n";

  setColor(YELLOW);
  std::cout << "          Score: " << snakeScore << "\n\n";

  setColor(CYAN);
  std::cout << "    Press Enter to play or Q for menu";
  resetColor();
}

void handleSnakeInput() {
  std::string input;
  std::getline(std::cin, input);

  if (input.empty()) {
    snakeScore += 5;
    renderSnake();
  } else if (input == "q" || input == "Q") {
    currentState = MENU;
    renderMenu();
  }
}

// Info functions
void renderInfo() {
  clearScreen();

  setColor(CYAN);
  std::cout << "\n\n\n        ℹ️ PLATFORM INFO ℹ️\n\n";

  setColor(WHITE);
  std::cout << "  📱 M5Stack Core2 Gaming Platform\n";
  std::cout << "  🔢 Version: 1.0.0\n";
  std::cout << "  🖥️  Display: 320x240 Touch LCD\n";
  std::cout << "  💾 Processor: ESP32-D0WDQ6-V3\n";
  std::cout << "  🧠 Memory: PSRAM 8MB\n";
  std::cout << "  🎮 Games: TicTacToe, Tetris, Snake\n\n";

  setColor(YELLOW);
  std::cout << "          📊 PERFORMANCE\n";
  setColor(WHITE);
  std::cout << "  ⚡ Target: 60 FPS\n";
  std::cout << "  🔋 Battery: 4+ hours gameplay\n";
  std::cout << "  🎵 Features: Audio, Haptic, Touch\n\n";

  setColor(GREEN);
  std::cout << "    Press Enter to return to menu";
  resetColor();
}

void handleInfoInput() {
  std::string input;
  std::getline(std::cin, input);

  if (input.empty()) {
    currentState = MENU;
    renderMenu();
  }
}

int main() {
  setup();

  while (true) {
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
  }

  return 0;
}