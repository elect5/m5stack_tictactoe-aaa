/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        MENU MANAGER COORDINATOR                              ║
 * ║                     Integration Layer for Menu System                        ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation:                                                            ║
 * ║  • Seamless state management between menu and games                         ║
 * ║  • Smooth transitions with visual feedback                                 ║
 * ║  • Game lifecycle management                                                ║
 * ║  • Input coordination and focus management                                  ║
 * ║  • Performance optimization                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "MenuManager.h"
#include "../engine/AnimationFramework.h"
#include <algorithm>

MenuManager::MenuManager(GameEngine* engine)
    : engine(engine)
    , currentState(STATE_MENU)
    , previousState(STATE_MENU)
    , menuOverlayVisible(false)
    , transitionActive(false)
    , transitionFromState(STATE_MENU)
    , transitionToState(STATE_MENU)
    , transitionProgress(0.0f)
    , transitionDuration(DEFAULT_TRANSITION_DURATION)
    , transitionStartTime(0) {

    // Initialize game systems
    if (engine) {
        menuSystem = std::make_unique<GameMenuSystem>(engine);
    }
}

bool MenuManager::initialize() {
    if (!engine || !menuSystem) {
        return false;
    }

    // Initialize menu system
    if (!menuSystem->initialize()) {
        return false;
    }

    // Set up menu callback for game selection
    menuSystem->setMenuCallback([this](const std::string& gameId) {
        onGameSelected(gameId);
    });

    // Initialize default games if needed
    initializeDefaultGames();

    // Start in menu state
    currentState = STATE_MENU;
    menuSystem->setMenuState(MENU_SPLASH, false);

    return true;
}

void MenuManager::update(float deltaTime) {
    // Update based on current state
    switch (currentState) {
        case STATE_MENU:
            if (menuSystem) {
                menuSystem->update(deltaTime);
            }
            break;

        case STATE_GAME:
            // Game update is handled by the game itself
            // But we might need to handle menu overlay
            if (menuOverlayVisible && menuSystem) {
                menuSystem->update(deltaTime);
            }
            break;

        case STATE_TRANSITION:
            updateTransitions(deltaTime);
            break;
    }
}

void MenuManager::render() {
    // Render based on current state
    switch (currentState) {
        case STATE_MENU:
            if (menuSystem) {
                menuSystem->render();
            }
            break;

        case STATE_GAME:
            // Game rendering is handled by the game itself
            // But we might need to render menu overlay
            if (menuOverlayVisible && menuSystem) {
                menuSystem->render();
            }
            break;

        case STATE_TRANSITION:
            // Render transition effects
            // This could be a fade, slide, or other transition
            if (menuSystem) {
                menuSystem->render();
            }

            // Apply transition overlay
            if (transitionActive && engine && engine->getRenderingUtils()) {
                auto& sprite = engine->getRenderingUtils()->getBackBuffer();

                // Calculate transition alpha
                float alpha = 0.0f;
                if (transitionFromState == STATE_MENU && transitionToState == STATE_GAME) {
                    // Fading out menu, fading in game
                    alpha = transitionProgress;
                } else if (transitionFromState == STATE_GAME && transitionToState == STATE_MENU) {
                    // Fading out game, fading in menu
                    alpha = 1.0f - transitionProgress;
                }

                // Apply overlay
                if (alpha > 0.0f && alpha < 1.0f) {
                    uint16_t overlayColor = ((uint16_t)(alpha * 255) & 0xF800) |  // Red
                                         (((uint16_t)(alpha * 255) >> 5) & 0x07E0) |  // Green
                                         (((uint16_t)(alpha * 255) >> 11) & 0x001F);  // Blue
                    sprite.fillScreen(overlayColor);
                }
            }
            break;
    }
}

void MenuManager::handleInput() {
    // Handle input based on current state
    switch (currentState) {
        case STATE_MENU:
            if (menuSystem) {
                menuSystem->handleInput();
            }
            break;

        case STATE_GAME:
            // Check for menu toggle input
            if (engine && engine->getInputManager()) {
                auto inputManager = engine->getInputManager();

                // Check for menu toggle (long press or specific button combo)
                if (inputManager->getLastEvent().type == InputManager::INPUT_LONG_PRESS) {
                    toggleMenuOverlay();
                }

                // Handle menu overlay input if visible
                if (menuOverlayVisible && menuSystem) {
                    menuSystem->handleInput();
                }
            }
            break;

        case STATE_TRANSITION:
            handleTransitionInput();
            break;
    }
}

void MenuManager::returnToMenu(bool animated) {
    if (currentState == STATE_MENU) {
        return; // Already in menu
    }

    // Cleanup current game if needed
    if (!currentGameId.empty() && gameLauncherCallback) {
        // Signal game to cleanup
        // This could be extended to call a game cleanup callback
    }

    currentGameId.clear();
    setAppState(STATE_MENU, animated);

    // Hide menu overlay if it was visible
    menuOverlayVisible = false;
    if (menuSystem) {
        menuSystem->setVisible(true, animated);
        menuSystem->setMenuState(MENU_MAIN, animated);
    }
}

void MenuManager::launchGame(const std::string& gameId, bool animated) {
    if (gameId.empty()) {
        return;
    }

    currentGameId = gameId;
    setAppState(STATE_GAME, animated);

    // Hide main menu
    if (menuSystem) {
        menuSystem->setVisible(false, animated);
    }

    // Launch the game via callback
    if (gameLauncherCallback) {
        gameLauncherCallback(gameId);
    }
}

void MenuManager::setMenuVisible(bool visible) {
    menuOverlayVisible = visible;

    if (menuSystem) {
        menuSystem->setVisible(visible, true);

        if (visible) {
            menuSystem->setMenuState(MENU_MAIN, false);
        }
    }
}

bool MenuManager::isMenuVisible() const {
    return currentState == STATE_MENU || menuOverlayVisible;
}

bool MenuManager::registerGame(const GameEntry& game) {
    if (menuSystem) {
        return menuSystem->registerGame(game);
    }
    return false;
}

void MenuManager::start() {
    // Start the application with splash screen
    setAppState(STATE_MENU, false);

    if (menuSystem) {
        menuSystem->setMenuState(MENU_SPLASH, false);
    }
}

void MenuManager::setAppState(AppState state, bool animated) {
    if (state == currentState) {
        return;
    }

    if (animated && engine && engine->getAnimationFramework()) {
        startTransition(currentState, state);
    } else {
        currentState = state;
        transitionActive = false;
        transitionProgress = 0.0f;
    }
}

void MenuManager::startTransition(AppState fromState, AppState toState, float duration) {
    if (transitionActive) {
        return; // Already transitioning
    }

    transitionFromState = fromState;
    transitionToState = toState;
    transitionDuration = duration;
    transitionProgress = 0.0f;
    transitionStartTime = millis();
    transitionActive = true;

    // Start transition animation using AnimationFramework
    if (engine && engine->getAnimationFramework()) {
        auto animationFramework = engine->getAnimationFramework();

        animationFramework->animateProperty(
            0.0f, 1.0f, duration,
            animationFramework->quadInOut(),
            [this](float progress) {
                transitionProgress = progress;
            },
            [this]() {
                // Transition complete
                currentState = transitionToState;
                transitionActive = false;
                transitionProgress = 0.0f;

                // Initialize new state
                switch (currentState) {
                    case STATE_MENU:
                        if (menuSystem) {
                            menuSystem->setVisible(true, false);
                        }
                        break;

                    case STATE_GAME:
                        if (menuSystem) {
                            menuSystem->setVisible(false, false);
                        }
                        break;

                    default:
                        break;
                }
            }
        );
    } else {
        // Fallback if animation framework not available
        currentState = toState;
        transitionActive = false;
    }
}

void MenuManager::updateTransitions(float deltaTime) {
    // Transition updates are handled by the AnimationFramework
    // But we might need to update manual progress here
    if (!transitionActive || !engine || !engine->getAnimationFramework()) {
        return;
    }

    // Check if transition should complete
    unsigned long currentTime = millis();
    float elapsed = (currentTime - transitionStartTime) / 1000.0f;

    if (elapsed >= transitionDuration) {
        currentState = transitionToState;
        transitionActive = false;
        transitionProgress = 0.0f;
    } else {
        transitionProgress = elapsed / transitionDuration;
    }
}

void MenuManager::handleTransitionInput() {
    // Generally, we don't handle input during transitions
    // But we might want to allow canceling transitions
    if (engine && engine->getInputManager()) {
        auto inputManager = engine->getInputManager();

        // Allow canceling transition with back button
        if (inputManager->wasButtonClicked(InputManager::BUTTON_A)) {
            // Cancel transition and return to previous state
            currentState = transitionFromState;
            transitionActive = false;
            transitionProgress = 0.0f;
        }
    }
}

void MenuManager::onGameSelected(const std::string& gameId) {
    launchGame(gameId, true);
}

void MenuManager::initializeDefaultGames() {
    // Register default games if they're not already registered
    if (menuSystem) {
        // Check if games are already registered
        auto existingGames = menuSystem->getRegisteredGames();
        if (existingGames.empty()) {
            // Register default games
            GameEntry games[] = {
                {"tictactoe", "Tic-Tac-Toe", "Classic strategy game", "1.0", 0x07FF, 0xF81F, 2, true, "Strategy", 2, true, 4.5f},
                {"tetris", "Tetris", "Block stacking puzzle", "1.0", 0xF800, 0xFFE0, 1, false, "Puzzle", 3, true, 4.8f},
                {"snake", "Snake", "Classic arcade game", "1.0", 0x07E0, 0x03E0, 1, false, "Arcade", 2, true, 4.2f},
                {"tiltmaze", "Tilt Maze", "Motion-controlled puzzle", "1.0", 0x841F, 0x881F, 1, false, "Physics", 4, true, 4.0f}
            };

            for (const auto& game : games) {
                menuSystem->registerGame(game);
            }
        }
    }
}

void MenuManager::toggleMenuOverlay() {
    if (currentState == STATE_GAME) {
        menuOverlayVisible = !menuOverlayVisible;
        setMenuVisible(menuOverlayVisible);
    }
}