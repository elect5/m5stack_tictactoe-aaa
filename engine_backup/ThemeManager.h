/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    THEME MANAGER ENGINE COMPONENT                          ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Multiple predefined visual themes                                       ║
 * ║  • Custom theme creation support                                          ║
 * ║  • Smooth theme transitions                                                ║
 * ║  • Color palette management                                                ║
 * ║  • Gradient background rendering                                           ║
 * ║  • Theme persistence and loading                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef THEME_MANAGER_H
#define THEME_MANAGER_H

#include <Arduino.h>
#include <M5Core2.h>

/**
 * @brief Complete color palette for a visual theme
 */
struct ThemePalette {
    uint16_t bgTop;           // Background top color
    uint16_t bgBottom;        // Background bottom color
    uint16_t gridColor;       // Game grid color
    uint16_t gridGlow;        // Grid glow effect color
    uint16_t xColor;          // X piece color
    uint16_t xGlow;           // X piece glow color
    uint16_t oColor;          // O piece color
    uint16_t oGlow;           // O piece glow color
    uint16_t winColor;        // Winning highlight color
    uint16_t textColor;       // UI text color
    uint16_t accentColor;     // Accent/highlight color
    uint16_t buttonColor;     // Button background color
    uint16_t buttonPressed;   // Button pressed color
    uint16_t borderColor;     // Border/separator color
    uint16_t shadowColor;     // Shadow/dark overlay color
    const char* name;         // Theme name
    const char* description;  // Theme description
};

/**
 * @brief Theme transition animation data
 */
struct ThemeTransition {
    bool active;              // Is transition active
    float progress;           // Transition progress (0.0 to 1.0)
    float duration;           // Transition duration in seconds
    ThemePalette from;        // Source theme
    ThemePalette to;          // Target theme
    unsigned long startTime;  // Transition start time
};

/**
 * @brief Comprehensive theme management system
 */
class ThemeManager {
public:
    /**
     * @brief Built-in theme identifiers
     */
    enum BuiltInTheme {
        THEME_NEON = 0,
        THEME_CLASSIC = 1,
        THEME_FIRE_ICE = 2,
        THEME_NATURE = 3,
        THEME_SUNSET = 4,
        THEME_OCEAN = 5,
        THEME_SPACE = 6,
        THEME_RETRO = 7,
        THEME_COUNT = 8
    };

    /**
     * @brief Construct theme manager
     */
    ThemeManager();

    /**
     * @brief Initialize theme manager
     */
    void begin();

    /**
     * @brief Update theme transitions
     * @param currentTime Current time in milliseconds
     * @return True if any transition is active
     */
    bool update(unsigned long currentTime);

    /**
     * @brief Set theme by ID
     * @param themeId Theme identifier
     * @param animated Enable smooth transition
     * @param duration Transition duration in seconds
     */
    void setTheme(BuiltInTheme themeId, bool animated = false, float duration = 1.0f);

    /**
     * @brief Set custom theme
     * @param theme Custom theme palette
     * @param animated Enable smooth transition
     * @param duration Transition duration in seconds
     */
    void setTheme(const ThemePalette& theme, bool animated = false, float duration = 1.0f);

    /**
     * @brief Get current theme
     * @return Current theme palette
     */
    const ThemePalette& getCurrentTheme() const;

    /**
     * @brief Get theme by ID
     * @param themeId Theme identifier
     * @return Theme palette
     */
    const ThemePalette& getTheme(BuiltInTheme themeId) const;

    /**
     * @brief Get built-in theme count
     * @return Number of built-in themes
     */
    int getThemeCount() const;

    /**
     * @brief Get current theme ID
     * @return Current theme identifier
     */
    BuiltInTheme getCurrentThemeId() const;

    /**
     * @brief Cycle to next theme
     * @param animated Enable smooth transition
     */
    void nextTheme(bool animated = false);

    /**
     * @brief Cycle to previous theme
     * @param animated Enable smooth transition
     */
    void previousTheme(bool animated = false);

    /**
     * @brief Check if theme transition is active
     * @return True if transition is in progress
     */
    bool isTransitionActive() const;

    /**
     * @brief Get transition progress
     * @return Transition progress (0.0 to 1.0)
     */
    float getTransitionProgress() const;

    /**
     * @brief Cancel current transition
     */
    void cancelTransition();

    /**
     * @brief Create custom theme with base colors
     * @param name Theme name
     * @param primaryColor Primary color
     * @param secondaryColor Secondary color
     * @param backgroundColor Background color
     * @return Generated theme palette
     */
    static ThemePalette createCustomTheme(
        const char* name,
        uint16_t primaryColor,
        uint16_t secondaryColor,
        uint16_t backgroundColor
    );

    /**
     * @brief Create neon cyberpunk theme variant
     * @param name Theme name
     * @param primary Neon primary color
     * @param secondary Neon secondary color
     * @return Neon theme palette
     */
    static ThemePalette createNeonTheme(
        const char* name,
        uint16_t primary = 0x00FFFF,    // Cyan
        uint16_t secondary = 0xFF00FF   // Magenta
    );

    /**
     * @brief Create natural theme variant
     * @param name Theme name
     * @param green Base green color
     * @param brown Earth tone color
     * @return Nature theme palette
     */
    static ThemePalette createNatureTheme(
        const char* name,
        uint16_t green = 0x07E0,        // Green
        uint16_t brown = 0x8410         // Brown
    );

    /**
     * @brief Create monochrome theme variant
     * @param name Theme name
     * @param primary Primary mono color
     * @param brightness Brightness multiplier (0.0 to 1.0)
     * @return Monochrome theme palette
     */
    static ThemePalette createMonochromeTheme(
        const char* name,
        uint16_t primary = 0xFFFF,      // White
        float brightness = 1.0f
    );

    /**
     * @brief Blend two colors
     * @param color1 First color
     * @param color2 Second color
     * @param t Blend factor (0.0 to 1.0)
     * @return Blended color
     */
    static uint16_t blendColors(uint16_t color1, uint16_t color2, float t);

    /**
     * @brief Brighten color
     * @param color Base color
     * @param factor Brightness factor (1.0 = no change, 2.0 = double brightness)
     * @return Brightened color
     */
    static uint16_t brightenColor(uint16_t color, float factor = 1.5f);

    /**
     * @brief Darken color
     * @param color Base color
     * @param factor Darken factor (1.0 = no change, 0.5 = half brightness)
     * @return Darkened color
     */
    static uint16_t darkenColor(uint16_t color, float factor = 0.7f);

    /**
     * @brief Generate complementary color
     * @param color Base color
     * @return Complementary color
     */
    static uint16_t getComplementaryColor(uint16_t color);

private:
    ThemePalette themes[THEME_COUNT];       // Built-in themes array
    ThemePalette currentTheme;              // Current active theme
    BuiltInTheme currentThemeId;            // Current theme ID
    ThemeTransition transition;             // Active transition data
    bool transitionActive;                  // Transition state

    /**
     * @brief Initialize built-in themes
     */
    void initializeThemes();

    /**
     * @brief Start theme transition
     * @param fromTheme Source theme
     * @param toTheme Target theme
     * @param duration Transition duration
     */
    void startTransition(const ThemePalette& fromTheme, const ThemePalette& toTheme, float duration);

    /**
     * @brief Update transition progress
     * @param currentTime Current time
     * @return True if transition is still active
     */
    bool updateTransition(unsigned long currentTime);

    /**
     * @brief Interpolate between two themes
     * @param theme1 First theme
     * @param theme2 Second theme
     * @param t Interpolation factor (0.0 to 1.0)
     * @return Interpolated theme
     */
    ThemePalette interpolateThemes(const ThemePalette& theme1, const ThemePalette& theme2, float t);

    /**
     * @brief Apply easing to transition progress
     * @param t Linear progress (0.0 to 1.0)
     * @return Eased progress
     */
    float easeTransition(float t);

    /**
     * @brief Create gradient background
     * @param sprite Target sprite
     * @param topColor Top gradient color
     * @param bottomColor Bottom gradient color
     * @param width Background width
     * @param height Background height
     */
    void drawGradientBackground(TFT_eSprite& sprite, uint16_t topColor, uint16_t bottomColor, int width, int height);
};

#endif // THEME_MANAGER_H