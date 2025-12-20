/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    THEME MANAGER ENGINE COMPONENT                          ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation:                                                            ║
 * ║  • Smooth theme transitions with easing functions                          ║
 * ║  • High-quality color interpolation algorithms                             ║
 * ║  • Pre-built theme presets for different game styles                       ║
 * ║  • Dynamic theme generation utilities                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "ThemeManager.h"
#include <algorithm>
#include <cmath>

ThemeManager::ThemeManager()
    : currentThemeId(THEME_NEON), transitionActive(false) {
    transition.active = false;
}

void ThemeManager::begin() {
    initializeThemes();
    currentTheme = themes[currentThemeId];
}

void ThemeManager::initializeThemes() {
    // NEON CYBERPUNK
    themes[THEME_NEON] = {
        M5.Lcd.color565(10, 5, 30),      // bgTop
        M5.Lcd.color565(5, 0, 15),       // bgBottom
        M5.Lcd.color565(100, 50, 150),   // gridColor
        M5.Lcd.color565(180, 100, 255),  // gridGlow
        M5.Lcd.color565(0, 255, 255),    // xColor (cyan)
        M5.Lcd.color565(0, 150, 200),    // xGlow
        M5.Lcd.color565(255, 0, 150),    // oColor (magenta)
        M5.Lcd.color565(200, 0, 100),    // oGlow
        M5.Lcd.color565(0, 255, 100),    // winColor
        M5.Lcd.color565(255, 255, 255),  // textColor
        M5.Lcd.color565(255, 200, 0),    // accentColor
        M5.Lcd.color565(50, 50, 80),     // buttonColor
        M5.Lcd.color565(80, 80, 120),    // buttonPressed
        M5.Lcd.color565(60, 60, 90),     // borderColor
        M5.Lcd.color565(5, 5, 10),       // shadowColor
        "NEON",
        "Cyberpunk neon glow effects"
    };

    // CLASSIC ELEGANT
    themes[THEME_CLASSIC] = {
        M5.Lcd.color565(25, 25, 35),     // bgTop
        M5.Lcd.color565(15, 15, 20),     // bgBottom
        M5.Lcd.color565(80, 80, 100),    // gridColor
        M5.Lcd.color565(120, 120, 150),  // gridGlow
        M5.Lcd.color565(100, 180, 255),  // xColor (blue)
        M5.Lcd.color565(60, 120, 180),   // xGlow
        M5.Lcd.color565(255, 180, 100),  // oColor (gold)
        M5.Lcd.color565(200, 140, 60),   // oGlow
        M5.Lcd.color565(150, 255, 150),  // winColor
        M5.Lcd.color565(230, 230, 240),  // textColor
        M5.Lcd.color565(200, 200, 220),  // accentColor
        M5.Lcd.color565(60, 60, 80),     // buttonColor
        M5.Lcd.color565(90, 90, 110),    // buttonPressed
        M5.Lcd.color565(50, 50, 70),     // borderColor
        M5.Lcd.color565(10, 10, 15),     // shadowColor
        "CLASSIC",
        "Elegant traditional design"
    };

    // FIRE & ICE
    themes[THEME_FIRE_ICE] = {
        M5.Lcd.color565(15, 10, 25),     // bgTop
        M5.Lcd.color565(5, 5, 15),       // bgBottom
        M5.Lcd.color565(60, 60, 80),     // gridColor
        M5.Lcd.color565(100, 100, 130),  // gridGlow
        M5.Lcd.color565(50, 150, 255),   // xColor (ice blue)
        M5.Lcd.color565(100, 200, 255),  // xGlow
        M5.Lcd.color565(255, 100, 30),   // oColor (fire orange)
        M5.Lcd.color565(255, 150, 50),   // oGlow
        M5.Lcd.color565(255, 255, 100),  // winColor
        M5.Lcd.color565(255, 255, 255),  // textColor
        M5.Lcd.color565(200, 150, 255),  // accentColor
        M5.Lcd.color565(70, 70, 90),     // buttonColor
        M5.Lcd.color565(100, 100, 120),  // buttonPressed
        M5.Lcd.color565(45, 45, 65),     // borderColor
        M5.Lcd.color565(8, 8, 12),       // shadowColor
        "FIRE&ICE",
        "Elemental contrast theme"
    };

    // NATURE
    themes[THEME_NATURE] = {
        M5.Lcd.color565(20, 40, 20),     // bgTop (dark green)
        M5.Lcd.color565(10, 20, 10),     // bgBottom
        M5.Lcd.color565(60, 120, 60),    // gridColor
        M5.Lcd.color565(100, 180, 100),  // gridGlow
        M5.Lcd.color565(139, 90, 43),    // xColor (brown)
        M5.Lcd.color565(180, 120, 60),   // xGlow
        M5.Lcd.color565(100, 200, 100),  // oColor (leaf green)
        M5.Lcd.color565(150, 255, 150),  // oGlow
        M5.Lcd.color565(255, 220, 100),  // winColor (sunflower)
        M5.Lcd.color565(240, 240, 220),  // textColor
        M5.Lcd.color565(150, 255, 150),  // accentColor
        M5.Lcd.color565(40, 80, 40),     // buttonColor
        M5.Lcd.color565(60, 120, 60),    // buttonPressed
        M5.Lcd.color565(30, 60, 30),     // borderColor
        M5.Lcd.color565(5, 15, 5),       // shadowColor
        "NATURE",
        "Earthy organic tones"
    };

    // SUNSET
    themes[THEME_SUNSET] = {
        M5.Lcd.color565(60, 20, 40),     // bgTop (purple-red)
        M5.Lcd.color5grad(20, 10, 30),   // bgBottom
        M5.Lcd.color565(100, 60, 80),    // gridColor
        M5.Lcd.color565(150, 100, 130),  // gridGlow
        M5.Lcd.color565(255, 150, 100),  // xColor (sunset orange)
        M5.Lcd.color565(255, 180, 130),  // xGlow
        M5.Lcd.color565(200, 100, 150),  // oColor (twilight purple)
        M5.Lcd.color565(230, 130, 180),  // oGlow
        M5.Lcd.color565(255, 220, 150),  // winColor (golden hour)
        M5.Lcd.color565(255, 240, 230),  // textColor
        M5.Lcd.color565(255, 200, 150),  // accentColor
        M5.Lcd.color565(80, 40, 60),     // buttonColor
        M5.Lcd.color565(120, 60, 90),    // buttonPressed
        M5.Lcd.color565(50, 30, 45),     // borderColor
        M5.Lcd.color565(15, 10, 20),     // shadowColor
        "SUNSET",
        "Warm twilight colors"
    };

    // OCEAN
    themes[THEME_OCEAN] = {
        M5.Lcd.color5grad(10, 30, 50),   // bgTop (deep blue)
        M5.Lcd.color5grad(5, 15, 25),    // bgBottom
        M5.Lcd.color5grad(40, 80, 120),  // gridColor
        M5.Lcd.color5grad(80, 140, 200), // gridGlow
        M5.Lcd.color5grad(100, 180, 255), // xColor (sky blue)
        M5.Lcd.color5grad(140, 200, 255), // xGlow
        M5.Lcd.color5grad(0, 150, 200),   // oColor (deep ocean)
        M5.Lcd.color5grad(50, 180, 220),  // oGlow
        M5.Lcd.color5grad(150, 255, 255), // winColor (foam white)
        M5.Lcd.color5grad(220, 240, 255), // textColor
        M5.Lcd.color5grad(100, 200, 255), // accentColor
        M5.Lcd.color5grad(30, 60, 90),    // buttonColor
        M5.Lcd.color5grad(50, 90, 130),   // buttonPressed
        M5.Lcd.color5grad(20, 40, 65),    // borderColor
        M5.Lcd.color5grad(5, 10, 20),     // shadowColor
        "OCEAN",
        "Deep sea tranquility"
    };

    // SPACE
    themes[THEME_SPACE] = {
        M5.Lcd.color5grad(5, 0, 15),     // bgTop (deep space)
        M5.Lcd.color5grad(0, 0, 5),      // bgBottom
        M5.Lcd.color5grad(80, 40, 120),  // gridColor
        M5.Lcd.color5grad(150, 80, 200), // gridGlow
        M5.Lcd.color5grad(255, 100, 255), // xColor (magenta)
        M5.Lcd.color5grad(255, 150, 255), // xGlow
        M5.Lcd.color5grad(100, 200, 255), // oColor (cyan)
        M5.Lcd.color5grad(150, 220, 255), // oGlow
        M5.Lcd.color5grad(255, 255, 200), // winColor (star yellow)
        M5.Lcd.color5grad(200, 200, 255), // textColor
        M5.Lcd.color5grad(200, 100, 255), // accentColor
        M5.Lcd.color5grad(40, 20, 60),    // buttonColor
        M5.Lcd.color5grad(80, 40, 100),   // buttonPressed
        M5.Lcd.color5grad(30, 15, 45),    // borderColor
        M5.Lcd.color5grad(2, 0, 8),       // shadowColor
        "SPACE",
        "Cosmic nebula theme"
    };

    // RETRO
    themes[THEME_RETRO] = {
        M5.Lcd.color5grad(40, 30, 10),   // bgTop (amber)
        M5.Lcd.color5grad(20, 15, 5),    // bgBottom
        M5.Lcd.color5grad(100, 80, 50),  // gridColor
        M5.Lcd.color5grad(150, 120, 80), // gridGlow
        M5.Lcd.color5grad(255, 200, 100), // xColor (amber)
        M5.Lcd.color5grad(255, 220, 150), // xGlow
        M5.Lcd.color5grad(100, 255, 100), // oColor (green phosphor)
        M5.Lcd.color5grad(150, 255, 150), // oGlow
        M5.Lcd.color5grad(255, 255, 100), // winColor (yellow)
        M5.Lcd.color5grad(200, 200, 150), // textColor
        M5.Lcd.color5grad(255, 150, 50),  // accentColor
        M5.Lcd.color5grad(60, 45, 25),    // buttonColor
        M5.Lcd.color5grad(100, 75, 40),   // buttonPressed
        M5.Lcd.color5grad(50, 35, 20),    // borderColor
        M5.Lcd.color5grad(15, 10, 5),     // shadowColor
        "RETRO",
        "Vintage arcade colors"
    };
}

bool ThemeManager::update(unsigned long currentTime) {
    if (transition.active) {
        return updateTransition(currentTime);
    }
    return false;
}

void ThemeManager::setTheme(BuiltInTheme themeId, bool animated, float duration) {
    if (themeId >= THEME_COUNT) return;

    if (animated && currentThemeId != themeId) {
        startTransition(currentTheme, themes[themeId], duration);
    } else {
        currentTheme = themes[themeId];
        cancelTransition();
    }
    currentThemeId = themeId;
}

void ThemeManager::setTheme(const ThemePalette& theme, bool animated, float duration) {
    if (animated) {
        startTransition(currentTheme, theme, duration);
    } else {
        currentTheme = theme;
        cancelTransition();
    }
    currentThemeId = THEME_COUNT; // Custom theme
}

const ThemePalette& ThemeManager::getCurrentTheme() const {
    return currentTheme;
}

const ThemePalette& ThemeManager::getTheme(BuiltInTheme themeId) const {
    if (themeId >= THEME_COUNT) return themes[THEME_NEON];
    return themes[themeId];
}

int ThemeManager::getThemeCount() const {
    return THEME_COUNT;
}

ThemeManager::BuiltInTheme ThemeManager::getCurrentThemeId() const {
    return currentThemeId;
}

void ThemeManager::nextTheme(bool animated) {
    BuiltInTheme next = (BuiltInTheme)((currentThemeId + 1) % THEME_COUNT);
    setTheme(next, animated);
}

void ThemeManager::previousTheme(bool animated) {
    BuiltInTheme prev = (BuiltInTheme)((currentThemeId - 1 + THEME_COUNT) % THEME_COUNT);
    setTheme(prev, animated);
}

bool ThemeManager::isTransitionActive() const {
    return transition.active;
}

float ThemeManager::getTransitionProgress() const {
    return transition.progress;
}

void ThemeManager::cancelTransition() {
    transition.active = false;
    transitionActive = false;
}

void ThemeManager::startTransition(const ThemePalette& fromTheme, const ThemePalette& toTheme, float duration) {
    transition.active = true;
    transition.progress = 0.0f;
    transition.duration = duration;
    transition.from = fromTheme;
    transition.to = toTheme;
    transition.startTime = millis();
    transitionActive = true;
}

bool ThemeManager::updateTransition(unsigned long currentTime) {
    if (!transition.active) return false;

    float elapsed = (currentTime - transition.startTime) / 1000.0f;
    transition.progress = std::min(1.0f, elapsed / transition.duration);

    float easedProgress = easeTransition(transition.progress);
    currentTheme = interpolateThemes(transition.from, transition.to, easedProgress);

    if (transition.progress >= 1.0f) {
        transition.active = false;
        transitionActive = false;
        return false;
    }

    return true;
}

ThemePalette ThemeManager::interpolateThemes(const ThemePalette& theme1, const ThemePalette& theme2, float t) {
    ThemePalette result = theme1; // Start with theme1 as base

    // Interpolate all color values
    result.bgTop = blendColors(theme1.bgTop, theme2.bgTop, t);
    result.bgBottom = blendColors(theme1.bgBottom, theme2.bgBottom, t);
    result.gridColor = blendColors(theme1.gridColor, theme2.gridColor, t);
    result.gridGlow = blendColors(theme1.gridGlow, theme2.gridGlow, t);
    result.xColor = blendColors(theme1.xColor, theme2.xColor, t);
    result.xGlow = blendColors(theme1.xGlow, theme2.xGlow, t);
    result.oColor = blendColors(theme1.oColor, theme2.oColor, t);
    result.oGlow = blendColors(theme1.oGlow, theme2.oGlow, t);
    result.winColor = blendColors(theme1.winColor, theme2.winColor, t);
    result.textColor = blendColors(theme1.textColor, theme2.textColor, t);
    result.accentColor = blendColors(theme1.accentColor, theme2.accentColor, t);
    result.buttonColor = blendColors(theme1.buttonColor, theme2.buttonColor, t);
    result.buttonPressed = blendColors(theme1.buttonPressed, theme2.buttonPressed, t);
    result.borderColor = blendColors(theme1.borderColor, theme2.borderColor, t);
    result.shadowColor = blendColors(theme1.shadowColor, theme2.shadowColor, t);

    // Keep the name and description from the target theme as transition completes
    if (t > 0.5f) {
        result.name = theme2.name;
        result.description = theme2.description;
    }

    return result;
}

float ThemeManager::easeTransition(float t) {
    // Smooth cubic ease-in-out
    return t < 0.5f ? 4.0f * t * t * t : 1.0f - pow(-2.0f * t + 2.0f, 3.0f) / 2.0f;
}

uint16_t ThemeManager::blendColors(uint16_t color1, uint16_t color2, float t) {
    if (t <= 0.0f) return color1;
    if (t >= 1.0f) return color2;

    // Extract RGB components (RGB565)
    uint8_t r1 = (color1 >> 11) & 0x1F;
    uint8_t g1 = (color1 >> 5) & 0x3F;
    uint8_t b1 = color1 & 0x1F;

    uint8_t r2 = (color2 >> 11) & 0x1F;
    uint8_t g2 = (color2 >> 5) & 0x3F;
    uint8_t b2 = color2 & 0x1F;

    // Blend
    uint8_t r = r1 + (uint8_t)((r2 - r1) * t);
    uint8_t g = g1 + (uint8_t)((g2 - g1) * t);
    uint8_t b = b1 + (uint8_t)((b2 - b1) * t);

    return (r << 11) | (g << 5) | b;
}

uint16_t ThemeManager::brightenColor(uint16_t color, float factor) {
    if (factor <= 1.0f) return color;

    // Extract RGB components
    uint8_t r = (color >> 11) & 0x1F;
    uint8_t g = (color >> 5) & 0x3F;
    uint8_t b = color & 0x1F;

    // Brighten
    r = std::min(31, (uint8_t)(r * factor));
    g = std::min(63, (uint8_t)(g * factor));
    b = std::min(31, (uint8_t)(b * factor));

    return (r << 11) | (g << 5) | b;
}

uint16_t ThemeManager::darkenColor(uint16_t color, float factor) {
    if (factor >= 1.0f) return color;

    // Extract RGB components
    uint8_t r = (color >> 11) & 0x1F;
    uint8_t g = (color >> 5) & 0x3F;
    uint8_t b = color & 0x1F;

    // Darken
    r = (uint8_t)(r * factor);
    g = (uint8_t)(g * factor);
    b = (uint8_t)(b * factor);

    return (r << 11) | (g << 5) | b;
}

uint16_t ThemeManager::getComplementaryColor(uint16_t color) {
    // Extract RGB components
    uint8_t r = (color >> 11) & 0x1F;
    uint8_t g = (color >> 5) & 0x3F;
    uint8_t b = color & 0x1F;

    // Complement (invert each component)
    r = 31 - r;
    g = 63 - g;
    b = 31 - b;

    return (r << 11) | (g << 5) | b;
}

ThemePalette ThemeManager::createCustomTheme(const char* name, uint16_t primaryColor, uint16_t secondaryColor, uint16_t backgroundColor) {
    ThemePalette theme = {};

    theme.name = name;
    theme.description = "Custom generated theme";

    // Generate palette from base colors
    theme.bgTop = backgroundColor;
    theme.bgBottom = darkenColor(backgroundColor, 0.6f);
    theme.gridColor = brightenColor(backgroundColor, 1.5f);
    theme.gridGlow = brightenColor(backgroundColor, 2.0f);
    theme.xColor = primaryColor;
    theme.xGlow = brightenColor(primaryColor, 1.3f);
    theme.oColor = secondaryColor;
    theme.oGlow = brightenColor(secondaryColor, 1.3f);
    theme.winColor = brightenColor(primaryColor, 1.5f);
    theme.textColor = brightenColor(backgroundColor, 3.0f);
    theme.accentColor = blendColors(primaryColor, secondaryColor, 0.5f);
    theme.buttonColor = blendColors(backgroundColor, primaryColor, 0.3f);
    theme.buttonPressed = blendColors(backgroundColor, primaryColor, 0.5f);
    theme.borderColor = darkenColor(backgroundColor, 0.8f);
    theme.shadowColor = darkenColor(backgroundColor, 0.4f);

    return theme;
}

ThemePalette ThemeManager::createNeonTheme(const char* name, uint16_t primary, uint16_t secondary) {
    ThemePalette theme = {};

    theme.name = name;
    theme.description = "Neon cyberpunk theme";

    // Dark background for neon effect
    theme.bgTop = M5.Lcd.color565(10, 5, 30);
    theme.bgBottom = M5.Lcd.color565(5, 0, 15);

    // Neon grid
    theme.gridColor = M5.Lcd.color565(100, 50, 150);
    theme.gridGlow = M5.Lcd.color565(180, 100, 255);

    // Player colors
    theme.xColor = primary;
    theme.xGlow = brightenColor(primary, 1.5f);
    theme.oColor = secondary;
    theme.oGlow = brightenColor(secondary, 1.5f);

    theme.winColor = M5.Lcd.color565(0, 255, 100);
    theme.textColor = 0xFFFF; // White
    theme.accentColor = M5.Lcd.color565(255, 200, 0);
    theme.buttonColor = M5.Lcd.color565(50, 50, 80);
    theme.buttonPressed = M5.Lcd.color565(80, 80, 120);
    theme.borderColor = M5.Lcd.color565(60, 60, 90);
    theme.shadowColor = M5.Lcd.color5grad(5, 5, 10);

    return theme;
}

ThemePalette ThemeManager::createNatureTheme(const char* name, uint16_t green, uint16_t brown) {
    return createCustomTheme(name, brown, green, M5.Lcd.color5grad(20, 40, 20));
}

ThemePalette ThemeManager::createMonochromeTheme(const char* name, uint16_t primary, float brightness) {
    ThemePalette theme = {};

    theme.name = name;
    theme.description = "Monochrome theme";

    uint16_t bg = darkenColor(primary, 0.2f * brightness);
    uint16_t text = brightenColor(primary, 1.8f * brightness);

    theme.bgTop = bg;
    theme.bgBottom = darkenColor(bg, 0.6f);
    theme.gridColor = brightenColor(bg, 1.5f);
    theme.gridGlow = brightenColor(bg, 2.0f);
    theme.xColor = primary;
    theme.xGlow = brightenColor(primary, 1.2f);
    theme.oColor = primary;
    theme.oGlow = brightenColor(primary, 1.2f);
    theme.winColor = text;
    theme.textColor = text;
    theme.accentColor = brightenColor(primary, 1.3f);
    theme.buttonColor = blendColors(bg, primary, 0.3f);
    theme.buttonPressed = blendColors(bg, primary, 0.5f);
    theme.borderColor = darkenColor(bg, 0.8f);
    theme.shadowColor = darkenColor(bg, 0.4f);

    return theme;
}