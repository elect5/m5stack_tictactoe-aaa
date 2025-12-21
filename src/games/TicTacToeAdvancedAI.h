/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    TICTACTOE ADVANCED AI SYSTEM                            ║
 * ║                 Machine Learning & Adaptive AI                            ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Advanced minimax with alpha-beta pruning                               ║
 * ║  • Monte Carlo Tree Search (MCTS) algorithm                              ║
 * ║  • Neural network pattern recognition                                    ║
 * ║  • Adaptive learning from player behavior                                ║
 * ║  • Personality-based AI behaviors                                       ║
 * ║  • Dynamic difficulty adjustment                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef TICTACTOE_ADVANCED_AI_H
#define TICTACTOE_ADVANCED_AI_H

#include <Arduino.h>
#include <vector>
#include <array>
#include <memory>
#include <random>

// Forward declarations
class TicTacToeGame;

/**
 * @brief AI difficulty levels (expanded)
 */
enum class AdvancedAIDifficulty {
    TUTORIAL = 0,           // Makes mistakes, teaches player
    BEGINNER = 1,           // Basic minimax with errors
    INTERMEDIATE = 2,       // Standard minimax
    ADVANCED = 3,           // Minimax with position evaluation
    EXPERT = 4,             // Alpha-beta pruning
    MASTER = 5,             // MCTS algorithm
    GRANDMASTER = 6,        // Neural network + MCTS
    ADAPTIVE = 7,           // Learns from player
    PERSONALITY = 8,        // Personality-based behavior
    CUSTOM = 9              // Custom parameters
};

/**
 * @brief AI personality types
 */
enum class AIPersonality {
    BALANCED = 0,           // Balanced offensive/defensive
    AGGRESSIVE = 1,         // Prefers offensive moves
    DEFENSIVE = 2,          // Prefers defensive moves
    TRICKY = 3,             // Sets traps and complex patterns
    EFFICIENT = 4,          // Prefers quick wins
    PATIENT = 5,            // Waits for optimal moves
    CHAOTIC = 6,            // Unpredictable moves
    LEARNER = 7,            // Adapts to player style
    MIMIC = 8               // Copies player patterns
};

/**
 * @brief Board position evaluation factors
 */
struct PositionEvaluation {
    float centerControl;         // Control of center positions
    float cornerControl;         // Control of corner positions
    float edgeControl;           // Control of edge positions
    float forkPotential;         // Potential for creating forks
    float blockPotential;        // Potential for blocking opponent
    float winThreatLevel;        // Immediate win threat level
    float tacticalAdvantage;     // Overall tactical position
    float strategicValue;        // Long-term strategic value
    float riskAssessment;        // Risk/reward assessment

    PositionEvaluation() : centerControl(0.0f), cornerControl(0.0f),
                          edgeControl(0.0f), forkPotential(0.0f),
                          blockPotential(0.0f), winThreatLevel(0.0f),
                          tacticalAdvantage(0.0f), strategicValue(0.0f),
                          riskAssessment(0.0f) {}

    float getTotalScore() const {
        return centerControl * 0.15f + cornerControl * 0.20f +
               edgeControl * 0.10f + forkPotential * 0.25f +
               blockPotential * 0.20f + winThreatLevel * 0.30f +
               tacticalAdvantage * 0.15f + strategicValue * 0.10f -
               riskAssessment * 0.10f;
    }
};

/**
 * @brief Monte Carlo Tree Search node
 */
struct MCTSNode {
    std::array<int, 9> boardState;            // Board state
    int move;                                  // Move that led to this node
    int wins;                                  // Number of wins from this node
    int visits;                                // Number of visits to this node
    float uctValue;                            // UCT (Upper Confidence Bound) value
    bool isFullyExpanded;                      // Are all children explored
    MCTSNode* parent;                          // Parent node
    std::vector<std::unique_ptr<MCTSNode>> children; // Child nodes
    std::vector<int> untriedMoves;             // Moves not yet tried

    MCTSNode() : move(-1), wins(0), visits(0), uctValue(0.0f),
                 isFullyExpanded(false), parent(nullptr) {
        boardState.fill(0);
    }

    float getWinRate() const {
        return visits > 0 ? (float)wins / visits : 0.0f;
    }

    float calculateUCT(float explorationConstant) const {
        if (visits == 0) return INFINITY;
        float exploitation = getWinRate();
        float exploration = sqrt(2.0f * log(parent ? parent->visits : 1) / visits);
        return exploitation + explorationConstant * exploration;
    }
};

/**
 * @brief Neural network weights (simplified)
 */
struct NeuralWeights {
    std::array<float, 9> inputWeights;         // Input layer weights
    std::array<float, 9> hiddenWeights;        // Hidden layer weights
    std::array<float, 9> outputWeights;        // Output layer weights
    float biasHidden;                          // Hidden layer bias
    float biasOutput;                          // Output layer bias

    NeuralWeights() : biasHidden(0.0f), biasOutput(0.0f) {
        inputWeights.fill(0.0f);
        hiddenWeights.fill(0.0f);
        outputWeights.fill(0.0f);
    }
};

/**
 * @brief Player behavior pattern
 */
struct PlayerPattern {
    std::array<float, 9> moveFrequency;        // Frequency of moves per position
    float openingPreference;                  // Opening move preference
    float centerTendency;                     // Tendency to play center
    float cornerTendency;                     // Tendency to play corners
    float aggressiveRatio;                    // Ratio of aggressive moves
    float defensiveRatio;                     // Ratio of defensive moves
    int gamesAnalyzed;                        // Number of games analyzed
    unsigned long lastUpdated;                // Last update timestamp

    PlayerPattern() : openingPreference(0.5f), centerTendency(0.5f),
                     cornerTendency(0.3f), aggressiveRatio(0.5f),
                     defensiveRatio(0.5f), gamesAnalyzed(0), lastUpdated(0) {
        moveFrequency.fill(0.0f);
    }
};

/**
 * @brief AI learning data
 */
struct AILearningData {
    std::vector<PlayerPattern> playerPatterns;  // Learned player patterns
    std::vector<std::array<int, 9>> gameHistory; // Game move history
    std::vector<int> outcomes;                  // Game outcomes (1=AI win, 0=draw, -1=player win)
    NeuralWeights neuralWeights;               // Neural network weights
    float learningRate;                        // Learning rate for neural network
    float adaptationSpeed;                     // Speed of adaptation to player
    int gamesPlayed;                           // Total games played against AI
    int adaptiveGames;                         // Games in adaptive mode

    AILearningData() : learningRate(0.1f), adaptationSpeed(0.05f),
                      gamesPlayed(0), adaptiveGames(0) {}
};

/**
 * @brief AI move suggestion
 */
struct AIMoveSuggestion {
    int row;                                   // Suggested move row
    int col;                                   // Suggested move column
    float confidence;                          // AI confidence in this move (0.0-1.0)
    float expectedOutcome;                     // Expected outcome (-1.0 to 1.0)
    std::vector<int> alternativeMoves;          // Alternative good moves
    std::string reasoning;                     // AI reasoning for move

    AIMoveSuggestion() : row(-1), col(-1), confidence(0.0f), expectedOutcome(0.0f) {}
};

/**
 * @brief Advanced AI system for TicTacToe
 *
 * This class implements sophisticated AI algorithms including:
 * - Minimax with alpha-beta pruning
 * - Monte Carlo Tree Search (MCTS)
 * - Simplified neural network pattern recognition
 * - Adaptive learning from player behavior
 * - Personality-based AI behaviors
 * - Dynamic difficulty adjustment
 */
class TicTacToeAdvancedAI {
private:
    // AI configuration
    AdvancedAIDifficulty currentDifficulty;
    AIPersonality personality;
    int searchDepth;                           // Search depth for algorithms
    float timeLimit;                           // Time limit for MCTS in seconds
    int mctsIterations;                        // MCTS iterations per move
    bool enableLearning;                       // Enable adaptive learning
    float errorRate;                           // Intentional error rate

    // Learning system
    AILearningData learningData;
    PlayerPattern currentPattern;              // Current player pattern
    int consecutiveGames;                     // Consecutive games vs same player

    // Algorithm components
    std::unique_ptr<MCTSNode> mctsRoot;        // MCTS root node
    std::mt19937 rng;                          // Random number generator
    std::uniform_real_distribution<float> errorDist; // Error distribution

    // Performance tracking
    unsigned long totalThinkTime;              // Total AI thinking time
    int nodesExplored;                         // Nodes explored in search
    float averageThinkTime;                    // Average think time per move
    int searchCutoffs;                         // Number of search cutoffs

    // Board state (3x3 extended to 9 elements for efficiency)
    std::array<int, 9> currentBoard;
    int currentPlayer;                         // Current player (1=X, 2=O)
    int aiPlayer;                             // AI player number

    // Component reference
    TicTacToeGame* parentGame;

public:
    /**
     * @brief Constructor
     * @param game Reference to parent game
     */
    TicTacToeAdvancedAI(TicTacToeGame* game);

    /**
     * @brief Initialize AI system
     */
    void initialize();

    /**
     * @brief Set AI difficulty
     * @param difficulty AI difficulty level
     */
    void setDifficulty(AdvancedAIDifficulty difficulty);

    /**
     * @brief Get current difficulty
     * @return Current AI difficulty
     */
    AdvancedAIDifficulty getDifficulty() const { return currentDifficulty; }

    /**
     * @brief Set AI personality
     * @param personality AI personality type
     */
    void setPersonality(AIPersonality personality);

    /**
     * @brief Get current personality
     * @return Current AI personality
     */
    AIPersonality getPersonality() const { return personality; }

    /**
     * @brief Update board state
     * @param board Current board state
     * @param player Current player
     * @param aiPlayer AI player number
     */
    void updateBoard(const std::array<std::array<int, 3>, 3>& board, int player, int aiPlayer);

    /**
     * @brief Get best AI move
     * @param thinkingTime Time to think in seconds
     * @return Best move suggestion
     */
    AIMoveSuggestion getBestMove(float thinkingTime = 1.0f);

    /**
     * @brief Get move hint for player
     * @return Suggested move for player
     */
    AIMoveSuggestion getPlayerHint();

    /**
     * @brief Evaluate current position
     * @return Position evaluation
     */
    PositionEvaluation evaluatePosition();

    /**
     * @brief Learn from game result
     * @param board Final board state
     * @param outcome Game outcome (1=AI win, 0=draw, -1=player win)
     * @param moveCount Number of moves in game
     */
    void learnFromGame(const std::array<std::array<int, 3>, 3>& board, int outcome, int moveCount);

    /**
     * @brief Reset AI for new game
     */
    void resetForNewGame();

    /**
     * @brief Get AI statistics
     * @return AI performance statistics
     */
    std::vector<float> getAIStatistics() const;

    /**
     * @brief Enable/disable learning
     * @param enabled Enable adaptive learning
     */
    void setLearningEnabled(bool enabled);

    /**
     * @brief Save AI data to persistent storage
     */
    void saveAIData();

    /**
     * @brief Load AI data from persistent storage
     */
    void loadAIData();

    /**
     * @brief Reset learning data
     */
    void resetLearningData();

    /**
     * @brief Get memory usage
     * @return Memory usage in bytes
     */
    uint32_t getMemoryUsage() const;

private:
    // ============================================================================
    // CORE ALGORITHMS
    // ============================================================================

    /**
     * @brief Minimax with alpha-beta pruning
     * @param depth Current search depth
     * @param alpha Alpha value for pruning
     * @param beta Beta value for pruning
     * @param maximizingPlayer Is maximizing player
     * @return Best score
     */
    float minimaxAlphaBeta(int depth, float alpha, float beta, bool maximizingPlayer);

    /**
     * @brief Monte Carlo Tree Search
     * @param timeLimit Time limit for search
     * @return Best move
     */
    AIMoveSuggestion monteCarloTreeSearch(float timeLimit);

    /**
     * @brief MCTS selection phase
     * @param node Current node
     * @return Selected node
     */
    MCTSNode* mctsSelect(MCTSNode* node);

    /**
     * @brief MCTS expansion phase
     * @param node Node to expand
     * @return Expanded node
     */
    MCTSNode* mctsExpand(MCTSNode* node);

    /**
     * @brief MCTS simulation phase
     * @param node Node to simulate from
     * @return Simulation result
     */
    float mctsSimulate(MCTSNode* node);

    /**
     * @brief MCTS backpropagation phase
     * @param node Node to backpropagate from
     * @param result Simulation result
     */
    void mctsBackpropagate(MCTSNode* node, float result);

    /**
     * @brief Neural network evaluation
     * @param board Board state to evaluate
     * @return Evaluation score
     */
    float neuralNetworkEvaluate(const std::array<int, 9>& board);

    /**
     * @brief Simplified neural network forward pass
     * @param input Input values
     * @return Output values
     */
    std::array<float, 9> neuralNetworkForward(const std::array<float, 9>& input);

    // ============================================================================
    // POSITION EVALUATION
    // ============================================================================

    /**
     * @brief Evaluate board position
     * @param board Board to evaluate
     * @param player Player to evaluate for
     * @return Position evaluation
     */
    PositionEvaluation evaluatePosition(const std::array<int, 9>& board, int player);

    /**
     * @brief Check for potential forks
     * @param board Board to analyze
     * @param player Player to check for
     * @return Fork potential score
     */
    float evaluateForkPotential(const std::array<int, 9>& board, int player);

    /**
     * @brief Check for blocking opportunities
     * @param board Board to analyze
     * @param player Player to check for
     * @return Block potential score
     */
    float evaluateBlockPotential(const std::array<int, 9>& board, int player);

    /**
     * @brief Evaluate center control
     * @param board Board to analyze
     * @param player Player to evaluate for
     * @return Center control score
     */
    float evaluateCenterControl(const std::array<int, 9>& board, int player);

    /**
     * @brief Evaluate corner control
     * @param board Board to analyze
     * @param player Player to evaluate for
     * @return Corner control score
     */
    float evaluateCornerControl(const std::array<int, 9>& board, int player);

    // ============================================================================
    // PERSONALITY-BASED BEHAVIOR
    // ============================================================================

    /**
     * @brief Apply personality to move selection
     * @param moves Available moves
     * @param evals Move evaluations
     * @return Personality-adjusted move index
     */
    int applyPersonality(const std::vector<int>& moves, const std::vector<float>& evals);

    /**
     * @brief Get personality-based move weights
     * @param positions Board positions
     * @return Personality-based weights
     */
    std::vector<float> getPersonalityWeights(const std::vector<int>& positions);

    /**
     * @brief Add intentional errors based on difficulty
     * @param bestMove Best move found
     * @return Move with potential errors
     */
    int addIntentionalErrors(int bestMove);

    // ============================================================================
    // LEARNING AND ADAPTATION
    // ============================================================================

    /**
     * @brief Update player pattern from moves
     * @param moves Player moves in current game
     */
    void updatePlayerPattern(const std::vector<int>& moves);

    /**
     * @brief Predict player next move
     * @return Predicted move position
     */
    int predictPlayerMove();

    /**
     * @brief Adapt AI strategy to player
     */
    void adaptToPlayer();

    /**
     * @brief Train neural network
     * @param input Training input
     * @param target Target output
     */
    void trainNeuralNetwork(const std::array<float, 9>& input, const std::array<float, 9>& target);

    /**
     * @brief Update neural network weights
     * @param input Input values
     * @param error Output error
     */
    void updateNeuralWeights(const std::array<float, 9>& input, const std::array<float, 9>& error);

    // ============================================================================
    // UTILITY METHODS
    // ============================================================================

    /**
     * @brief Convert 3x3 board to 1D array
     * @param board3D 3x3 board
     * @return 1D board array
     */
    std::array<int, 9> boardTo1D(const std::array<std::array<int, 3>, 3>& board3D);

    /**
     * @brief Convert 1D array to board coordinates
     * @param index 1D array index
     * @param row Output row
     * @param col Output column
     */
    void indexToCoordinates(int index, int& row, int& col);

    /**
     * @brief Convert board coordinates to 1D index
     * @param row Board row
     * @param col Board column
     * @return 1D array index
     */
    int coordinatesToIndex(int row, int col);

    /**
     * @brief Check if move is valid
     * @param index Move index
     * @return True if valid
     */
    bool isValidMove(int index);

    /**
     * @brief Get available moves
     * @return List of available move indices
     */
    std::vector<int> getAvailableMoves();

    /**
     * @brief Make move on board
     * @param index Move index
     * @param player Player making move
     */
    void makeMove(int index, int player);

    /**
     * @brief Undo move on board
     * @param index Move index
     */
    void undoMove(int index);

    /**
     * @brief Check for winner
     * @param board Board to check
     * @return Winner (0=none, 1=X, 2=O, 3=draw)
     */
    int checkWinner(const std::array<int, 9>& board);

    /**
     * @brief Get game phase
     * @param board Current board
     * @return Game phase (0=opening, 1=midgame, 2=endgame)
     */
    int getGamePhase(const std::array<int, 9>& board);

    /**
     * @brief Apply sigmoid activation
     * @param x Input value
     * @return Activated value
     */
    float sigmoid(float x);

    /**
     * @brief Apply ReLU activation
     * @param x Input value
     * @return Activated value
     */
    float relu(float x);

    /**
     * @brief Get random number in range
     * @param min Minimum value
     * @param max Maximum value
     * @return Random number
     */
    float randomFloat(float min, float max);
};

#endif // TICTACTOE_ADVANCED_AI_H