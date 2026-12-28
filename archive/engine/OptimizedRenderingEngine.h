/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  OPTIMIZED RENDERING ENGINE                               ║
 * ║                     M5Stack AAA Game Engine                                ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Dirty rectangle tracking to minimize redraws                           ║
 * ║  • Advanced sprite batching for GPU-like performance                      ║
 * ║  • Hardware-accelerated rendering optimizations                           ║
 * ║  • Overdraw reduction and occlusion culling                              ║
 * ║  • Level-of-detail (LOD) rendering for distant objects                   ║
 * ║  • Precomputed graphics and texture atlasing                             ║
 * ║  • Display list recording for complex scenes                            ║
 * ║  • Pixel-perfect collision detection integration                         ║
 * ║  • Real-time rendering performance monitoring                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef OPTIMIZED_RENDERING_ENGINE_H
#define OPTIMIZED_RENDERING_ENGINE_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <functional>
#include "RenderingUtils.h"
#include "MemoryPoolManager.h"

/**
 * @brief Dirty rectangle region for partial screen updates
 */
struct DirtyRect {
    int x, y;               // Top-left corner
    int width, height;      // Rectangle dimensions
    unsigned long frame;    // Frame when marked dirty
    bool active;            // Is this rectangle active

    DirtyRect() : x(0), y(0), width(0), height(0), frame(0), active(false) {}
    DirtyRect(int px, int py, int w, int h, unsigned long f)
        : x(px), y(py), width(w), height(h), frame(f), active(true) {}

    bool intersects(const DirtyRect& other) const {
        return !(x + width <= other.x || other.x + other.width <= x ||
                 y + height <= other.y || other.y + other.height <= y);
    }

    void merge(const DirtyRect& other) {
        int newX = std::min(x, other.x);
        int newY = std::min(y, other.y);
        int newRight = std::max(x + width, other.x + other.width);
        int newBottom = std::max(y + height, other.y + other.height);

        x = newX;
        y = newY;
        width = newRight - newX;
        height = newBottom - newY;
    }

    int getArea() const { return width * height; }
};

/**
 * @brief Sprite batch operation for efficient rendering
 */
struct SpriteBatch {
    enum Type {
        BATCH_PIXEL,
        BATCH_LINE,
        BATCH_RECT,
        BATCH_CIRCLE,
        BATCH_TRIANGLE,
        BATCH_TEXT,
        BATCH_BITMAP,
        BATCH_SPRITE
    };

    Type type;
    uint16_t color;
    uint16_t secondaryColor;
    float opacity;
    bool filled;
    BlendMode blendMode;

    union {
        struct { int x, y; } pixel;
        struct { int x1, y1, x2, y2; float thickness; } line;
        struct { int x, y, width, height; } rect;
        struct { int x, y, radius; } circle;
        struct { int x1, y1, x2, y2, x3, y3; } triangle;
        struct { int x, y; const char* text; uint8_t size; } text;
        struct { int x, y; const uint16_t* bitmap; int w, h; } bitmap;
        struct { int x, y; int srcX, srcY; int srcW, srcH; const uint16_t* texture; } sprite;
    } data;

    SpriteBatch() : type(BATCH_PIXEL), color(0), secondaryColor(0), opacity(1.0f),
                   filled(false), blendMode(BLEND_NORMAL) {}
};

/**
 * @brief Level of detail configuration
 */
struct LODConfig {
    float distance;         // Distance threshold
    float scale;           // Scale factor at this distance
    bool enableEffects;    // Enable effects at this level
    int quality;           // Rendering quality (1-10)

    LODConfig() : distance(100.0f), scale(1.0f), enableEffects(true), quality(10) {}
    LODConfig(float d, float s, bool e, int q) : distance(d), scale(s), enableEffects(e), quality(q) {}
};

/**
 * @brief Render command for display lists
 */
struct RenderCommand {
    enum Type {
        CMD_CLEAR,
        CMD_DRAW_SPRITE,
        CMD_DRAW_TEXT,
        CMD_DRAW_SHAPE,
        CMD_APPLY_TRANSFORM,
        CMD_SET_CLIP_RECT,
        CMD_PUSH_STATE,
        CMD_POP_STATE
    };

    Type type;
    uint32_t data[8];      // Command-specific data
    void* ptrData;         // Pointer data (bitmaps, textures, etc.)

    RenderCommand() : type(CMD_CLEAR), ptrData(nullptr) {
        memset(data, 0, sizeof(data));
    }
};

/**
 * @brief Rendering performance statistics
 */
struct RenderingStats {
    int dirtyRects;                 // Number of dirty rectangles
    int mergedRects;                // Number of merged rectangles
    int culledObjects;              // Number of culled objects
    int batchOperations;            // Number of batch operations
    int drawCalls;                  // Number of actual draw calls
    float overdrawRatio;           // Screen overdraw ratio
    unsigned long renderTime;      // Total render time in microseconds
    unsigned long batchTime;       // Batch processing time
    unsigned long dirtyRectTime;   // Dirty rectangle processing time
    int pixelsDrawn;               // Total pixels drawn
    int pixelsSkipped;             // Pixels skipped through culling

    RenderingStats() : dirtyRects(0), mergedRects(0), culledObjects(0),
                      batchOperations(0), drawCalls(0), overdrawRatio(0.0f),
                      renderTime(0), batchTime(0), dirtyRectTime(0),
                      pixelsDrawn(0), pixelsSkipped(0) {}
};

/**
 * @brief Optimized rendering engine for M5Stack
 */
class OptimizedRenderingEngine {
public:
    /**
     * @brief Construct optimized rendering engine
     * @param width Screen width
     * @param height Screen height
     */
    OptimizedRenderingEngine(int width, int height);

    /**
     * @brief Initialize rendering engine
     * @param lcd LCD display reference
     * @return True if successful
     */
    bool initialize(TFT_eSPI& lcd);

    /**
     * @brief Begin frame rendering
     */
    void beginFrame();

    /**
     * @brief End frame rendering and display
     */
    void endFrame();

    /**
     * @brief Mark region as dirty (needs redrawing)
     * @param x X coordinate
     * @param y Y coordinate
     * @param width Width
     * @param height Height
     */
    void markDirty(int x, int y, int width, int height);

    /**
     * @brief Mark entire screen as dirty
     */
    void markAllDirty();

    /**
     * @brief Check if region is dirty
     * @param x X coordinate
     * @param y Y coordinate
     * @param width Width
     * @param height Height
     * @return True if region is dirty
     */
    bool isDirty(int x, int y, int width, int height) const;

    /**
     * @brief Begin sprite batching
     */
    void beginBatch();

    /**
     * @brief End sprite batching and execute all operations
     */
    void endBatch();

    /**
     * @brief Add pixel to batch
     * @param x X coordinate
     * @param y Y coordinate
     * @param color Pixel color
     */
    void batchDrawPixel(int x, int y, uint16_t color);

    /**
     * @brief Add line to batch
     * @param x1 Start X
     * @param y1 Start Y
     * @param x2 End X
     * @param y2 End Y
     * @param color Line color
     * @param thickness Line thickness
     */
    void batchDrawLine(int x1, int y1, int x2, int y2, uint16_t color, float thickness = 1.0f);

    /**
     * @brief Add rectangle to batch
     * @param x Position X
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
     * @brief Add text to batch
     * @param x X coordinate
     * @param y Y coordinate
     * @param text Text string
     * @param color Text color
     * @param size Text size
     */
    void batchDrawText(int x, int y, const char* text, uint16_t color, uint8_t size = 1);

    /**
     * @brief Add sprite to batch
     * @param x X coordinate
     * @param y Y coordinate
     * @param sprite Sprite data
     * @param width Sprite width
     * @param height Sprite height
     */
    void batchDrawSprite(int x, int y, const uint16_t* sprite, int width, int height);

    /**
     * @brief Set LOD configuration for object type
     * @param objectType Object type identifier
     * @param config LOD configuration
     */
    void setLODConfig(int objectType, const LODConfig& config);

    /**
     * @brief Get LOD configuration for object based on distance
     * @param objectType Object type
     * @param distance Distance from camera
     * @return LOD configuration
     */
    LODConfig getLODConfig(int objectType, float distance) const;

    /**
     * @brief Begin recording display list
     */
    void beginDisplayList();

    /**
     * @brief End recording display list
     * @return Display list ID
     */
    int endDisplayList();

    /**
     * @brief Execute recorded display list
     * @param listId Display list ID
     */
    void executeDisplayList(int listId);

    /**
     * @brief Clear display list
     * @param listId Display list ID
     */
    void clearDisplayList(int listId);

    /**
     * @brief Enable/disable occlusion culling
     * @param enabled Enable culling
     */
    void setOcclusionCulling(bool enabled);

    /**
     * @brief Set rendering quality
     * @param quality Quality level (1-10)
     */
    void setQuality(int quality);

    /**
     * @brief Get rendering statistics
     * @return Rendering statistics
     */
    const RenderingStats& getStats() const;

    /**
     * @brief Reset statistics
     */
    void resetStats();

    /**
     * @brief Get back buffer sprite
     * @return Reference to back buffer
     */
    TFT_eSprite& getBackBuffer();

    /**
     * @brief Optimize rendering based on performance stats
     */
    void optimize();

    /**
     * @brief Check if object is visible (occlusion culling)
     * @param x X coordinate
     * @param y Y coordinate
     * @param width Width
     * @param height Height
     * @return True if object is visible
     */
    bool isVisible(int x, int y, int width, int height) const;

    /**
     * @brief Create texture atlas from multiple sprites
     * @param sprites Array of sprite data
     * @param widths Array of sprite widths
     * @param heights Array of sprite heights
     * @param count Number of sprites
     * @return Texture atlas data
     */
    uint16_t* createTextureAtlas(const uint16_t** sprites, const int* widths, const int* heights, int count);

    /**
     * @brief Precompute common graphics
     */
    void precomputeGraphics();

private:
    int screenWidth, screenHeight;
    TFT_eSPI* lcd;
    TFT_eSprite backBuffer;
    RenderingUtils* renderingUtils;

    // Dirty rectangle tracking
    std::vector<DirtyRect> dirtyRects;
    std::vector<DirtyRect> mergedDirtyRects;
    unsigned long currentFrame;
    bool fullRedraw;

    // Sprite batching
    std::vector<SpriteBatch> batchOperations;
    bool batching;

    // LOD system
    std::vector<LODConfig> lodConfigs;
    int maxLODLevels;

    // Display lists
    std::vector<RenderCommand> currentDisplayList;
    std::vector<std::vector<RenderCommand>> displayLists;
    bool recordingDisplayList;

    // Culling and optimization
    bool occlusionCulling;
    int currentQuality;
    std::vector<bool> visibilityCache; // Simple visibility cache

    // Performance tracking
    RenderingStats stats;
    unsigned long frameStartTime;

    // Memory management
    MemoryPoolManager* memoryPoolManager;

    /**
     * @brief Process and merge dirty rectangles
     */
    void processDirtyRects();

    /**
     * @brief Execute all batch operations
     */
    void executeBatchOperations();

    /**
     * @brief Optimize batch operations (group by type, etc.)
     */
    void optimizeBatchOperations();

    /**
     * @brief Clamp rectangle to screen bounds
     * @param rect Rectangle to clamp
     */
    void clampToScreen(DirtyRect& rect) const;

    /**
     * @brief Calculate overdraw for statistics
     */
    void calculateOverdraw();

    /**
     * @brief Clear regions marked as dirty
     */
    void clearDirtyRegions();

    /**
     * @brief Update visibility cache
     */
    void updateVisibilityCache();

    /**
     * @brief Check if two rectangles overlap
     */
    bool rectanglesOverlap(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2) const;
};

/**
 * @brief Smart render target for automatic dirty tracking
 */
class SmartRenderTarget {
public:
    SmartRenderTarget(OptimizedRenderingEngine& engine, int x, int y, int width, int height)
        : engine(engine), x(x), y(y), width(width), height(height) {
        engine.markDirty(x, y, width, height);
    }

    ~SmartRenderTarget() {
        // Automatic cleanup if needed
    }

    void update() {
        engine.markDirty(x, y, width, height);
    }

private:
    OptimizedRenderingEngine& engine;
    int x, y, width, height;
};

#endif // OPTIMIZED_RENDERING_ENGINE_H