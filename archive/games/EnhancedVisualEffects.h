/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              ENHANCED VISUAL EFFECTS SYSTEM FOR SNAKE                      ║
 * ║              Advanced Particles, Shaders & Dynamic Themes                  ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Advanced particle system with physics simulation                       ║
 * ║  • Dynamic theme transitions and morphing                                 ║
 * ║  • Screen-space effects (blur, glow, distortion)                          ║
 * ║  • Real-time shadow and lighting system                                   ║
 * ║  • Weather effects and environmental particles                            ║
 * ║  • Custom shader effects for M5Stack hardware                             ║
 * ║  • Holographic and retro display modes                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef ENHANCED_VISUAL_EFFECTS_H
#define ENHANCED_VISUAL_EFFECTS_H

#include "SnakeGame.h"
#include "../engine/ParticleSystem.h"
#include <vector>
#include <memory>
#include <functional>

namespace HiveGames {

/**
 * @brief Advanced particle types
 */
enum class AdvancedParticleType {
    // Basic particles
    PIXEL_DUST,           // Small pixel particles
    ENERGY_ORB,           // Glowing energy orbs
    SMOKE_PUFF,           // Smoke effect
    FIRE_SPARK,           // Fire sparks
    WATER_DROP,           // Water droplets
    SNOW_FLAKE,           // Snow particles

    // Complex particles
    PLASMA_BOLT,          // Plasma energy
    HOLOGRAM_DOT,         // Holographic pixels
    MATRIX_RAIN,          // Matrix-style falling code
    GHOST_TRAIL,          // Ghost-like trail particles
    NEON_LIGHT,           // Neon light rays
    LASER_PARTICLE,       // Laser beam particles

    // Environmental particles
    LEAF,                 // Falling leaves
    PETAL,                // Flower petals
    BUBBLE,               // Soap bubbles
    SAND_PARTICLE,        // Sand/dust
    ELECTRIC_SPARK,       // Electricity sparks
    MAGIC_DUST,           // Magical sparkles

    // Special effect particles
    EXPLOSION_DEBRIS,     // Explosion fragments
    SHATTER_SHARD,        // Glass shards
    PORTAL_SWIRL,         // Portal swirling effect
    GRAVITY_WELL,         // Gravity distortion
    TIME_DISTORTION,      // Time warp effect
    QUANTUM_PARTICLE      // Quantum foam particles
};

/**
 * @brief Visual effect categories
 */
enum class VisualEffectCategory {
    PARTICLE_EFFECTS,     // All particle-based effects
    SCREEN_EFFECTS,       // Screen-space effects
    ENVIRONMENTAL,        // Weather and environment
    TRANSITIONAL,         // Scene transitions
    IMPACT_EFFECTS,       // Collision and impact effects
    UI_EFFECTS,           // User interface effects
    SPECIAL_ABILITIES,    // Power-up and ability effects
    ATMOSPHERIC          // Ambient and mood effects
};

/**
 * @brief Advanced theme types with dynamic elements
 */
enum class AdvancedTheme {
    CLASSIC_ENHANCED,     // Enhanced classic theme
    NEON_CYBERPUNK,       // Cyberpunk neon aesthetic
    RAINBOW_FLOW,         // Flowing rainbow gradients
    FIRE_AND_ICE,         // Dual fire/ice theme
    OCEAN_DEPTHS,         // Underwater ocean theme
    NATURE_LIVING,        // Living nature theme
    SPACE_NEBULA,         // Space and nebula theme
    MATRIX_DIGITAL,       // Matrix digital rain
    RETRO_ARCADE,         // 80s arcade aesthetic
    STEAMPUNK,            // Victorian steampunk theme
    HOLOGRAPHIC,          // Holographic display theme
    QUANTUM_REALITY,      // Quantum physics theme
    AURORA_BOREALIS,      // Northern lights theme
    VULCANIC,             // Volcanic lava theme
    CRYSTALLINE,          // Crystal formations theme
    SHADOW_REALM,         // Dark shadow theme
    CELESTIAL,            // Celestial bodies theme
    TECHNO_ORGANIC,       // Bio-mechanical theme
    DREAMSCAPE,           // Surreal dream theme
    APOTHEOSIS,           // Transcendent theme
    CHAOS_THEORY         // Chaotic patterns theme
};

/**
 * @brief Screen-space effect types
 */
enum class ScreenEffectType {
    NONE,
    BLUR,                 // Gaussian blur effect
    GLOW,                 // Bloom/glow effect
    DISTORTION,           // Screen distortion
    CHROMATIC_ABERRATION, // Color separation
    VIGNETTE,             // Darkened corners
    SCANLINES,            // Retro scanline effect
    PIXELATE,             // Pixelation effect
    COLOR_SHIFT,          // Color shifting
    MOTION_BLUR,          // Motion blur
    SCREEN_SHAKE,         // Screen shake effect
    FLASH_WHITE,          // White flash effect
    FADE_BLACK,           // Black fade effect
    WAVE_DISTORTION,      // Wave distortion
    GLITCH,               // Digital glitch effect
    HOLOGRAPHIC_NOISE,    // Hologram static
    MATRIX_RAIN_OVERLAY   // Matrix rain overlay
};

/**
 * @brief Advanced particle structure
 */
struct AdvancedParticle {
    Position position;
    Position velocity;
    Position acceleration;
    float size;
    float maxSize;
    float lifeTime;
    float maxLifeTime;
    uint16_t color;
    uint16_t startColor;
    uint16_t endColor;
    float rotation;
    float rotationSpeed;
    float alpha;
    AdvancedParticleType type;
    bool isActive;
    bool affectedByGravity;
    bool affectedByWind;
    bool glowEnabled;
    float glowIntensity;
    std::vector<Position> trail; // Particle trail history
};

/**
 * @brief Light source for dynamic lighting
 */
struct LightSource {
    Position position;
    float intensity;
    float radius;
    uint16_t color;
    float pulseSpeed;
    float pulsePhase;
    bool isDynamic;
    Position velocity;
    float lifeTime;
    bool castShadows;
};

/**
 * @brief Shadow information
 */
struct Shadow {
    Position position;
    float opacity;
    float blur;
    Position offset;
    bool isDynamic;
};

/**
 * @brief Weather effect parameters
 */
struct WeatherEffect {
    enum class WeatherType {
        NONE,
        RAIN,
        SNOW,
        STORM,
        FOG,
        SANDSTORM,
        LEAVES_FALLING,
        CHERRY_BLOSSOM,
        METEOR_SHOWER,
        AURORA
    };

    WeatherType type;
    float intensity;         // 0.0 to 1.0
    float windStrength;
    float windDirection;     // Radians
    float particleCount;
    float coverage;          // Screen coverage percentage
    float transitionTime;    // Transition between weather types
};

/**
 * @brief Theme animation parameters
 */
struct ThemeAnimation {
    float time;
    float speed;
    float intensity;
    float phase;
    bool isAnimated;
    std::function<float(float)> animationFunction;
};

/**
 * @brief Enhanced visual effects system
 */
class EnhancedVisualEffects {
private:
    // Core references
    SnakeGame* parentGame;
    std::unique_ptr<ParticleSystem> baseParticleSystem;

    // Particle system
    std::vector<AdvancedParticle> particles;
    int maxParticles;
    std::vector<std::vector<AdvancedParticle>> particlePools; // Pooled by type

    // Lighting system
    std::vector<LightSource> lightSources;
    std::vector<Shadow> shadows;
    bool ambientLighting;
    float globalLightIntensity;

    // Screen effects
    std::vector<ScreenEffectType> activeScreenEffects;
    std::map<ScreenEffectType, float> effectIntensities;
    std::map<ScreenEffectType, float> effectDurations;

    // Theme system
    AdvancedTheme currentTheme;
    AdvancedTheme targetTheme;
    float themeTransitionTime;
    float themeTransitionDuration;
    ThemeAnimation themeAnimation;

    // Weather system
    WeatherEffect currentWeather;
    WeatherEffect targetWeather;
    float weatherTransitionTime;

    // Performance tracking
    unsigned long lastUpdateTime;
    float frameTime;
    int particlesRendered;
    float averageFrameTime;

    // Visual buffers
    std::vector<uint16_t> screenBuffer;
    std::vector<float> depthBuffer;
    bool needBufferUpdate;

    // Effect settings
    bool enableParticles;
    bool enableLighting;
    bool enableShadows;
    bool enableWeather;
    bool enableScreenEffects;
    bool enableThemeTransitions;

public:
    /**
     * @brief Constructor
     */
    EnhancedVisualEffects(SnakeGame* game);

    /**
     * @brief Initialize enhanced visual effects
     */
    bool initialize(int maxParticles = 500);

    /**
     * @brief Update all visual effects
     */
    void update(float deltaTime);

    /**
     * @brief Render all visual effects
     */
    void render();

    /**
     * @brief Spawn advanced particle
     */
    void spawnParticle(AdvancedParticleType type, const Position& pos,
                      const Position& velocity = Position(0, 0));

    /**
     * @brief Spawn particle burst
     */
    void spawnParticleBurst(AdvancedParticleType type, const Position& pos,
                           int count = 10);

    /**
     * @brief Spawn particle trail
     */
    void spawnParticleTrail(AdvancedParticleType type,
                          const std::vector<Position>& points);

    /**
     * @brief Update particle physics
     */
    void updateParticles(float deltaTime);

    /**
     * @brief Apply physics to particle
     */
    void applyParticlePhysics(AdvancedParticle& particle, float deltaTime);

    /**
     * @brief Add light source
     */
    void addLightSource(const Position& pos, float intensity,
                       float radius, uint16_t color);

    /**
     * @brief Update dynamic lighting
     */
    void updateLighting(float deltaTime);

    /**
     * @brief Calculate lighting at position
     */
    uint16_t calculateLighting(const Position& pos, uint16_t baseColor);

    /**
     * @brief Add screen effect
     */
    void addScreenEffect(ScreenEffectType effect, float intensity,
                        float duration = 1.0f);

    /**
     * @brief Update screen effects
     */
    void updateScreenEffects(float deltaTime);

    /**
     * @brief Apply screen effect to buffer
     */
    void applyScreenEffect(ScreenEffectType effect);

    /**
     * @brief Set theme with transition
     */
    void setTheme(AdvancedTheme theme, float transitionDuration = 1.0f);

    /**
     * @brief Update theme transition
     */
    void updateThemeTransition(float deltaTime);

    /**
     * @brief Get interpolated color for theme
     */
    uint16_t getThemeColor(const std::string& colorName);

    /**
     * @brief Set weather effect
     */
    void setWeather(WeatherEffect::WeatherType weather, float intensity = 1.0f);

    /**
     * @brief Update weather effects
     */
    void updateWeather(float deltaTime);

    /**
     * @brief Spawn weather particles
     */
    void spawnWeatherParticles();

    /**
     * @brief Create special effect
     */
    void createSpecialEffect(const std::string& effectName,
                           const Position& pos, float intensity = 1.0f);

    /**
     * @brief Render particle
     */
    void renderParticle(const AdvancedParticle& particle);

    /**
     * @brief Render lighting
     */
    void renderLighting();

    /**
     * @brief Render shadows
     */
    void renderShadows();

    /**
     * @brief Update screen buffer
     */
    void updateScreenBuffer();

    /**
     * @brief Apply post-processing effects
     */
    void applyPostProcessing();

    /**
     * @brief Get performance metrics
     */
    float getAverageFrameTime() const;
    int getActiveParticleCount() const;
    int getActiveLightCount() const;

    /**
     * @brief Configure effect settings
     */
    void setEffectSettings(bool particles, bool lighting, bool shadows,
                          bool weather, bool screenEffects);

    /**
     * @brief Get theme name
     */
    static std::string getThemeName(AdvancedTheme theme);

    /**
     * @brief Get available themes
     */
    static std::vector<AdvancedTheme> getAvailableThemes();

private:
    /**
     * @brief Initialize particle pools
     */
    void initializeParticlePools();

    /**
     * @brief Get particle from pool
     */
    AdvancedParticle* getParticleFromPool(AdvancedParticleType type);

    /**
     * @brief Return particle to pool
     */
    void returnParticleToPool(AdvancedParticle* particle);

    /**
     * @brief Theme color interpolation
     */
    uint16_t interpolateThemeColors(AdvancedTheme fromTheme,
                                   AdvancedTheme toTheme,
                                   const std::string& colorName,
                                   float t);

    /**
     * @brief Calculate particle collision with walls
     */
    bool checkParticleCollision(const AdvancedParticle& particle);

    /**
     * @brief Apply environmental forces to particle
     */
    void applyEnvironmentalForces(AdvancedParticle& particle);

    /**
     * @brief Render specific particle type
     */
    void renderPixelDust(const AdvancedParticle& particle);
    void renderEnergyOrb(const AdvancedParticle& particle);
    void renderPlasmaBolt(const AdvancedParticle& particle);
    void renderHologramDot(const AdvancedParticle& particle);
    void renderNeonLight(const AdvancedParticle& particle);
    void renderPortalSwirl(const AdvancedParticle& particle);

    /**
     * @brief Apply specific screen effects
     */
    void applyBlurEffect();
    void applyGlowEffect();
    void applyDistortionEffect();
    void applyChromaticAberration();
    void applyVignetteEffect();
    void applyScanlinesEffect();
    void applyPixelateEffect();
    void applyGlitchEffect();

    /**
     * @brief Weather particle spawning
     */
    void spawnRainParticles();
    void spawnSnowParticles();
    void spawnStormParticles();
    void spawnFogParticles();
    void spawnSandstormParticles();
    void spawnLeavesParticles();
    void spawnCherryBlossomParticles();
    void spawnMeteorShowerParticles();
    void spawnAuroraParticles();

    /**
     * @brief Special effect implementations
     */
    void createExplosionEffect(const Position& pos, float intensity);
    void createImplosionEffect(const Position& pos, float intensity);
    void createShockwaveEffect(const Position& pos, float intensity);
    void createVortexEffect(const Position& pos, float intensity);
    void createTimeWarpEffect(const Position& pos, float intensity);
    void createQuantumEffect(const Position& pos, float intensity);
};

} // namespace HiveGames

#endif // ENHANCED_VISUAL_EFFECTS_H