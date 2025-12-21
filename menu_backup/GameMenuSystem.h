/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    GAME MENU SYSTEM ENGINE COMPONENT                           ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Main menu with game selection interface                                 ║
 * ║  • Visual game cards with icons and descriptions                           ║
 * ║  • Smooth navigation using InputManager gestures & button controls         ║
 * ║  • Theme integration with ThemeManager                                      ║
 * ║  • Particle effects for menu interactions                                 ║
 * ║  • Smooth transitions using AnimationFramework                            ║
 * ║  • Settings screen for audio/theme preferences                            ║
 * ║  • Battery indicator and system status display                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef GAME_MENU_SYSTEM_H
#define GAME_MENU_SYSTEM_H

#include <Arduino.h>
#include <M5Core2.h>
#include <functional>
#include <vector>
#include <memory>

// Engine component forward declarations
class GameEngine;
class ParticleSystem;
class ThemeManager;
class AnimationFramework;
class InputManager;
class AudioHapticSystem;
class RenderingUtils;

/**
 * @brief Menu state enumeration
 */
enum MenuState {
    MENU_SPLASH = 0,
    MENU_MAIN,
    MENU_GAME_SELECT,
    MENU_SETTINGS,
    MENU_ABOUT,
    MENU_GAME_LAUNCHING,
    MENU_TRANSITION
};

/**
 * @brief Game entry metadata
 */
struct GameEntry {
    std::string id;                    // Unique game identifier
    std::string name;                  // Display name
    std::string description;           // Short description
    std::string version;               // Game version
    uint16_t primaryColor;             // Primary theme color
    uint16_t secondaryColor;           // Secondary theme color
    int playerCount;                   // Number of players (1-4)
    bool hasAI;                        // AI support
    std::string genre;                 // Game genre
    int difficulty;                    // Difficulty rating (1-5)
    bool isUnlocked;                   // Is game unlocked
    float rating;                      // User rating (0.0-5.0)
};

/**
 * @brief Visual game card component
 */
struct GameCard {
    GameEntry entry;                   // Game metadata
    int x, y;                          // Position on screen
    int width, height;                 // Card dimensions
    float scale;                       // Current scale (for animations)
    float rotation;                    // Current rotation
    uint16_t backgroundColor;          // Card background color
    bool isSelected;                   // Is card currently selected
    bool isHovered;                    // Is mouse/touch hovering
    float pulsePhase;                  // Pulse animation phase
    int particleSpawnTimer;            // Particle effect timer
};

/**
 * @brief Menu settings configuration
 */
struct MenuSettings {
    bool soundEnabled;                 // Master sound toggle
    bool hapticsEnabled;               // Haptic feedback toggle
    bool particlesEnabled;             // Particle effects toggle
    bool animationsEnabled;            // Animation system toggle
    int transitionSpeed;               // Transition animation speed (ms)
    int themeIndex;                    // Currently selected theme
    int brightness;                    // Screen brightness (0-255)
    bool batteryIndicatorEnabled;      // Show battery status
    bool fpsCounterEnabled;            // Show FPS counter
};

/**
 * @brief System status information
 */
struct SystemStatus {
    int batteryLevel;                  // Battery percentage (0-100)
    bool isCharging;                   // Is device charging
    float currentFPS;                  // Current frames per second
    int memoryUsage;                   // Memory usage in bytes
    int activeParticles;               // Active particle count
    int activeAnimations;              // Active animation count
    unsigned long uptime;              // System uptime in milliseconds
};

/**
 * @brief Main game menu system with AAA-quality features
 *
 * This class provides a complete menu system that integrates with all
 * engine components to create a professional, polished user experience.
 */
class GameMenuSystem {
public:
    /**
     * @brief Menu navigation callback type
     * @param gameId Selected game identifier (empty for back/cancel)
     */
    typedef std::function<void(const std::string&)> MenuCallback;

    /**
     * @brief Construct game menu system
     * @param engine Game engine instance for component access
     */
    GameMenuSystem(GameEngine* engine);

    /**
     * @brief Initialize menu system
     * @return True if initialization successful
     */
    bool initialize();

    /**
     * @brief Update menu system logic
     * @param deltaTime Time since last frame in seconds
     */
    void update(float deltaTime);

    /**
     * @brief Render menu system
     */
    void render();

    /**
     * @brief Handle input events
     */
    void handleInput();

    /**
     * @brief Set current menu state
     * @param state New menu state
     * @param animated Use transition animation
     */
    void setMenuState(MenuState state, bool animated = true);

    /**
     * @brief Get current menu state
     * @return Current menu state
     */
    MenuState getMenuState() const { return currentState; }

    /**
     * @brief Register a game with the menu system
     * @param game Game entry metadata
     * @return True if registration successful
     */
    bool registerGame(const GameEntry& game);

    /**
     * @brief Unregister a game from the menu system
     * @param gameId Game identifier to remove
     * @return True if unregistration successful
     */
    bool unregisterGame(const std::string& gameId);

    /**
     * @brief Get list of registered games
     * @return Vector of game entries
     */
    std::vector<GameEntry> getRegisteredGames() const;

    /**
     * @brief Set menu navigation callback
     * @param callback Function to call when game selected
     */
    void setMenuCallback(MenuCallback callback) { menuCallback = callback; }

    /**
     * @brief Show/hide menu
     * @param visible Menu visibility
     * @param animated Use fade animation
     */
    void setVisible(bool visible, bool animated = true);

    /**
     * @brief Check if menu is visible
     * @return True if menu is visible
     */
    bool isVisible() const { return isVisible; }

    /**
     * @brief Update system status information
     */
    void updateSystemStatus();

    /**
     * @brief Get current system status
     * @return System status structure
     */
    const SystemStatus& getSystemStatus() const { return systemStatus; }

    /**
     * @brief Get current menu settings
     * @return Menu settings structure
     */
    const MenuSettings& getSettings() const { return settings; }

    /**
     * @brief Update menu settings
     * @param newSettings New settings to apply
     */
    void updateSettings(const MenuSettings& newSettings);

    /**
     * @brief Trigger haptic feedback for menu interactions
     * @param intensity Haptic intensity (0-255)
     * @param duration Duration in milliseconds
     */
    void playHapticFeedback(uint8_t intensity = 128, uint16_t duration = 50);

    /**
     * @brief Play menu sound effect
     * @param soundType Sound effect identifier
     */
    void playMenuSound(int soundType);

    /**
     * @brief Spawn particles at position
     * @param x X coordinate
     * @param y Y coordinate
     * @param particleType Type of particles to spawn
     * @param count Number of particles
     */
    void spawnMenuParticles(int x, int y, int particleType, int count = 10);

    /**
     * @brief Start menu transition animation
     * @param fromState Starting menu state
     * @param toState Target menu state
     * @param duration Transition duration in seconds
     */
    void startMenuTransition(MenuState fromState, MenuState toState, float duration = 0.5f);

    /**
     * @brief Check if menu transition is active
     * @return True if transition in progress
     */
    bool isTransitionActive() const { return transitionActive; }

private:
    // Engine components
    GameEngine* engine;                         // Game engine instance
    ParticleSystem* particleSystem;             // Particle system
    ThemeManager* themeManager;                 // Theme manager
    AnimationFramework* animationFramework;     // Animation framework
    InputManager* inputManager;                 // Input manager
    AudioHapticSystem* audioHapticSystem;       // Audio/haptic system
    RenderingUtils* renderingUtils;             // Rendering utilities

    // Menu state
    MenuState currentState;                      // Current menu state
    MenuState previousState;                     // Previous menu state
    bool visible;                                // Menu visibility flag
    float menuAlpha;                             // Menu transparency (for fade effects)

    // Game registration
    std::vector<GameEntry> registeredGames;      // Registered games list
    std::vector<GameCard> gameCards;            // Visual game cards

    // UI elements
    int selectedGameIndex;                       // Currently selected game
    int settingsOptionIndex;                     // Current settings option
    int scrollOffset;                            // Game list scroll offset
    float touchStartX, touchStartY;              // Touch start position
    bool isDragging;                             // Dragging flag
    float dragVelocity;                          // Current drag velocity

    // Settings
    MenuSettings settings;                       // Menu configuration

    // System monitoring
    SystemStatus systemStatus;                   // System information
    unsigned long lastStatusUpdate;             // Last status update time

    // Transitions
    bool transitionActive;                       // Transition in progress
    MenuState transitionFromState;               // Transition source state
    MenuState transitionToState;                 // Transition target state
    float transitionProgress;                    // Transition progress (0-1)
    float transitionDuration;                    // Transition duration
    unsigned long transitionStartTime;           // Transition start time

    // Animations
    float splashTimer;                           // Splash screen timer
    float backgroundPulse;                       // Background animation phase
    float cardHoverAnimation;                    // Card hover animation
    float statusBlinkTimer;                      // Status blink timer

    // Callbacks
    MenuCallback menuCallback;                   // Navigation callback

    // UI constants
    static const int CARD_WIDTH = 140;           // Game card width
    static const int CARD_HEIGHT = 100;          // Game card height
    static const int CARD_SPACING = 20;          // Space between cards
    static const int CARDS_PER_ROW = 2;          // Cards per row
    static const int HEADER_HEIGHT = 40;          // Header area height
    static const int FOOTER_HEIGHT = 30;          // Footer area height

    // Private methods
    void initializeGameCards();                  // Initialize game card positions
    void updateSplashScreen(float deltaTime);     // Update splash screen animation
    void updateMainMenu(float deltaTime);         // Update main menu logic
    void updateGameSelect(float deltaTime);       // Update game selection menu
    void updateSettingsMenu(float deltaTime);     // Update settings menu
    void updateTransitions(float deltaTime);      // Update transition animations
    void updateGameCards(float deltaTime);        // Update game card animations

    void renderSplashScreen();                   // Render splash screen
    void renderMainMenu();                       // Render main menu
    void renderGameSelect();                     // Render game selection
    void renderSettingsMenu();                   // Render settings menu
    void renderGameCards();                      // Render game cards
    void renderSystemStatus();                   // Render system information
    void renderBackground();                     // Render menu background

    void handleSplashInput();                    // Handle splash screen input
    void handleMainMenuInput();                  // Handle main menu input
    void handleGameSelectInput();                // Handle game selection input
    void handleSettingsInput();                  // Handle settings menu input
    void handleTouchNavigation();                // Handle touch gestures

    void startCardAnimation(int cardIndex, float targetScale, float duration);
    void playSelectionSound();                   // Play selection sound
    void playNavigationSound();                  // Play navigation sound
    void playBackSound();                        // Play back/cancel sound

    bool isPointInCard(int x, int y, const GameCard& card) const;
    int getCardAtPosition(int x, int y) const;
    void scrollGames(int direction);             // Scroll game list
    void selectGame(int index);                  // Select game by index
    void launchSelectedGame();                   // Launch currently selected game

    void renderCard(const GameCard& card);      // Render individual game card
    void renderCardIcon(const GameCard& card);   // Render game card icon
    void renderCardText(const GameCard& card);   // Render game card text

    void updateBatteryLevel();                   // Update battery information
    void updatePerformanceStats();               // Update performance statistics

    void startIntroAnimation();                  // Start menu introduction animation
    void startOutroAnimation();                 // Start menu exit animation
    void resetMenuState();                       // Reset menu to initial state
};

#endif // GAME_MENU_SYSTEM_H