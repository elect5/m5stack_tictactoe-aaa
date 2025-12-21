/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        MENU MANAGER COORDINATOR                              ║
 * ║                     Integration Layer for Menu System                        ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Coordinates between menu system and game logic                           ║
 * ║  • Manages application lifecycle (menu ↔ game)                              ║
 * ║  • Handles game launching and returning                                     ║
 * ║  • Provides unified input handling                                          ║
 * ║  • Maintains consistent rendering pipeline                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef MENU_MANAGER_H
#define MENU_MANAGER_H

#include <Arduino.h>
#include <M5Core2.h>
#include <memory>
#include <string>
#include <functional>
#include "../engine/GameEngine.h"
#include "GameMenuSystem.h"

/**
 * @brief Application state enumeration
 */
enum AppState {
    STATE_MENU = 0,
    STATE_GAME,
    STATE_TRANSITION
};

/**
 * @brief Game launcher callback type
 * @param gameId Game identifier to launch
 */
typedef std::function<void(const std::string&)> GameLauncherCallback;

/**
 * @brief Menu manager coordinator class
 *
 * This class acts as the main coordinator between the menu system
 * and individual game instances, managing the overall application flow.
 */
class MenuManager {
public:
    /**
     * @brief Construct menu manager
     * @param engine Game engine instance
     */
    MenuManager(GameEngine* engine);

    /**
     * @brief Initialize menu manager
     * @return True if initialization successful
     */
    bool initialize();

    /**
     * @brief Update menu manager
     * @param deltaTime Time since last frame in seconds
     */
    void update(float deltaTime);

    /**
     * @brief Render menu manager
     */
    void render();

    /**
     * @brief Handle input
     */
    void handleInput();

    /**
     * @brief Set game launcher callback
     * @param callback Function to call when game is selected
     */
    void setGameLauncherCallback(GameLauncherCallback callback) {
        gameLauncherCallback = callback;
    }

    /**
     * @brief Return to menu from game
     * @param animated Use transition animation
     */
    void returnToMenu(bool animated = true);

    /**
     * @brief Launch specific game
     * @param gameId Game identifier
     * @param animated Use transition animation
     */
    void launchGame(const std::string& gameId, bool animated = true);

    /**
     * @brief Get current application state
     * @return Current state
     */
    AppState getCurrentState() const { return currentState; }

    /**
     * @brief Check if currently in menu
     * @return True if in menu state
     */
    bool isInMenu() const { return currentState == STATE_MENU; }

    /**
     * @brief Check if currently in game
     * @return True if in game state
     */
    bool isInGame() const { return currentState == STATE_GAME; }

    /**
     * @brief Get currently loaded game
     * @return Game identifier or empty string
     */
    std::string getCurrentGame() const { return currentGameId; }

    /**
     * @brief Show/hide menu overlay
     * @param visible Menu visibility
     */
    void setMenuVisible(bool visible);

    /**
     * @brief Check if menu is visible
     * @return True if menu visible
     */
    bool isMenuVisible() const;

    /**
     * @brief Register a game with the menu system
     * @param game Game entry metadata
     * @return True if registration successful
     */
    bool registerGame(const GameEntry& game);

    /**
     * @brief Get menu system instance
     * @return Menu system pointer
     */
    GameMenuSystem* getMenuSystem() { return menuSystem.get(); }

    /**
     * @brief Start application with menu
     */
    void start();

private:
    // Engine and systems
    GameEngine* engine;                           // Game engine instance
    std::unique_ptr<GameMenuSystem> menuSystem; // Menu system instance

    // Application state
    AppState currentState;                        // Current application state
    AppState previousState;                       // Previous application state
    std::string currentGameId;                   // Currently loaded game
    bool menuOverlayVisible;                     // Menu overlay visibility

    // Transitions
    bool transitionActive;                        // Transition in progress
    AppState transitionFromState;                // Transition source state
    AppState transitionToState;                  // Transition target state
    float transitionProgress;                    // Transition progress (0-1)
    float transitionDuration;                    // Transition duration
    unsigned long transitionStartTime;           // Transition start time

    // Callbacks
    GameLauncherCallback gameLauncherCallback;    // Game launch callback

    // Constants
    static constexpr float DEFAULT_TRANSITION_DURATION = 0.5f;

    // Private methods
    void startTransition(AppState fromState, AppState toState, float duration = DEFAULT_TRANSITION_DURATION);
    void updateTransitions(float deltaTime);
    void handleTransitionInput();
    void onGameSelected(const std::string& gameId);
    void initializeDefaultGames();
    void setAppState(AppState state, bool animated = true);
};

#endif // MENU_MANAGER_H