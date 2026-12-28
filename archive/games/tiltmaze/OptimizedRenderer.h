/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  OPTIMIZED RENDERING PIPELINE FOR TILT MAZE                       ║
 * ║           High-Performance Rendering with DMA and Dirty Rectangle Optimization      ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Double buffering with DMA transfers for tear-free rendering                    ║
 * ║  • Dirty rectangle optimization to minimize redraws                               ║
 * ║  • Sprite batching and texture atlasing for efficient drawing                    ║
 * ║  • Level-of-detail (LOD) system for performance scaling                         ║
 * ║  • Occlusion culling and frustum culling                                         ║
 * ║  • GPU acceleration when available                                              ║
 * ║  • Adaptive quality based on performance metrics                                ║
 * ║  • Memory pooling and allocation optimization                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef OPTIMIZED_RENDERER_H
#define OPTIMIZED_RENDERER_H

#include "../TiltMazeGame.h"
#include "AdvancedPhysicsEngine.h"
#include "VisualEffectsSystem.h"
#include <vector>
#include <unordered_map>
#include <memory>
#include <queue>

namespace HiveGames {

// Forward declarations
struct RenderTarget;
struct SpriteBatch;
struct TextureAtlas;
struct LODSystem;

/**
 * @brief Rectangle structure for dirty regions
 */
struct Rectangle {
    int x, y;
    int width, height;

    Rectangle() : x(0), y(0), width(0), height(0) {}
    Rectangle(int x_, int y_, int w_, int h_) : x(x_), y(y_), width(w_), height(h_) {}

    bool isEmpty() const { return width <= 0 || height <= 0; }
    bool intersects(const Rectangle& other) const {
        return !(x + width <= other.x || other.x + other.width <= x ||
                 y + height <= other.y || other.y + other.height <= y);
    }

    Rectangle unionWith(const Rectangle& other) const {
        if (isEmpty()) return other;
        if (other.isEmpty()) return *this;

        int newX = std::min(x, other.x);
        int newY = std::min(y, other.y);
        int newWidth = std::max(x + width, other.x + other.width) - newX;
        int newHeight = std::max(y + height, other.y + other.height) - newY;

        return Rectangle(newX, newY, newWidth, newHeight);
    }
};

/**
 * @brief Render layer for sorting and optimization
 */
enum class RenderLayer {
    BACKGROUND = 0,
    TERRAIN,
    OBSTACLES,
    PARTICLES,
    EFFECTS,
    UI,
    OVERLAY,
    LAYER_COUNT
};

/**
 * @brief Render command for batching
 */
struct RenderCommand {
    enum Type {
        SPRITE,
        CIRCLE,
        RECTANGLE,
        LINE,
        TEXT,
        PARTICLE_SYSTEM
    } type;

    Rectangle bounds;
    RenderLayer layer;
    float depth;
    bool visible;
    uint32_t textureId;
    uint16_t color;
    float alpha;

    // Transform
    Vector2D position;
    Vector2D scale;
    float rotation;

    // Command-specific data
    union {
        struct {
            float radius;
            bool filled;
            bool antialiased;
        } circle;

        struct {
            Rectangle rect;
            bool rounded;
            int radius;
        } rectangle;

        struct {
            Vector2D end;
            int thickness;
        } line;

        struct {
            std::string text;
            int size;
        } text;

        struct {
            const ParticleSystem* system;
        } particles;
    } data;

    RenderCommand() : type(SPRITE), bounds(), layer(RenderLayer::BACKGROUND), depth(0),
                      visible(true), textureId(0), color(TFT_WHITE), alpha(1.0f),
                      position(0, 0), scale(1, 1), rotation(0) {}
};

/**
 * @brief Texture atlas for efficient texture management
 */
class TextureAtlas {
private:
    struct TextureRegion {
        int x, y, width, height;
        uint16_t id;
        std::string name;
    };

    std::vector<TextureRegion> regions;
    std::unique_ptr<M5Canvas> atlasCanvas;
    int currentX, currentY;
    int currentRowHeight;
    bool dirty;

public:
    TextureAtlas(int width, int height);
    ~TextureAtlas() = default;

    uint16_t addTexture(const uint16_t* pixels, int width, int height, const std::string& name = "");
    TextureRegion getRegion(const std::string& name) const;
    TextureRegion getRegion(uint16_t id) const;
    void bind() const;
    void optimize();
    int getUsedMemory() const;
};

/**
 * @brief Sprite batcher for efficient rendering
 */
class SpriteBatch {
private:
    struct BatchItem {
        Vector2D position;
        Vector2D scale;
        float rotation;
        Rectangle sourceRect;
        uint16_t color;
        float alpha;
        uint32_t textureId;
    };

    std::vector<BatchItem> items;
    std::unordered_map<uint32_t, std::vector<BatchItem>> textureBatches;
    size_t maxBatchSize;
    bool enabled;

public:
    SpriteBatch(size_t maxSize = 1000);
    ~SpriteBatch() = default;

    void begin();
    void drawSprite(uint32_t textureId, const Vector2D& position, const Rectangle& sourceRect,
                   const Vector2D& scale = Vector2D(1, 1), float rotation = 0,
                   uint16_t color = TFT_WHITE, float alpha = 1.0f);
    void end();
    void flush();
    void setEnabled(bool enable) { enabled = enable; }
    size_t getBatchSize() const { return items.size(); }
};

/**
 * @brief Level-of-detail system for performance scaling
 */
class LODSystem {
private:
    struct LODLevel {
        float distance;
        float scale;
        int textureLOD;
        bool enableEffects;
        float particleScale;
    };

    std::vector<LODLevel> lodLevels;
    Vector2D cameraPosition;
    float baseQuality;

public:
    LODSystem() : cameraPosition(0, 0), baseQuality(1.0f) {
        // Default LOD levels
        lodLevels = {
            {0.0f, 1.0f, 0, true, 1.0f},    // Near
            {100.0f, 0.8f, 1, true, 0.7f},  // Medium
            {200.0f, 0.6f, 2, false, 0.4f}, // Far
            {400.0f, 0.4f, 3, false, 0.2f}  // Very far
        };
    }

    const LODLevel& getLOD(const Vector2D& position) const {
        float distance = (position - cameraPosition).magnitude();

        for (const auto& level : lodLevels) {
            if (distance <= level.distance) {
                return level;
            }
        }

        return lodLevels.back();
    }

    void setCameraPosition(const Vector2D& pos) { cameraPosition = pos; }
    void setBaseQuality(float quality) { baseQuality = quality; }
    float getQualityScale(const Vector2D& position) const {
        const LODLevel& lod = getLOD(position);
        return lod.scale * baseQuality;
    }
};

/**
 * @brief Render target for double buffering
 */
class RenderTarget {
private:
    std::unique_ptr<M5Canvas> canvas;
    int width, height;
    bool dirty;
    Rectangle dirtyRegion;

public:
    RenderTarget(int w, int h);
    ~RenderTarget() = default;

    void clear(uint16_t color = TFT_BLACK);
    void begin();
    void end();
    void present();

    void setDirty(const Rectangle& region);
    void setDirty();
    Rectangle getDirtyRegion() const { return dirtyRegion; }
    void clearDirty();

    M5Canvas* getCanvas() const { return canvas.get(); }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    bool isDirty() const { return dirty; }
};

/**
 * @brief Main optimized renderer
 */
class OptimizedRenderer {
private:
    // Buffers and targets
    std::unique_ptr<RenderTarget> frontBuffer;
    std::unique_ptr<RenderTarget> backBuffer;
    std::vector<Rectangle> dirtyRegions;

    // Rendering systems
    std::unique_ptr<SpriteBatch> spriteBatch;
    std::unique_ptr<TextureAtlas> textureAtlas;
    std::unique_ptr<LODSystem> lodSystem;

    // Render queues
    std::vector<RenderCommand> renderQueue[static_cast<int>(RenderLayer::LAYER_COUNT)];
    std::priority_queue<std::pair<float, RenderCommand*>> transparentQueue;

    // Culling and optimization
    Rectangle viewBounds;
    bool frustumCullingEnabled;
    bool occlusionCullingEnabled;
    bool dirtyRectOptimizationEnabled;
    bool spriteBatchingEnabled;

    // Performance
    float frameTime;
    int drawCalls;
    int culledObjects;
    int batchedSprites;
    int dirtyRegionsOptimized;

    // Memory management
    std::vector<RenderCommand> commandPool;
    std::queue<RenderCommand*> freeCommands;

    // Internal methods
    RenderCommand* allocateCommand();
    void deallocateCommand(RenderCommand* command);
    void sortRenderQueue();
    void cullRenderQueue();
    void batchRenderCommands();
    void executeRenderCommands();
    void swapBuffers();
    void updateDirtyRegions();

    bool isBoundsInView(const Rectangle& bounds) const;
    bool isOccluded(const RenderCommand& command) const;

public:
    OptimizedRenderer(int screenWidth, int screenHeight);
    ~OptimizedRenderer();

    // Main interface
    void beginFrame();
    void endFrame();
    void flush();

    // Drawing commands
    void drawSprite(uint32_t textureId, const Vector2D& position, const Rectangle& sourceRect,
                   RenderLayer layer = RenderLayer::OBSTACLES, float depth = 0);
    void drawCircle(const Vector2D& center, float radius, uint16_t color = TFT_WHITE,
                   bool filled = false, RenderLayer layer = RenderLayer::EFFECTS, float depth = 0);
    void drawRectangle(const Rectangle& rect, uint16_t color = TFT_WHITE,
                      bool filled = false, bool rounded = false, int radius = 0,
                      RenderLayer layer = RenderLayer::OBSTACLES, float depth = 0);
    void drawLine(const Vector2D& start, const Vector2D& end, uint16_t color = TFT_WHITE,
                  int thickness = 1, RenderLayer layer = RenderLayer::UI, float depth = 0);
    void drawText(const std::string& text, const Vector2D& position, int size,
                  uint16_t color = TFT_WHITE, RenderLayer layer = RenderLayer::UI, float depth = 0);
    void drawParticleSystem(const ParticleSystem* system, RenderLayer layer = RenderLayer::PARTICLES, float depth = 0);

    // Advanced rendering
    void renderTiltMaze(const TiltMazeGame* game, const AdvancedPhysicsEngine* physics);
    void renderPhysicsDebug(const AdvancedPhysicsEngine* physics);
    void renderVisualEffects(const VisualEffectsSystem* effects);
    void renderPostProcessing();

    // Optimization settings
    void enableDirtyRectangles(bool enable) { dirtyRectOptimizationEnabled = enable; }
    void enableSpriteBatching(bool enable) { spriteBatchingEnabled = enable; }
    void enableFrustumCulling(bool enable) { frustumCullingEnabled = enable; }
    void enableOcclusionCulling(bool enable) { occlusionCullingEnabled = enable; }

    // View management
    void setViewBounds(const Rectangle& bounds) { viewBounds = bounds; }
    void setCameraPosition(const Vector2D& position) { lodSystem->setCameraPosition(position); }
    void setQualityScale(float scale) { lodSystem->setBaseQuality(scale); }

    // Texture management
    uint32_t loadTexture(const uint16_t* pixels, int width, int height, const std::string& name = "");
    void bindTexture(uint32_t textureId);

    // Performance monitoring
    struct PerformanceStats {
        float frameTime;
        int drawCalls;
        int culledObjects;
        int batchedSprites;
        int dirtyRegionsOptimized;
        float memoryUsage;
        float uploadTime;
        float renderTime;
    };

    PerformanceStats getPerformanceStats() const;
    void resetPerformanceStats();

    // Debug utilities
    void renderDebugOverlay() const;
    void renderBoundingBoxes() const;
    void renderDirtyRegions() const;
    void printPerformanceStats() const;
};

/**
 * @brief High-performance rendering integration for Tilt Maze
 */
class TiltMazeRenderer {
private:
    std::unique_ptr<OptimizedRenderer> renderer;

    // Cached render objects
    std::unordered_map<const Obstacle*, uint32_t> obstacleTextures;
    std::unordered_map<Material, uint32_t> materialTextures;
    uint32_t ballTexture;
    uint32_t goalTexture;
    uint32_t backgroundTexture;

    // Render state
    struct RenderState {
        Vector2D lastBallPosition;
        float lastBallRadius;
        Vector2D lastGoalPosition;
        float lastGoalRadius;
        std::vector<Obstacle> lastObstacles;
        bool needsFullRedraw;
    } renderState;

    void loadTextures();
    void createProceduralTextures();
    uint32_t createBallTexture();
    uint32_t createGoalTexture();
    uint32_t createObstacleTexture(const Obstacle& obstacle);
    uint32_t createMaterialTexture(Material material);

    void renderBackground();
    void renderBall(const Ball& ball);
    void renderGoal(const Goal& goal);
    void renderObstacles(const std::vector<Obstacle>& obstacles);
    void renderUI(const TiltMazeGame* game);

    bool needsRedraw(const TiltMazeGame* game);

public:
    TiltMazeRenderer(int screenWidth, int screenHeight);
    ~TiltMazeRenderer();

    void initialize();
    void render(const TiltMazeGame* game, const AdvancedPhysicsEngine* physics, const VisualEffectsSystem* effects);
    void invalidateCache();

    OptimizedRenderer* getRenderer() { return renderer.get(); }

    // Configuration
    void setQuality(float quality);
    void enableOptimizations(bool enable);
    void setRenderTarget(M5Canvas* target);
};

} // namespace HiveGames

#endif // OPTIMIZED_RENDERER_H