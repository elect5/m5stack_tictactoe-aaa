# Menu System Implementation Guide
# Practical Code Examples for UX/UI Improvements

## Quick Start: Critical Touch Target Improvements

### 1. Enhanced Touch Zone Detection

```cpp
// In GameMenuSystem.h - add new fields
struct EnhancedGameCard : public GameCard {
    int touchExpansionZone = 10;          // Extra touch area around card
    bool isInTouchZone(int x, int y) const;

    // Visual enhancement fields
    float accessibilityScale = 1.0f;
    bool highContrastMode = false;
    uint16_t focusBorderColor = 0xFFFF;
    int focusBorderWidth = 3;
};

// Implementation in GameMenuSystem.cpp
bool EnhancedGameCard::isInTouchZone(int x, int y) const {
    // Expanded touch area for better finger interaction
    int expandedLeft = x - touchExpansionZone;
    int expandedRight = x + width + touchExpansionZone;
    int expandedTop = y - touchExpansionZone;
    int expandedBottom = y + height + touchExpansionZone;

    return (touchX >= expandedLeft && touchX <= expandedRight &&
            touchY >= expandedTop && touchY <= expandedBottom);
}
```

### 2. One-Handed Operation Zones

```cpp
// Add to GameMenuSystem.h
struct OneHandedZones {
    static constexpr int PRIMARY_ZONE_TOP = 80;      // Easy thumb reach
    static constexpr int PRIMARY_ZONE_BOTTOM = 240;
    static constexpr int SECONDARY_ZONE_TOP = 0;
    static constexpr int SECONDARY_ZONE_BOTTOM = 80;

    static bool isPrimaryZone(int y) {
        return (y >= PRIMARY_ZONE_TOP && y <= PRIMARY_ZONE_BOTTOM);
    }

    static bool isSecondaryZone(int y) {
        return (y >= SECONDARY_ZONE_TOP && y <= SECONDARY_ZONE_BOTTOM);
    }
};
```

### 3. Accessibility Mode Implementation

```cpp
// Add to GameMenuSystem.h
struct AccessibilitySettings {
    bool enabled = false;
    bool highContrastMode = false;
    bool largeTextMode = false;
    bool reducedMotion = false;
    bool enhancedTouchTargets = true;
    TextSizeMode textSize = TEXT_MEDIUM;
    float contrastBoost = 1.0f;

    void applyToCard(EnhancedGameCard& card) {
        if (enhancedTouchTargets) {
            card.touchExpansionZone = 15;  // Larger touch areas
        }

        if (largeTextMode) {
            card.accessibilityScale = 1.3f;
        }

        if (highContrastMode) {
            card.highContrastMode = true;
            card.focusBorderColor = 0xFFFF;  // White focus border
            card.focusBorderWidth = 4;
        }
    }
};
```

## Visual Hierarchy Implementation

### 4. Enhanced Card Rendering

```cpp
void GameMenuSystem::renderEnhancedCard(const EnhancedGameCard& card) {
    auto& sprite = renderingUtils->getBackBuffer();
    auto& theme = themeManager->getCurrentTheme();

    int renderY = card.y - scrollOffset;

    // Apply accessibility scaling
    int scaledWidth = card.width * card.accessibilityScale;
    int scaledHeight = card.height * card.accessibilityScale;
    int scaledX = card.x - (scaledWidth - card.width) / 2;
    int scaledY = renderY - (scaledHeight - card.height) / 2;

    // Enhanced shadow for accessibility
    if (card.isSelected || card.highContrastMode) {
        uint16_t shadowColor = theme.shadowColor;
        if (card.highContrastMode) {
            shadowColor = 0x0000;  // Pure black shadow for contrast
        }
        sprite.fillRoundRect(scaledX + 4, scaledY + 4, scaledWidth, scaledHeight,
                            8, shadowColor);
    }

    // High contrast background
    uint16_t bgColor = card.backgroundColor;
    if (card.highContrastMode) {
        // Use solid colors without gradients
        bgColor = (card.isSelected) ? card.entry.primaryColor : theme.bgTop;
    } else if (card.isSelected) {
        float pulse = (sin(card.pulsePhase) + 1.0f) / 2.0f;
        bgColor = themeManager->blendColors(card.backgroundColor,
                                           card.entry.primaryColor, pulse * 0.3f);
    }

    // Draw card background with enhanced borders
    sprite.fillRoundRect(scaledX, scaledY, scaledWidth, scaledHeight, 8, bgColor);

    // Enhanced focus border
    if (card.isSelected || card.isHovered) {
        uint16_t borderColor = (card.highContrastMode) ?
                               card.focusBorderColor : theme.accentColor;
        int borderWidth = (card.highContrastMode) ?
                         card.focusBorderWidth : 2;

        sprite.drawRoundRect(scaledX - borderWidth, scaledY - borderWidth,
                            scaledWidth + borderWidth * 2,
                            scaledHeight + borderWidth * 2,
                            8 + borderWidth, borderColor);
    }

    renderEnhancedCardIcon(card, scaledX, scaledY, scaledWidth, scaledHeight);
    renderEnhancedCardText(card, scaledX, scaledY, scaledWidth, scaledHeight);
}
```

### 5. Enhanced Text Rendering

```cpp
void GameMenuSystem::renderEnhancedCardText(const EnhancedGameCard& card,
                                          int x, int y, int width, int height) {
    auto& sprite = renderingUtils->getBackBuffer();
    auto& theme = themeManager->getCurrentTheme();

    // Calculate text positions based on accessibility scaling
    int textY1 = y + height * 0.4f;  // Game title
    int textY2 = y + height * 0.6f;  // Game info
    int textY3 = y + height * 0.75f; // Additional info

    // Adjust text size based on accessibility
    int titleSize = (card.accessibilityScale > 1.2f) ? 2 : 1;
    int infoSize = 1;

    // Enhanced title rendering
    sprite.setTextColor(card.highContrastMode ? 0x0000 :
                      (card.isSelected ? card.entry.primaryColor : theme.textColor));
    sprite.setTextSize(titleSize);
    sprite.setTextDatum(MC_DATUM);

    // Text with better truncation
    String displayName = card.entry.name.c_str();
    int maxChars = (card.accessibilityScale > 1.2f) ? 8 : 12;
    if (displayName.length() > maxChars) {
        displayName = displayName.substring(0, maxChars - 1) + "...";
    }
    sprite.drawString(displayName, x + width / 2, textY1);

    // Secondary information (genre, player count)
    if (card.accessibilityScale <= 1.2f) {  // Only show if space allows
        sprite.setTextColor(themeManager->blendColors(theme.textColor, theme.bgBottom, 0.7f));
        sprite.setTextSize(infoSize);

        String gameInfo = String(card.entry.playerCount) + "P";
        if (card.entry.hasAI) gameInfo += "+AI";
        sprite.drawString(gameInfo, x + width / 2, textY2);
    }

    // Rating indicator (high contrast mode always shows)
    if (card.highContrastMode || card.isSelected) {
        String rating = String(card.entry.rating, 1) + "★";
        sprite.setTextColor(card.entry.primaryColor);
        sprite.drawString(rating, x + width / 2, textY3);
    }
}
```

## Gesture Control Enhancements

### 6. Advanced Touch Handling

```cpp
struct AdvancedTouchHandler {
    TouchPoint lastTouch;
    TouchPoint touchStart;
    unsigned long touchStartTime = 0;
    bool isLongPress = false;
    bool isSwipe = false;
    float swipeVelocity = 0;

    enum GestureType {
        GESTURE_TAP = 0,
        GESTURE_LONG_PRESS = 1,
        GESTURE_SWIPE_UP = 2,
        GESTURE_SWIPE_DOWN = 3,
        GESTURE_SWIPE_LEFT = 4,
        GESTURE_SWIPE_RIGHT = 5,
        GESTURE_PINCH = 6
    };

    GestureType detectGesture(TouchPoint currentTouch, unsigned long currentTime) {
        if (!lastTouch.active && currentTouch.active) {
            // Touch started
            touchStart = currentTouch;
            touchStartTime = currentTime;
            isLongPress = false;
            isSwipe = false;
            return GESTURE_TAP;
        }

        if (lastTouch.active && currentTouch.active) {
            // Touch continuing
            int deltaX = abs(currentTouch.x - touchStart.x);
            int deltaY = abs(currentTouch.y - touchStart.y);
            int deltaTime = currentTime - touchStartTime;

            // Long press detection
            if (!isLongPress && deltaTime > 800) {
                isLongPress = true;
                return GESTURE_LONG_PRESS;
            }

            // Swipe detection
            if (!isSwipe && (deltaX > 30 || deltaY > 30)) {
                isSwipe = true;
                if (deltaY > deltaX) {
                    return (currentTouch.y > touchStart.y) ? GESTURE_SWIPE_DOWN : GESTURE_SWIPE_UP;
                } else {
                    return (currentTouch.x > touchStart.x) ? GESTURE_SWIPE_RIGHT : GESTURE_SWIPE_LEFT;
                }
            }
        }

        return GESTURE_TAP;
    }
};
```

### 7. Contextual Menu System

```cpp
void GameMenuSystem::handleAdvancedTouch() {
    auto touch = inputManager->getTouchPoint();
    auto gesture = touchHandler.detectGesture(touch, millis());

    switch (gesture) {
        case AdvancedTouchHandler::GESTURE_TAP:
            handleTap(touch.x, touch.y);
            break;

        case AdvancedTouchHandler::GESTURE_LONG_PRESS:
            handleLongPress(touch.x, touch.y);
            break;

        case AdvancedTouchHandler::GESTURE_SWIPE_UP:
            handleSwipeUp();
            break;

        case AdvancedTouchHandler::GESTURE_SWIPE_DOWN:
            handleSwipeDown();
            break;

        case AdvancedTouchHandler::GESTURE_SWIPE_LEFT:
        case AdvancedTouchHandler::GESTURE_SWIPE_RIGHT:
            handleSwipeHorizontal();
            break;
    }
}

void GameMenuSystem::handleLongPress(int x, int y) {
    // Show context menu for long-pressed card
    int cardIndex = getCardAtPosition(x, y);
    if (cardIndex >= 0) {
        showGameContextMenu(cardIndex);
    }
}

void GameMenuSystem::showGameContextMenu(int cardIndex) {
    const auto& game = registeredGames[cardIndex];

    // Create context menu options
    std::vector<String> options = {
        "Launch " + game.name,
        "View Details",
        "Mark as Favorite",
        "Settings"
    };

    // Show context menu overlay
    setMenuState(MENU_CONTEXT, true);
    contextMenuOptions = options;
    selectedContextOption = 0;
}
```

## Theme System Enhancements

### 8. Reading Mode Themes

```cpp
void ThemeManager::initializeReadingThemes() {
    // Reading Day Theme - High contrast, bright
    themes[THEME_READING_DAY] = {
        0xFFFF,                          // bgTop - Pure white
        0xF0E0,                          // bgBottom - Slight warm white
        0x0000,                          // gridColor - Black
        0x0000,                          // gridGlow - Black
        0x0000,                          // xColor - Black
        0x0000,                          // xGlow - Black
        0x0000,                          // oColor - Black
        0x0000,                          // oGlow - Black
        0x0000,                          // winColor - Black
        0x0000,                          // textColor - Black
        0x0000,                          // accentColor - Black
        0x0000,                          // buttonColor - Black
        0x0000,                          // buttonPressed - Black
        0x0000,                          // borderColor - Black
        0x0000,                          // shadowColor - Black
        "READING_DAY",
        "Maximum contrast day reading mode"
    };

    // Reading Night Theme - Dark mode with reduced blue
    themes[THEME_READING_NIGHT] = {
        0x0000,                          // bgTop - Black
        0x0000,                          // bgBottom - Black
        0x8410,                          // gridColor - Amber
        0xC618,                          // gridGlow - Light amber
        0x8410,                          // xColor - Amber
        0xC618,                          // xGlow - Light amber
        0x8410,                          // oColor - Amber
        0xC618,                          // oGlow - Light amber
        0x8410,                          // winColor - Amber
        0xFFFF,                          // textColor - White
        0x8410,                          // accentColor - Amber
        0x8410,                          // buttonColor - Amber
        0xC618,                          // buttonPressed - Light amber
        0x8410,                          // borderColor - Amber
        0x0000,                          // shadowColor - Black
        "READING_NIGHT",
        "Reduced blue dark reading mode"
    };
}
```

### 9. Adaptive Brightness System

```cpp
struct AdaptiveBrightnessManager {
    int currentBrightness = 180;
    int targetBrightness = 180;
    float transitionSpeed = 0.1f;
    unsigned long lastAdjustment = 0;
    int adjustmentInterval = 2000;  // Check every 2 seconds

    void update() {
        unsigned long currentTime = millis();
        if (currentTime - lastAdjustment > adjustmentInterval) {
            lastAdjustment = currentTime;

            // Simulate ambient light detection (would use sensor in real implementation)
            int ambientLight = simulateAmbientLight();
            targetBrightness = calculateTargetBrightness(ambientLight);
        }

        // Smooth transition to target brightness
        if (abs(currentBrightness - targetBrightness) > 2) {
            currentBrightness += (targetBrightness - currentBrightness) * transitionSpeed;
            M5.Lcd.setBrightness(currentBrightness);
        }
    }

private:
    int simulateAmbientLight() {
        // This would use real sensor data
        // For demo, cycle through different lighting conditions
        static int simulation = 0;
        simulation = (simulation + 1) % 3;
        return simulation * 50;  // 0, 50, 100
    }

    int calculateTargetBrightness(int ambientLight) {
        if (ambientLight < 30) {
            return 255;  // Max brightness for bright environments
        } else if (ambientLight < 70) {
            return 180;  // Medium brightness for normal lighting
        } else {
            return 100;  // Lower brightness for dark environments
        }
    }
};
```

## Performance Optimizations

### 10. Dirty Region Rendering

```cpp
struct DirtyRegionManager {
    struct DirtyRect {
        int x, y, width, height;
        bool isValid;

        DirtyRect() : x(0), y(0), width(0), height(0), isValid(false) {}
        DirtyRect(int _x, int _y, int _w, int _h)
            : x(_x), y(_y), width(_w), height(_h), isValid(true) {}

        void expand(int margin = 5) {
            x -= margin;
            y -= margin;
            width += margin * 2;
            height += margin * 2;
        }
    };

    DirtyRect dirtyRegion;

    void markDirty(int x, int y, int width, int height) {
        if (!dirtyRegion.isValid) {
            dirtyRegion = DirtyRect(x, y, width, height);
        } else {
            // Expand to include new region
            int x1 = min(dirtyRegion.x, x);
            int y1 = min(dirtyRegion.y, y);
            int x2 = max(dirtyRegion.x + dirtyRegion.width, x + width);
            int y2 = max(dirtyRegion.y + dirtyRegion.height, y + height);

            dirtyRegion.x = x1;
            dirtyRegion.y = y1;
            dirtyRegion.width = x2 - x1;
            dirtyRegion.height = y2 - y1;
        }

        dirtyRegion.expand(10);  // Add margin for anti-aliasing
    }

    bool needsFullRedraw() const {
        return !dirtyRegion.isValid ||
               dirtyRegion.width > 200 || dirtyRegion.height > 200;
    }

    void clear() {
        dirtyRegion = DirtyRect();
    }
};
```

### 11. Smart Particle System

```cpp
struct SmartParticleSystem {
    int maxParticles = 50;
    int currentParticles = 0;
    bool batterySavingMode = false;

    struct SmartParticle {
        int x, y;
        float vx, vy;
        uint16_t color;
        int lifetime;
        int maxLifetime;
        bool isActive;

        void update(float deltaTime) {
            if (!isActive) return;

            x += vx * deltaTime;
            y += vy * deltaTime;
            lifetime--;

            if (lifetime <= 0) {
                isActive = false;
                currentParticles--;
            }
        }
    };

    std::vector<SmartParticle> particles;

    void spawnParticle(int x, int y, uint16_t color) {
        if (currentParticles >= maxParticles || batterySavingMode) {
            return;
        }

        // Find inactive particle or create new one
        for (auto& particle : particles) {
            if (!particle.isActive) {
                particle.x = x;
                particle.y = y;
                particle.vx = random(-50, 50) / 10.0f;
                particle.vy = random(-50, 50) / 10.0f;
                particle.color = color;
                particle.lifetime = random(30, 60);
                particle.maxLifetime = particle.lifetime;
                particle.isActive = true;
                currentParticles++;
                return;
            }
        }

        // Create new particle if space allows
        if (particles.size() < maxParticles) {
            SmartParticle newParticle;
            newParticle.x = x;
            newParticle.y = y;
            newParticle.vx = random(-50, 50) / 10.0f;
            newParticle.vy = random(-50, 50) / 10.0f;
            newParticle.color = color;
            newParticle.lifetime = random(30, 60);
            newParticle.maxLifetime = newParticle.lifetime;
            newParticle.isActive = true;
            particles.push_back(newParticle);
            currentParticles++;
        }
    }

    void setBatterySavingMode(bool enabled) {
        batterySavingMode = enabled;
        if (enabled) {
            maxParticles = 20;  // Reduce particles to save battery
        } else {
            maxParticles = 50;  // Normal particle count
        }
    }
};
```

## Integration Guide

### 12. Main Integration Steps

```cpp
// In GameMenuSystem.cpp constructor
GameMenuSystem::GameMenuSystem(GameEngine* engine)
    : /* existing initializations */
    , accessibilitySettings()
    , dirtyRegionManager()
    , adaptiveBrightnessManager()
    , smartParticleSystem()
    , advancedTouchHandler() {

    // Initialize enhanced features
    enableAccessibilityFeatures();
    initializePerformanceOptimizations();
}

void GameMenuSystem::enableAccessibilityFeatures() {
    // Check if accessibility should be enabled
    // This could be loaded from settings or detected automatically

    accessibilitySettings.enabled = true;  // For demo
    accessibilitySettings.enhancedTouchTargets = true;
    accessibilitySettings.largeTextMode = false;  // Start with normal text

    // Apply settings to existing cards
    for (auto& card : gameCards) {
        accessibilitySettings.applyToCard(card);
    }
}

void GameMenuSystem::update(float deltaTime) {
    // Existing update logic...

    // Add enhanced feature updates
    adaptiveBrightnessManager.update();
    smartParticleSystem.update(deltaTime);

    // Handle advanced touch input
    handleAdvancedTouch();

    // Update existing logic
    switch (currentState) {
        // existing cases...
    }
}

void GameMenuSystem::render() {
    // Check if full redraw is needed
    if (!dirtyRegionManager.needsFullRedraw()) {
        renderDirtyRegions();
        return;
    }

    // Full render with enhancements
    renderBackground();

    switch (currentState) {
        case MENU_GAME_SELECT:
            renderEnhancedGameSelect();
            break;
        // existing cases...
    }

    dirtyRegionManager.clear();
}
```

This implementation guide provides practical, ready-to-use code examples that can be integrated into the existing M5Stack menu system. The improvements focus on the most critical UX issues while maintaining performance and battery efficiency.