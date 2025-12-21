/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    INPUT MANAGER ENGINE COMPONENT                           ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation:                                                            ║
 * ║  • Debounced input processing for reliable detection                       ║
 * ║  • Efficient gesture recognition algorithms                                 ║
 * ║  • Low-latency button handling with proper state management               ║
 * ║  • Flexible callback system for game integration                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "InputManager.h"
#include <algorithm>
#include <cmath>

InputManager::InputManager()
    : inputThisFrame(false), enabled(true), lastUpdateTime(0),
      gestureStartTime(0), tapCount(0), lastTapTime(0) {

    // Initialize touch points
    for (int i = 0; i < 5; i++) {
        touchPoints[i].active = false;
        touchPoints[i].id = i;
        touchPoints[i].timestamp = 0;
    }

    // Initialize button states
    for (int i = 0; i < BUTTON_COUNT; i++) {
        buttons[i].isPressed = false;
        buttons[i].wasPressed = false;
        buttons[i].wasClicked = false;
        buttons[i].wasReleased = false;
        buttons[i].pressTime = 0;
        buttons[i].releaseTime = 0;
        buttons[i].holdDuration = 0;
    }

    // Initialize last event
    lastEvent.type = INPUT_NONE;
    lastEvent.timestamp = 0;
}

void InputManager::begin(const InputConfig& config) {
    this->config = config;
    lastUpdateTime = millis();
    clearEvents();
}

void InputManager::update(unsigned long currentTime) {
    if (!enabled) return;

    // Reset frame-specific states
    inputThisFrame = false;

    for (int i = 0; i < BUTTON_COUNT; i++) {
        buttons[i].wasClicked = false;
        buttons[i].wasReleased = false;
    }

    // Update input subsystems
    updateTouch(currentTime);
    updateButtons(currentTime);

    if (config.enableGestures) {
        processGestures(currentTime);
    }

    lastUpdateTime = currentTime;
}

void InputManager::updateTouch(unsigned long currentTime) {
    // Get current touch state from M5Stack
    bool isPressed = M5.Touch.ispressed();
    TouchPoint_t rawTouch = M5.Touch.getPressPoint();

    // Apply debouncing
    static bool lastPressed = false;
    static unsigned long lastPressTime = 0;

    if (isPressed != lastPressed) {
        if (currentTime - lastPressTime < config.touchDebounceMs) {
            // Debounce - ignore this change
            return;
        }
        lastPressTime = currentTime;
        lastPressed = isPressed;
    }

    if (isPressed) {
        inputThisFrame = true;

        // Update primary touch point
        if (!touchPoints[0].active) {
            // Touch just started
            touchPoints[0].active = true;
            touchPoints[0].x = rawTouch.x;
            touchPoints[0].y = rawTouch.y;
            touchPoints[0].timestamp = currentTime;

            // Trigger touch down event
            InputEvent event;
            event.type = INPUT_TOUCH_DOWN;
            event.x = rawTouch.x;
            event.y = rawTouch.y;
            event.timestamp = currentTime;
            triggerEvent(event);

            // Start gesture tracking
            gestureStart = touchPoints[0];
            gestureStartTime = currentTime;
        } else {
            // Touch moved
            if (touchPoints[0].x != rawTouch.x || touchPoints[0].y != rawTouch.y) {
                touchPoints[0].x = rawTouch.x;
                touchPoints[0].y = rawTouch.y;

                // Trigger touch move event
                InputEvent event;
                event.type = INPUT_TOUCH_MOVE;
                event.x = rawTouch.x;
                event.y = rawTouch.y;
                event.timestamp = currentTime;
                triggerEvent(event);
            }
        }
    } else {
        if (touchPoints[0].active) {
            // Touch just ended
            InputEvent event;
            event.type = INPUT_TOUCH_UP;
            event.x = touchPoints[0].x;
            event.y = touchPoints[0].y;
            event.timestamp = currentTime;
            triggerEvent(event);

            touchPoints[0].active = false;
        }
    }
}

void InputManager::updateButtons(unsigned long currentTime) {
    // Update each button
    buttons[0].wasPressed = buttons[0].isPressed;
    buttons[0].isPressed = M5.BtnA.isPressed();

    buttons[1].wasPressed = buttons[1].isPressed;
    buttons[1].isPressed = M5.BtnB.isPressed();

    buttons[2].wasPressed = buttons[2].isPressed;
    buttons[2].isPressed = M5.BtnC.isPressed();

    // Process button events with debouncing
    for (int i = 0; i < BUTTON_COUNT; i++) {
        ButtonState& btn = buttons[i];
        ButtonId id = (ButtonId)i;

        if (btn.isPressed && !btn.wasPressed) {
            // Button just pressed
            if (currentTime - btn.releaseTime >= config.buttonDebounceMs) {
                btn.pressTime = currentTime;
                inputThisFrame = true;

                InputEvent event;
                event.type = INPUT_BUTTON_DOWN;
                event.buttonId = id;
                event.timestamp = currentTime;
                triggerEvent(event);
            }
        } else if (!btn.isPressed && btn.wasPressed) {
            // Button just released
            if (currentTime - btn.pressTime >= config.buttonDebounceMs) {
                btn.releaseTime = currentTime;
                btn.wasReleased = true;
                inputThisFrame = true;

                InputEvent event;
                event.type = INPUT_BUTTON_UP;
                event.buttonId = id;
                event.timestamp = currentTime;
                event.duration = currentTime - btn.pressTime;
                triggerEvent(event);

                // Check if this was a click (short press)
                if (event.duration < config.longPressTime) {
                    btn.wasClicked = true;

                    InputEvent clickEvent;
                    clickEvent.type = INPUT_BUTTON_CLICKED;
                    clickEvent.buttonId = id;
                    clickEvent.timestamp = currentTime;
                    clickEvent.duration = event.duration;
                    triggerEvent(clickEvent);
                }
            }
        }

        // Update hold duration
        if (btn.isPressed) {
            btn.holdDuration = currentTime - btn.pressTime;
        } else {
            btn.holdDuration = 0;
        }
    }
}

void InputManager::processGestures(unsigned long currentTime) {
    if (!touchPoints[0].active) return;

    // Check for long press
    if (currentTime - gestureStartTime >= config.longPressTime) {
        // Check if we haven't already triggered long press
        static bool longPressTriggered = false;
        if (!longPressTriggered) {
            InputEvent event;
            event.type = INPUT_LONG_PRESS;
            event.x = touchPoints[0].x;
            event.y = touchPoints[0].y;
            event.timestamp = currentTime;
            event.duration = currentTime - gestureStartTime;
            triggerEvent(event);
            longPressTriggered = true;
        }
    }

    // Check for swipe (only when touch ends)
    // This is handled in touch processing when touch ends
}

bool InputManager::isTouched(int x, int y, int width, int height) {
    if (!touchPoints[0].active) return false;

    return isPointInRect(touchPoints[0].x, touchPoints[0].y, x, y, width, height);
}

TouchPoint InputManager::getTouchPoint() {
    if (touchPoints[0].active) {
        return touchPoints[0];
    } else {
        TouchPoint none = {-1, -1, -1, 0, false};
        return none;
    }
}

std::vector<TouchPoint> InputManager::getAllTouchPoints() {
    std::vector<TouchPoint> activePoints;

    for (int i = 0; i < 5; i++) {
        if (touchPoints[i].active) {
            activePoints.push_back(touchPoints[i]);
        }
    }

    return activePoints;
}

bool InputManager::isButtonPressed(ButtonId buttonId) {
    if (buttonId >= 0 && buttonId < BUTTON_COUNT) {
        return buttons[buttonId].isPressed;
    }
    return false;
}

bool InputManager::wasButtonClicked(ButtonId buttonId) {
    if (buttonId >= 0 && buttonId < BUTTON_COUNT) {
        return buttons[buttonId].wasClicked;
    }
    return false;
}

bool InputManager::wasButtonReleased(ButtonId buttonId) {
    if (buttonId >= 0 && buttonId < BUTTON_COUNT) {
        return buttons[buttonId].wasReleased;
    }
    return false;
}

const ButtonState& InputManager::getButtonState(ButtonId buttonId) {
    if (buttonId >= 0 && buttonId < BUTTON_COUNT) {
        return buttons[buttonId];
    }
    static ButtonState emptyState = {};
    return emptyState;
}

void InputManager::registerCallback(InputEventType eventType, InputCallback callback, void* userData) {
    // Store callback with event type
    callbacks.push_back({eventType, callback});
}

void InputManager::unregisterCallback(InputEventType eventType, InputCallback callback) {
    // Remove matching callback
    callbacks.erase(
        std::remove_if(callbacks.begin(), callbacks.end(),
            [&](const std::pair<InputEventType, InputCallback>& pair) {
                return pair.first == eventType;
            }),
        callbacks.end()
    );
}

void InputManager::processTouch(int x, int y, bool pressed, unsigned long currentTime) {
    // This allows manual touch processing for testing or custom input sources

    if (pressed) {
        if (!touchPoints[0].active) {
            touchPoints[0].active = true;
            touchPoints[0].x = x;
            touchPoints[0].y = y;
            touchPoints[0].timestamp = currentTime;

            // Start gesture tracking
            gestureStart = touchPoints[0];
            gestureStartTime = currentTime;
        } else {
            touchPoints[0].x = x;
            touchPoints[0].y = y;
        }
        inputThisFrame = true;
    } else {
        if (touchPoints[0].active) {
            // Check for swipe before deactivating
            float distance = getDistance(gestureStart.x, gestureStart.y, x, y);
            int duration = currentTime - gestureStartTime;

            if (distance >= config.swipeThreshold && duration > 0) {
                float velocity = calculateSwipeVelocity(gestureStart.x, gestureStart.y, x, y, duration);

                if (velocity >= config.swipeVelocity) {
                    // Determine swipe direction
                    int dx = x - gestureStart.x;
                    int dy = y - gestureStart.y;

                    InputEvent swipeEvent;
                    swipeEvent.timestamp = currentTime;
                    swipeEvent.velocity = velocity;

                    if (abs(dx) > abs(dy)) {
                        // Horizontal swipe
                        if (dx > 0) {
                            swipeEvent.type = INPUT_SWIPE_RIGHT;
                        } else {
                            swipeEvent.type = INPUT_SWIPE_LEFT;
                        }
                    } else {
                        // Vertical swipe
                        if (dy > 0) {
                            swipeEvent.type = INPUT_SWIPE_DOWN;
                        } else {
                            swipeEvent.type = INPUT_SWIPE_UP;
                        }
                    }

                    triggerEvent(swipeEvent);
                }
            } else if (distance < config.tapThreshold) {
                // Check for tap
                InputEvent tapEvent;
                tapEvent.type = INPUT_TAP;
                tapEvent.x = x;
                tapEvent.y = y;
                tapEvent.timestamp = currentTime;
                triggerEvent(tapEvent);

                // Check for double tap
                if (currentTime - lastTapTime < config.doubleTapTime) {
                    tapCount++;
                    if (tapCount == 2) {
                        InputEvent doubleTapEvent;
                        doubleTapEvent.type = INPUT_DOUBLE_TAP;
                        doubleTapEvent.x = x;
                        doubleTapEvent.y = y;
                        doubleTapEvent.timestamp = currentTime;
                        triggerEvent(doubleTapEvent);
                        tapCount = 0;
                    }
                } else {
                    tapCount = 1;
                }
                lastTapTime = currentTime;
            }

            touchPoints[0].active = false;
        }
    }
}

void InputManager::processButton(ButtonId buttonId, bool pressed, unsigned long currentTime) {
    if (buttonId >= 0 && buttonId < BUTTON_COUNT) {
        ButtonState& btn = buttons[buttonId];

        if (pressed && !btn.isPressed) {
            btn.isPressed = true;
            btn.pressTime = currentTime;
            inputThisFrame = true;

            InputEvent event;
            event.type = INPUT_BUTTON_DOWN;
            event.buttonId = buttonId;
            event.timestamp = currentTime;
            triggerEvent(event);
        } else if (!pressed && btn.isPressed) {
            btn.isPressed = false;
            btn.releaseTime = currentTime;
            btn.wasReleased = true;
            inputThisFrame = true;

            InputEvent event;
            event.type = INPUT_BUTTON_UP;
            event.buttonId = buttonId;
            event.timestamp = currentTime;
            event.duration = currentTime - btn.pressTime;
            triggerEvent(event);

            if (event.duration < config.longPressTime) {
                btn.wasClicked = true;

                InputEvent clickEvent;
                clickEvent.type = INPUT_BUTTON_CLICKED;
                clickEvent.buttonId = buttonId;
                clickEvent.timestamp = currentTime;
                clickEvent.duration = event.duration;
                triggerEvent(clickEvent);
            }
        }
    }
}

void InputManager::setConfig(const InputConfig& config) {
    this->config = config;
}

const InputConfig& InputManager::getConfig() const {
    return config;
}

void InputManager::clearEvents() {
    lastEvent.type = INPUT_NONE;
    inputThisFrame = false;
    tapCount = 0;
    lastTapTime = 0;
}

InputEvent InputManager::getLastEvent(InputEventType eventType) {
    if (eventType == INPUT_NONE || lastEvent.type == eventType) {
        return lastEvent;
    }

    // Return empty event if type doesn't match
    InputEvent empty = {};
    return empty;
}

bool InputManager::hasInputThisFrame() {
    return inputThisFrame;
}

void InputManager::setEnabled(bool enabled) {
    this->enabled = enabled;
    if (!enabled) {
        clearEvents();
    }
}

bool InputManager::isEnabled() {
    return enabled;
}

void InputManager::triggerEvent(const InputEvent& event) {
    // Store as last event
    lastEvent = event;

    // Call matching callbacks
    for (auto& callbackPair : callbacks) {
        if (callbackPair.first == INPUT_NONE || callbackPair.first == event.type) {
            if (callbackPair.second) {
                callbackPair.second(event);
            }
        }
    }
}

bool InputManager::isPointInRect(int px, int py, int rectX, int rectY, int rectWidth, int rectHeight) {
    return px >= rectX && px < rectX + rectWidth && py >= rectY && py < rectY + rectHeight;
}

float InputManager::getDistance(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

float InputManager::calculateSwipeVelocity(int startX, int startY, int endX, int endY, int duration) {
    if (duration <= 0) return 0.0f;

    float distance = getDistance(startX, startY, endX, endY);
    return (distance / duration) * 1000.0f; // Convert to pixels/second
}

InputConfig InputManager::getDefaultConfig() {
    InputConfig config;
    config.tapThreshold = 15;           // 15 pixels max movement for tap
    config.doubleTapTime = 300;         // 300ms between taps
    config.longPressTime = 1000;        // 1 second for long press
    config.swipeThreshold = 50;         // 50 pixels minimum for swipe
    config.swipeVelocity = 300;         // 300 pixels/second minimum velocity
    config.touchDebounceMs = 20;        // 20ms touch debounce
    config.buttonDebounceMs = 50;       // 50ms button debounce
    config.enableMultiTouch = false;    // Disable multi-touch for simplicity
    config.enableGestures = true;       // Enable gesture recognition

    return config;
}