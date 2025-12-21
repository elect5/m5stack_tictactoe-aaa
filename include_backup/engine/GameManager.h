#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <vector>
#include <string>
#include <memory>
#include <functional>
#include <unordered_map>
#include <stack>
#include <chrono>
#include "Arduino.h"
#include "M5Stack.h"

namespace HiveEngine {

// Forward declarations
class Screen;
class IGame;
class TransitionEffect;

// Game state enumeration
enum class GameState {
    MENU,
    PLAYING,
    PAUSED,
    TRANSITIONING,
    SHUTDOWN
};

// Menu state enumeration
enum class MenuState {
    MAIN_MENU,
    GAME_SELECT,
    SETTINGS,
    ABOUT,
    LOADING
};

// Transition types
enum class TransitionType {
    NONE,
    FADE,
    SLIDE_LEFT,
    SLIDE_RIGHT,
    SLIDE_UP,
    SLIDE_DOWN,
    ZOOM,
    PIXELATE
};

// Game metadata structure
struct GameMetadata {
    std::string id;
    std::string name;
    std::string description;
    std::string version;
    std::string author;
    uint32_t memoryRequirement;
    bool requiresNetwork;
    std::vector<std::string> dependencies;

    GameMetadata() : memoryRequirement(0), requiresNetwork(false) {}
};

// Game registry entry
struct GameEntry {
    GameMetadata metadata;
    std::function<std::unique_ptr<IGame>()> factory;
    bool isLoaded;

    GameEntry() : isLoaded(false) {}
    GameEntry(const GameMetadata& meta, std::function<std::unique_ptr<IGame>()> fact)
        : metadata(meta), factory(fact), isLoaded(false) {}
};

// Configuration structure
struct GameConfig {
    std::string gameId;
    std::unordered_map<std::string, std::string> settings;
    std::unordered_map<std::string, int> intSettings;
    std::unordered_map<std::string, float> floatSettings;
    std::unordered_map<std::string, bool> boolSettings;

    // Default values
    bool soundEnabled = true;
    int brightness = 128;
    bool autoSave = true;
    int transitionSpeed = 500; // milliseconds
    TransitionType defaultTransition = TransitionType::FADE;

    GameConfig() = default;
};

// Memory coordinate structure for inter-game communication
struct MemoryCoordinate {
    std::string key;
    std::string value;
    std::string sourceGame;
    std::chrono::system_clock::time_point timestamp;

    MemoryCoordinate(const std::string& k, const std::string& v, const std::string& source)
        : key(k), value(v), sourceGame(source), timestamp(std::chrono::system_clock::now()) {}
};

// Screen position and dimensions
struct ScreenRect {
    int x, y, width, height;

    ScreenRect() : x(0), y(0), width(320), height(240) {} // M5Stack default
    ScreenRect(int x_, int y_, int w_, int h_) : x(x_), y(y_), width(w_), height(h_) {}
};

// Abstract game interface
class IGame {
public:
    virtual ~IGame() = default;

    // Lifecycle methods
    virtual bool initialize() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void handleInput() = 0;
    virtual void pause() = 0;
    virtual void resume() = 0;
    virtual void cleanup() = 0;

    // Game information
    virtual GameMetadata getMetadata() const = 0;
    virtual uint32_t getMemoryUsage() const = 0;

    // Configuration
    virtual void applyConfig(const GameConfig& config) = 0;
    virtual GameConfig getConfig() const = 0;
};

// Abstract screen interface
class Screen {
public:
    virtual ~Screen() = default;
    virtual void show() = 0;
    virtual void hide() = 0;
    virtual void update() = 0;
    virtual void render() = 0;
    virtual void handleInput() = 0;
};

// Transition effect interface
class TransitionEffect {
public:
    virtual ~TransitionEffect() = default;
    virtual bool isComplete() const = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void reset() = 0;
};

// Main Game Manager class
class GameManager {
private:
    // Singleton instance
    static GameManager* instance;

    // Core components
    std::vector<GameEntry> gameRegistry;
    std::unique_ptr<IGame> currentGame;
    std::unique_ptr<Screen> currentScreen;
    std::unique_ptr<TransitionEffect> currentTransition;

    // State management
    GameState gameState;
    MenuState menuState;
    std::stack<MenuState> menuStack;

    // Memory management
    std::unordered_map<std::string, MemoryCoordinate> sharedMemory;
    std::unordered_map<std::string, GameConfig> configurations;

    // Screen management
    ScreenRect displayBounds;
    std::unique_ptr<TFT_eSprite> screenBuffer;

    // Configuration
    std::string configFilePath;
    bool initialized;

    // Performance tracking
    std::chrono::system_clock::time_point lastFrameTime;
    float deltaTime;
    uint32_t frameCount;

    // Private methods
    GameManager();
    bool loadConfigurations();
    bool saveConfigurations();
    void updateDeltaTime();
    void cleanupCurrentGame();
    void cleanupCurrentTransition();
    std::unique_ptr<TransitionEffect> createTransitionEffect(TransitionType type);

public:
    // Singleton access
    static GameManager& getInstance();
    static void destroyInstance();

    // Lifecycle management
    bool initialize(const std::string& configPath = "/game_config.json");
    void update();
    void render();
    void shutdown();

    // Game registry management
    bool registerGame(const GameMetadata& metadata, std::function<std::unique_ptr<IGame>()> factory);
    bool unregisterGame(const std::string& gameId);
    std::vector<GameMetadata> getAvailableGames() const;
    GameMetadata getGameMetadata(const std::string& gameId) const;
    bool isGameRegistered(const std::string& gameId) const;

    // Game lifecycle control
    bool launchGame(const std::string& gameId);
    bool returnToMenu();
    bool pauseGame();
    bool resumeGame();
    bool quitCurrentGame();

    // Menu state management
    void setMenuState(MenuState state);
    MenuState getMenuState() const;
    void pushMenuState(MenuState state);
    void popMenuState();
    void clearMenuStack();

    // Screen and display management
    void setDisplayBounds(const ScreenRect& bounds);
    ScreenRect getDisplayBounds() const;
    void clearScreen(uint16_t color = TFT_BLACK);
    void drawPixel(int x, int y, uint16_t color);
    void drawLine(int x1, int y1, int x2, int y2, uint16_t color);
    void drawRect(int x, int y, int width, int height, uint16_t color);
    void fillRect(int x, int y, int width, int height, uint16_t color);
    void drawText(int x, int y, const std::string& text, uint16_t color, uint8_t size = 1);

    // Transition management
    void startTransition(TransitionType type, std::function<void()> onComplete = nullptr);
    bool isTransitioning() const;
    void setTransitionSpeed(int milliseconds);

    // Configuration management
    bool saveGameConfig(const std::string& gameId, const GameConfig& config);
    GameConfig loadGameConfig(const std::string& gameId);
    bool hasGameConfig(const std::string& gameId) const;
    void applyGlobalConfig(const GameConfig& config);
    GameConfig getGlobalConfig() const;

    // Memory coordination
    void setSharedMemory(const std::string& key, const std::string& value, const std::string& sourceGame = "");
    std::string getSharedMemory(const std::string& key) const;
    bool hasSharedMemory(const std::string& key) const;
    void clearSharedMemory();
    void clearSharedMemoryForGame(const std::string& gameId);
    std::vector<MemoryCoordinate> getSharedMemoryByGame(const std::string& gameId) const;

    // State getters
    GameState getGameState() const { return gameState; }
    bool isInitialized() const { return initialized; }
    IGame* getCurrentGame() const { return currentGame.get(); }
    uint32_t getFrameCount() const { return frameCount; }
    float getDeltaTime() const { return deltaTime; }

    // Performance monitoring
    uint32_t getCurrentFPS() const;
    uint32_t getMemoryUsage() const;
    std::string getPerformanceInfo() const;

    // Error handling
    std::string getLastError() const;
    bool hasError() const;
    void clearError();

    // Utility methods
    void reset();
    bool validateGameDependencies(const std::string& gameId) const;
    std::vector<std::string> getMissingDependencies(const std::string& gameId) const;
};

} // namespace HiveEngine

#endif // GAME_MANAGER_H