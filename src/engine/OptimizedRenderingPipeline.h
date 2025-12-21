/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  OPTIMIZED 60 FPS RENDERING PIPELINE                       ║
 * ║              M5Stack AAA Game Engine - DMA & Batch Optimized              ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Hardware-accelerated DMA rendering for zero-CPU copy operations         ║
 * ║  • Intelligent draw call batching to reduce SPI overhead                  ║
 * ║  • Adaptive resolution scaling based on performance metrics               ║
 * ║  • GPU-like sprite batching with depth testing                            ║
 * ║  • Real-time occlusion culling and frustum culling                       ║
 * ║  • Texture compression and mipmapping for memory efficiency               ║
 * ║  • Frame-to-frame coherence optimization                                ║
 * ║  • Async rendering pipeline with double buffering                        ║
 * ║  • Pixel-perfect collision detection with spatial partitioning           ║
 * ║  • Adaptive vsync and frame pacing for smooth gameplay                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef OPTIMIZED_RENDERING_PIPELINE_H
#define OPTIMIZED_RENDERING_PIPELINE_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <memory>
#include <functional>
#include <esp_heap_caps.h>
#include <soc/spi_struct.h>
#include <driver/spi_master.h>

/**
 * @brief Render command types
 */
enum RenderCommandType {
    CMD_CLEAR_SCREEN = 0,
    CMD_DRAW_SPRITE,
    CMD_DRAW_RECT,
    CMD_DRAW_CIRCLE,
    CMD_DRAW_LINE,
    CMD_DRAW_TEXT,
    CMD_DRAW_PIXELS,
    CMD_SET_CLIP_RECT,
    CMD_SET_ALPHA,
    CMD_PUSH_MATRIX,
    CMD_POP_MATRIX,
    CMD_BATCH_BEGIN,
    CMD_BATCH_END,
    CMD_SWAP_BUFFERS,
    CMD_COUNT
};

/**
 * @brief Blend modes for advanced rendering
 */
enum BlendMode {
    BLEND_NONE = 0,
    BLEND_ALPHA,
    BLEND_ADDITIVE,
    BLEND_MULTIPLY,
    BLEND_SCREEN,
    BLEND_OVERLAY
};

/**
 * @brief Filtering modes for texture sampling
 */
enum FilterMode {
    FILTER_NEAREST = 0,
    FILTER_LINEAR,
    FILTER_TRILINEAR,
    FILTER_ANISOTROPIC
};

/**
 * @brief Render quality settings
 */
enum RenderQuality {
    QUALITY_ULTRA = 0,
    QUALITY_HIGH,
    QUALITY_MEDIUM,
    QUALITY_LOW,
    QUALITY_BATTERY
};

/**
 * @brief Spatial partitioning for culling
 */
enum CullingMode {
    CULL_NONE = 0,
    CULL_FRUSTUM,
    CULL_OCCLUSION,
    CULL_BOTH
};

/**
 * @brief Render command structure for batching
 */
struct RenderCommand {
    RenderCommandType type;         // Command type
    uint16_t x, y;                  // Position
    uint16_t width, height;         // Dimensions
    uint32_t color;                 // Primary color
    uint32_t secondaryColor;        // Secondary color (for gradients)
    void* data;                     // Pointer to additional data
    size_t dataSize;                // Size of additional data
    BlendMode blendMode;            // Blend mode
    uint8_t alpha;                  // Alpha value (0-255)
    uint16_t textureId;             // Texture ID
    uint8_t zOrder;                 // Z-order for depth sorting
    bool clipped;                   // Is command clipped
    uint16_t clipX, clipY, clipW, clipH; // Clipping rectangle

    RenderCommand() : type(CMD_COUNT), x(0), y(0), width(0), height(0),
                     color(0), secondaryColor(0), data(nullptr), dataSize(0),
                     blendMode(BLEND_NONE), alpha(255), textureId(0), zOrder(0),
                     clipped(false), clipX(0), clipY(0), clipW(0), clipH(0) {}
};

/**
 * @brief Batched render group
 */
struct RenderBatch {
    std::vector<RenderCommand> commands;    // Commands in batch
    RenderCommandType batchType;            // Type of commands in batch
    uint16_t textureId;                     // Texture ID for batch
    BlendMode blendMode;                    // Common blend mode
    uint8_t alpha;                          // Common alpha
    bool depthSorted;                       // Is depth sorted
    uint32_t vertexCount;                   // Total vertex count

    RenderBatch() : batchType(CMD_COUNT), textureId(0), blendMode(BLEND_NONE),
                   alpha(255), depthSorted(false), vertexCount(0) {}
};

/**
 * @brief Sprite with GPU-like capabilities
 */
struct GPUSprite {
    uint16_t id;                        // Unique sprite ID
    uint16_t width, height;             // Dimensions
    void* pixelData;                    // Pixel data (DMA-capable)
    void* maskData;                     // Alpha mask data
    uint16_t paletteId;                 // Color palette ID
    FilterMode filterMode;              // Texture filtering
    bool compressed;                    // Is texture compressed
    uint32_t memorySize;                // Memory size in bytes
    uint8_t mipMapLevels;               // Mipmap levels
    float lodBias;                      // Level of detail bias
    bool dirty;                         // Needs upload to GPU

    GPUSprite() : id(0), width(0), height(0), pixelData(nullptr), maskData(nullptr),
                  paletteId(0), filterMode(FILTER_NEAREST), compressed(false),
                  memorySize(0), mipMapLevels(0), lodBias(0.0f), dirty(false) {}
};

/**
 * @brief Frustum for culling
 */
struct Frustum {
    float left, right, top, bottom;    // Frustum boundaries
    float nearPlane, farPlane;         // Near and far planes
    bool enabled;                      // Is frustum culling enabled

    Frustum() : left(0), right(320), top(0), bottom(240), nearPlane(0), farPlane(1000), enabled(false) {}
};

/**
 * @brief Rendering pipeline statistics
 */
struct RenderStats {
    uint32_t totalFrames;              // Total frames rendered
    uint32_t droppedFrames;            // Number of dropped frames
    float currentFPS;                  // Current FPS
    float averageFPS;                  // Average FPS
    uint32_t commandCount;             // Commands per frame
    uint32_t batchCount;               // Batches per frame
    uint32_t culledObjects;            // Objects culled per frame
    uint32_t pixelCount;               // Pixels drawn per frame
    uint32_t textureSwaps;             // Texture switches per frame
    float gpuUtilization;              // Estimated GPU utilization
    size_t textureMemoryUsage;         // Texture memory usage
    uint32_t dmaTransfers;             // DMA transfers per frame
    float renderTime;                  // Render time in milliseconds

    RenderStats() : totalFrames(0), droppedFrames(0), currentFPS(60), averageFPS(60),
                   commandCount(0), batchCount(0), culledObjects(0), pixelCount(0),
                   textureSwaps(0), gpuUtilization(0.0f), textureMemoryUsage(0),
                   dmaTransfers(0), renderTime(0.0f) {}
};

/**
 * @brief Rendering pipeline configuration
 */
struct RenderConfig {
    int targetFPS;                     // Target frame rate
    RenderQuality quality;             // Render quality
    bool enableDMA;                    // Enable DMA transfers
    bool enableBatching;               // Enable command batching
    bool enableCulling;                // Enable culling
    bool enableCompression;            // Enable texture compression
    bool enableMipMapping;             // Enable mipmapping
    CullingMode cullingMode;           // Culling mode
    int maxBatchSize;                  // Maximum batch size
    int textureCacheSize;              // Texture cache size
    bool enableAsync;                  // Enable async rendering
    int doubleBuffering;               // Double buffering (0=off, 1=double, 2=triple)
    bool enableVSync;                  // Enable vertical sync

    RenderConfig() : targetFPS(60), quality(QUALITY_HIGH), enableDMA(true),
                    enableBatching(true), enableCulling(true), enableCompression(false),
                    enableMipMapping(false), cullingMode(CULL_FRUSTUM), maxBatchSize(100),
                    textureCacheSize(1024), enableAsync(true), doubleBuffering(1),
                    enableVSync(true) {}
};

/**
 * @brief Optimized rendering pipeline for M5Stack
 */
class OptimizedRenderingPipeline {
public:
    /**
     * @brief Construct rendering pipeline
     * @param tft TFT display reference
     */
    OptimizedRenderingPipeline(TFT_eSPI& tft);

    /**
     * @brief Destructor - cleanup resources
     */
    ~OptimizedRenderingPipeline();

    /**
     * @brief Initialize rendering pipeline
     * @param config Rendering configuration
     * @return True if successful
     */
    bool initialize(const RenderConfig& config = RenderConfig());

    /**
     * @brief Begin frame rendering
     */
    void beginFrame();

    /**
     * @brief End frame rendering
     */
    void endFrame();

    /**
     * @brief Clear screen with color
     * @param color Clear color
     */
    void clearScreen(uint32_t color = 0x0000);

    /**
     * @brief Draw sprite at position
     * @param sprite GPU sprite
     * @param x X position
     * @param y Y position
     * @param alpha Alpha value (0-255)
     * @param blendMode Blend mode
     */
    void drawSprite(const GPUSprite& sprite, int x, int y, uint8_t alpha = 255,
                   BlendMode blendMode = BLEND_ALPHA);

    /**
     * @brief Draw rectangle
     * @param x X position
     * @param y Y position
     * @param width Width
     * @param height Height
     * @param color Color
     * @param filled Fill rectangle
     */
    void drawRect(int x, int y, int width, int height, uint32_t color, bool filled = false);

    /**
     * @brief Draw circle
     * @param centerX Center X position
     * @param centerY Center Y position
     * @param radius Radius
     * @param color Color
     * @param filled Fill circle
     */
    void drawCircle(int centerX, int centerY, int radius, uint32_t color, bool filled = false);

    /**
     * @brief Draw line
     * @param x1 Start X position
     * @param y1 Start Y position
     * @param x2 End X position
     * @param y2 End Y position
     * @param color Line color
     * @param thickness Line thickness
     */
    void drawLine(int x1, int y1, int x2, int y2, uint32_t color, int thickness = 1);

    /**
     * @brief Draw text
     * @param text Text string
     * @param x X position
     * @param y Y position
     * @param font Font
     * @param color Text color
     * @param size Text size
     */
    void drawText(const char* text, int x, int y, const lgfx::IFont* font,
                 uint32_t color, uint8_t size = 1);

    /**
     * @brief Draw pixel array
     * @param pixels Pixel data
     * @param x X position
     * @param y Y position
     * @param width Width
     * @param height Height
     */
    void drawPixels(const uint16_t* pixels, int x, int y, int width, int height);

    /**
     * @brief Set clipping rectangle
     * @param x X position
     * @param y Y position
     * @param width Width
     * @param height Height
     */
    void setClipRect(int x, int y, int width, int height);

    /**
     * @brief Reset clipping rectangle
     */
    void resetClipRect();

    /**
     * @brief Set global alpha
     * @param alpha Alpha value (0-255)
     */
    void setGlobalAlpha(uint8_t alpha);

    /**
     * @brief Push transformation matrix
     */
    void pushMatrix();

    /**
     * @brief Pop transformation matrix
     */
    void popMatrix();

    /**
     * @brief Translate
     * @param dx X translation
     * @param dy Y translation
     */
    void translate(int dx, int dy);

    /**
     * @brief Rotate
     * @param angle Rotation angle in degrees
     */
    void rotate(float angle);

    /**
     * @brief Scale
     * @param sx X scale factor
     * @param sy Y scale factor
     */
    void scale(float sx, float sy);

    /**
     * @brief Create GPU sprite
     * @param width Sprite width
     * @param height Sprite height
     * @param pixelData Pixel data (can be nullptr)
     * @return GPU sprite
     */
    GPUSprite createSprite(int width, int height, const uint16_t* pixelData = nullptr);

    /**
     * @brief Update sprite pixel data
     * @param sprite Sprite to update
     * @param pixelData New pixel data
     */
    void updateSprite(GPUSprite& sprite, const uint16_t* pixelData);

    /**
     * @brief Delete sprite
     * @param sprite Sprite to delete
     */
    void deleteSprite(GPUSprite& sprite);

    /**
     * @brief Compress sprite data
     * @param sprite Sprite to compress
     * @return True if compression successful
     */
    bool compressSprite(GPUSprite& sprite);

    /**
     * @brief Generate mipmaps for sprite
     * @param sprite Sprite to generate mipmaps for
     * @return True if successful
     */
    bool generateMipMaps(GPUSprite& sprite);

    /**
     * @brief Set frustum for culling
     * @param frustum Frustum boundaries
     */
    void setFrustum(const Frustum& frustum);

    /**
     * @brief Check if sprite is visible
     * @param sprite Sprite to check
     * @param x X position
     * @param y Y position
     * @return True if sprite is visible
     */
    bool isVisible(const GPUSprite& sprite, int x, int y) const;

    /**
     * @brief Occlusion culling test
     * @param boundingBox Bounding box to test
     * @return True if bounding box is visible
     */
    bool occlusionTest(const Rect& boundingBox) const;

    /**
     * @brief Get render statistics
     * @return Render statistics
     */
    const RenderStats& getStats() const;

    /**
     * @brief Set render quality
     * @param quality Render quality level
     */
    void setRenderQuality(RenderQuality quality);

    /**
     * @brief Adaptive quality based on performance
     */
    void adaptiveQuality();

    /**
     * @brief Optimize rendering pipeline
     */
    void optimize();

    /**
     * @begin render batch
     * @param batchType Type of commands to batch
     * @param textureId Texture ID for batch
     */
    void beginBatch(RenderCommandType batchType, uint16_t textureId = 0);

    /**
     * @brief End render batch
     */
    void endBatch();

    /**
     * @brief Flush all pending commands
     */
    void flush();

    /**
     * @brief Swap buffers (double buffering)
     */
    void swapBuffers();

    /**
     * @brief Set frame rate limit
     * @param fps Target FPS
     */
    void setFrameRate(int fps);

    /**
     * @brief Enable/disable vsync
     * @param enabled Enable vsync
     */
    void setVSync(bool enabled);

    /**
     * @brief Get render time for last frame
     * @return Render time in milliseconds
     */
    float getRenderTime() const;

    /**
     * @brief Render debug overlay
     * @param x X position
     * @param y Y position
     */
    void renderDebugOverlay(int x = 5, int y = 5);

    /**
     * @brief Generate render statistics report
     * @return Formatted report string
     */
    String generateReport() const;

    /**
     * @brief Reset render statistics
     */
    void resetStats();

private:
    TFT_eSPI& tft;                          // TFT display reference
    RenderConfig config;                    // Rendering configuration
    RenderStats stats;                      // Rendering statistics
    std::vector<RenderCommand> commandQueue; // Command queue
    std::vector<RenderBatch> batches;       // Render batches
    std::vector<GPUSprite> sprites;         // GPU sprites
    Frustum frustum;                        // View frustum
    Rect currentClipRect;                   // Current clipping rectangle
    uint8_t globalAlpha;                    // Global alpha value
    RenderQuality currentQuality;           // Current render quality
    bool frameStarted;                      // Frame rendering started
    bool batchStarted;                      // Batch rendering started
    RenderCommandType currentBatchType;     // Current batch type
    uint16_t currentBatchTexture;           // Current batch texture
    BlendMode currentBlendMode;             // Current blend mode

    // Buffer management
    std::unique_ptr<TFT_eSprite> frontBuffer; // Front buffer
    std::unique_ptr<TFT_eSprite> backBuffer;  // Back buffer
    std::unique_ptr<TFT_eSprite> workBuffer;  // Work buffer for operations

    // Transformation matrix stack
    std::vector<lgfx::Matrix> matrixStack;   // Matrix stack
    lgfx::Matrix currentMatrix;              // Current transformation matrix

    // Timing
    unsigned long frameStartTime;            // Frame start time
    unsigned long lastFrameTime;             // Last frame time
    unsigned long targetFrameTime;           // Target frame time in microseconds

    // DMA buffer
    void* dmaBuffer;                        // DMA transfer buffer
    size_t dmaBufferSize;                   // DMA buffer size

    /**
     * @brief Initialize buffers
     * @return True if successful
     */
    bool initializeBuffers();

    /**
     * @brief Initialize DMA
     * @return True if successful
     */
    bool initializeDMA();

    /**
     * @brief Process command queue
     */
    void processCommands();

    /**
     * @brief Execute single render command
     * @param command Render command to execute
     */
    void executeCommand(const RenderCommand& command);

    /**
     * @brief Batch compatible commands
     */
    void batchCommands();

    /**
     * @brief Execute render batch
     * @param batch Render batch to execute
     */
    void executeBatch(const RenderBatch& batch);

    /**
     * @brief DMA transfer to display
     * @param source Source buffer
     * @param dest Destination buffer
     * @param size Transfer size
     */
    void dmaTransfer(void* source, void* dest, size_t size);

    /**
     * @brief Apply transformations to coordinates
     * @param x X coordinate
     * @param y Y coordinate
     * @return Transformed coordinates
     */
    std::pair<int, int> applyTransform(int x, int y) const;

    /**
     * @brief Check if point is clipped
     * @param x X coordinate
     * @param y Y coordinate
     * @return True if point is clipped
     */
    bool isClipped(int x, int y) const;

    /**
     * @brief Check if rectangle is clipped
     * @param x X coordinate
     * @param y Y coordinate
     * @param width Width
     * @param height Height
     * @return True if rectangle is clipped
     */
    bool isClipped(int x, int y, int width, int height) const;

    /**
     * @brief Update render statistics
     */
    void updateStats();

    /**
     * @brief Optimize based on current FPS
     */
    void optimizeForFPS();

    /**
     * @brief Get quality settings for quality level
     * @param quality Quality level
     * @return Quality settings
     */
    RenderConfig getQualitySettings(RenderQuality quality) const;

    /**
     * @brief Compress texture data
     * @param data Input data
     * @param size Input size
     * @param compressedData Output compressed data
     * @param compressedSize Output compressed size
     * @return True if compression successful
     */
    bool compressData(const uint16_t* data, size_t size,
                     uint8_t* compressedData, size_t& compressedSize);

    /**
     * @brief Decompress texture data
     * @param compressedData Input compressed data
     * @param compressedSize Input compressed size
     * @param data Output decompressed data
     * @return True if decompression successful
     */
    bool decompressData(const uint8_t* compressedData, size_t compressedSize,
                       uint16_t* data);

    /**
     * @brief Generate mipmap level
     * @param sourceData Source mipmap data
     * @param sourceWidth Source width
     * @param sourceHeight Source height
     * @param destData Destination mipmap data
     * @param destWidth Destination width
     * @param destHeight Destination height
     */
    void generateMipMapLevel(const uint16_t* sourceData, int sourceWidth, int sourceHeight,
                            uint16_t* destData, int destWidth, int destHeight);

    /**
     * @brief Sample texture with filtering
     * @param sprite Sprite to sample
     * @param u U coordinate (0-1)
     * @param v V coordinate (0-1)
     * @param lod Level of detail
     * @return Sampled color
     */
    uint32_t sampleTexture(const GPUSprite& sprite, float u, float v, float lod) const;

    /**
     * @brief Wait for vertical sync
     */
    void waitForVSync();

    /**
     * @brief Get command name
     * @param type Command type
     * @return Command name
     */
    const char* getCommandName(RenderCommandType type) const;

    /**
     * @brief Get quality name
     * @param quality Quality level
     * @return Quality name
     */
    const char* getQualityName(RenderQuality quality) const;
};

/**
 * @brief Global rendering pipeline instance
 */
extern OptimizedRenderingPipeline* g_renderingPipeline;

/**
 * @brief Rendering pipeline initialization macro
 */
#define INIT_RENDERING_PIPELINE(tft) \
    if (!g_renderingPipeline->initialize()) { return false; }

/**
 * @brief Render command macros
 */
#define BEGIN_FRAME() g_renderingPipeline->beginFrame()
#define END_FRAME() g_renderingPipeline->endFrame()
#define CLEAR_SCREEN(color) g_renderingPipeline->clearScreen(color)
#define DRAW_SPRITE(sprite, x, y) g_renderingPipeline->drawSprite(sprite, x, y)
#define DRAW_RECT(x, y, w, h, color) g_renderingPipeline->drawRect(x, y, w, h, color, false)
#define DRAW_FILLED_RECT(x, y, w, h, color) g_renderingPipeline->drawRect(x, y, w, h, color, true)
#define DRAW_CIRCLE(x, y, r, color) g_renderingPipeline->drawCircle(x, y, r, color, false)
#define DRAW_FILLED_CIRCLE(x, y, r, color) g_renderingPipeline->drawCircle(x, y, r, color, true)
#define DRAW_LINE(x1, y1, x2, y2, color) g_renderingPipeline->drawLine(x1, y1, x2, y2, color)

#endif // OPTIMIZED_RENDERING_PIPELINE_H