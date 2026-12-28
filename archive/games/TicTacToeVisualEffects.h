/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  TICTACTOE ADVANCED VISUAL EFFECTS                        ║
 * ║                     Showcase-Quality Graphics                             ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Dynamic particle systems with physics                                  ║
 * ║  • Advanced shader-like effects on M5Stack                               ║
 * ║  • Screen transitions and morphing animations                           ║
 * ║  • Real-time shadow and lighting effects                                 ║
 * ║  • Liquid and fluid simulation effects                                  ║
 * ║  • 3D-like perspective and depth effects                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef TICTACTOE_VISUAL_EFFECTS_H
#define TICTACTOE_VISUAL_EFFECTS_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <memory>
#include <array>
#include <cmath>

// Forward declarations
class ParticleSystem;
class ThemeManager;
class AnimationFramework;
class TicTacToeGame;

/**
 * @brief Effect types
 */
enum class EffectType {
    NONE = 0,
    PARTICLE_EXPLOSION,     // Explosion particles
    LIQUID_RIPPLE,          // Water ripple effect
    ELECTRIC_ARC,           // Electric bolt effect
    MORPH_TRANSFORM,        // Shape morphing
    LIGHTNING_FLASH,        // Lightning strike
    SHADOW_PULSE,           // Pulsing shadow
    GLASS_SHATTER,          // Glass shattering
    FLUID_MOTION,           // Fluid-like motion
    VORTEX_SWIRL,           // Vortex swirling
    HOLOGRAPHIC_GLITCH,     // Hologram glitch effect
    REALISTIC_GLOW,         // Realistic glow effect
    DEPTH_FIELD,            // 3D depth effect
    MOTION_BLUR,            // Motion blur effect
    CHROMATIC_ABERRATION,   // Chromatic aberration
    EFFECT_COUNT
};

/**
 * @brief Advanced particle with extended properties
 */
struct AdvancedParticle {
    float x, y;                      // Position
    float vx, vy;                    // Velocity
    float ax, ay;                    // Acceleration
    float life;                      // Current life (0.0 to 1.0)
    float maxLife;                   // Maximum life duration
    float size;                      // Current size
    float maxSize;                   // Maximum size
    float minSize;                   // Minimum size
    uint16_t color;                  // RGB565 color
    uint16_t glowColor;              // Glow color
    float rotation;                  // Current rotation angle
    float rotationSpeed;             // Rotation speed
    float opacity;                   // Current opacity (0.0 to 1.0)
    bool active;                     // Is particle active
    float elasticity;                // Bounce elasticity (0.0 to 1.0)
    float mass;                      // Particle mass for physics
    float friction;                  // Air resistance
    bool affectedByGravity;          // Affected by gravity
    bool affectedByWind;             // Affected by wind
    int particleType;                // Type of particle
    float customData[4];             // Custom data for special effects

    AdvancedParticle() : x(0), y(0), vx(0), vy(0), ax(0), ay(0),
                        life(0), maxLife(1.0f), size(1.0f), maxSize(1.0f),
                        minSize(0.1f), color(0xFFFF), glowColor(0xFFFF),
                        rotation(0), rotationSpeed(0), opacity(1.0f),
                        active(false), elasticity(0.5f), mass(1.0f),
                        friction(0.98f), affectedByGravity(false),
                        affectedByWind(false), particleType(0) {
        customData[0] = customData[1] = customData[2] = customData[3] = 0;
    }
};

/**
 * @brief Liquid ripple effect
 */
struct LiquidRipple {
    float centerX, centerY;          // Ripple center position
    float radius;                    // Current radius
    float maxRadius;                 // Maximum radius
    float intensity;                 // Ripple intensity (0.0 to 1.0)
    float waveSpeed;                 // Wave propagation speed
    float wavelength;                // Wavelength of ripples
    int waveCount;                   // Number of wave rings
    uint16_t color;                  // Ripple color
    bool active;                     // Is ripple active
    float distortion;                // Distortion amount
    float fadeSpeed;                 // Fade out speed

    LiquidRipple() : centerX(0), centerY(0), radius(0), maxRadius(100),
                    intensity(1.0f), waveSpeed(50.0f), wavelength(20.0f),
                    waveCount(3), color(0x00FFFF), active(false),
                    distortion(0.3f), fadeSpeed(0.5f) {}
};

/**
 * @brief Electric arc effect
 */
struct ElectricArc {
    float startX, startY;            // Arc start position
    float endX, endY;                // Arc end position
    float intensity;                 // Arc intensity
    float thickness;                 // Arc thickness
    float waviness;                  // Arc waviness
    float segments[10][2];           // Arc segment points
    int segmentCount;                // Number of segments
    float life;                      // Arc life
    float maxLife;                   // Maximum life
    uint16_t color;                  // Arc color
    bool active;                     // Is arc active
    float pulseSpeed;                // Pulsing speed
    float branchProbability;         // Probability of creating branches

    ElectricArc() : startX(0), startY(0), endX(0), endY(0),
                   intensity(1.0f), thickness(2.0f), waviness(0.3f),
                   segmentCount(0), life(0), maxLife(1.0f), color(0xFFFF),
                   active(false), pulseSpeed(10.0f), branchProbability(0.2f) {
        for (int i = 0; i < 10; i++) {
            segments[i][0] = segments[i][1] = 0;
        }
    }
};

/**
 * @brief Morphing transform effect
 */
struct MorphTransform {
    float fromX, fromY;              // Source position
    float toX, toY;                  // Target position
    float fromSize;                  // Source size
    float toSize;                    // Target size
    float fromRotation;              // Source rotation
    float toRotation;                // Target rotation
    uint16_t fromColor;              // Source color
    uint16_t toColor;                // Target color
    float progress;                  // Morph progress (0.0 to 1.0)
    float duration;                  // Morph duration
    float easeType;                  // Easing type (0=linear, 1=ease-in, etc.)
    bool active;                     // Is morph active
    bool yoyo;                       // Reverse animation
    int loops;                       // Number of loops (-1 = infinite)

    MorphTransform() : fromX(0), fromY(0), toX(0), toY(0), fromSize(1.0f),
                      toSize(1.0f), fromRotation(0), toRotation(0),
                      fromColor(0xFFFF), toColor(0xFFFF), progress(0),
                      duration(1.0f), easeType(0), active(false),
                      yoyo(false), loops(1) {}
};

/**
 * @brief Shadow and lighting effect
 */
struct ShadowLightEffect {
    float lightX, lightY;             // Light source position
    float lightIntensity;            // Light intensity (0.0 to 1.0)
    float lightRadius;               // Light radius
    uint16_t lightColor;             // Light color
    bool castShadows;                // Enable shadow casting
    float shadowOpacity;             // Shadow opacity
    float shadowBlur;                // Shadow blur amount
    bool dynamicLighting;            // Dynamic light movement
    float lightMoveSpeed;            // Light movement speed
    float lightMoveRadius;           // Light movement radius

    ShadowLightEffect() : lightX(160), lightY(120), lightIntensity(1.0f),
                         lightRadius(150), lightColor(0xFFFFFF), castShadows(true),
                         shadowOpacity(0.5f), shadowBlur(5.0f), dynamicLighting(false),
                         lightMoveSpeed(0.5f), lightMoveRadius(50) {}
};

/**
 * @brief 3D depth effect
 */
struct Depth3DEffect {
    float perspective;               // Perspective strength
    float rotationX, rotationY;      // 3D rotation angles
    float depthZ;                    // Z-axis depth
    bool enableParallax;             // Enable parallax scrolling
    float parallaxSpeed;             // Parallax movement speed
    float fieldOfView;               // Field of view angle
    bool enableFog;                  // Enable depth fog
    float fogDistance;               // Fog start distance
    float fogIntensity;              // Fog intensity
    uint16_t fogColor;               // Fog color

    Depth3DEffect() : perspective(0.5f), rotationX(0), rotationY(0),
                     depthZ(0), enableParallax(false), parallaxSpeed(0.1f),
                     fieldOfView(60.0f), enableFog(false), fogDistance(100),
                     fogIntensity(0.5f), fogColor(0x0000) {}
};

/**
 * @brief Screen shake effect
 */
struct ScreenShake {
    float intensity;                 // Shake intensity
    float duration;                  // Shake duration
    float timeRemaining;             // Time remaining
    float frequency;                 // Shake frequency
    bool active;                     // Is shake active
    float currentOffsetX;            // Current X offset
    float currentOffsetY;            // Current Y offset
    bool decay;                      // Decay shake over time
    float decayRate;                 // Decay rate

    ScreenShake() : intensity(0), duration(0), timeRemaining(0),
                   frequency(10.0f), active(false), currentOffsetX(0),
                   currentOffsetY(0), decay(true), decayRate(0.95f) {}
};

/**
 * @brief Advanced visual effects manager
 *
 * This class provides sophisticated visual effects that showcase
 * the M5Stack's capabilities including:
 * - Advanced particle physics simulation
 * - Liquid and fluid-like effects
 * - Electric and energy effects
 * - 3D perspective and depth
 * - Dynamic lighting and shadows
 * - Screen transformations
 */
class TicTacToeVisualEffects {
private:
    // Component references
    TicTacToeGame* parentGame;
    ParticleSystem* particleSystem;
    ThemeManager* themeManager;
    AnimationFramework* animationFramework;

    // Advanced particle system
    std::vector<AdvancedParticle> advancedParticles;
    int maxAdvancedParticles;
    float particleWindX, particleWindY;
    float particleGravity;

    // Effect instances
    std::vector<LiquidRipple> ripples;
    std::vector<ElectricArc> electricArcs;
    std::vector<MorphTransform> morphs;
    ShadowLightEffect shadowLight;
    Depth3DEffect depth3D;
    ScreenShake screenShake;

    // Effect settings
    bool effectsEnabled;
    float effectIntensity;
    float performanceScale;
    bool batteryOptimization;

    // Rendering buffers
    std::unique_ptr<TFT_eSprite> effectBuffer;
    std::unique_ptr<TFT_eSprite> lightBuffer;
    std::unique_ptr<TFT_eSprite> shadowBuffer;

    // Color gradients
    std::vector<uint16_t> colorGradient;
    int gradientSize;

    // Performance tracking
    unsigned long lastFrameTime;
    float frameTime;
    int activeEffectsCount;
    float maxFrameTime;

public:
    /**
     * @brief Constructor
     * @param game Reference to parent game
     * @param particles Reference to particle system
     * @param themes Reference to theme manager
     * @param animations Reference to animation framework
     */
    TicTacToeVisualEffects(TicTacToeGame* game, ParticleSystem* particles,
                          ThemeManager* themes, AnimationFramework* animations);

    /**
     * @brief Initialize visual effects system
     */
    void initialize();

    /**
     * @brief Update all visual effects
     * @param deltaTime Time since last frame
     */
    void update(float deltaTime);

    /**
     * @brief Render all visual effects
     * @param sprite Target sprite to render to
     */
    void render(TFT_eSprite& sprite);

    /**
     * @brief Enable/disable effects
     * @param enabled Enable effects
     */
    void setEffectsEnabled(bool enabled);

    /**
     * @brief Set effect intensity
     * @param intensity Effect intensity (0.0 to 1.0)
     */
    void setEffectIntensity(float intensity);

    /**
     * @brief Set performance scale for effects
     * @param scale Performance scale (0.0 to 1.0)
     */
    void setPerformanceScale(float scale);

    // ============================================================================
    // PARTICLE EFFECTS
    // ============================================================================

    /**
     * @brief Spawn advanced particle explosion
     * @param x X position
     * @param y Y position
     * @param color Particle color
     * @param count Number of particles
     * @param explosionPower Explosion power
     */
    void spawnAdvancedExplosion(float x, float y, uint16_t color, int count = 30, float explosionPower = 1.0f);

    /**
     * @brief Spawn liquid splash effect
     * @param x X position
     * @param y Y position
     * @param color Liquid color
     * @param splashIntensity Splash intensity
     */
    void spawnLiquidSplash(float x, float y, uint16_t color, float splashIntensity = 1.0f);

    /**
     * @brief Spawn electric burst
     * @param x X position
     * @param y Y position
     * @param color Electric color
     * @param branchCount Number of electric branches
     */
    void spawnElectricBurst(float x, float y, uint16_t color, int branchCount = 5);

    /**
     * @brief Create particle trail
     * @param pathX X path points
     * @param pathY Y path points
     * @param color Trail color
     * @param density Trail density
     */
    void createParticleTrail(const std::vector<float>& pathX, const std::vector<float>& pathY,
                           uint16_t color, float density = 1.0f);

    // ============================================================================
    // LIQUID EFFECTS
    // ============================================================================

    /**
     * @brief Create liquid ripple
     * @param x Center X position
     * @param y Center Y position
     * @param maxRadius Maximum ripple radius
     * @param color Ripple color
     * @param intensity Ripple intensity
     */
    void createLiquidRipple(float x, float y, float maxRadius, uint16_t color, float intensity = 1.0f);

    /**
     * @brief Create water drop effect
     * @param x Drop X position
     * @param y Drop Y position
     * @param color Water color
     */
    void createWaterDrop(float x, float y, uint16_t color);

    /**
     * @brief Update liquid effects
     * @param deltaTime Time delta
     */
    void updateLiquidEffects(float deltaTime);

    /**
     * @brief Render liquid effects
     * @param sprite Target sprite
     */
    void renderLiquidEffects(TFT_eSprite& sprite);

    // ============================================================================
    // ELECTRIC EFFECTS
    // ============================================================================

    /**
     * @brief Create electric arc
     * @param startX Start X position
     * @param startY Start Y position
     * @param endX End X position
     * @param endY End Y position
     * @param color Arc color
     * @param intensity Arc intensity
     */
    void createElectricArc(float startX, float startY, float endX, float endY,
                         uint16_t color, float intensity = 1.0f);

    /**
     * @brief Create lightning strike
     * @param x Strike X position
     * @param startY Strike start Y
     * @param endY Strike end Y
     * @param color Lightning color
     */
    void createLightningStrike(float x, float startY, float endY, uint16_t color);

    /**
     * @brief Update electric effects
     * @param deltaTime Time delta
     */
    void updateElectricEffects(float deltaTime);

    /**
     * @brief Render electric effects
     * @param sprite Target sprite
     */
    void renderElectricEffects(TFT_eSprite& sprite);

    // ============================================================================
    // MORPHING EFFECTS
    // ============================================================================

    /**
     * @brief Create morphing transform
     * @param fromX Source X position
     * @param fromY Source Y position
     * @param toX Target X position
     * @param toY Target Y position
     * @param fromSize Source size
     * @param toSize Target size
     * @param duration Morph duration
     * @param color Start color
     * @param toColor End color
     */
    void createMorphTransform(float fromX, float fromY, float toX, float toY,
                             float fromSize, float toSize, float duration,
                             uint16_t color, uint16_t toColor);

    /**
     * @brief Create piece transformation
     * @param row Board row
     * @param col Board column
     * @param fromType Original piece type
     * @param toType Target piece type
     * @param duration Transform duration
     */
    void createPieceTransform(int row, int col, int fromType, int toType, float duration);

    /**
     * @brief Update morphing effects
     * @param deltaTime Time delta
     */
    void updateMorphingEffects(float deltaTime);

    /**
     * @brief Render morphing effects
     * @param sprite Target sprite
     */
    void renderMorphingEffects(TFT_eSprite& sprite);

    // ============================================================================
    // LIGHTING AND SHADOWS
    // ============================================================================

    /**
     * @brief Set light source position
     * @param x Light X position
     * @param y Light Y position
     */
    void setLightSource(float x, float y);

    /**
     * @brief Set light intensity
     * @param intensity Light intensity (0.0 to 1.0)
     */
    void setLightIntensity(float intensity);

    /**
     * @brief Enable dynamic lighting
     * @param enabled Enable dynamic lighting
     */
    void setDynamicLighting(bool enabled);

    /**
     * @brief Apply lighting to sprite
     * @param source Source sprite
     * @param target Target sprite
     */
    void applyLighting(TFT_eSprite& source, TFT_eSprite& target);

    /**
     * @brief Apply shadows to sprite
     * @param source Source sprite
     * @param target Target sprite
     */
    void applyShadows(TFT_eSprite& source, TFT_eSprite& target);

    // ============================================================================
    // 3D DEPTH EFFECTS
    // ============================================================================

    /**
     * @brief Set 3D rotation
     * @param rotX X rotation angle
     * @param rotY Y rotation angle
     */
    void set3DRotation(float rotX, float rotY);

    /**
     * @brief Set perspective strength
     * @param perspective Perspective amount
     */
    void setPerspective(float perspective);

    /**
     * @brief Apply 3D transformation
     * @param source Source sprite
     * @param target Target sprite
     * @param depth Depth value for transformation
     */
    void apply3DTransform(TFT_eSprite& source, TFT_eSprite& target, float depth);

    /**
     * @brief Apply depth fog
     * @param sprite Target sprite
     * @param depth Depth value for fog
     */
    void applyDepthFog(TFT_eSprite& sprite, float depth);

    // ============================================================================
    // SCREEN EFFECTS
    // ============================================================================

    /**
     * @brief Trigger screen shake
     * @param intensity Shake intensity
     * @param duration Shake duration
     * @param frequency Shake frequency
     */
    void triggerScreenShake(float intensity, float duration, float frequency = 10.0f);

    /**
     * @brief Apply screen shake offset
     * @param x X offset output
     * @param y Y offset output
     */
    void applyScreenShake(int& x, int& y);

    /**
     * @brief Create screen flash
     * @param color Flash color
     * @param duration Flash duration
     * @param intensity Flash intensity
     */
    void createScreenFlash(uint16_t color, float duration, float intensity = 1.0f);

    /**
     * @brief Create fade transition
     * @param fromColor Start color
     * @param toColor End color
     * @param duration Fade duration
     */
    void createFadeTransition(uint16_t fromColor, uint16_t toColor, float duration);

    // ============================================================================
    // SPECIALIZED GAME EFFECTS
    // ============================================================================

    /**
     * @brief Create winning line effect
     * @param startRow Start row
     * @param startCol Start column
     * @param endRow End row
     * @param endCol End column
     * @param color Effect color
     */
    void createWinningLineEffect(int startRow, int startCol, int endRow, int endCol, uint16_t color);

    /**
     * @brief Create piece placement effect
     * @param row Placement row
     * @param col Placement column
     * @param pieceType Piece type (X or O)
     */
    void createPlacementEffect(int row, int col, int pieceType);

    /**
     * @brief Create AI thinking effect
     * @param row AI move row
     * @param col AI move column
     */
    void createAIThinkingEffect(int row, int col);

    /**
     * @brief Create power-up activation effect
     * @param x Effect X position
     * @param y Effect Y position
     * @param powerUpType Power-up type
     */
    void createPowerUpEffect(float x, float y, int powerUpType);

    /**
     * @brief Create celebration effect
     * @param intensity Celebration intensity
     */
    void createCelebrationEffect(float intensity = 1.0f);

    // ============================================================================
    // PERFORMANCE AND OPTIMIZATION
    // ============================================================================

    /**
     * @brief Optimize effects for performance
     * @param targetFrameTime Target frame time in milliseconds
     */
    void optimizeForPerformance(float targetFrameTime);

    /**
     * @brief Get performance metrics
     * @return Performance information
     */
    std::vector<float> getPerformanceMetrics() const;

    /**
     * @brief Get memory usage
     * @return Memory usage in bytes
     */
    uint32_t getMemoryUsage() const;

    /**
     * @brief Cleanup old effects
     */
    void cleanupOldEffects();

    /**
     * @brief Reset all effects
     */
    void resetAllEffects();

private:
    // Helper methods
    void initializeEffectBuffers();
    void updateAdvancedParticles(float deltaTime);
    void renderAdvancedParticles(TFT_eSprite& sprite);
    void updateScreenShake(float deltaTime);
    void applyEasingFunction(float& value, float progress, int easeType);
    uint16_t blendColorsWithDepth(uint16_t color, float depth);
    void generateElectricArcSegments(ElectricArc& arc);
    float calculateLightIntensity(float x, float y);
    void renderShadow(float x, float y, float size, TFT_eSprite& sprite);
    void createColorGradient(uint16_t fromColor, uint16_t toColor);
    void applyColorBlend(TFT_eSprite& sprite, uint16_t color, float intensity);
    float calculateParticlePhysics(AdvancedParticle& particle, float deltaTime);
    void renderParticleWithGlow(const AdvancedParticle& particle, TFT_eSprite& sprite);
};

#endif // TICTACTOE_VISUAL_EFFECTS_H