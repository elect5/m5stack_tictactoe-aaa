/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  OPTIMIZED PARTICLE SYSTEM                                 ║
 * ║                     M5Stack AAA Game Engine                                ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Zero-allocation particle system with memory pools                       ║
 * ║  • Frustum culling and LOD for distant particles                         ║
 * ║  • SIMD-optimized particle physics                                        ║
 * ║  • Batch rendering with GPU-like efficiency                              ║
 * ║  • Particle collision detection and response                             ║
 * ║  • Advanced particle behaviors and emitters                             ║
 * ║  • Dynamic quality adjustment based on performance                      ║
 * ║  • Particle recycling and object pooling                                ║
 * ║  • GPU-style vertex buffer simulation                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef OPTIMIZED_PARTICLE_SYSTEM_H
#define OPTIMIZED_PARTICLE_SYSTEM_H

#include <Arduino.h>
#include <M5Core2.h>
#include "ParticleSystem.h"
#include "MemoryPoolManager.h"
#include "CPUSystemOptimizer.h"
#include "OptimizedRenderingEngine.h"

/**
 * @brief Optimized particle with advanced properties
 */
struct OptimizedParticle {
    FixedPoint x, y;              // Position using fixed-point math
    FixedPoint vx, vy;            // Velocity using fixed-point math
    FixedPoint ax, ay;            // Acceleration
    FixedPoint life;              // Current life (0.0 to 1.0)
    FixedPoint maxLife;           // Maximum life duration
    FixedPoint size;              // Current size
    FixedPoint maxSize;           // Maximum size
    FixedPoint rotation;          // Current rotation angle
    FixedPoint rotationSpeed;     // Rotation speed
    uint16_t color;              // RGB565 color
    uint16_t endColor;           // End color for interpolation
    uint8_t type;                // Particle type
    uint8_t flags;               // Particle flags
    uint16_t textureId;          // Texture ID (if applicable)
    float distance;              // Distance from camera for LOD
    bool visible;                // Is particle visible (culling)
    bool active;                 // Is particle active
    uint32_t id;                 // Unique particle ID

    // Particle flags
    enum {
        FLAG_GRAVITY = 0x01,
        FLAG_COLLISION = 0x02,
        FLAG_FADE = 0x04,
        FLAG_ROTATE = 0x08,
        FLAG_TEXTURED = 0x10,
        FLAG_GLOW = 0x20,
        FLAG_TRAIL = 0x40
    };

    OptimizedParticle() : x(0), y(0), vx(0), vy(0), ax(0), ay(0), life(0), maxLife(1),
                        size(1), maxSize(1), rotation(0), rotationSpeed(0), color(0xFFFF),
                        endColor(0xFFFF), type(0), flags(0), textureId(0), distance(0),
                        visible(true), active(false), id(0) {}
};

/**
 * @brief Particle emitter configuration
 */
struct ParticleEmitter {
    FixedPoint x, y;              // Emitter position
    FixedPoint vx, vy;            // Emitter velocity
    FixedPoint angle;             // Emission angle
    FixedPoint spread;            // Spread angle
    FixedPoint rate;              // Emission rate (particles per second)
    FixedPoint life;              // Emitter life (-1 = infinite)
    uint16_t color;              // Particle color
    uint16_t endColor;           // End color
    FixedPoint minSize;           // Minimum particle size
    FixedPoint maxSize;           // Maximum particle size
    FixedPoint minSpeed;          // Minimum particle speed
    FixedPoint maxSpeed;          // Maximum particle speed
    FixedPoint gravity;           // Gravity effect
    FixedPoint fadeRate;          // Fade rate
    uint8_t type;                // Particle type
    uint8_t flags;                // Emitter flags
    uint16_t textureId;          // Texture ID
    uint32_t id;                 // Unique emitter ID
    bool active;                 // Is emitter active
    float emissionAccumulator;   // Accumulator for fractional emissions

    // Emitter flags
    enum {
        EMITTER_CONTINUOUS = 0x01,
        EMITTER_BURST = 0x02,
        EMITTER_FOLLOW_MOUSE = 0x04,
        EMITTER_RANDOM_COLOR = 0x08,
        EMITTER_SHAPE_CIRCLE = 0x10,
        EMITTER_SHAPE_LINE = 0x20,
        EMITTER_SHAPE_POINT = 0x40
    };

    ParticleEmitter() : x(0), y(0), vx(0), vy(0), angle(0), spread(3.14159f), rate(10),
                      life(-1), color(0xFFFF), endColor(0xFFFF), minSize(1), maxSize(3),
                      minSpeed(1), maxSpeed(3), gravity(0.5f), fadeRate(1.0f), type(0),
                      flags(EMITTER_CONTINUOUS), textureId(0), id(0), active(false),
                      emissionAccumulator(0.0f) {}
};

/**
 * @brief Particle system performance statistics
 */
struct ParticleSystemStats {
    int activeParticles;          // Number of active particles
    int activeEmitters;           // Number of active emitters
    int particlesRendered;        // Particles rendered this frame
    int particlesCulled;          // Particles culled this frame
    float averageLifeTime;        // Average particle lifetime
    float emissionRate;           // Current emission rate
    unsigned long updateTime;     // Update time in microseconds
    unsigned long renderTime;     // Render time in microseconds
    int poolHits;                 // Memory pool hits
    int poolMisses;               // Memory pool misses
    float lodLevel;               // Current LOD level
    int qualityLevel;             // Current quality level

    ParticleSystemStats() : activeParticles(0), activeEmitters(0), particlesRendered(0),
                           particlesCulled(0), averageLifeTime(1.0f), emissionRate(0.0f),
                           updateTime(0), renderTime(0), poolHits(0), poolMisses(0),
                           lodLevel(1.0f), qualityLevel(10) {}
};

/**
 * @brief Advanced optimized particle system
 */
class OptimizedParticleSystem {
public:
    /**
     * @brief Construct optimized particle system
     * @param maxParticles Maximum number of particles
     */
    OptimizedParticleSystem(int maxParticles = 256);

    /**
     * @brief Initialize particle system
     * @return True if successful
     */
    bool initialize();

    /**
     * @brief Update particle system
     * @param deltaTime Time since last frame
     * @param cameraX Camera X position for culling
     * @param cameraY Camera Y position for culling
     */
    void update(float deltaTime, float cameraX = 0, float cameraY = 0);

    /**
     * @brief Render particles
     * @param renderer Optimized rendering engine
     * @param backgroundColor Background color for blending
     */
    void render(OptimizedRenderingEngine& renderer, uint16_t backgroundColor = TFT_BLACK);

    /**
     * @brief Create particle emitter
     * @param emitter Emitter configuration
     * @return Emitter ID
     */
    uint32_t createEmitter(const ParticleEmitter& emitter);

    /**
     * @brief Update existing emitter
     * @param emitterId Emitter ID
     * @param emitter New emitter configuration
     * @return True if successful
     */
    bool updateEmitter(uint32_t emitterId, const ParticleEmitter& emitter);

    /**
     * @brief Remove emitter
     * @param emitterId Emitter ID
     */
    void removeEmitter(uint32_t emitterId);

    /**
     * @brief Emit particle burst
     * @param emitterId Emitter ID
     * @param count Number of particles to emit
     */
    void emitBurst(uint32_t emitterId, int count);

    /**
     * @brief Spawn single particle
     * @param x X position
     * @param y Y position
     * @param vx X velocity
     * @param vy Y velocity
     * @param color Particle color
     * @param size Particle size
     * @param life Particle lifetime
     * @return True if particle was spawned
     */
    bool spawnParticle(FixedPoint x, FixedPoint y, FixedPoint vx, FixedPoint vy,
                     uint16_t color, FixedPoint size, FixedPoint life);

    /**
     * @brief Clear all particles and emitters
     */
    void clear();

    /**
     * @brief Get system statistics
     * @return Particle system statistics
     */
    const ParticleSystemStats& getStats() const;

    /**
     * @brief Set quality level
     * @param quality Quality level (1-10)
     */
    void setQuality(int quality);

    /**
     * @brief Get current quality level
     * @return Quality level
     */
    int getQuality() const;

    /**
     * @brief Set culling distance
     * @param distance Maximum render distance
     */
    void setCullingDistance(float distance);

    /**
     * @brief Enable/disable particle collisions
     * @param enabled Enable collisions
     */
    void setCollisionsEnabled(bool enabled);

    /**
     * @brief Set global gravity
     * @param gravity Gravity strength
     */
    void setGlobalGravity(FixedPoint gravity);

    /**
     * @brief Optimize system based on performance
     */
    void optimize();

    /**
     * @brief Get active particle count
     * @return Number of active particles
     */
    int getActiveParticleCount() const;

    /**
     * @brief Get active emitter count
     * @return Number of active emitters
     */
    int getActiveEmitterCount() const;

    /**
     * @brief Check if system is at capacity
     * @return True if at maximum capacity
     */
    bool isAtCapacity() const;

private:
    std::vector<OptimizedParticle> particles;
    std::vector<ParticleEmitter> emitters;
    ParticleSystemStats stats;
    MemoryPoolManager* memoryPoolManager;
    CPUSystemOptimizer* cpuOptimizer;

    int maxParticles;
    int currentQuality;
    float cullingDistance;
    bool collisionsEnabled;
    FixedPoint globalGravity;
    uint32_t nextParticleId;
    uint32_t nextEmitterId;

    // Memory pools for particles
    MemoryPool* particlePool;
    std::vector<OptimizedParticle*> freeParticles;

    // Culling and optimization
    float cameraX, cameraY;
    bool needsSorting;
    int frameCount;

    /**
     * @brief Update particle physics
     * @param particle Particle to update
     * @param deltaTime Time delta
     */
    void updateParticlePhysics(OptimizedParticle& particle, float deltaTime);

    /**
     * @brief Apply particle collisions
     * @param particle Particle to check
     */
    void applyParticleCollisions(OptimizedParticle& particle);

    /**
     * @brief Check particle visibility
     * @param particle Particle to check
     */
    void checkParticleVisibility(OptimizedParticle& particle);

    /**
     * @brief Update emitter emissions
     * @param emitter Emitter to update
     * @param deltaTime Time delta
     */
    void updateEmitterEmissions(ParticleEmitter& emitter, float deltaTime);

    /**
     * @brief Get free particle from pool
     * @return Particle pointer, or nullptr if none available
     */
    OptimizedParticle* getFreeParticle();

    /**
     * @brief Return particle to pool
     * @param particle Particle to return
     */
    void returnParticle(OptimizedParticle* particle);

    /**
     * @brief Sort particles by depth for proper rendering
     */
    void sortParticles();

    /**
     * @brief Calculate particle distance from camera
     * @param particle Particle
     */
    void calculateParticleDistance(OptimizedParticle& particle);

    /**
     * @brief Apply level of detail to particle
     * @param particle Particle
     */
    void applyLOD(OptimizedParticle& particle);

    /**
     * @brief Render single particle
     * @param renderer Rendering engine
     * @param particle Particle to render
     * @param backgroundColor Background color
     */
    void renderParticle(OptimizedRenderingEngine& renderer, const OptimizedParticle& particle, uint16_t backgroundColor);

    /**
     * @brief Find emitter by ID
     * @param emitterId Emitter ID
     * @return Emitter pointer, or nullptr if not found
     */
    ParticleEmitter* findEmitter(uint32_t emitterId);

    /**
     * @brief Optimized color interpolation
     * @param startColor Start color
     * @param endColor End color
     * @param t Interpolation factor (0-1)
     * @return Interpolated color
     */
    uint16_t interpolateColor(uint16_t startColor, uint16_t endColor, float t) const;

    /**
     * @brief Fixed-point fast square root
     * @param value Value
     * @return Square root
     */
    FixedPoint fastSqrt(const FixedPoint& value) const;

    /**
     * @brief Check particle boundaries
     * @param particle Particle to check
     * @return True if particle is out of bounds
     */
    bool isParticleOutOfBounds(const OptimizedParticle& particle) const;
};

/**
 * @brief Particle effect presets
 */
class ParticlePresets {
public:
    static ParticleEmitter createExplosion(float x, float y);
    static ParticleEmitter createFire(float x, float y);
    static ParticleEmitter createSmoke(float x, float y);
    static ParticleEmitter createSparkle(float x, float y);
    static ParticleEmitter createRain(float x, float y);
    static ParticleEmitter createSnow(float x, float y);
    static ParticleEmitter createStarfield(float x, float y, int width, int height);
};

#endif // OPTIMIZED_PARTICLE_SYSTEM_H