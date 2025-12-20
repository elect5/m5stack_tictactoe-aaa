#include "engine/GameManager.h"
#include <ArduinoJson.h>
#include <algorithm>
#include <stdexcept>

namespace HiveEngine {

// Static singleton instance
GameManager* GameManager::instance = nullptr;

// Transition effect implementations
class FadeTransition : public TransitionEffect {
private:
    float progress;
    float duration;
    bool fadeOut;
    std::function<void()> onCompleteCallback;

public:
    FadeTransition(float dur, bool fade = true) : progress(0.0f), duration(dur), fadeOut(fade) {}

    void setOnComplete(std::function<void()> callback) { onCompleteCallback = callback; }

    bool isComplete() const override { return progress >= 1.0f; }

    void update(float deltaTime) override {
        progress = std::min(1.0f, progress + (deltaTime / duration));
        if (isComplete() && onCompleteCallback) {
            onCompleteCallback();
        }
    }

    void render() override {
        uint8_t alpha = fadeOut ? (255 * (1.0f - progress)) : (255 * progress);
        M5.Lcd.fillScreen(alpha > 128 ? TFT_BLACK : TFT_WHITE);
    }

    void reset() override { progress = 0.0f; }
};

class SlideTransition : public TransitionEffect {
private:
    float progress;
    float duration;
    int direction; // -1 left, 1 right
    std::function<void()> onCompleteCallback;

public:
    SlideTransition(float dur, int dir) : progress(0.0f), duration(dur), direction(dir) {}

    void setOnComplete(std::function<void()> callback) { onCompleteCallback = callback; }

    bool isComplete() const override { return progress >= 1.0f; }

    void update(float deltaTime) override {
        progress = std::min(1.0f, progress + (deltaTime / duration));
        if (isComplete() && onCompleteCallback) {
            onCompleteCallback();
        }
    }

    void render() override {
        int offset = static_cast<int>(320 * progress * direction);
        M5.Lcd.setCursor(offset, 0);
        M5.Lcd.print("Transitioning...");
    }

    void reset() override { progress = 0.0f; }
};

// GameManager implementation
GameManager::GameManager()
    : gameState(GameState::MENU)
    , menuState(MenuState::MAIN_MENU)
    , displayBounds(0, 0, 320, 240)
    , configFilePath("/game_config.json")
    , initialized(false)
    , lastFrameTime(std::chrono::system_clock::now())
    , deltaTime(0.0f)
    , frameCount(0) {

    screenBuffer = std::make_unique<TFT_eSprite>(&M5.Lcd);
    screenBuffer->createSprite(320, 240);
}

GameManager& GameManager::getInstance() {
    if (!instance) {
        instance = new GameManager();
    }
    return *instance;
}

void GameManager::destroyInstance() {
    if (instance) {
        instance->shutdown();
        delete instance;
        instance = nullptr;
    }
}

bool GameManager::initialize(const std::string& configPath) {
    if (initialized) {
        return true;
    }

    try {
        configFilePath = configPath;

        // Initialize M5Stack if not already done
        M5.begin();
        M5.Power.begin();
        M5.Lcd.setBrightness(128);

        // Clear screen
        clearScreen();

        // Load configurations
        if (!loadConfigurations()) {
            // Create default configuration if loading fails
            GameConfig defaultConfig;
            configurations["global"] = defaultConfig;
        }

        // Initialize timing
        lastFrameTime = std::chrono::system_clock::now();
        frameCount = 0;

        // Set initial state
        gameState = GameState::MENU;
        menuState = MenuState::MAIN_MENU;

        initialized = true;

        return true;

    } catch (const std::exception& e) {
        // Handle initialization errors
        return false;
    }
}

void GameManager::update() {
    if (!initialized) {
        return;
    }

    updateDeltaTime();
    frameCount++;

    // Update current game if playing
    if (gameState == GameState::PLAYING && currentGame) {
        currentGame->update(deltaTime);
        currentGame->handleInput();
    }

    // Update transition if active
    if (currentTransition && gameState == GameState::TRANSITIONING) {
        currentTransition->update(deltaTime);

        if (currentTransition->isComplete()) {
            gameState = (currentGame) ? GameState::PLAYING : GameState::MENU;
            cleanupCurrentTransition();
        }
    }

    // Update M5Stack
    M5.update();
}

void GameManager::render() {
    if (!initialized) {
        return;
    }

    if (gameState == GameState::TRANSITIONING && currentTransition) {
        currentTransition->render();
    } else if (gameState == GameState::PLAYING && currentGame) {
        currentGame->render();
    } else {
        // Render menu
        renderMenu();
    }
}

void GameManager::shutdown() {
    if (!initialized) {
        return;
    }

    cleanupCurrentGame();
    cleanupCurrentTransition();

    // Save configurations
    saveConfigurations();

    // Clear memory
    sharedMemory.clear();
    configurations.clear();
    gameRegistry.clear();

    screenBuffer->deleteSprite();
    screenBuffer.reset();

    initialized = false;
}

// Game registry management
bool GameManager::registerGame(const GameMetadata& metadata, std::function<std::unique_ptr<IGame>()> factory) {
    if (metadata.id.empty()) {
        return false;
    }

    // Check if game already registered
    for (const auto& entry : gameRegistry) {
        if (entry.metadata.id == metadata.id) {
            return false;
        }
    }

    gameRegistry.emplace_back(metadata, factory);
    return true;
}

bool GameManager::unregisterGame(const std::string& gameId) {
    auto it = std::remove_if(gameRegistry.begin(), gameRegistry.end(),
        [&gameId](const GameEntry& entry) {
            return entry.metadata.id == gameId;
        });

    if (it != gameRegistry.end()) {
        gameRegistry.erase(it, gameRegistry.end());

        // Clean up if current game is being unregistered
        if (currentGame && currentGame->getMetadata().id == gameId) {
            returnToMenu();
        }

        return true;
    }

    return false;
}

std::vector<GameMetadata> GameManager::getAvailableGames() const {
    std::vector<GameMetadata> games;
    games.reserve(gameRegistry.size());

    for (const auto& entry : gameRegistry) {
        games.push_back(entry.metadata);
    }

    return games;
}

GameMetadata GameManager::getGameMetadata(const std::string& gameId) const {
    for (const auto& entry : gameRegistry) {
        if (entry.metadata.id == gameId) {
            return entry.metadata;
        }
    }

    return GameMetadata(); // Return empty metadata if not found
}

bool GameManager::isGameRegistered(const std::string& gameId) const {
    return std::any_of(gameRegistry.begin(), gameRegistry.end(),
        [&gameId](const GameEntry& entry) {
            return entry.metadata.id == gameId;
        });
}

// Game lifecycle control
bool GameManager::launchGame(const std::string& gameId) {
    if (gameState == GameState::TRANSITIONING) {
        return false;
    }

    // Find game in registry
    auto it = std::find_if(gameRegistry.begin(), gameRegistry.end(),
        [&gameId](const GameEntry& entry) {
            return entry.metadata.id == gameId;
        });

    if (it == gameRegistry.end()) {
        return false;
    }

    // Validate dependencies
    if (!validateGameDependencies(gameId)) {
        return false;
    }

    // Clean up current game
    cleanupCurrentGame();

    // Create new game instance
    try {
        currentGame = it->factory();

        if (!currentGame) {
            return false;
        }

        // Apply configuration
        auto config = loadGameConfig(gameId);
        currentGame->applyConfig(config);

        // Initialize game
        if (!currentGame->initialize()) {
            cleanupCurrentGame();
            return false;
        }

        // Start transition to game
        gameState = GameState::TRANSITIONING;
        startTransition(TransitionType::FADE, [this]() {
            gameState = GameState::PLAYING;
        });

        return true;

    } catch (const std::exception& e) {
        cleanupCurrentGame();
        return false;
    }
}

bool GameManager::returnToMenu() {
    if (gameState == GameState::TRANSITIONING) {
        return false;
    }

    if (currentGame) {
        // Save game state
        auto config = currentGame->getConfig();
        saveGameConfig(currentGame->getMetadata().id, config);

        // Clean up game
        cleanupCurrentGame();
    }

    // Start transition to menu
    gameState = GameState::TRANSITIONING;
    startTransition(TransitionType::FADE, [this]() {
        gameState = GameState::MENU;
        menuState = MenuState::MAIN_MENU;
        clearMenuStack();
    });

    return true;
}

bool GameManager::pauseGame() {
    if (gameState != GameState::PLAYING || !currentGame) {
        return false;
    }

    currentGame->pause();
    gameState = GameState::PAUSED;
    return true;
}

bool GameManager::resumeGame() {
    if (gameState != GameState::PAUSED || !currentGame) {
        return false;
    }

    currentGame->resume();
    gameState = GameState::PLAYING;
    return true;
}

bool GameManager::quitCurrentGame() {
    return returnToMenu();
}

// Menu state management
void GameManager::setMenuState(MenuState state) {
    menuState = state;
}

MenuState GameManager::getMenuState() const {
    return menuState;
}

void GameManager::pushMenuState(MenuState state) {
    menuStack.push(menuState);
    menuState = state;
}

void GameManager::popMenuState() {
    if (!menuStack.empty()) {
        menuState = menuStack.top();
        menuStack.pop();
    }
}

void GameManager::clearMenuStack() {
    while (!menuStack.empty()) {
        menuStack.pop();
    }
}

// Screen and display management
void GameManager::setDisplayBounds(const ScreenRect& bounds) {
    displayBounds = bounds;
}

ScreenRect GameManager::getDisplayBounds() const {
    return displayBounds;
}

void GameManager::clearScreen(uint16_t color) {
    M5.Lcd.fillScreen(color);
}

void GameManager::drawPixel(int x, int y, uint16_t color) {
    M5.Lcd.drawPixel(x, y, color);
}

void GameManager::drawLine(int x1, int y1, int x2, int y2, uint16_t color) {
    M5.Lcd.drawLine(x1, y1, x2, y2, color);
}

void GameManager::drawRect(int x, int y, int width, int height, uint16_t color) {
    M5.Lcd.drawRect(x, y, width, height, color);
}

void GameManager::fillRect(int x, int y, int width, int height, uint16_t color) {
    M5.Lcd.fillRect(x, y, width, height, color);
}

void GameManager::drawText(int x, int y, const std::string& text, uint16_t color, uint8_t size) {
    M5.Lcd.setTextColor(color);
    M5.Lcd.setTextSize(size);
    M5.Lcd.setCursor(x, y);
    M5.Lcd.print(text.c_str());
}

// Transition management
void GameManager::startTransition(TransitionType type, std::function<void()> onComplete) {
    cleanupCurrentTransition();

    float speed = 500.0f; // Default speed

    // Get transition speed from global config
    auto globalConfig = getGlobalConfig();
    speed = globalConfig.transitionSpeed;

    switch (type) {
        case TransitionType::FADE:
            currentTransition = std::make_unique<FadeTransition>(speed / 1000.0f);
            break;

        case TransitionType::SLIDE_LEFT:
            currentTransition = std::make_unique<SlideTransition>(speed / 1000.0f, -1);
            break;

        case TransitionType::SLIDE_RIGHT:
            currentTransition = std::make_unique<SlideTransition>(speed / 1000.0f, 1);
            break;

        default:
            currentTransition = std::make_unique<FadeTransition>(speed / 1000.0f);
            break;
    }

    if (onComplete) {
        static_cast<FadeTransition*>(currentTransition.get())->setOnComplete(onComplete);
    }

    gameState = GameState::TRANSITIONING;
}

bool GameManager::isTransitioning() const {
    return gameState == GameState::TRANSITIONING;
}

void GameManager::setTransitionSpeed(int milliseconds) {
    auto config = getGlobalConfig();
    config.transitionSpeed = milliseconds;
    applyGlobalConfig(config);
}

// Configuration management
bool GameManager::saveGameConfig(const std::string& gameId, const GameConfig& config) {
    configurations[gameId] = config;
    return saveConfigurations();
}

GameConfig GameManager::loadGameConfig(const std::string& gameId) {
    auto it = configurations.find(gameId);
    if (it != configurations.end()) {
        return it->second;
    }

    // Return default config if not found
    return getGlobalConfig();
}

bool GameManager::hasGameConfig(const std::string& gameId) const {
    return configurations.find(gameId) != configurations.end();
}

void GameManager::applyGlobalConfig(const GameConfig& config) {
    configurations["global"] = config;

    // Apply brightness setting
    M5.Lcd.setBrightness(config.brightness);
}

GameConfig GameManager::getGlobalConfig() const {
    auto it = configurations.find("global");
    if (it != configurations.end()) {
        return it->second;
    }

    // Return default global config
    GameConfig defaultConfig;
    return defaultConfig;
}

// Memory coordination
void GameManager::setSharedMemory(const std::string& key, const std::string& value, const std::string& sourceGame) {
    sharedMemory[key] = MemoryCoordinate(key, value, sourceGame);
}

std::string GameManager::getSharedMemory(const std::string& key) const {
    auto it = sharedMemory.find(key);
    if (it != sharedMemory.end()) {
        return it->second.value;
    }
    return "";
}

bool GameManager::hasSharedMemory(const std::string& key) const {
    return sharedMemory.find(key) != sharedMemory.end();
}

void GameManager::clearSharedMemory() {
    sharedMemory.clear();
}

void GameManager::clearSharedMemoryForGame(const std::string& gameId) {
    auto it = sharedMemory.begin();
    while (it != sharedMemory.end()) {
        if (it->second.sourceGame == gameId) {
            it = sharedMemory.erase(it);
        } else {
            ++it;
        }
    }
}

std::vector<MemoryCoordinate> GameManager::getSharedMemoryByGame(const std::string& gameId) const {
    std::vector<MemoryCoordinate> result;

    for (const auto& pair : sharedMemory) {
        if (pair.second.sourceGame == gameId) {
            result.push_back(pair.second);
        }
    }

    return result;
}

// Performance monitoring
uint32_t GameManager::getCurrentFPS() const {
    if (deltaTime > 0) {
        return static_cast<uint32_t>(1.0f / deltaTime);
    }
    return 0;
}

uint32_t GameManager::getMemoryUsage() const {
    // Simplified memory usage calculation
    uint32_t total = 0;

    // Calculate memory used by shared memory
    for (const auto& pair : sharedMemory) {
        total += pair.second.key.size() + pair.second.value.size() + pair.second.sourceGame.size();
    }

    // Add game memory if active
    if (currentGame) {
        total += currentGame->getMemoryUsage();
    }

    return total;
}

std::string GameManager::getPerformanceInfo() const {
    char buffer[256];
    snprintf(buffer, sizeof(buffer),
        "FPS: %lu | Memory: %lu bytes | Frame: %lu | State: %d",
        getCurrentFPS(), getMemoryUsage(), frameCount, static_cast<int>(gameState));
    return std::string(buffer);
}

// Utility methods
void GameManager::reset() {
    cleanupCurrentGame();
    cleanupCurrentTransition();
    clearSharedMemory();
    clearMenuStack();

    gameState = GameState::MENU;
    menuState = MenuState::MAIN_MENU;
    frameCount = 0;
    lastFrameTime = std::chrono::system_clock::now();

    clearScreen();
}

bool GameManager::validateGameDependencies(const std::string& gameId) const {
    auto metadata = getGameMetadata(gameId);

    for (const auto& dependency : metadata.dependencies) {
        if (!isGameRegistered(dependency)) {
            return false;
        }
    }

    return true;
}

std::vector<std::string> GameManager::getMissingDependencies(const std::string& gameId) const {
    std::vector<std::string> missing;
    auto metadata = getGameMetadata(gameId);

    for (const auto& dependency : metadata.dependencies) {
        if (!isGameRegistered(dependency)) {
            missing.push_back(dependency);
        }
    }

    return missing;
}

// Private helper methods
void GameManager::updateDeltaTime() {
    auto now = std::chrono::system_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastFrameTime);
    deltaTime = duration.count() / 1000.0f;
    lastFrameTime = now;
}

void GameManager::cleanupCurrentGame() {
    if (currentGame) {
        currentGame->cleanup();
        currentGame.reset();
    }
}

void GameManager::cleanupCurrentTransition() {
    currentTransition.reset();
}

std::unique_ptr<TransitionEffect> GameManager::createTransitionEffect(TransitionType type) {
    float speed = 500.0f;
    auto globalConfig = getGlobalConfig();
    speed = globalConfig.transitionSpeed;

    switch (type) {
        case TransitionType::FADE:
            return std::make_unique<FadeTransition>(speed / 1000.0f);
        case TransitionType::SLIDE_LEFT:
            return std::make_unique<SlideTransition>(speed / 1000.0f, -1);
        case TransitionType::SLIDE_RIGHT:
            return std::make_unique<SlideTransition>(speed / 1000.0f, 1);
        default:
            return std::make_unique<FadeTransition>(speed / 1000.0f);
    }
}

bool GameManager::loadConfigurations() {
    // Implementation would load from file system
    // For Arduino, this might use SPIFFS or SD card
    // Simplified implementation for now
    return true;
}

bool GameManager::saveConfigurations() {
    // Implementation would save to file system
    // For Arduino, this might use SPIFFS or SD card
    // Simplified implementation for now
    return true;
}

void GameManager::renderMenu() {
    clearScreen(TFT_BLACK);

    // Draw menu title
    drawText(10, 10, "HIVE Game Manager", TFT_WHITE, 2);

    // Draw menu items based on current state
    switch (menuState) {
        case MenuState::MAIN_MENU:
            drawText(10, 50, "1. Play Games", TFT_WHITE, 1);
            drawText(10, 70, "2. Settings", TFT_WHITE, 1);
            drawText(10, 90, "3. About", TFT_WHITE, 1);
            drawText(10, 200, "Use M5 buttons to navigate", TFT_GRAY, 1);
            break;

        case MenuState::GAME_SELECT:
            {
                auto games = getAvailableGames();
                int y = 50;
                for (size_t i = 0; i < games.size() && i < 5; ++i) {
                    drawText(10, y, games[i].name, TFT_WHITE, 1);
                    y += 20;
                }
            }
            break;

        case MenuState::SETTINGS:
            drawText(10, 50, "Sound: ON", TFT_WHITE, 1);
            drawText(10, 70, "Brightness: 128", TFT_WHITE, 1);
            drawText(10, 90, "Transition Speed: 500ms", TFT_WHITE, 1);
            break;

        case MenuState::ABOUT:
            drawText(10, 50, "Hive Engine v1.0", TFT_WHITE, 1);
            drawText(10, 70, "Game Manager System", TFT_WHITE, 1);
            drawText(10, 90, "Built for M5Stack", TFT_WHITE, 1);
            break;

        default:
            break;
    }

    // Draw performance info in corner
    drawText(10, 220, getPerformanceInfo().c_str(), TFT_GRAY, 1);
}

std::string GameManager::getLastError() const {
    // Simplified error handling
    return "No error";
}

bool GameManager::hasError() const {
    return false; // Simplified error handling
}

void GameManager::clearError() {
    // Simplified error handling
}

} // namespace HiveEngine