/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    PARTICLE SYSTEM ENGINE COMPONENT                        ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Explosions with configurable particle count                             ║
 * ║  • Trail effects for moving objects                                        ║
 * ║  • Physics simulation with gravity                                         ║
 * ║  • Alpha blending and fade effects                                         ║
 * ║  • Configurable particle properties                                        ║
 * ║  • Performance optimized with object pooling                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H

#include <Arduino.h>
#include <M5Core2.h>

/**
 * @brief Individual particle with physics properties
 */
struct Particle {
    float x, y;              // Position
    float vx, vy;            // Velocity
    float life;              // Current life (0.0 to 1.0)
    float maxLife;           // Maximum life duration
    float size;              // Particle size
    uint16_t color;          // RGB565 color
    bool active;             // Is particle active
    float gravity;           // Gravity multiplier
    float fadeRate;          // How quickly particle fades
};

/**
 * @brief Particle emission configuration
 */
struct ParticleConfig {
    uint16_t color;          // Particle color
    float minLife;           // Minimum lifetime in seconds
    float maxLife;           // Maximum lifetime in seconds
    float minSpeed;          // Minimum emission speed
    float maxSpeed;          // Maximum emission speed
    float minSize;           // Minimum particle size
    float maxSize;           // Maximum particle size
    float gravity;           // Gravity effect (0.0 = none, 1.0 = normal)
    float fadeRate;          // Fade rate multiplier
    int spreadAngle;         // Emission spread angle in degrees (360 = full circle)
    float upwardBias;        // Initial upward velocity bias
};

/**
 * @brief High-performance particle system for game effects
 */
class ParticleSystem {
public:
    /**
     * @brief Construct particle system with maximum particle limit
     * @param maxParticles Maximum number of concurrent particles
     */
    ParticleSystem(int maxParticles = 80);

    /**
     * @brief Initialize particle system
     */
    void begin();

    /**
     * @brief Update all active particles
     * @param deltaTime Time since last frame in seconds
     */
    void update(float deltaTime);

    /**
     * @brief Render all active particles to a sprite
     * @param sprite Target sprite to render to
     * @param backgroundColor Background color for alpha blending
     */
    void render(TFT_eSprite& sprite, uint16_t backgroundColor);

    /**
     * @brief Create explosion effect at position
     * @param x X position
     * @param y Y position
     * @param config Particle configuration
     * @param count Number of particles to emit
     */
    void spawnExplosion(int x, int y, const ParticleConfig& config, int count = 20);

    /**
     * @brief Create trail effect at position
     * @param x X position
     * @param y Y position
     * @param config Particle configuration
     * @param count Number of particles to emit
     */
    void spawnTrail(int x, int y, const ParticleConfig& config, int count = 1);

    /**
     * @brief Create burst effect in all directions
     * @param x X position
     * @param y Y position
     * @param config Particle configuration
     * @param count Number of particles to emit
     */
    void spawnBurst(int x, int y, const ParticleConfig& config, int count = 15);

    /**
     * @brief Create directional spray effect
     * @param x X position
     * @param y Y position
     * @param angle Direction angle in degrees
     * @param spread Spread angle in degrees
     * @param config Particle configuration
     * @param count Number of particles to emit
     */
    void spawnSpray(int x, int y, float angle, float spread, const ParticleConfig& config, int count = 10);

    /**
     * @brief Clear all active particles
     */
    void clear();

    /**
     * @brief Get current active particle count
     * @return Number of active particles
     */
    int getActiveCount() const;

    /**
     * @brief Get maximum particle capacity
     * @return Maximum particle capacity
     */
    int getMaxParticles() const;

    /**
     * @brief Check if particle system is full
     * @return True if no more particles can be spawned
     */
    bool isFull() const;

    /**
     * @brief Get default explosion configuration
     * @return Default explosion config
     */
    static ParticleConfig getDefaultExplosionConfig();

    /**
     * @brief Get default trail configuration
     * @return Default trail config
     */
    static ParticleConfig getDefaultTrailConfig();

    /**
     * @brief Get fire-themed configuration
     * @param color Base fire color
     * @return Fire particle config
     */
    static ParticleConfig getFireConfig(uint16_t color = 0xF800); // Red

    /**
     * @brief Get ice-themed configuration
     * @param color Base ice color
     * @return Ice particle config
     */
    static ParticleConfig getIceConfig(uint16_t color = 0x07FF); // Cyan

    /**
     * @brief Get magic-themed configuration
     * @param color Base magic color
     * @return Magic particle config
     */
    static ParticleConfig getMagicConfig(uint16_t color = 0xF81F); // Magenta

private:
    Particle* particles;      // Particle array
    int maxParticles;          // Maximum particles
    int nextFreeIndex;         // Next free particle index

    /**
     * @brief Find next available particle slot
     * @return Index of free particle, or -1 if none available
     */
    int findFreeParticle();

    /**
     * @brief Initialize a single particle
     * @param index Particle index to initialize
     * @param x X position
     * @param y Y position
     * @param vx X velocity
     * @param vy Y velocity
     * @param config Particle configuration
     */
    void initParticle(int index, float x, float y, float vx, float vy, const ParticleConfig& config);

    /**
     * @brief Blend particle color with background
     * @param particleColor Particle color
     * @param backgroundColor Background color
     * @param alpha Alpha value (0.0 to 1.0)
     * @return Blended color
     */
    uint16_t blendColors(uint16_t particleColor, uint16_t backgroundColor, float alpha);
};

#endif // PARTICLE_SYSTEM_H