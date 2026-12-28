/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    RENDERING UTILITIES ENGINE COMPONENT                      ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Double buffering for flicker-free rendering                             ║
 * ║  • Advanced color blending algorithms                                      ║
 * ║  • Gradient background rendering                                          ║
 * ║  • Glow effect utilities                                                  ║
 * ║  • Optimized drawing primitives                                            ║
 * ║  • Sprite batch rendering                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef RENDERING_UTILS_H
#define RENDERING_UTILS_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>

/**
 * @brief Blend modes for color operations
 */
enum BlendMode {
    BLEND_NORMAL = 0,
    BLEND_MULTIPLY,
    BLEND_SCREEN,
    BLEND_OVERLAY,
    BLEND_SOFT_LIGHT,
    BLEND_HARD_LIGHT,
    BLEND_COLOR_DODGE,
    BLEND_COLOR_BURN,
    BLEND_DARKEN,
    BLEND_LIGHTEN,
    BLEND_DIFFERENCE,
    BLEND_EXCLUSION,
    BLEND_ADD,
    BLEND_SUBTRACT
};

/**
 * @brief Gradient direction types
 */
enum GradientDirection {
    GRADIENT_VERTICAL = 0,
    GRADIENT_HORIZONTAL,
    GRADIENT_DIAGONAL,
    GRADIENT_RADIAL
};

/**
 * @brief Drawing configuration
 */
struct DrawingConfig {
    BlendMode blendMode;          // Current blend mode
    bool antiAliasing;            // Enable anti-aliasing
    float strokeWidth;            // Line stroke width
    uint16_t strokeColor;         // Line stroke color
    uint16_t fillColor;           // Fill color
    bool smoothLines;             // Enable line smoothing
    int quality;                  // Rendering quality (1-10)
};

/**
 * @brief Batch drawing operation
 */
struct BatchOperation {
    enum Type {
        BATCH_LINE,
        BATCH_RECT,
        BATCH_CIRCLE,
        BATCH_PIXEL,
        BATCH_TRIANGLE
    } type;

    union {
        struct { int x1, y1, x2, y2; } line;
        struct { int x, y, w, h; } rect;
        struct { int x, y, r; } circle;
        struct { int x, y; } pixel;
        struct { int x1, y1, x2, y2, x3, y3; } triangle;
    } data;

    uint16_t color;
    uint16_t secondaryColor;      // For gradients
    float opacity;
    bool filled;
};

/**
 * @brief Comprehensive rendering utilities
 */
class RenderingUtils {
public:
    /**
     * @brief Construct rendering utilities
     * @param width Screen width
     * @param height Screen height
     */
    RenderingUtils(int width, int height);

    /**
     * @brief Initialize rendering system
     * @param lcd LCD display reference
     */
    void begin(TFT_eSPI& lcd);

    /**
     * @brief Initialize double buffering
     * @return True if successful
     */
    bool initDoubleBuffer();

    /**
     * @brief Get back buffer sprite
     * @return Reference to back buffer sprite
     */
    TFT_eSprite& getBackBuffer();

    /**
     * @brief Swap buffers and display content
     */
    void swapBuffers();

    /**
     * @brief Clear back buffer with color
     * @param color Clear color
     */
    void clearBackBuffer(uint16_t color = TFT_BLACK);

    /**
     * @brief Begin batch rendering
     */
    void beginBatch();

    /**
     * @brief End batch rendering and execute all operations
     */
    void endBatch();

    /**
     * @brief Add line to batch
     * @param x1 Start X
     * @param y1 Start Y
     * @param x2 End X
     * @param y2 End Y
     * @param color Line color
     * @param width Line width
     */
    void batchDrawLine(int x1, int y1, int x2, int y2, uint16_t color, float width = 1.0f);

    /**
     * @brief Add rectangle to batch
     * @param X Position X
     * @param y Position Y
     * @param width Rectangle width
     * @param height Rectangle height
     * @param color Border color
     * @param fillColor Fill color (optional)
     */
    void batchDrawRect(int x, int y, int width, int height, uint16_t color, uint16_t fillColor = 0xFFFF);

    /**
     * @brief Add circle to batch
     * @param x Center X
     * @param y Center Y
     * @param radius Circle radius
     * @param color Border color
     * @param fillColor Fill color (optional)
     */
    void batchDrawCircle(int x, int y, int radius, uint16_t color, uint16_t fillColor = 0xFFFF);

    /**
     * @brief Blend two colors
     * @param color1 First color
     * @param color2 Second color
     * @param t Blend factor (0.0 to 1.0)
     * @param blendMode Blend mode
     * @return Blended color
     */
    static uint16_t blendColors(uint16_t color1, uint16_t color2, float t, BlendMode blendMode = BLEND_NORMAL);

    /**
     * @brief Draw gradient background
     * @param sprite Target sprite
     * @param topColor Top gradient color
     * @param bottomColor Bottom gradient color
     * @param direction Gradient direction
     * @param x Start X (for radial gradients)
     * @param y Start Y (for radial gradients)
     * @param radius Radius (for radial gradients)
     */
    void drawGradient(TFT_eSprite& sprite, uint16_t topColor, uint16_t bottomColor,
                     GradientDirection direction = GRADIENT_VERTICAL,
                     int x = 0, int y = 0, int radius = 0);

    /**
     * @brief Draw glow effect
     * @param sprite Target sprite
     * @param centerX Center X
     * @param centerY Center Y
     * @param radius Base radius
     * @param color Glow color
     * @param intensity Glow intensity (0.0 to 1.0)
     * @param layers Number of glow layers
     */
    void drawGlow(TFT_eSprite& sprite, int centerX, int centerY, int radius,
                  uint16_t color, float intensity = 1.0f, int layers = 8);

    /**
     * @brief Draw anti-aliased line
     * @param sprite Target sprite
     * @param x1 Start X
     * @param y1 Start Y
     * @param x2 End X
     * @param y2 End Y
     * @param color Line color
     * @param width Line width
     */
    void drawAntiAliasedLine(TFT_eSprite& sprite, int x1, int y1, int x2, int y2,
                            uint16_t color, float width = 1.0f);

    /**
     * @brief Draw rounded rectangle
     * @param sprite Target sprite
     * @param x Position X
     * @param y Position Y
     * @param width Rectangle width
     * @param height Rectangle height
     * @param radius Corner radius
     * @param color Border color
     * @param fillColor Fill color (optional)
     */
    void drawRoundedRect(TFT_eSprite& sprite, int x, int y, int width, int height,
                        int radius, uint16_t color, uint16_t fillColor = 0xFFFF);

    /**
     * @brief Draw smooth circle
     * @param sprite Target sprite
     * @param centerX Center X
     * @param centerY Center Y
     * @param radius Circle radius
     * @param color Circle color
     * @param filled Fill the circle
     */
    void drawSmoothCircle(TFT_eSprite& sprite, int centerX, int centerY, int radius,
                         uint16_t color, bool filled = false);

    /**
     * @brief Draw X shape with glow effect
     * @param sprite Target sprite
     * @param centerX Center X
     * @param centerY Center Y
     * @param size Size of X
     * @param color X color
     * @param glowColor Glow color
     * @param intensity Glow intensity
     * @param thickness Line thickness
     */
    void drawGlowX(TFT_eSprite& sprite, int centerX, int centerY, int size,
                  uint16_t color, uint16_t glowColor, float intensity = 1.0f,
                  int thickness = 3);

    /**
     * @brief Draw O shape with glow effect
     * @param sprite Target sprite
     * @param centerX Center X
     * @param centerY Center Y
     * @param radius Circle radius
     * @param color O color
     * @param glowColor Glow color
     * @param intensity Glow intensity
     * @param thickness Line thickness
     */
    void drawGlowO(TFT_eSprite& sprite, int centerX, int centerY, int radius,
                  uint16_t color, uint16_t glowColor, float intensity = 1.0f,
                  int thickness = 3);

    /**
     * @brief Set drawing configuration
     * @param config Drawing configuration
     */
    void setDrawingConfig(const DrawingConfig& config);

    /**
     * @brief Get current drawing configuration
     * @return Current configuration
     */
    const DrawingConfig& getDrawingConfig();

    /**
     * @brief Set blend mode
     * @param blendMode New blend mode
     */
    void setBlendMode(BlendMode blendMode);

    /**
     * @brief Get current blend mode
     * @return Current blend mode
     */
    BlendMode getBlendMode();

    /**
     * @brief Enable/disable anti-aliasing
     * @param enabled Anti-aliasing enabled
     */
    void setAntiAliasing(bool enabled);

    /**
     * @brief Check if anti-aliasing is enabled
     * @return True if anti-aliasing is enabled
     */
    bool isAntiAliasingEnabled();

    /**
     * @brief Calculate color intensity based on distance
     * @param baseColor Base color
     * @param distance Distance from center
     * @param maxDistance Maximum distance
     * @param intensity Intensity factor
     * @return Calculated color
     */
    static uint16_t calculateDistanceColor(uint16_t baseColor, float distance,
                                         float maxDistance, float intensity);

    /**
     * @brief Extract RGB components from RGB565 color
     * @param color RGB565 color
     * @param r Red component (0-31)
     * @param g Green component (0-63)
     * @param b Blue component (0-31)
     */
    static void extractRGB(uint16_t color, uint8_t& r, uint8_t& g, uint8_t& b);

    /**
     * @brief Pack RGB components into RGB565 color
     * @param r Red component (0-31)
     * @param g Green component (0-63)
     * @param b Blue component (0-31)
     * @return RGB565 color
     */
    static uint16_t packRGB(uint8_t r, uint8_t g, uint8_t b);

    /**
     * @brief Convert RGB888 to RGB565
     * @param r Red component (0-255)
     * @param g Green component (0-255)
     * @param b Blue component (0-255)
     * @return RGB565 color
     */
    static uint16_t rgb888to565(uint8_t r, uint8_t g, uint8_t b);

    /**
     * @brief Convert RGB565 to RGB888
     * @param color RGB565 color
     * @param r Red component (0-255)
     * @param g Green component (0-255)
     * @param b Blue component (0-255)
     */
    static void rgb565to888(uint16_t color, uint8_t& r, uint8_t& g, uint8_t& b);

    /**
     * @brief Create default drawing configuration
     * @return Default config
     */
    static DrawingConfig getDefaultDrawingConfig();

private:
    int screenWidth;                    // Screen width
    int screenHeight;                   // Screen height
    TFT_eSPI* lcd;                     // LCD display reference
    TFT_eSprite backBuffer;             // Back buffer sprite
    bool doubleBufferEnabled;           // Double buffering enabled

    DrawingConfig drawingConfig;        // Current drawing configuration
    std::vector<BatchOperation> batchOperations; // Batch operations
    bool batching;                      // Currently batching

    /**
     * @brief Execute batch operations
     */
    void executeBatch();

    /**
     * @brief Apply blend mode to colors
     * @param base Base color
     * @param blend Blend color
     * @return Result color
     */
    uint16_t applyBlendMode(uint16_t base, uint16_t blend);

    /**
     * @brief Draw Wu anti-aliased line algorithm
     * @param sprite Target sprite
     * @param x1 Start X
     * @param y1 Start Y
     * @param x2 End X
     * @param y2 End Y
     * @param color Line color
     * @param gamma Gamma correction
     */
    void drawWuLine(TFT_eSprite& sprite, float x1, float y1, float x2, float y2,
                   uint16_t color, float gamma = 1.0f);

    /**
     * @brief Plot anti-aliased pixel for Wu algorithm
     * @param sprite Target sprite
     * @param x Pixel X
     * @param y Pixel Y
     * @param color Pixel color
     * @param alpha Alpha value (0.0 to 1.0)
     */
    void plotAAPixel(TFT_eSprite& sprite, int x, int y, uint16_t color, float alpha);

    /**
     * @brief Draw circle using midpoint algorithm
     * @param sprite Target sprite
     * @param centerX Center X
     * @param centerY Center Y
     * @param radius Circle radius
     * @param color Circle color
     * @param filled Fill the circle
     */
    void drawCircleMidpoint(TFT_eSprite& sprite, int centerX, int centerY,
                           int radius, uint16_t color, bool filled);

    /**
     * @brief Calculate distance between two points
     * @param x1 First point X
     * @param y1 First point Y
     * @param x2 Second point X
     * @param y2 Second point Y
     * @return Distance
     */
    float getDistance(float x1, float y1, float x2, float y2);
};

#endif // RENDERING_UTILS_H