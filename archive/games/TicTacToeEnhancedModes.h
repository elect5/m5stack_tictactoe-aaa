/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    TICTACTOE ENHANCED GAME MODES                           ║
 * ║                    Advanced TicTacToe Variants                              ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Multiple game variants beyond classic 3x3                               ║
 * ║  • Timed gameplay with countdown timers                                     ║
 * ║  • Power-ups and special abilities                                         ║
 * ║  • Tournament and progression systems                                     ║
 * ║  • Handicap and accessibility modes                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef TICTACTOE_ENHANCED_MODES_H
#define TICTACTOE_ENHANCED_MODES_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <memory>

// Forward declarations
class TicTacToeGame;
class ParticleSystem;
class ThemeManager;
class AnimationFramework;

/**
 * @brief Enhanced game mode types
 */
enum class EnhancedGameMode {
    CLASSIC_3X3 = 0,        // Standard 3x3 game
    CLASSIC_4X4 = 1,        // 4x4 grid (need 4 in a row)
    CHRONO = 2,             // Timed gameplay
    POWER_UP = 3,           // Power-ups and abilities
    BLITZ = 4,              // Fast-paced with limited time per move
    TOURNAMENT = 5,         // Tournament mode
    handicap = 6,           // Handicap mode for skill balancing
    CHAOS = 7,              // Random events and modifiers
    PUZZLE = 8,             // Solve specific board scenarios
    SURVIVAL = 9,           // Survive against increasingly hard AI
    MODE_COUNT = 10
};

/**
 * @brief Game mode configuration
 */
struct GameModeConfig {
    EnhancedGameMode mode;
    int boardSize;                    // Grid size (3, 4, 5)
    int winCondition;                // Pieces needed to win (3, 4, 5)
    float gameTimeLimit;             // Total game time in seconds (0 = unlimited)
    float moveTimeLimit;             // Time per move in seconds (0 = unlimited)
    bool powerUpsEnabled;            // Enable power-ups
    bool specialEffectsEnabled;      // Enable special visual effects
    int difficultyScaling;           // AI difficulty scaling factor
    bool persistentBoard;            // Board persists between rounds
    int maxRounds;                   // Maximum rounds (0 = play until game over)
    const char* modeName;            // Display name
    const char* description;         // Mode description

    GameModeConfig() : mode(EnhancedGameMode::CLASSIC_3X3), boardSize(3),
                     winCondition(3), gameTimeLimit(0.0f), moveTimeLimit(0.0f),
                     powerUpsEnabled(false), specialEffectsEnabled(true),
                     difficultyScaling(1), persistentBoard(false), maxRounds(0),
                     modeName("Classic"), description("Standard Tic-Tac-Toe") {}
};

/**
 * @brief Power-up types
 */
enum class PowerUpType {
    NONE = 0,
    DOUBLE_MOVE,          // Place two pieces in one turn
    BLOCK,                // Block opponent's next move
    REMOVE,               // Remove one opponent piece
    SWAP,                 // Swap positions of two pieces
    WILDCARD,             // Piece counts as both X and O
    FREEZE,               // Freeze opponent for one turn
    BOMB,                 // Clear a 3x3 area
    SHIELD,               // Protect piece from being removed
    TELEPORT,             // Move a piece to new position
    POWERUP_COUNT
};

/**
 * @brief Power-up instance
 */
struct PowerUp {
    PowerUpType type;
    int uses;                        // Remaining uses
    float cooldownTime;             // Cooldown before next use
    bool available;                 // Is power-up available to use
    uint16_t color;                 // Display color
    const char* name;               // Display name
    const char* description;        // Description of effect

    PowerUp() : type(PowerUpType::NONE), uses(0), cooldownTime(0.0f),
               available(false), color(0xFFFF), name(""), description("") {}
};

/**
 * @brief Timer system for timed gameplay
 */
struct GameTimer {
    float timeRemaining;            // Time remaining in seconds
    float moveTimeRemaining;        // Time remaining for current move
    bool isPaused;                  // Is timer paused
    bool moveTimerActive;           // Is move timer active
    float warningThreshold;         // Time remaining to show warning
    bool warningActive;             // Warning state (low time)

    GameTimer() : timeRemaining(0.0f), moveTimeRemaining(0.0f),
                 isPaused(false), moveTimerActive(false),
                 warningThreshold(5.0f), warningActive(false) {}
};

/**
 * @brief Tournament round data
 */
struct TournamentRound {
    int roundNumber;                // Current round number
    int playerScore;                // Player wins this round
    int aiScore;                    // AI wins this round
    int totalRounds;                // Total rounds in tournament
    int winsToAdvance;              // Wins needed to advance
    bool isFinals;                  // Is this the finals round

    TournamentRound() : roundNumber(1), playerScore(0), aiScore(0),
                        totalRounds(3), winsToAdvance(2), isFinals(false) {}
};

/**
 * @brief Handicap configuration for accessibility
 */
struct HandicapConfig {
    float playerTimeBonus;          // Extra time for player moves
    float aiSpeedReduction;         // AI thinking time multiplier
    bool showHints;                 // Show optimal moves hints
    bool allowUndos;                // Allow undoing moves
    int aiMistakeChance;            // AI makes mistakes percentage
    bool visualAssist;              // Enhanced visual indicators
    float difficultyOffset;         // Difficulty adjustment offset

    HandicapConfig() : playerTimeBonus(0.0f), aiSpeedReduction(1.0f),
                      showHints(false), allowUndos(false), aiMistakeChance(0),
                      visualAssist(false), difficultyOffset(0.0f) {}
};

/**
 * @brief Chaos event types for random modifiers
 */
enum class ChaosEventType {
    NONE = 0,
    BOARD_ROTATE,           // Rotate entire board
    RANDOM_REMOVE,          // Remove random pieces
    SWAP_SIDES,             // Swap all X and O pieces
    DOUBLE_POINTS,          // Next move worth double points
    FREEZE_TIME,            // Stop timer temporarily
    REVERSE_CONTROLS,       // Reverse touch controls
    SCRAMBLE_THEME,         // Random theme change
    BONUS_PIECE,            // Place an extra piece
    GRAVITY_SWITCH,         // Pieces fall to bottom
    EVENT_COUNT
};

/**
 * @brief Active chaos event
 */
struct ChaosEvent {
    ChaosEventType type;
    float duration;                 // Event duration in seconds
    float timeRemaining;            // Time remaining in event
    const char* name;               // Event display name
    const char* description;        // Event description
    bool hasStarted;                // Has event effects been applied

    ChaosEvent() : type(ChaosEventType::NONE), duration(0.0f),
                  timeRemaining(0.0f), name(""), description(""), hasStarted(false) {}
};

/**
 * @brief Puzzle scenario definition
 */
struct PuzzleScenario {
    int board[5][5];                // Board state (up to 5x5)
    int boardSize;                  // Board size for this puzzle
    int playerTurn;                 // Who's turn it is (1 for X, 2 for O)
    int solutionMoves[10][3];       // Solution moves [row, col, count]
    int moveCount;                  // Number of solution moves
    int maxMoves;                   // Maximum moves allowed
    const char* title;              // Puzzle title
    const char* description;        // Puzzle description
    int difficulty;                 // Difficulty rating (1-5)

    PuzzleScenario() : boardSize(3), playerTurn(1), moveCount(0), maxMoves(3),
                      title(""), description(""), difficulty(1) {
        // Clear board
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                board[i][j] = 0;
            }
        }
        // Clear solution
        for (int i = 0; i < 10; i++) {
            solutionMoves[i][0] = -1;
            solutionMoves[i][1] = -1;
            solutionMoves[i][2] = 0;
        }
    }
};

/**
 * @brief Survival wave data
 */
struct SurvivalWave {
    int waveNumber;                 // Current wave number
    int aiDifficulty;               // AI difficulty for this wave
    float timeBonus;                // Time bonus for completing wave
    int requiredWins;               // Wins needed to complete wave
    int playerWins;                 // Current player wins
    int aiWins;                     // Current AI wins
    float aiSpeedMultiplier;        // AI thinking speed multiplier
    bool chaosEnabled;              // Enable chaos events this wave

    SurvivalWave() : waveNumber(1), aiDifficulty(1), timeBonus(10.0f),
                    requiredWins(1), playerWins(0), aiWins(0),
                    aiSpeedMultiplier(1.0f), chaosEnabled(false) {}
};

/**
 * @brief Enhanced TicTacToe game modes manager
 *
 * This class manages all enhanced game modes, power-ups, timers,
 * and special features for the AAA TicTacToe experience.
 */
class TicTacToeEnhancedModes {
private:
    // Game mode management
    EnhancedGameMode currentMode;
    GameModeConfig modeConfig;

    // Power-up system
    std::vector<PowerUp> playerPowerUps;
    std::vector<PowerUp> aiPowerUps;
    float powerUpSpawnTimer;
    float powerUpSpawnInterval;

    // Timer system
    GameTimer gameTimer;
    GameTimer moveTimer;

    // Tournament system
    TournamentRound tournament;
    bool tournamentActive;

    // Handicap system
    HandicapConfig handicap;
    bool handicapEnabled;

    // Chaos system
    ChaosEvent currentChaosEvent;
    float chaosEventTimer;
    float chaosEventInterval;
    bool chaosActive;

    // Puzzle system
    std::vector<PuzzleScenario> puzzles;
    int currentPuzzleIndex;
    int puzzleMovesUsed;
    bool puzzleActive;

    // Survival system
    SurvivalWave survival;
    bool survivalActive;
    float survivalMultiplier;

    // Enhanced scoring
    int comboCount;
    float comboMultiplier;
    int scoreStreak;
    float scoreStreakMultiplier;

    // Special effects
    bool screenShakeActive;
    float screenShakeIntensity;
    float screenShakeDuration;

    // Visual enhancements
    bool rainbowModeActive;
    float rainbowHue;
    bool particleTrailEnabled;

    // Game state tracking
    int enhancedScore;
    int highScore;
    int totalGamesPlayed;
    int totalWins;
    int totalLosses;

    // Component references
    TicTacToeGame* parentGame;
    ParticleSystem* particleSystem;
    ThemeManager* themeManager;
    AnimationFramework* animationFramework;

public:
    /**
     * @brief Constructor
     * @param game Reference to parent game
     */
    TicTacToeEnhancedModes(TicTacToeGame* game);

    /**
     * @brief Initialize enhanced modes system
     */
    void initialize();

    /**
     * @brief Update enhanced modes logic
     * @param deltaTime Time since last frame
     */
    void update(float deltaTime);

    /**
     * @brief Render enhanced modes overlay
     */
    void renderEnhancedOverlay();

    /**
     * @brief Handle enhanced input
     */
    void handleEnhancedInput();

    // ============================================================================
    // GAME MODE MANAGEMENT
    // ============================================================================

    /**
     * @brief Set current game mode
     * @param mode Game mode to set
     */
    void setGameMode(EnhancedGameMode mode);

    /**
     * @brief Get current game mode
     * @return Current game mode
     */
    EnhancedGameMode getCurrentGameMode() const { return currentMode; }

    /**
     * @brief Get game mode configuration
     * @return Current mode configuration
     */
    const GameModeConfig& getModeConfig() const { return modeConfig; }

    /**
     * @brief Get game mode name
     * @param mode Game mode
     * @return Mode name string
     */
    const char* getGameModeName(EnhancedGameMode mode) const;

    /**
     * @brief Cycle to next game mode
     */
    void nextGameMode();

    /**
     * @brief Reset enhanced game state
     */
    void resetEnhancedGameState();

    // ============================================================================
    // POWER-UP SYSTEM
    // ============================================================================

    /**
     * @brief Activate power-up for player
     * @param type Power-up type
     * @return True if power-up was activated
     */
    bool activatePowerUp(PowerUpType type);

    /**
     * @brief Check if power-up is available
     * @param type Power-up type
     * @return True if available
     */
    bool isPowerUpAvailable(PowerUpType type) const;

    /**
     * @brief Get power-up cooldown
     * @param type Power-up type
     * @return Cooldown time remaining
     */
    float getPowerUpCooldown(PowerUpType type) const;

    /**
     * @brief Spawn random power-up
     */
    void spawnRandomPowerUp();

    /**
     * @brief Update power-up timers
     * @param deltaTime Time delta
     */
    void updatePowerUps(float deltaTime);

    // ============================================================================
    // TIMER SYSTEM
    // ============================================================================

    /**
     * @brief Start game timer
     * @param duration Timer duration in seconds
     */
    void startGameTimer(float duration);

    /**
     * @brief Start move timer
     * @param duration Move timer duration in seconds
     */
    void startMoveTimer(float duration);

    /**
     * @brief Pause timers
     */
    void pauseTimers();

    /**
     * @brief Resume timers
     */
    void resumeTimers();

    /**
     * @brief Update timers
     * @param deltaTime Time delta
     * @return True if time expired
     */
    bool updateTimers(float deltaTime);

    /**
     * @brief Check if time is critical
     * @return True if low on time
     */
    bool isTimeCritical() const;

    // ============================================================================
    // TOURNAMENT SYSTEM
    // ============================================================================

    /**
     * @brief Start tournament
     * @param rounds Number of rounds
     */
    void startTournament(int rounds = 3);

    /**
     * @brief Record tournament win
     * @param playerWon True if player won the round
     */
    void recordTournamentRound(bool playerWon);

    /**
     * @brief Check if tournament is complete
     * @return True if tournament ended
     */
    bool isTournamentComplete() const;

    /**
     * @brief Get tournament winner
     * @return True if player won tournament
     */
    bool didPlayerWinTournament() const;

    // ============================================================================
    // HANDICAP SYSTEM
    // ============================================================================

    /**
     * @brief Enable handicap mode
     * @param config Handicap configuration
     */
    void enableHandicap(const HandicapConfig& config);

    /**
     * @brief Disable handicap mode
     */
    void disableHandicap();

    /**
     * @brief Apply handicap to AI
     * @param baseDifficulty Base AI difficulty
     * @return Adjusted difficulty
     */
    int applyHandicapToAI(int baseDifficulty) const;

    /**
     * @brief Get time bonus from handicap
     * @return Time bonus in seconds
     */
    float getHandicapTimeBonus() const;

    // ============================================================================
    // CHAOS SYSTEM
    // ============================================================================

    /**
     * @brief Enable chaos mode
     * @param eventInterval Time between chaos events
     */
    void enableChaosMode(float eventInterval = 15.0f);

    /**
     * @brief Disable chaos mode
     */
    void disableChaosMode();

    /**
     * @brief Trigger chaos event
     * @param type Event type (random if NONE)
     */
    void triggerChaosEvent(ChaosEventType type = ChaosEventType::NONE);

    /**
     * @brief Update chaos events
     * @param deltaTime Time delta
     */
    void updateChaosEvents(float deltaTime);

    // ============================================================================
    // PUZZLE SYSTEM
    // ============================================================================

    /**
     * @brief Load puzzle scenarios
     */
    void loadPuzzles();

    /**
     * @brief Start puzzle mode
     * @param puzzleIndex Puzzle to start with
     */
    void startPuzzleMode(int puzzleIndex = 0);

    /**
     * @brief Check puzzle solution
     * @param row Move row
     * @param col Move column
     * @return True if move is correct
     */
    bool checkPuzzleSolution(int row, int col);

    /**
     * @brief Get current puzzle
     * @return Current puzzle scenario
     */
    const PuzzleScenario& getCurrentPuzzle() const;

    /**
     * @brief Next puzzle
     * @return True if more puzzles available
     */
    bool nextPuzzle();

    // ============================================================================
    // SURVIVAL SYSTEM
    // ============================================================================

    /**
     * @brief Start survival mode
     */
    void startSurvivalMode();

    /**
     * @brief Complete current survival wave
     * @param playerWon True if player won the wave
     */
    void completeSurvivalWave(bool playerWon);

    /**
     * @brief Advance to next survival wave
     */
    void nextSurvivalWave();

    /**
     * @brief Check if game over in survival
     * @return True if survival ended
     */
    bool isSurvivalGameOver() const;

    // ============================================================================
    // SCORING SYSTEM
    // ============================================================================

    /**
     * @brief Calculate enhanced score
     * @param baseScore Base score from game
     * @param movesTaken Number of moves taken
     * @param timeTaken Time taken in seconds
     * @return Enhanced score
     */
    int calculateEnhancedScore(int baseScore, int movesTaken, float timeTaken);

    /**
     * @brief Add combo multiplier
     * @param multiplier Combo multiplier to add
     */
    void addComboMultiplier(float multiplier);

    /**
     * @brief Reset combo
     */
    void resetCombo();

    /**
     * @brief Get current combo
     * @return Current combo multiplier
     */
    float getCurrentCombo() const { return comboMultiplier; }

    /**
     * @brief Update high score
     * @param score New score
     */
    void updateHighScore(int score);

    // ============================================================================
    // VISUAL EFFECTS
    // ============================================================================

    /**
     * @brief Trigger screen shake
     * @param intensity Shake intensity
     * @param duration Shake duration
     */
    void triggerScreenShake(float intensity, float duration);

    /**
     * @brief Update screen shake
     * @param deltaTime Time delta
     * @return Screen shake offset [x, y]
     */
    std::pair<int, int> updateScreenShake(float deltaTime);

    /**
     * @brief Enable rainbow mode
     */
    void enableRainbowMode();

    /**
     * @brief Disable rainbow mode
     */
    void disableRainbowMode();

    /**
     * @brief Update rainbow mode
     * @param deltaTime Time delta
     * @return Current rainbow color
     */
    uint16_t updateRainbowMode(float deltaTime);

    // ============================================================================
    // CONFIGURATION AND PERSISTENCE
    // ============================================================================

    /**
     * @brief Save enhanced configuration
     */
    void saveConfiguration();

    /**
     * @brief Load enhanced configuration
     */
    void loadConfiguration();

    /**
     * @brief Reset all settings to defaults
     */
    void resetToDefaults();

    /**
     * @brief Get game statistics
     * @return Statistics array [games, wins, losses, highScore]
     */
    std::vector<int> getGameStatistics() const;

    // ============================================================================
    // UTILITY METHODS
    // ============================================================================

    /**
     * @brief Check if enhanced features are active
     * @return True if any enhanced mode is active
     */
    bool isEnhancedModeActive() const;

    /**
     * @brief Get game state summary
     * @return State summary string
     */
    String getGameStateSummary() const;

    /**
     * @brief Process enhanced move validation
     * @param row Move row
     * @param col Move column
     * @return True if move is valid in current mode
     */
    bool validateEnhancedMove(int row, int col);

    /**
     * @brief Process enhanced move effects
     * @param row Move row
     * @param col Move column
     */
    void processEnhancedMoveEffects(int row, int col);

    /**
     * @brief Get memory usage
     * @return Memory usage in bytes
     */
    uint32_t getMemoryUsage() const;

private:
    // Helper methods
    void initializePowerUps();
    void initializeTimers();
    void initializeChaosEvents();
    void initializePuzzleScenarios();

    // Game mode specific methods
    void updateChronoMode(float deltaTime);
    void updatePowerUpMode(float deltaTime);
    void updateBlitzMode(float deltaTime);
    void updateTournamentMode(float deltaTime);
    void updateChaosMode(float deltaTime);
    void updatePuzzleMode(float deltaTime);
    void updateSurvivalMode(float deltaTime);

    // Power-up effect methods
    void applyDoubleMovePowerUp();
    void applyBlockPowerUp();
    void applyRemovePowerUp(int row, int col);
    void applySwapPowerUp();
    void applyWildcardPowerUp();
    void applyFreezePowerUp();
    void applyBombPowerUp(int row, int col);
    void applyShieldPowerUp(int row, int col);
    void applyTeleportPowerUp(int fromRow, int fromCol, int toRow, int toCol);

    // Chaos event effect methods
    void applyBoardRotateEvent();
    void applyRandomRemoveEvent();
    void applySwapSidesEvent();
    void applyDoublePointsEvent();
    void applyFreezeTimeEvent();
    void applyReverseControlsEvent();
    void applyScrambleThemeEvent();
    void applyBonusPieceEvent();
    void applyGravitySwitchEvent();
};

#endif // TICTACTOE_ENHANCED_MODES_H