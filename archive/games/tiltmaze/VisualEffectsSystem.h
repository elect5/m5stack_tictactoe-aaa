/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  ADVANCED VISUAL EFFECTS SYSTEM FOR TILT MAZE                    ║
 * ║              Physics-Based Particle Systems & Visual Feedback                       ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • GPU-accelerated particle rendering with sprite batching                       ║
 * ║  • Physics-based particle dynamics (forces, constraints, collisions)            ║
 * ║  • Advanced trail rendering with motion blur and fading                          ║
 * ║  • Impact effects with shockwaves and screen shake                               ║
 * ║  • Glow effects with additive blending and bloom simulation                     ║
 * ║  • Deformation effects and mesh distortion                                      ║
 * ║  • Temporal effects (slow motion, time distortion)                             ║
 * ║  • Procedural shaders and post-processing effects                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef VISUAL_EFFECTS_SYSTEM_H
#define VISUAL_EFFECTS_SYSTEM_H

#include "../TiltMazeGame.h"
#include <vector>
#include <deque>
#include <array>
#include <memory>
#include <unordered_map>

namespace HiveGames {

// Forward declarations
struct Particle;
struct ParticleSystem;
struct TrailRenderer;
struct EffectRenderer;
struct PostProcessor;

/**
 * @brief Visual effect types
 */
enum class EffectType {
    NONE,
    IMPACT_SPARKS,           // Sparks on collision
    EXPLOSION,              // Explosion effect
    SMOKE,                  // Smoke particles
    FIRE,                   // Fire effect
    MAGIC_GLOW,             // Magical glow
    TRAIL_MOTION_BLUR,      // Motion blur trail
    SHOCKWAVE,              // Shockwave effect
    SCREEN_SHAKE,           // Screen shake
    BLOOM,                  // Bloom effect
    MOTION_BLUR,            // Global motion blur
    COLOR_SHIFT,            // Color shift effect
    PARTICLE_BURST,         // Particle explosion
    RING_EXPLOSION,         // Ring-shaped explosion
    SPIRAL_SWIRL,           // Spiral swirl effect
    ELECTRIC_ARC,           // Electric arc effect
    LIQUID_SPLASH,          // Liquid splash
    DEFORMATION,            // Mesh deformation
    TEMPORAL_DISTORTION     // Time distortion effect
};

/**
 * @brief Blend modes for particle rendering
 */
enum class BlendMode {
    NORMAL,                 // Standard alpha blending
    ADDITIVE,               // Additive blending
    MULTIPLY,               // Multiply blending
    SCREEN,                 // Screen blending
    OVERLAY,                // Overlay blending
    SOFT_ADD,               // Soft additive
    ALPHA_ADD               // Alpha additive
};

/**
 * @brief Physics-based particle
 */
struct Particle {
    // Position and motion
    Vector2D position;             // Current position
    Vector2D velocity;             // Current velocity
    Vector2D acceleration;         // Current acceleration
    Vector2D oldPosition;          // Previous position for motion blur

    // Physics properties
    float mass;                   // Particle mass
    float radius;                  // Particle radius
    float damping;                 // Air resistance
    float restitution;             // Bounciness
    float friction;                // Friction coefficient
    bool affectedByGravity;        // Affected by gravity

    // Visual properties
    uint16_t color;                // Particle color
    uint16_t colorStart;           // Starting color
    uint16_t colorEnd;             // Ending color
    float size;                    // Current size
    float sizeStart;               // Starting size
    float sizeEnd;                 // Ending size
    float alpha;                   // Current alpha (0-1)
    float alphaStart;              // Starting alpha
    float alphaEnd;                // Ending alpha
    float rotation;                // Current rotation
    float rotationSpeed;           // Rotation speed

    // Lifetime
    float lifeTime;                // Current lifetime
    float maxLifeTime;             // Maximum lifetime
    float delayTime;               // Delay before activation

    // Texture and animation
    int textureIndex;              // Texture/sprite index
    int animationFrames;           // Number of animation frames
    float animationSpeed;          // Animation speed
    float currentFrame;            // Current animation frame

    // Physics constraints
    Vector2D forceAccumulator;     // Accumulated forces
    bool isStatic;                 // Static particle flag
    bool collidesWithWorld;        // World collision flag
    bool collidesWithParticles;    // Particle collision flag

    // Special effects
    bool leavesTrail;              // Leaves motion trail
    bool glowEffect;               // Glow effect
    bool pulsing;                  // Pulsing size effect
    float pulseFrequency;          // Pulse frequency
    float pulsePhase;              // Current pulse phase

    // Performance
    bool isVisible;                // Visibility flag
    bool isActive;                 // Active state
    uint32_t particleId;           // Unique identifier

    Particle() : position(0, 0), velocity(0, 0), acceleration(0, 0), oldPosition(0, 0),
                 mass(1.0f), radius(2.0f), damping(0.98f), restitution(0.5f),
                 friction(0.3f), affectedByGravity(true), color(TFT_WHITE), colorStart(TFT_WHITE),
                 colorEnd(TFT_WHITE), size(2.0f), sizeStart(2.0f), sizeEnd(1.0f),
                 alpha(1.0f), alphaStart(1.0f), alphaEnd(0.0f), rotation(0.0f),
                 rotationSpeed(0.0f), lifeTime(0.0f), maxLifeTime(1.0f), delayTime(0.0f),
                 textureIndex(0), animationFrames(1), animationSpeed(1.0f), currentFrame(0.0f),
                 forceAccumulator(0, 0), isStatic(false), collidesWithWorld(false),
                 collidesWithParticles(false), leavesTrail(false), glowEffect(false),
                 pulsing(false), pulseFrequency(1.0f), pulsePhase(0.0f), isVisible(true),
                 isActive(false), particleId(0) {}

    void applyForce(const Vector2D& force);
    void integrate(float dt);
    void updateLifetime(float dt);
    void updateVisuals(float dt);
    void updateAnimation(float dt);
    bool isAlive() const;
};

/**
 * @brief Emitter configuration
 */
struct EmitterConfig {
    Vector2D position;             // Emitter position
    Vector2D direction;            // Emission direction
    Vector2D spread;               // Spread angle (degrees)
    float emissionRate;            // Particles per second
    float burstCount;              // Particles per burst
    float particleLifetime;        // Particle lifetime
    float particleLifetimeVariance; // Lifetime variance

    // Particle properties
    Vector2D velocityRange;        // Min/max velocity
    Vector2D sizeRange;            // Min/max size
    Vector2D massRange;            // Min/max mass
    float dampingRange[2];         // Min/max damping
    float restitutionRange[2];     // Min/max restitution

    // Visual properties
    uint16_t colorStart;           // Starting color
    uint16_t colorEnd;             // Ending color
    bool randomColors;             // Random colors
    BlendMode blendMode;           // Rendering blend mode

    // Physics
    bool gravityAffected;          // Particles affected by gravity
    Vector2D gravity;              // Custom gravity vector
    bool worldCollisions;          // World collision enabled
    bool particleCollisions;       // Particle collision enabled

    // Special effects
    bool trailsEnabled;            // Motion trails
    bool glowEnabled;              // Glow effect
    bool pulsingEnabled;           // Pulsing effect
    bool textureAnimated;          // Animated textures

    EmitterConfig() : position(0, 0), direction(0, -1), spread(45, 45), emissionRate(10.0f),
                      burstCount(0), particleLifetime(2.0f), particleLifetimeVariance(0.5f),
                      velocityRange(-50, 50), sizeRange(1, 5), massRange(0.5f, 2.0f),
                      dampingRange{0.95f, 0.99f}, restitutionRange{0.3f, 0.7f},
                      colorStart(TFT_WHITE), colorEnd(TFT_BLACK), randomColors(false),
                      blendMode(BlendMode::ADDITIVE), gravityAffected(true), gravity(0, 100),
                      worldCollisions(false), particleCollisions(false), trailsEnabled(false),
                      glowEnabled(false), pulsingEnabled(false), textureAnimated(false) {}
};

/**
 * @brief Particle emitter
 */
class ParticleEmitter {
private:
    EmitterConfig config;
    std::vector<Particle> particles;
    float emissionTimer;
    float lifetime;
    bool isActive;
    bool isLooping;
    uint32_t nextParticleId;

public:
    ParticleEmitter(const EmitterConfig& config = EmitterConfig());
    virtual ~ParticleEmitter() = default;

    virtual void update(float dt);
    virtual void emit(int count = 1);
    virtual void burst();
    virtual void start();
    virtual void stop();
    virtual void reset();

    const std::vector<Particle>& getParticles() const { return particles; }
    std::vector<Particle>& getParticles() { return particles; }

    void setPosition(const Vector2D& pos) { config.position = pos; }
    void setDirection(const Vector2D& dir) { config.direction = dir; }
    void setActive(bool active) { isActive = active; }

    bool getActive() const { return isActive; }
    const EmitterConfig& getConfig() const { return config; }
};

/**
 * @brief Trail renderer for motion trails
 */
struct TrailPoint {
    Vector2D position;
    float alpha;
    float width;
    uint16_t color;
    uint32_t timestamp;

    TrailPoint() : position(0, 0), alpha(1.0f), width(2.0f), color(TFT_WHITE), timestamp(0) {}
    TrailPoint(const Vector2D& pos, float a, float w, uint16_t col)
        : position(pos), alpha(a), width(w), color(col), timestamp(millis()) {}
};

class TrailRenderer {
private:
    std::deque<TrailPoint> trailPoints;
    float maxTrailLength;           // Maximum trail length
    float fadeSpeed;                // Trail fade speed
    float minWidth;                 // Minimum trail width
    float maxWidth;                 // Maximum trail width
    uint16_t baseColor;             // Base trail color
    bool enableGlow;               // Glow effect

public:
    TrailRenderer(float maxLength = 50.0f, float fade = 2.0f,
                 float minW = 1.0f, float maxW = 5.0f,
                 uint16_t color = TFT_BLUE, bool glow = false);

    void addPoint(const Vector2D& position, float velocity = 0.0f);
    void update(float dt);
    void render() const;
    void clear();

    void setMaxLength(float length) { maxTrailLength = length; }
    void setBaseColor(uint16_t color) { baseColor = color; }
    void enableGlowEffect(bool enable) { enableGlow = enable; }
};

/**
 * @brief Shockwave effect
 */
struct Shockwave {
    Vector2D center;               // Shockwave center
    float radius;                  // Current radius
    float maxRadius;               // Maximum radius
    float speed;                   // Expansion speed
    float intensity;               // Shockwave intensity
    uint16_t color;                // Shockwave color
    float thickness;               // Wave thickness
    bool isActive;                 // Active state

    Shockwave() : center(0, 0), radius(0), maxRadius(100), speed(50), intensity(1.0f),
                 color(TFT_WHITE), thickness(5.0f), isActive(false) {}

    void start(const Vector2D& pos, float maxR, float spd, float intens);
    void update(float dt);
    void render() const;
};

/**
 * @brief Screen shake effect
 */
struct ScreenShake {
    Vector2D offset;               // Current shake offset
    Vector2D intensity;            // Shake intensity
    float duration;                // Shake duration
    float frequency;               // Shake frequency
    float decay;                   // Shake decay rate
    bool isActive;                 // Active state
    uint32_t seed;                 // Random seed

    ScreenShake() : offset(0, 0), intensity(0, 0), duration(0), frequency(10.0f),
                    decay(0.9f), isActive(false), seed(0) {}

    void start(const Vector2D& intens, float dur, float freq = 10.0f, float dec = 0.9f);
    void update(float dt);
    Vector2D getOffset() const { return offset; }
};

/**
 * @brief Glow effect renderer
 */
class GlowEffect {
private:
    struct GlowPoint {
        Vector2D position;
        float radius;
        uint16_t color;
        float intensity;
    };

    std::vector<GlowPoint> glowPoints;
    bool enabled;

public:
    GlowEffect() : enabled(true) {}

    void addGlow(const Vector2D& position, float radius, uint16_t color, float intensity = 1.0f);
    void clear();
    void render() const;
    void setEnabled(bool enable) { enabled = enable; }
};

/**
 * @brief Post-processing effects
 */
class PostProcessor {
private:
    struct Effect {
        EffectType type;
        float intensity;
        float duration;
        float timer;
        bool isActive;

        Effect() : type(EffectType::NONE), intensity(0), duration(0), timer(0), isActive(false) {}
        Effect(EffectType t, float intens, float dur) : type(t), intensity(intens), duration(dur), timer(0), isActive(true) {}
    };

    std::vector<Effect> activeEffects;
    bool bloomEnabled;
    float bloomIntensity;
    bool motionBlurEnabled;
    float motionBlurStrength;
    uint16_t colorOverlayColor;
    float colorOverlayAlpha;

public:
    PostProcessor() : bloomEnabled(false), bloomIntensity(1.0f), motionBlurEnabled(false),
                     motionBlurStrength(0.5f), colorOverlayColor(TFT_BLACK), colorOverlayAlpha(0.0f) {}

    void update(float dt);
    void render() const;

    void addEffect(EffectType type, float intensity, float duration);
    void enableBloom(bool enable, float intensity = 1.0f);
    void enableMotionBlur(bool enable, float strength = 0.5f);
    void setColorOverlay(uint16_t color, float alpha);
    void clearEffects();
};

/**
 * @brief Visual effects configuration
 */
struct VisualEffectsConfig {
    // Particle system settings
    int maxParticles;               // Maximum particles
    int maxEmitters;                // Maximum emitters
    float particleUpdateFrequency;  // Update frequency
    bool enableParticleCollisions;  // Particle collision
    bool enableWorldCollisions;     // World collision
    bool enableTextureBatching;     // Texture batching
    bool enableGPURendering;        // GPU acceleration

    // Trail settings
    int maxTrailPoints;             // Maximum trail points
    float trailFadeSpeed;           // Trail fade speed
    bool enableTrailGlow;           // Trail glow effect

    // Screen shake settings
    float maxShakeIntensity;        // Maximum shake intensity
    float shakeDecayRate;           // Shake decay rate

    // Performance settings
    bool enableLOD;                 // Level of detail
    float lodDistance;              // LOD distance
    bool enableFrustumCulling;       // Frustum culling
    bool enableOcclusion;           // Occlusion culling

    VisualEffectsConfig() : maxParticles(500), maxEmitters(20), particleUpdateFrequency(60.0f),
                            enableParticleCollisions(false), enableWorldCollisions(true),
                            enableTextureBatching(true), enableGPURendering(false),
                            maxTrailPoints(50), trailFadeSpeed(2.0f, enableTrailGlow(false),
                            maxShakeIntensity(10.0f), shakeDecayRate(0.9f),
                            enableLOD(true), lodDistance(100.0f, enableFrustumCulling(true),
                            enableOcclusion(false) {}
};

/**
 * @brief Main visual effects system
 */
class VisualEffectsSystem {
private:
    VisualEffectsConfig config;

    // Particle systems
    std::vector<std::unique_ptr<ParticleEmitter>> emitters;
    std::vector<Particle> globalParticles;
    std::unordered_map<EffectType, EmitterConfig> effectTemplates;

    // Trail system
    std::unique_ptr<TrailRenderer> ballTrail;
    std::unordered_map<uint32_t, std::unique_ptr<TrailRenderer>> objectTrails;

    // Screen effects
    Shockwave shockwave;
    ScreenShake screenShake;
    std::unique_ptr<GlowEffect> glowRenderer;
    std::unique_ptr<PostProcessor> postProcessor;

    // Performance tracking
    uint32_t frameCount;
    float averageFrameTime;
    int activeParticleCount;
    int activeEmitterCount;
    int renderedTrailPoints;

    // Memory management
    std::vector<Particle> particlePool;
    std::deque<int> freeParticleIds;

    // Internal methods
    void updateParticles(float dt);
    void updateEmitters(float dt);
    void updateTrails(float dt);
    void updateScreenEffects(float dt);
    void cullInvisibleParticles();
    void optimizeRendering();

    // Particle management
    Particle* allocateParticle();
    void deallocateParticle(Particle* particle);
    void createParticleTemplate(EffectType type, const EmitterConfig& config);

public:
    VisualEffectsSystem(const VisualEffectsConfig& config = VisualEffectsConfig());
    ~VisualEffectsSystem();

    // Main interface
    void update(float dt);
    void render();
    void reset();
    void cleanup();

    // Particle system management
    uint32_t createEmitter(const EmitterConfig& config);
    void destroyEmitter(uint32_t emitterId);
    void emitParticles(EffectType type, const Vector2D& position, int count = 10);
    void emitBurst(EffectType type, const Vector2D& position, int count = 50);
    void createExplosion(const Vector2D& position, float intensity = 1.0f);
    void createImpactEffect(const Vector2D& position, const Vector2D& normal, float intensity = 1.0f);

    // Trail management
    void addBallTrailPoint(const Vector2D& position, float velocity = 0.0f);
    void addObjectTrail(uint32_t objectId, const Vector2D& position, float velocity = 0.0f);
    void clearTrail(uint32_t objectId);
    void clearAllTrails();

    // Screen effects
    void triggerShockwave(const Vector2D& center, float radius, float intensity = 1.0f);
    void triggerScreenShake(const Vector2D& intensity, float duration);
    void addGlow(const Vector2D& position, float radius, uint16_t color, float intensity = 1.0f);
    void addPostEffect(EffectType type, float intensity, float duration);

    // Configuration
    void setConfig(const VisualEffectsConfig& newConfig);
    const VisualEffectsConfig& getConfig() const { return config; }

    // Performance monitoring
    struct PerformanceStats {
        float averageFrameTime;
        int totalParticles;
        int activeParticles;
        int activeEmitters;
        int trailPoints;
        uint32_t frameCount;
        float memoryUsage;
    };

    PerformanceStats getPerformanceStats() const;
    void resetPerformanceStats();

    // Debug utilities
    void debugRender() const;
    void debugPrintStats() const;
};

} // namespace HiveGames

#endif // VISUAL_EFFECTS_SYSTEM_H