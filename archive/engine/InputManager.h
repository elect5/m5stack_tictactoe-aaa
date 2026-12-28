/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    INPUT MANAGER ENGINE COMPONENT                           ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Touch input processing with debouncing                                 ║
 * ║  • Button input handling with press detection                             ║
 * ║  • Multi-touch support                                                    ║
 * ║  • Input event system with callbacks                                      ║
 * ║  • Gesture recognition (tap, swipe, long press)                          ║
 * ║  • Configurable input thresholds and timings                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <Arduino.h>
#include <M5Core2.h>
#include <functional>
#include <vector>

/**
 * @brief Input event types
 */
enum InputEventType {
    INPUT_NONE = 0,
    INPUT_TOUCH_DOWN,
    INPUT_TOUCH_UP,
    INPUT_TOUCH_MOVE,
    INPUT_TAP,
    INPUT_DOUBLE_TAP,
    INPUT_LONG_PRESS,
    INPUT_SWIPE_LEFT,
    INPUT_SWIPE_RIGHT,
    INPUT_SWIPE_UP,
    INPUT_SWIPE_DOWN,
    INPUT_BUTTON_DOWN,
    INPUT_BUTTON_UP,
    INPUT_BUTTON_CLICKED
};

/**
 * @brief Button identifiers
 */
enum ButtonId {
    BUTTON_A = 0,
    BUTTON_B = 1,
    BUTTON_C = 2,
    BUTTON_COUNT = 3
};

/**
 * @brief Touch point with additional data
 */
struct TouchPoint {
    int x;                    // X coordinate
    int y;                    // Y coordinate
    int id;                   // Touch point ID (for multi-touch)
    unsigned long timestamp;  // When touch was registered
    bool active;              // Is touch point active
};

/**
 * @brief Button state information
 */
struct ButtonState {
    bool isPressed;           // Current press state
    bool wasPressed;          // Previous frame press state
    bool wasClicked;          // Was clicked this frame
    bool wasReleased;         // Was released this frame
    unsigned long pressTime;  // When button was pressed
    unsigned long releaseTime; // When button was released
    int holdDuration;         // Current hold duration in ms
};

/**
 * @brief Input event data
 */
struct InputEvent {
    InputEventType type;      // Event type
    int x, y;                 // Position (for touch events)
    ButtonId buttonId;        // Button ID (for button events)
    unsigned long timestamp;  // Event timestamp
    int duration;             // Event duration in ms (for long press)
    float velocity;           // Swipe velocity (for swipe events)
    void* userData;           // Optional user data
};

/**
 * @brief Input configuration settings
 */
struct InputConfig {
    int tapThreshold;         // Maximum movement for tap recognition (pixels)
    int doubleTapTime;        // Maximum time between taps for double tap (ms)
    int longPressTime;        // Minimum time for long press (ms)
    int swipeThreshold;       // Minimum movement for swipe (pixels)
    int swipeVelocity;        // Minimum velocity for swipe (pixels/second)
    int touchDebounceMs;      // Touch debounce time (ms)
    int buttonDebounceMs;     // Button debounce time (ms)
    bool enableMultiTouch;    // Enable multi-touch support
    bool enableGestures;      // Enable gesture recognition
};

/**
 * @brief Input event callback function type
 */
typedef std::function<void(const InputEvent&)> InputCallback;

/**
 * @brief Comprehensive input management system
 */
class InputManager {
public:
    /**
     * @brief Construct input manager
     */
    InputManager();

    /**
     * @brief Initialize input manager
     * @param config Input configuration settings (optional)
     */
    void begin(const InputConfig& config = InputConfig());

    /**
     * @brief Update input processing
     * @param currentTime Current time in milliseconds
     */
    void update(unsigned long currentTime);

    /**
     * @brief Check if position is being touched
     * @param x X coordinate to check
     * @param y Y coordinate to check
     * @param width Touch area width (optional)
     * @param height Touch area height (optional)
     * @return True if position is being touched
     */
    bool isTouched(int x, int y, int width = 1, int height = 1);

    /**
     * @brief Get current touch point
     * @return Touch point (x=-1 if no touch)
     */
    TouchPoint getTouchPoint();

    /**
     * @brief Get all active touch points
     * @return Vector of active touch points
     */
    std::vector<TouchPoint> getAllTouchPoints();

    /**
     * @brief Check if button is pressed
     * @param buttonId Button ID
     * @return True if button is currently pressed
     */
    bool isButtonPressed(ButtonId buttonId);

    /**
     * @brief Check if button was clicked this frame
     * @param buttonId Button ID
     * @return True if button was clicked
     */
    bool wasButtonClicked(ButtonId buttonId);

    /**
     * @brief Check if button was released this frame
     * @param buttonId Button ID
     * @return True if button was released
     */
    bool wasButtonReleased(ButtonId buttonId);

    /**
     * @brief Get button state
     * @param buttonId Button ID
     * @return Button state structure
     */
    const ButtonState& getButtonState(ButtonId buttonId);

    /**
     * @brief Register input event callback
     * @param eventType Event type to listen for
     * @param callback Callback function
     * @param userData Optional user data pointer
     */
    void registerCallback(InputEventType eventType, InputCallback callback, void* userData = nullptr);

    /**
     * @brief Unregister input event callback
     * @param eventType Event type
     * @param callback Callback function to remove
     */
    void unregisterCallback(InputEventType eventType, InputCallback callback);

    /**
     * @brief Process touch input manually
     * @param x X coordinate
     * @param y Y coordinate
     * @param pressed Touch state
     * @param currentTime Current time
     */
    void processTouch(int x, int y, bool pressed, unsigned long currentTime);

    /**
     * @brief Process button input manually
     * @param buttonId Button ID
     * @param pressed Button state
     * @param currentTime Current time
     */
    void processButton(ButtonId buttonId, bool pressed, unsigned long currentTime);

    /**
     * @brief Set input configuration
     * @param config New configuration settings
     */
    void setConfig(const InputConfig& config);

    /**
     * @brief Get input configuration
     * @return Current configuration
     */
    const InputConfig& getConfig() const;

    /**
     * @brief Clear all input events
     */
    void clearEvents();

    /**
     * @brief Get last input event
     * @param eventType Filter by event type (optional)
     * @return Last matching event or empty event
     */
    InputEvent getLastEvent(InputEventType eventType = INPUT_NONE);

    /**
     * @brief Check if any input was received this frame
     * @return True if any input detected
     */
    bool hasInputThisFrame();

    /**
     * @brief Enable/disable input processing
     * @param enabled Enable state
     */
    void setEnabled(bool enabled);

    /**
     * @brief Check if input processing is enabled
     * @return True if enabled
     */
    bool isEnabled();

    /**
     * @brief Create default input configuration
     * @return Default config with reasonable defaults
     */
    static InputConfig getDefaultConfig();

private:
    InputConfig config;                        // Input configuration
    TouchPoint touchPoints[5];                 // Touch point storage (max 5)
    ButtonState buttons[BUTTON_COUNT];         // Button states
    std::vector<std::pair<InputEventType, InputCallback>> callbacks;
    InputEvent lastEvent;                      // Last input event
    bool inputThisFrame;                       // Any input this frame
    bool enabled;                              // Input processing enabled
    unsigned long lastUpdateTime;             // Last update time

    // Gesture tracking
    TouchPoint gestureStart;                   // Start position for gesture
    unsigned long gestureStartTime;            // Start time for gesture
    int tapCount;                              // Number of consecutive taps
    unsigned long lastTapTime;                 // Time of last tap

    /**
     * @brief Update touch processing
     * @param currentTime Current time
     */
    void updateTouch(unsigned long currentTime);

    /**
     * @brief Update button processing
     * @param currentTime Current time
     */
    void updateButtons(unsigned long currentTime);

    /**
     * @brief Process gestures
     * @param currentTime Current time
     */
    void processGestures(unsigned long currentTime);

    /**
     * @brief Trigger input event
     * @param event Input event to trigger
     */
    void triggerEvent(const InputEvent& event);

    /**
     * @brief Check if point is within rectangle
     * @param px Point X
     * @param py Point Y
     * @param rectX Rectangle X
     * @param rectY Rectangle Y
     * @param rectWidth Rectangle width
     * @param rectHeight Rectangle height
     * @return True if point is inside rectangle
     */
    bool isPointInRect(int px, int py, int rectX, int rectY, int rectWidth, int rectHeight);

    /**
     * @brief Calculate distance between two points
     * @param x1 First point X
     * @param y1 First point Y
     * @param x2 Second point X
     * @param y2 Second point Y
     * @return Distance in pixels
     */
    float getDistance(int x1, int y1, int x2, int y2);

    /**
     * @brief Calculate swipe velocity
     * @param startX Start X position
     * @param startY Start Y position
     * @param endX End X position
     * @param endY End Y position
     * @param duration Time duration in ms
     * @return Velocity in pixels/second
     */
    float calculateSwipeVelocity(int startX, int startY, int endX, int endY, int duration);
};

#endif // INPUT_MANAGER_H