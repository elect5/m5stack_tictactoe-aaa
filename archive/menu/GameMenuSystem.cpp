/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    GAME MENU SYSTEM ENGINE COMPONENT                           ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation:                                                            ║
 * ║  • AAA-quality visual design with smooth animations                         ║
 * ║  • Touch-enabled navigation with gesture support                            ║
 * ║  • Dynamic particle effects and visual feedback                             ║
 * ║  • Theme-aware rendering with consistent styling                           ║
 * ║  • Performance-optimized rendering with double buffering                    ║
 * ║  • Battery and system monitoring                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "GameMenuSystem.h"
#include "../engine/GameEngine.h"
#include "../engine/ParticleSystem.h"
#include "../engine/ThemeManager.h"
#include "../engine/AnimationFramework.h"
#include "../engine/InputManager.h"
#include "../engine/AudioHapticSystem.h"
#include "../engine/RenderingUtils.h"
#include <algorithm>
#include <cmath>

GameMenuSystem::GameMenuSystem(GameEngine* engine)
    : engine(engine)
    , currentState(MENU_SPLASH)
    , previousState(MENU_SPLASH)
    , visible(true)
    , menuAlpha(1.0f)
    , selectedGameIndex(0)
    , settingsOptionIndex(0)
    , scrollOffset(0)
    , touchStartX(0)
    , touchStartY(0)
    , isDragging(false)
    , dragVelocity(0)
    , transitionActive(false)
    , transitionFromState(MENU_SPLASH)
    , transitionToState(MENU_SPLASH)
    , transitionProgress(0.0f)
    , transitionDuration(0.5f)
    , transitionStartTime(0)
    , splashTimer(0.0f)
    , backgroundPulse(0.0f)
    , cardHoverAnimation(0.0f)
    , statusBlinkTimer(0.0f)
    , lastStatusUpdate(0) {

    // Initialize default settings
    settings.soundEnabled = true;
    settings.hapticsEnabled = true;
    settings.particlesEnabled = true;
    settings.animationsEnabled = true;
    settings.transitionSpeed = 500;
    settings.themeIndex = 0;
    settings.brightness = 180;
    settings.batteryIndicatorEnabled = true;
    settings.fpsCounterEnabled = false;

    // Initialize system status
    systemStatus.batteryLevel = 100;
    systemStatus.isCharging = false;
    systemStatus.currentFPS = 60.0f;
    systemStatus.memoryUsage = 0;
    systemStatus.activeParticles = 0;
    systemStatus.activeAnimations = 0;
    systemStatus.uptime = 0;
}

bool GameMenuSystem::initialize() {
    if (!engine) {
        return false;
    }

    // Get engine component references
    particleSystem = engine->getParticleSystem();
    themeManager = engine->getThemeManager();
    animationFramework = engine->getAnimationFramework();
    inputManager = engine->getInputManager();
    audioHapticSystem = engine->getAudioHapticSystem();
    renderingUtils = engine->getRenderingUtils();

    // Validate all components are available
    if (!particleSystem || !themeManager || !animationFramework ||
        !inputManager || !audioHapticSystem || !renderingUtils) {
        return false;
    }

    // Initialize game cards
    initializeGameCards();

    // Register default games if none exist
    if (registeredGames.empty()) {
        GameEntry tictactoe;
        tictactoe.id = "tictactoe";
        tictactoe.name = "Tic-Tac-Toe";
        tictactoe.description = "Classic strategy game";
        tictactoe.version = "1.0";
        tictactoe.primaryColor = 0x07FF; // Cyan
        tictactoe.secondaryColor = 0xF81F; // Magenta
        tictactoe.playerCount = 2;
        tictactoe.hasAI = true;
        tictactoe.genre = "Strategy";
        tictactoe.difficulty = 2;
        tictactoe.isUnlocked = true;
        tictactoe.rating = 4.5f;
        registerGame(tictactoe);

        GameEntry tetris;
        tetris.id = "tetris";
        tetris.name = "Tetris";
        tetris.description = "Block stacking puzzle";
        tetris.version = "1.0";
        tetris.primaryColor = 0xF800; // Red
        tetris.secondaryColor = 0xFFE0; // Yellow
        tetris.playerCount = 1;
        tetris.hasAI = false;
        tetris.genre = "Puzzle";
        tetris.difficulty = 3;
        tetris.isUnlocked = true;
        tetris.rating = 4.8f;
        registerGame(tetris);

        GameEntry snake;
        snake.id = "snake";
        snake.name = "Snake";
        snake.description = "Classic arcade game";
        snake.version = "1.0";
        snake.primaryColor = 0x07E0; // Green
        snake.secondaryColor = 0x03E0; // Dark Green
        snake.playerCount = 1;
        snake.hasAI = false;
        snake.genre = "Arcade";
        snake.difficulty = 2;
        snake.isUnlocked = true;
        snake.rating = 4.2f;
        registerGame(snake);

        GameEntry tiltMaze;
        tiltMaze.id = "tiltmaze";
        tiltMaze.name = "Tilt Maze";
        tiltMaze.description = "Motion-controlled puzzle";
        tiltMaze.version = "1.0";
        tiltMaze.primaryColor = 0x841F; // Purple
        tiltMaze.secondaryColor = 0x881F; // Dark Purple
        tiltMaze.playerCount = 1;
        tiltMaze.hasAI = false;
        tiltMaze.genre = "Physics";
        tiltMaze.difficulty = 4;
        tiltMaze.isUnlocked = true;
        tiltMaze.rating = 4.0f;
        registerGame(tiltMaze);
    }

    // Apply initial settings
    M5.Lcd.setBrightness(settings.brightness);

    // Start with intro animation
    startIntroAnimation();

    return true;
}

void GameMenuSystem::update(float deltaTime) {
    // Update system status periodically
    unsigned long currentTime = millis();
    if (currentTime - lastStatusUpdate > 1000) { // Update every second
        updateSystemStatus();
        lastStatusUpdate = currentTime;
    }

    // Update background animations
    backgroundPulse += deltaTime * 2.0f;
    if (backgroundPulse > 6.28f) {
        backgroundPulse -= 6.28f;
    }

    // Update status blink timer
    statusBlinkTimer += deltaTime * 3.0f;

    // Update based on current state
    switch (currentState) {
        case MENU_SPLASH:
            updateSplashScreen(deltaTime);
            break;
        case MENU_MAIN:
            updateMainMenu(deltaTime);
            break;
        case MENU_GAME_SELECT:
            updateGameSelect(deltaTime);
            break;
        case MENU_SETTINGS:
            updateSettingsMenu(deltaTime);
            break;
        case MENU_TRANSITION:
            updateTransitions(deltaTime);
            break;
        default:
            break;
    }

    // Update game cards
    if (currentState == MENU_GAME_SELECT) {
        updateGameCards(deltaTime);
    }

    // Handle touch drag physics
    if (isDragging) {
        dragVelocity *= 0.95f; // Apply damping
        scrollOffset += (int)(dragVelocity * deltaTime);
        scrollOffset = constrain(scrollOffset, 0, max(0, (int)gameCards.size() - 4) * (CARD_HEIGHT + CARD_SPACING) / 2);
    }
}

void GameMenuSystem::render() {
    if (!visible || menuAlpha <= 0.0f) {
        return;
    }

    // Render background
    renderBackground();

    // Render based on current state
    switch (currentState) {
        case MENU_SPLASH:
            renderSplashScreen();
            break;
        case MENU_MAIN:
            renderMainMenu();
            break;
        case MENU_GAME_SELECT:
            renderGameSelect();
            break;
        case MENU_SETTINGS:
            renderSettingsMenu();
            break;
        case MENU_ABOUT:
            // About screen rendering
            break;
        case MENU_GAME_LAUNCHING:
            // Launch screen rendering
            break;
        case MENU_TRANSITION:
            // Transition rendering handled by individual state renders
            break;
        default:
            break;
    }

    // Render system status (always on top)
    if (settings.batteryIndicatorEnabled || settings.fpsCounterEnabled) {
        renderSystemStatus();
    }
}

void GameMenuSystem::handleInput() {
    if (!visible || !inputManager) {
        return;
    }

    // Handle input based on current state
    switch (currentState) {
        case MENU_SPLASH:
            handleSplashInput();
            break;
        case MENU_MAIN:
            handleMainMenuInput();
            break;
        case MENU_GAME_SELECT:
            handleGameSelectInput();
            break;
        case MENU_SETTINGS:
            handleSettingsInput();
            break;
        default:
            break;
    }

    // Handle global touch navigation
    handleTouchNavigation();
}

bool GameMenuSystem::registerGame(const GameEntry& game) {
    // Check if game already registered
    for (const auto& existingGame : registeredGames) {
        if (existingGame.id == game.id) {
            return false; // Already registered
        }
    }

    // Add game to registry
    registeredGames.push_back(game);

    // Create visual card for the game
    GameCard card;
    card.entry = game;
    card.scale = 1.0f;
    card.rotation = 0.0f;
    card.isSelected = false;
    card.isHovered = false;
    card.pulsePhase = random(1000) / 1000.0f * 6.28f;
    card.particleSpawnTimer = 0;

    // Set card colors based on game theme
    card.backgroundColor = themeManager->darkenColor(game.primaryColor, 0.3f);

    gameCards.push_back(card);
    initializeGameCards(); // Recalculate positions

    return true;
}

bool GameMenuSystem::unregisterGame(const std::string& gameId) {
    // Remove from registered games
    auto it = std::remove_if(registeredGames.begin(), registeredGames.end(),
        [&gameId](const GameEntry& game) {
            return game.id == gameId;
        });

    if (it != registeredGames.end()) {
        registeredGames.erase(it, registeredGames.end());

        // Remove corresponding card
        auto cardIt = std::remove_if(gameCards.begin(), gameCards.end(),
            [&gameId](const GameCard& card) {
                return card.entry.id == gameId;
            });

        if (cardIt != gameCards.end()) {
            gameCards.erase(cardIt, gameCards.end());
        }

        initializeGameCards(); // Recalculate positions
        return true;
    }

    return false;
}

std::vector<GameEntry> GameMenuSystem::getRegisteredGames() const {
    return registeredGames;
}

void GameMenuSystem::setMenuState(MenuState state, bool animated) {
    if (state == currentState) {
        return;
    }

    previousState = currentState;

    if (animated && settings.animationsEnabled) {
        startMenuTransition(currentState, state, settings.transitionSpeed / 1000.0f);
    } else {
        currentState = state;
        transitionActive = false;
        transitionProgress = 0.0f;

        // Initialize state-specific elements
        switch (state) {
            case MENU_GAME_SELECT:
                selectedGameIndex = 0;
                if (!gameCards.empty()) {
                    gameCards[0].isSelected = true;
                }
                break;
            case MENU_SETTINGS:
                settingsOptionIndex = 0;
                break;
            default:
                break;
        }
    }

    playNavigationSound();
}

void GameMenuSystem::setVisible(bool visible, bool animated) {
    if (this->visible == visible) {
        return;
    }

    this->visible = visible;

    if (animated && settings.animationsEnabled && animationFramework) {
        // Fade in/out animation
        if (visible) {
            menuAlpha = 0.0f;
            animationFramework->animateProperty(
                0.0f, 1.0f, 0.3f,
                animationFramework->quadOut(),
                [this](float value) { menuAlpha = value; }
            );
        } else {
            animationFramework->animateProperty(
                1.0f, 0.0f, 0.3f,
                animationFramework->quadIn(),
                [this](float value) { menuAlpha = value; }
            );
        }
    } else {
        menuAlpha = visible ? 1.0f : 0.0f;
    }
}

void GameMenuSystem::updateSystemStatus() {
    // Update battery level (simplified - in real implementation would read from hardware)
    systemStatus.batteryLevel = max(0, min(100, systemStatus.batteryLevel - 1));

    // Update charging status (simplified)
    systemStatus.isCharging = (systemStatus.batteryLevel < 20);

    // Update FPS from engine
    if (engine) {
        systemStatus.currentFPS = engine->getCurrentFPS();
        systemStatus.activeParticles = particleSystem ? particleSystem->getActiveCount() : 0;
        systemStatus.activeAnimations = animationFramework ? animationFramework->getActiveAnimationCount() : 0;
    }

    // Update uptime
    systemStatus.uptime = millis();
}

void GameMenuSystem::updateSettings(const MenuSettings& newSettings) {
    settings = newSettings;

    // Apply settings immediately
    M5.Lcd.setBrightness(settings.brightness);

    // Update theme if changed
    if (themeManager && settings.themeIndex != themeManager->getCurrentThemeId()) {
        themeManager->setTheme((ThemeManager::BuiltInTheme)settings.themeIndex, true);
    }

    // Disable/enable systems based on settings
    if (particleSystem) {
        if (!settings.particlesEnabled) {
            particleSystem->clear();
        }
    }
}

void GameMenuSystem::playHapticFeedback(uint8_t intensity, uint16_t duration) {
    if (settings.hapticsEnabled && audioHapticSystem) {
        // Use audio haptic system for haptic feedback
        // Implementation depends on AudioHapticSystem interface
        M5.Axp.SetLDOEnable(3, true);
        delay(duration);
        M5.Axp.SetLDOEnable(3, false);
    }
}

void GameMenuSystem::playMenuSound(int soundType) {
    if (settings.soundEnabled && audioHapticSystem) {
        // Play different sounds based on soundType
        // Implementation depends on AudioHapticSystem interface
        switch (soundType) {
            case 0: // Select sound
                break;
            case 1: // Navigate sound
                break;
            case 2: // Back sound
                break;
            case 3: // Launch sound
                break;
            default:
                break;
        }
    }
}

void GameMenuSystem::spawnMenuParticles(int x, int y, int particleType, int count) {
    if (!settings.particlesEnabled || !particleSystem) {
        return;
    }

    ParticleConfig config;

    switch (particleType) {
        case 0: // Selection particles
            config = particleSystem->getMagicConfig(0x07FF); // Cyan
            break;
        case 1: // Navigation particles
            config = particleSystem->getDefaultTrailConfig();
            config.color = themeManager->getCurrentTheme().accentColor;
            break;
        case 2: // Launch particles
            config = particleSystem->getDefaultExplosionConfig();
            config.color = themeManager->getCurrentTheme().winColor;
            break;
        default:
            config = particleSystem->getDefaultExplosionConfig();
            break;
    }

    particleSystem->spawnBurst(x, y, config, count);
}

void GameMenuSystem::startMenuTransition(MenuState fromState, MenuState toState, float duration) {
    transitionFromState = fromState;
    transitionToState = toState;
    transitionDuration = duration;
    transitionProgress = 0.0f;
    transitionStartTime = millis();
    transitionActive = true;

    // Initialize transition animations
    if (animationFramework) {
        // Create smooth transition effect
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
                    case MENU_GAME_SELECT:
                        selectedGameIndex = 0;
                        if (!gameCards.empty()) {
                            gameCards[0].isSelected = true;
                        }
                        break;
                    case MENU_SETTINGS:
                        settingsOptionIndex = 0;
                        break;
                    default:
                        break;
                }
            }
        );
    }
}

// Private method implementations

void GameMenuSystem::initializeGameCards() {
    int screenWidth, screenHeight;
    engine->getScreenDimensions(screenWidth, screenHeight);

    // Calculate grid layout
    int startY = HEADER_HEIGHT + 20;
    int availableHeight = screenHeight - startY - FOOTER_HEIGHT;

    for (size_t i = 0; i < gameCards.size(); i++) {
        int row = i / CARDS_PER_ROW;
        int col = i % CARDS_PER_ROW;

        gameCards[i].x = 20 + col * (CARD_WIDTH + CARD_SPACING);
        gameCards[i].y = startY + row * (CARD_HEIGHT + CARD_SPACING);
        gameCards[i].width = CARD_WIDTH;
        gameCards[i].height = CARD_HEIGHT;
    }
}

void GameMenuSystem::updateSplashScreen(float deltaTime) {
    splashTimer += deltaTime;

    // Auto-transition to main menu after splash
    if (splashTimer > 3.0f) {
        setMenuState(MENU_MAIN, true);
    }

    // Spawn ambient particles during splash
    if (settings.particlesEnabled && particleSystem && random(100) < 5) {
        int screenWidth, screenHeight;
        engine->getScreenDimensions(screenWidth, screenHeight);

        int x = random(screenWidth);
        int y = random(screenHeight);
        spawnMenuParticles(x, y, 1, 3);
    }
}

void GameMenuSystem::updateMainMenu(float deltaTime) {
    // Main menu doesn't need much update logic
    // Most interaction is handled by input
}

void GameMenuSystem::updateGameSelect(float deltaTime) {
    // Update card hover animations
    cardHoverAnimation += deltaTime * 3.0f;

    // Update selected card pulse
    for (auto& card : gameCards) {
        if (card.isSelected) {
            card.pulsePhase += deltaTime * 2.0f;

            // Spawn particles on selected card periodically
            if (settings.particlesEnabled && particleSystem) {
                card.particleSpawnTimer += deltaTime;
                if (card.particleSpawnTimer > 0.5f) {
                    card.particleSpawnTimer = 0.0f;
                    int centerX = card.x + card.width / 2;
                    int centerY = card.y + card.height / 2;
                    spawnMenuParticles(centerX, centerY, 0, 5);
                }
            }
        }
    }
}

void GameMenuSystem::updateSettingsMenu(float deltaTime) {
    // Settings menu update logic
}

void GameMenuSystem::updateTransitions(float deltaTime) {
    // Transition updates are handled by the animation framework
}

void GameMenuSystem::updateGameCards(float deltaTime) {
    for (auto& card : gameCards) {
        // Update scale animations
        if (card.isHovered) {
            card.scale = min(1.1f, card.scale + deltaTime * 3.0f);
        } else {
            card.scale = max(1.0f, card.scale - deltaTime * 3.0f);
        }

        // Update rotation
        if (!card.isHovered) {
            card.rotation *= 0.95f; // Dampen rotation
        }
    }
}

void GameMenuSystem::renderBackground() {
    if (!renderingUtils) {
        return;
    }

    int screenWidth, screenHeight;
    engine->getScreenDimensions(screenWidth, screenHeight);

    // Get current theme colors
    auto& theme = themeManager->getCurrentTheme();

    // Create animated gradient background
    for (int y = 0; y < screenHeight; y++) {
        float ratio = (float)y / screenHeight;

        // Add pulsing effect to background
        float pulse = (sin(backgroundPulse + ratio * 2.0f) + 1.0f) / 2.0f;
        uint16_t color = themeManager->blendColors(theme.bgTop, theme.bgBottom, ratio + pulse * 0.1f);

        // Apply alpha for menu fade
        if (menuAlpha < 1.0f) {
            color = themeManager->blendColors(0x0000, color, menuAlpha);
        }

        renderingUtils->getBackBuffer().drawFastHLine(0, y, screenWidth, color);
    }

    // Add animated grid pattern
    if (settings.animationsEnabled) {
        uint16_t gridColor = themeManager->brightenColor(theme.gridColor,
            0.3f + (sin(backgroundPulse * 0.5f) + 1.0f) * 0.2f);

        for (int x = 0; x < screenWidth; x += 40) {
            for (int y = 0; y < screenHeight; y += 40) {
                renderingUtils->getBackBuffer().drawPixel(x, y, gridColor);
            }
        }
    }
}

void GameMenuSystem::renderSplashScreen() {
    if (!renderingUtils) {
        return;
    }

    auto& sprite = renderingUtils->getBackBuffer();
    auto& theme = themeManager->getCurrentTheme();

    int screenWidth, screenHeight;
    engine->getScreenDimensions(screenWidth, screenHeight);

    // Animated title
    float titleScale = min(1.0f, splashTimer * 1.5f);
    float titleAlpha = min(1.0f, splashTimer * 2.0f);

    // Title text
    sprite.setTextColor(theme.textColor);
    sprite.setTextSize(3);
    sprite.setTextDatum(MC_DATUM);

    String title = "HIVE GAMES";
    int titleWidth = title.length() * 18;
    int titleHeight = 24;

    // Render with glow effect
    for (int i = 3; i >= 0; i--) {
        uint16_t glowColor = themeManager->blendColors(theme.bgBottom, theme.accentColor,
            (3 - i) * 0.2f * titleAlpha);
        sprite.setTextColor(glowColor);
        sprite.drawString(title, screenWidth/2 + i, screenHeight/2 - 20 + i);
    }

    sprite.setTextColor(theme.textColor);
    sprite.drawString(title, screenWidth/2, screenHeight/2 - 20);

    // Subtitle
    if (splashTimer > 0.5f) {
        float subtitleAlpha = min(1.0f, (splashTimer - 0.5f) * 2.0f);
        uint16_t subtitleColor = themeManager->blendColors(theme.bgBottom, theme.textColor, subtitleAlpha);

        sprite.setTextColor(subtitleColor);
        sprite.setTextSize(2);
        sprite.drawString("AAA Gaming Experience", screenWidth/2, screenHeight/2 + 20);
    }

    // Tap to continue prompt
    if (splashTimer > 2.0f) {
        float promptAlpha = (sin(splashTimer * 4.0f) + 1.0f) / 2.0f;
        uint16_t promptColor = themeManager->blendColors(theme.bgBottom, theme.accentColor, promptAlpha);

        sprite.setTextColor(promptColor);
        sprite.setTextSize(1);
        sprite.drawString("TAP TO CONTINUE", screenWidth/2, screenHeight - 50);
    }
}

void GameMenuSystem::renderMainMenu() {
    if (!renderingUtils) {
        return;
    }

    auto& sprite = renderingUtils->getBackBuffer();
    auto& theme = themeManager->getCurrentTheme();

    int screenWidth, screenHeight;
    engine->getScreenDimensions(screenWidth, screenHeight);

    // Title
    sprite.setTextColor(theme.textColor);
    sprite.setTextSize(2);
    sprite.setTextDatum(MC_DATUM);
    sprite.drawString("MAIN MENU", screenWidth/2, 60);

    // Menu options
    const char* options[] = {"Play Games", "Settings", "About"};
    const int optionCount = 3;
    const int optionHeight = 50;
    const int startY = 120;

    for (int i = 0; i < optionCount; i++) {
        int y = startY + i * optionHeight;

        // Highlight selected option
        if (i == selectedGameIndex) {
            // Draw selection box
            sprite.fillRect(40, y - 15, screenWidth - 80, 35,
                themeManager->blendColors(theme.buttonColor, theme.accentColor, 0.3f));
        }

        // Option text
        sprite.setTextColor(theme.textColor);
        sprite.setTextSize(2);
        sprite.setTextDatum(MC_DATUM);
        sprite.drawString(options[i], screenWidth/2, y);
    }

    // Instructions
    sprite.setTextColor(themeManager->blendColors(theme.textColor, theme.bgBottom, 0.5f));
    sprite.setTextSize(1);
    sprite.drawString("Use buttons or touch to navigate", screenWidth/2, screenHeight - 30);
}

void GameMenuSystem::renderGameSelect() {
    if (!renderingUtils) {
        return;
    }

    auto& sprite = renderingUtils->getBackBuffer();
    auto& theme = themeManager->getCurrentTheme();

    int screenWidth, screenHeight;
    engine->getScreenDimensions(screenWidth, screenHeight);

    // Header
    sprite.setTextColor(theme.textColor);
    sprite.setTextSize(2);
    sprite.setTextDatum(MC_DATUM);
    sprite.drawString("SELECT GAME", screenWidth/2, 25);

    // Render game cards
    renderGameCards();

    // Navigation hints
    sprite.setTextColor(themeManager->blendColors(theme.textColor, theme.bgBottom, 0.6f));
    sprite.setTextSize(1);
    sprite.drawString("Touch card or use buttons to select", screenWidth/2, screenHeight - 20);
}

void GameMenuSystem::renderGameCards() {
    if (!renderingUtils) {
        return;
    }

    auto& sprite = renderingUtils->getBackBuffer();

    // Apply scroll offset
    for (auto& card : gameCards) {
        int renderY = card.y - scrollOffset;

        // Only render visible cards
        if (renderY + card.height < 0 || renderY > 240) {
            continue;
        }

        renderCard(card);
    }
}

void GameMenuSystem::renderCard(const GameCard& card) {
    if (!renderingUtils) {
        return;
    }

    auto& sprite = renderingUtils->getBackBuffer();
    auto& theme = themeManager->getCurrentTheme();

    int renderY = card.y - scrollOffset;

    // Card shadow
    if (card.isSelected || card.isHovered) {
        uint16_t shadowColor = themeManager->blendColors(theme.shadowColor, 0x0000, 0.8f);
        sprite.fillRoundRect(card.x + 3, renderY + 3, card.width, card.height, 8, shadowColor);
    }

    // Card background
    uint16_t bgColor = card.backgroundColor;
    if (card.isSelected) {
        float pulse = (sin(card.pulsePhase) + 1.0f) / 2.0f;
        bgColor = themeManager->blendColors(card.backgroundColor, card.entry.primaryColor, pulse * 0.3f);
    }

    sprite.fillRoundRect(card.x, renderY, card.width, card.height, 8, bgColor);

    // Card border
    uint16_t borderColor = card.isSelected ? card.entry.primaryColor : theme.borderColor;
    sprite.drawRoundRect(card.x, renderY, card.width, card.height, 8, borderColor);

    // Card content
    renderCardIcon(card);
    renderCardText(card);
}

void GameMenuSystem::renderCardIcon(const GameCard& card) {
    if (!renderingUtils) {
        return;
    }

    auto& sprite = renderingUtils->getBackBuffer();
    int renderY = card.y - scrollOffset;

    // Draw simple geometric icon based on game genre
    int iconX = card.x + card.width / 2;
    int iconY = renderY + 25;
    int iconSize = 20;

    if (card.entry.genre == "Strategy") {
        // Draw X for strategy games
        sprite.drawLine(iconX - iconSize, iconY - iconSize, iconX + iconSize, iconY + iconSize, card.entry.primaryColor);
        sprite.drawLine(iconX + iconSize, iconY - iconSize, iconX - iconSize, iconY + iconSize, card.entry.primaryColor);
    } else if (card.entry.genre == "Puzzle") {
        // Draw square for puzzle games
        sprite.drawRect(iconX - iconSize, iconY - iconSize, iconSize * 2, iconSize * 2, card.entry.primaryColor);
    } else if (card.entry.genre == "Arcade") {
        // Draw circle for arcade games
        sprite.drawCircle(iconX, iconY, iconSize, card.entry.primaryColor);
    } else if (card.entry.genre == "Physics") {
        // Draw triangle for physics games
        int points[6] = {iconX, iconY - iconSize, iconX - iconSize, iconY + iconSize, iconX + iconSize, iconY + iconSize};
        sprite.drawPolygon(points, 3, card.entry.primaryColor);
    }
}

void GameMenuSystem::renderCardText(const GameCard& card) {
    if (!renderingUtils) {
        return;
    }

    auto& sprite = renderingUtils->getBackBuffer();
    auto& theme = themeManager->getCurrentTheme();
    int renderY = card.y - scrollOffset;

    // Game name
    sprite.setTextColor(card.isSelected ? card.entry.primaryColor : theme.textColor);
    sprite.setTextSize(1);
    sprite.setTextDatum(MC_DATUM);

    // Truncate name if too long
    String displayName = card.entry.name.c_str();
    if (displayName.length() > 12) {
        displayName = displayName.substring(0, 11) + "...";
    }

    sprite.drawString(displayName, card.x + card.width / 2, renderY + 50);

    // Game description (smaller text)
    String desc = card.entry.description.c_str();
    if (desc.length() > 16) {
        desc = desc.substring(0, 15) + "...";
    }

    sprite.setTextColor(themeManager->blendColors(theme.textColor, theme.bgBottom, 0.6f));
    sprite.drawString(desc, card.x + card.width / 2, renderY + 65);

    // Rating stars
    int starX = card.x + 10;
    int starY = renderY + card.height - 15;

    for (int i = 0; i < 5; i++) {
        uint16_t starColor = (i < (int)card.entry.rating) ? card.entry.secondaryColor : theme.borderColor;
        // Simple star representation
        sprite.fillCircle(starX + i * 8, starY, 3, starColor);
    }
}

void GameMenuSystem::renderSettingsMenu() {
    if (!renderingUtils) {
        return;
    }

    auto& sprite = renderingUtils->getBackBuffer();
    auto& theme = themeManager->getCurrentTheme();

    int screenWidth, screenHeight;
    engine->getScreenDimensions(screenWidth, screenHeight);

    // Header
    sprite.setTextColor(theme.textColor);
    sprite.setTextSize(2);
    sprite.setTextDatum(MC_DATUM);
    sprite.drawString("SETTINGS", screenWidth/2, 25);

    // Settings options
    const char* options[] = {
        "Sound: " + String(settings.soundEnabled ? "ON" : "OFF"),
        "Haptics: " + String(settings.hapticsEnabled ? "ON" : "OFF"),
        "Particles: " + String(settings.particlesEnabled ? "ON" : "OFF"),
        "Animations: " + String(settings.animationsEnabled ? "ON" : "OFF"),
        "Theme: " + String(settings.themeIndex),
        "Brightness: " + String(settings.brightness),
        "Battery: " + String(systemStatus.batteryLevel) + "%"
    };

    for (int i = 0; i < 7; i++) {
        int y = 70 + i * 25;

        // Highlight selected option
        if (i == settingsOptionIndex) {
            sprite.fillRect(30, y - 10, screenWidth - 60, 20,
                themeManager->blendColors(theme.buttonColor, theme.accentColor, 0.2f));
        }

        sprite.setTextColor(i == settingsOptionIndex ? theme.accentColor : theme.textColor);
        sprite.setTextSize(1);
        sprite.setTextDatum(ML_DATUM);
        sprite.drawString(options[i], 40, y);
    }

    // Back hint
    sprite.setTextColor(themeManager->blendColors(theme.textColor, theme.bgBottom, 0.6f));
    sprite.setTextDatum(MC_DATUM);
    sprite.drawString("Press A to go back", screenWidth/2, screenHeight - 30);
}

void GameMenuSystem::renderSystemStatus() {
    if (!renderingUtils) {
        return;
    }

    auto& sprite = renderingUtils->getBackBuffer();
    auto& theme = themeManager->getCurrentTheme();

    int screenWidth, screenHeight;
    engine->getScreenDimensions(screenWidth, screenHeight);

    // Battery indicator
    if (settings.batteryIndicatorEnabled) {
        int batteryX = screenWidth - 50;
        int batteryY = 10;
        int batteryWidth = 40;
        int batteryHeight = 15;

        // Battery outline
        sprite.drawRect(batteryX, batteryY, batteryWidth, batteryHeight, theme.textColor);
        sprite.drawRect(batteryX + batteryWidth, batteryY + 4, 4, 7, theme.textColor);

        // Battery fill
        int fillWidth = (batteryWidth - 4) * systemStatus.batteryLevel / 100;
        uint16_t fillColor = (systemStatus.batteryLevel > 20) ?
            themeManager->getCurrentTheme().winColor :
            themeManager->getCurrentTheme().accentColor;

        if (fillWidth > 0) {
            sprite.fillRect(batteryX + 2, batteryY + 2, fillWidth, batteryHeight - 4, fillColor);
        }

        // Charging indicator
        if (systemStatus.isCharging) {
            sprite.setTextColor(fillColor);
            sprite.setTextSize(1);
            sprite.drawString("+", batteryX + batteryWidth/2 - 3, batteryY + 1);
        }
    }

    // FPS counter
    if (settings.fpsCounterEnabled) {
        sprite.setTextColor(themeManager->blendColors(theme.textColor, theme.bgBottom, 0.6f));
        sprite.setTextSize(1);
        sprite.setTextDatum(TR_DATUM);
        sprite.drawString(String(systemStatus.currentFPS, 1) + " FPS", screenWidth - 5, screenHeight - 5);
    }
}

void GameMenuSystem::handleSplashInput() {
    // Touch to continue
    if (inputManager->wasButtonClicked(InputManager::BUTTON_A) ||
        (inputManager->getTouchPoint().active && splashTimer > 2.0f)) {
        playHapticFeedback();
        playNavigationSound();
        setMenuState(MENU_MAIN, true);
    }
}

void GameMenuSystem::handleMainMenuInput() {
    // Button navigation
    if (inputManager->wasButtonClicked(InputManager::BUTTON_A)) {
        playHapticFeedback();
        playSelectionSound();

        switch (selectedGameIndex) {
            case 0: // Play Games
                setMenuState(MENU_GAME_SELECT, true);
                break;
            case 1: // Settings
                setMenuState(MENU_SETTINGS, true);
                break;
            case 2: // About
                setMenuState(MENU_ABOUT, true);
                break;
        }
    }

    // Navigation
    if (inputManager->wasButtonClicked(InputManager::BUTTON_B)) {
        selectedGameIndex = (selectedGameIndex + 1) % 3;
        playHapticFeedback(64, 30);
        playNavigationSound();
    }

    // Touch input
    TouchPoint touch = inputManager->getTouchPoint();
    if (touch.active) {
        int screenWidth, screenHeight;
        engine->getScreenDimensions(screenWidth, screenHeight);

        const int optionHeight = 50;
        const int startY = 120;

        for (int i = 0; i < 3; i++) {
            int optionY = startY + i * optionHeight;
            if (touch.y >= optionY - 15 && touch.y <= optionY + 20) {
                if (selectedGameIndex != i) {
                    selectedGameIndex = i;
                    playHapticFeedback(64, 30);
                }
            }
        }
    }
}

void GameMenuSystem::handleGameSelectInput() {
    // Button navigation
    if (inputManager->wasButtonClicked(InputManager::BUTTON_A)) {
        playHapticFeedback();
        playSelectionSound();
        launchSelectedGame();
    }

    if (inputManager->wasButtonClicked(InputManager::BUTTON_B)) {
        // Navigate between cards
        selectedGameIndex = (selectedGameIndex + 1) % gameCards.size();

        // Update card selection states
        for (auto& card : gameCards) {
            card.isSelected = false;
        }
        gameCards[selectedGameIndex].isSelected = true;

        playHapticFeedback(64, 30);
        playNavigationSound();
    }

    // Touch input for card selection
    TouchPoint touch = inputManager->getTouchPoint();
    if (touch.active) {
        int touchedCard = getCardAtPosition(touch.x, touch.y);
        if (touchedCard >= 0 && touchedCard != selectedGameIndex) {
            // Deselect previous card
            if (selectedGameIndex >= 0 && selectedGameIndex < (int)gameCards.size()) {
                gameCards[selectedGameIndex].isSelected = false;
            }

            // Select new card
            selectedGameIndex = touchedCard;
            gameCards[selectedGameIndex].isSelected = true;

            playHapticFeedback(96, 40);
            playSelectionSound();
        }
    }

    // Long press to launch
    if (inputManager->getLastEvent().type == InputManager::INPUT_LONG_PRESS) {
        launchSelectedGame();
    }
}

void GameMenuSystem::handleSettingsInput() {
    // Button navigation
    if (inputManager->wasButtonClicked(InputManager::BUTTON_A)) {
        playHapticFeedback();
        playNavigationSound();
        setMenuState(MENU_MAIN, true);
    }

    if (inputManager->wasButtonClicked(InputManager::BUTTON_B)) {
        settingsOptionIndex = (settingsOptionIndex + 1) % 7;
        playHapticFeedback(64, 30);
        playNavigationSound();
    }

    if (inputManager->wasButtonClicked(InputManager::BUTTON_C)) {
        // Toggle current setting
        switch (settingsOptionIndex) {
            case 0: settings.soundEnabled = !settings.soundEnabled; break;
            case 1: settings.hapticsEnabled = !settings.hapticsEnabled; break;
            case 2: settings.particlesEnabled = !settings.particlesEnabled; break;
            case 3: settings.animationsEnabled = !settings.animationsEnabled; break;
            case 4:
                settings.themeIndex = (settings.themeIndex + 1) % themeManager->getThemeCount();
                if (themeManager) {
                    themeManager->setTheme((ThemeManager::BuiltInTheme)settings.themeIndex, true);
                }
                break;
            case 5:
                settings.brightness = (settings.brightness + 32) % 256;
                M5.Lcd.setBrightness(settings.brightness);
                break;
            default: break;
        }

        playHapticFeedback(128, 50);
        playSelectionSound();
    }
}

void GameMenuSystem::handleTouchNavigation() {
    TouchPoint touch = inputManager->getTouchPoint();

    if (touch.active && !isDragging) {
        touchStartX = touch.x;
        touchStartY = touch.y;
        isDragging = true;
        dragVelocity = 0;
    } else if (!touch.active && isDragging) {
        isDragging = false;
        dragVelocity *= 0.1f; // Apply final damping
    } else if (isDragging) {
        // Calculate drag velocity
        dragVelocity = (touch.y - touchStartY) * 0.5f;
        touchStartY = touch.y;
    }
}

int GameMenuSystem::getCardAtPosition(int x, int y) {
    for (size_t i = 0; i < gameCards.size(); i++) {
        const auto& card = gameCards[i];
        int renderY = card.y - scrollOffset;

        if (x >= card.x && x <= card.x + card.width &&
            y >= renderY && y <= renderY + card.height) {
            return i;
        }
    }
    return -1;
}

void GameMenuSystem::launchSelectedGame() {
    if (selectedGameIndex >= 0 && selectedGameIndex < (int)gameCards.size()) {
        const auto& game = gameCards[selectedGameIndex].entry;

        // Play launch effects
        playHapticFeedback(200, 100);
        playMenuSound(3);

        int centerX = gameCards[selectedGameIndex].x + gameCards[selectedGameIndex].width / 2;
        int centerY = gameCards[selectedGameIndex].y - scrollOffset + gameCards[selectedGameIndex].height / 2;
        spawnMenuParticles(centerX, centerY, 2, 30);

        // Call menu callback with game ID
        if (menuCallback) {
            menuCallback(game.id);
        }

        // Transition to launching state
        setMenuState(MENU_GAME_LAUNCHING, true);
    }
}

void GameMenuSystem::startIntroAnimation() {
    if (animationFramework) {
        menuAlpha = 0.0f;
        animationFramework->animateProperty(
            0.0f, 1.0f, 1.0f,
            animationFramework->quadOut(),
            [this](float value) { menuAlpha = value; }
        );
    }
}

void GameMenuSystem::startOutroAnimation() {
    if (animationFramework) {
        animationFramework->animateProperty(
            1.0f, 0.0f, 0.5f,
            animationFramework->quadIn(),
            [this](float value) { menuAlpha = value; }
        );
    }
}

void GameMenuSystem::resetMenuState() {
    selectedGameIndex = 0;
    settingsOptionIndex = 0;
    scrollOffset = 0;
    isDragging = false;
    dragVelocity = 0;

    // Reset card states
    for (auto& card : gameCards) {
        card.isSelected = false;
        card.isHovered = false;
        card.scale = 1.0f;
        card.rotation = 0.0f;
    }
}