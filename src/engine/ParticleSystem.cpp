/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    PARTICLE SYSTEM ENGINE COMPONENT                        ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation:                                                            ║
 * ║  • Optimized particle pooling for performance                              ║
 * ║  • Delta time based physics simulation                                      ║
 * ║  • Efficient color blending algorithms                                     ║
 * ║  • Memory management for particle arrays                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "ParticleSystem.h"
#include <algorithm>
#include <cmath>

ParticleSystem::ParticleSystem(int maxParticles)
    : maxParticles(maxParticles), nextFreeIndex(0) {
    particles = new Particle[maxParticles];
}

ParticleSystem::~ParticleSystem() {
    delete[] particles;
}

void ParticleSystem::begin() {
    clear();
}

void ParticleSystem::clear() {
    for (int i = 0; i < maxParticles; i++) {
        particles[i].active = false;
    }
    nextFreeIndex = 0;
}

void ParticleSystem::update(float deltaTime) {
    // Cap delta time to prevent huge jumps
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    for (int i = 0; i < maxParticles; i++) {
        Particle& p = particles[i];
        if (!p.active) continue;

        // Update position with delta time scaling
        p.x += p.vx * deltaTime * 60.0f;
        p.y += p.vy * deltaTime * 60.0f;

        // Apply gravity
        p.vy += p.gravity * 0.15f * deltaTime * 60.0f;

        // Update life with fade rate
        p.life -= (deltaTime / p.maxLife) * p.fadeRate;

        // Deactivate dead particles
        if (p.life <= 0.0f) {
            p.active = false;
        }
    }
}

void ParticleSystem::render(TFT_eSprite& sprite, uint16_t backgroundColor) {
    for (int i = 0; i < maxParticles; i++) {
        Particle& p = particles[i];
        if (!p.active) continue;

        // Calculate alpha based on life
        float alpha = std::max(0.0f, std::min(1.0f, p.life));

        // Calculate size based on alpha
        int size = std::max(1, (int)(p.size * alpha));

        // Blend color with background
        uint16_t renderColor = blendColors(p.color, backgroundColor, alpha);

        // Render particle as filled circle
        sprite.fillCircle((int)p.x, (int)p.y, size, renderColor);
    }
}

void ParticleSystem::spawnExplosion(int x, int y, const ParticleConfig& config, int count) {
    for (int i = 0; i < count; i++) {
        int index = findFreeParticle();
        if (index == -1) break; // No more available particles

        // Random angle in full circle
        float angle = random(360) * (M_PI / 180.0f);

        // Random speed
        float speed = random(
            (int)(config.minSpeed * 10),
            (int)(config.maxSpeed * 10)
        ) / 10.0f;

        // Calculate velocities
        float vx = cos(angle) * speed;
        float vy = sin(angle) * speed - config.upwardBias;

        initParticle(index, (float)x, (float)y, vx, vy, config);
    }
}

void ParticleSystem::spawnTrail(int x, int y, const ParticleConfig& config, int count) {
    for (int i = 0; i < count; i++) {
        int index = findFreeParticle();
        if (index == -1) break;

        // Random velocity with upward bias
        float vx = random(-10, 10) / 10.0f;
        float vy = random(-20, -5) / 10.0f - config.upwardBias;

        initParticle(index, (float)x, (float)y, vx, vy, config);
    }
}

void ParticleSystem::spawnBurst(int x, int y, const ParticleConfig& config, int count) {
    for (int i = 0; i < count; i++) {
        int index = findFreeParticle();
        if (index == -1) break;

        // Evenly distributed angles
        float angle = (360.0f / count * i) * (M_PI / 180.0f);

        // Consistent speed
        float speed = (config.minSpeed + config.maxSpeed) / 2.0f;

        float vx = cos(angle) * speed;
        float vy = sin(angle) * speed;

        initParticle(index, (float)x, (float)y, vx, vy, config);
    }
}

void ParticleSystem::spawnSpray(int x, int y, float angle, float spread, const ParticleConfig& config, int count) {
    float angleRad = angle * (M_PI / 180.0f);
    float spreadRad = spread * (M_PI / 180.0f);

    for (int i = 0; i < count; i++) {
        int index = findFreeParticle();
        if (index == -1) break;

        // Random angle within spread
        float particleAngle = angleRad - spreadRad/2 + (random(100) / 100.0f) * spreadRad;

        float speed = random(
            (int)(config.minSpeed * 10),
            (int)(config.maxSpeed * 10)
        ) / 10.0f;

        float vx = cos(particleAngle) * speed;
        float vy = sin(particleAngle) * speed;

        initParticle(index, (float)x, (float)y, vx, vy, config);
    }
}

int ParticleSystem::getActiveCount() const {
    int count = 0;
    for (int i = 0; i < maxParticles; i++) {
        if (particles[i].active) count++;
    }
    return count;
}

int ParticleSystem::getMaxParticles() const {
    return maxParticles;
}

bool ParticleSystem::isFull() const {
    return getActiveCount() >= maxParticles;
}

int ParticleSystem::findFreeParticle() {
    // Start from nextFreeIndex and wrap around
    for (int i = 0; i < maxParticles; i++) {
        int index = (nextFreeIndex + i) % maxParticles;
        if (!particles[index].active) {
            nextFreeIndex = (index + 1) % maxParticles;
            return index;
        }
    }
    return -1; // No free particles
}

void ParticleSystem::initParticle(int index, float x, float y, float vx, float vy, const ParticleConfig& config) {
    Particle& p = particles[index];

    p.x = x;
    p.y = y;
    p.vx = vx;
    p.vy = vy;
    p.color = config.color;
    p.gravity = config.gravity;
    p.fadeRate = config.fadeRate;

    // Random lifetime within range
    p.life = random(
        (int)(config.minLife * 100),
        (int)(config.maxLife * 100)
    ) / 100.0f;
    p.maxLife = p.life;

    // Random size within range
    p.size = random(
        (int)(config.minSize * 10),
        (int)(config.maxSize * 10)
    ) / 10.0f;

    p.active = true;
}

uint16_t ParticleSystem::blendColors(uint16_t particleColor, uint16_t backgroundColor, float alpha) {
    if (alpha <= 0.0f) return backgroundColor;
    if (alpha >= 1.0f) return particleColor;

    // Extract RGB components (RGB565)
    uint8_t r1 = (particleColor >> 11) & 0x1F;
    uint8_t g1 = (particleColor >> 5) & 0x3F;
    uint8_t b1 = particleColor & 0x1F;

    uint8_t r2 = (backgroundColor >> 11) & 0x1F;
    uint8_t g2 = (backgroundColor >> 5) & 0x3F;
    uint8_t b2 = backgroundColor & 0x1F;

    // Blend
    uint8_t r = r2 + (uint8_t)((r1 - r2) * alpha);
    uint8_t g = g2 + (uint8_t)((g1 - g2) * alpha);
    uint8_t b = b2 + (uint8_t)((b1 - b2) * alpha);

    return (r << 11) | (g << 5) | b;
}

// Static configuration methods
ParticleConfig ParticleSystem::getDefaultExplosionConfig() {
    ParticleConfig config;
    config.color = 0xFFFF; // White
    config.minLife = 0.5f;
    config.maxLife = 1.5f;
    config.minSpeed = 2.0f;
    config.maxSpeed = 8.0f;
    config.minSize = 2.0f;
    config.maxSize = 5.0f;
    config.gravity = 1.0f;
    config.fadeRate = 1.0f;
    config.spreadAngle = 360;
    config.upwardBias = 2.0f;
    return config;
}

ParticleConfig ParticleSystem::getDefaultTrailConfig() {
    ParticleConfig config;
    config.color = 0x07FF; // Cyan
    config.minLife = 0.3f;
    config.maxLife = 0.8f;
    config.minSpeed = 0.5f;
    config.maxSpeed = 2.0f;
    config.minSize = 1.0f;
    config.maxSize = 3.0f;
    config.gravity = 0.3f;
    config.fadeRate = 1.5f;
    config.spreadAngle = 45;
    config.upwardBias = 1.0f;
    return config;
}

ParticleConfig ParticleSystem::getFireConfig(uint16_t color) {
    ParticleConfig config;
    config.color = color;
    config.minLife = 0.4f;
    config.maxLife = 1.0f;
    config.minSpeed = 1.0f;
    config.maxSpeed = 4.0f;
    config.minSize = 2.0f;
    config.maxSize = 6.0f;
    config.gravity = -0.2f; // Fire rises
    config.fadeRate = 1.2f;
    config.spreadAngle = 60;
    config.upwardBias = -3.0f; // Strong upward bias
    return config;
}

ParticleConfig ParticleSystem::getIceConfig(uint16_t color) {
    ParticleConfig config;
    config.color = color;
    config.minLife = 0.6f;
    config.maxLife = 1.8f;
    config.minSpeed = 1.5f;
    config.maxSpeed = 5.0f;
    config.minSize = 1.0f;
    config.maxSize = 4.0f;
    config.gravity = 0.8f; // Ice falls
    config.fadeRate = 0.8f;
    config.spreadAngle = 120;
    config.upwardBias = 0.5f;
    return config;
}

ParticleConfig ParticleSystem::getMagicConfig(uint16_t color) {
    ParticleConfig config;
    config.color = color;
    config.minLife = 0.8f;
    config.maxLife = 2.0f;
    config.minSpeed = 0.5f;
    config.maxSpeed = 3.0f;
    config.minSize = 1.0f;
    config.maxSize = 5.0f;
    config.gravity = 0.1f; // Magic floats
    config.fadeRate = 0.6f;
    config.spreadAngle = 360;
    config.upwardBias = -1.0f; // Gentle upward drift
    return config;
}