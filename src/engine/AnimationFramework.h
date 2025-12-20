/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    ANIMATION FRAMEWORK ENGINE COMPONENT                    ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Comprehensive easing function library                                  ║
 * ║  • Property animation system                                               ║
 * ║  • Tweening and interpolation                                              ║
 * ║  • Sequential and parallel animation support                               ║
 * ║  • Animation callbacks and events                                          ║
 * ║  • Performance optimized for embedded systems                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef ANIMATION_FRAMEWORK_H
#define ANIMATION_FRAMEWORK_H

#include <Arduino.h>
#include <functional>
#include <vector>

/**
 * @brief Animation easing function type
 */
typedef std::function<float(float)> EasingFunction;

/**
 * @brief Animation update callback type
 */
typedef std::function<void(float)> AnimationCallback;

/**
 * @brief Animation completion callback type
 */
typedef std::function<void()> CompletionCallback;

/**
 * @brief Property animation data
 */
struct PropertyAnimation {
    bool active;                  // Is animation active
    float duration;               // Animation duration in seconds
    float currentTime;            // Current elapsed time
    float fromValue;              // Start value
    float toValue;                // End value
    float currentValue;           // Current interpolated value
    EasingFunction easing;        // Easing function to use
    AnimationCallback onUpdate;   // Update callback
    CompletionCallback onComplete; // Completion callback
    bool loops;                   // Does animation loop
    int loopCount;                // Number of loops (-1 = infinite)
    int currentLoop;              // Current loop iteration
    bool yoyo;                    // Does animation reverse direction
    bool reversing;               // Currently reversing (for yoyo)
};

/**
 * @brief Animation data for transform-based animations
 */
struct TransformAnimation {
    bool active;                  // Is animation active
    float duration;               // Animation duration in seconds
    float currentTime;            // Current elapsed time

    // Position animation
    float fromX, fromY;           // Start position
    float toX, toY;               // End position
    float currentX, currentY;     // Current position

    // Scale animation
    float fromScale;              // Start scale
    float toScale;                // End scale
    float currentScale;           // Current scale

    // Rotation animation
    float fromRotation;           // Start rotation in degrees
    float toRotation;             // End rotation in degrees
    float currentRotation;        // Current rotation

    // Color animation
    uint16_t fromColor;           // Start color
    uint16_t toColor;             // End color
    uint16_t currentColor;        // Current color

    EasingFunction easing;        // Easing function
    AnimationCallback onUpdate;   // Update callback
    CompletionCallback onComplete; // Completion callback
    bool loops;                   // Does animation loop
    int loopCount;                // Number of loops (-1 = infinite)
    int currentLoop;              // Current loop iteration
    bool yoyo;                    // Does animation reverse direction
    bool reversing;               // Currently reversing

    // Animation flags
    bool animatePosition;         // Animate position
    bool animateScale;            // Animate scale
    bool animateRotation;         // Animate rotation
    bool animateColor;            // Animate color
};

/**
 * @brief Animation sequence for complex multi-part animations
 */
struct AnimationSequence {
    std::vector<PropertyAnimation> propertyAnimations;
    std::vector<TransformAnimation> transformAnimations;
    bool active;                  // Is sequence active
    int currentAnimation;         // Current animation index
    bool parallel;                // Run animations in parallel
    CompletionCallback onSequenceComplete; // Sequence completion callback
};

/**
 * @brief Comprehensive animation framework
 */
class AnimationFramework {
public:
    /**
     * @brief Maximum number of concurrent animations
     */
    static const int MAX_ANIMATIONS = 32;

    /**
     * @brief Construct animation framework
     */
    AnimationFramework();

    /**
     * @brief Initialize animation framework
     */
    void begin();

    /**
     * @brief Update all active animations
     * @param deltaTime Time since last frame in seconds
     */
    void update(float deltaTime);

    /**
     * @brief Animate a single property value
     * @param fromValue Start value
     * @param toValue End value
     * @param duration Animation duration in seconds
     * @param easing Easing function
     * @param onUpdate Update callback
     * @param onComplete Completion callback (optional)
     * @param loops Number of loops (0 = no loop, -1 = infinite)
     * @param yoyo Enable yoyo/reverse animation
     * @return Animation ID or -1 if failed
     */
    int animateProperty(
        float fromValue,
        float toValue,
        float duration,
        EasingFunction easing,
        AnimationCallback onUpdate,
        CompletionCallback onComplete = nullptr,
        int loops = 0,
        bool yoyo = false
    );

    /**
     * @brief Animate transform properties
     * @param fromX Start X position
     * @param fromY Start Y position
     * @param toX End X position
     * @param toY End Y position
     * @param fromScale Start scale
     * @param toScale End scale
     * @param fromRotation Start rotation in degrees
     * @param toRotation End rotation in degrees
     * @param fromColor Start color (optional)
     * @param toColor End color (optional)
     * @param duration Animation duration
     * @param easing Easing function
     * @param onUpdate Update callback
     * @param onComplete Completion callback (optional)
     * @param loops Number of loops (0 = no loop, -1 = infinite)
     * @param yoyo Enable yoyo/reverse animation
     * @return Animation ID or -1 if failed
     */
    int animateTransform(
        float fromX, float fromY,
        float toX, float toY,
        float fromScale, float toScale,
        float fromRotation, float toRotation,
        uint16_t fromColor, uint16_t toColor,
        float duration,
        EasingFunction easing,
        AnimationCallback onUpdate,
        CompletionCallback onComplete = nullptr,
        int loops = 0,
        bool yoyo = false
    );

    /**
     * @brief Create animation sequence
     * @param parallel Run animations in parallel
     * @param onSequenceComplete Sequence completion callback
     * @return Sequence ID or -1 if failed
     */
    int createSequence(bool parallel = false, CompletionCallback onSequenceComplete = nullptr);

    /**
     * @brief Add property animation to sequence
     * @param sequenceId Sequence ID
     * @param fromValue Start value
     * @param toValue End value
     * @param duration Animation duration
     * @param easing Easing function
     * @param onUpdate Update callback
     * @param onComplete Completion callback (optional)
     * @return True if added successfully
     */
    bool addPropertyToSequence(
        int sequenceId,
        float fromValue,
        float toValue,
        float duration,
        EasingFunction easing,
        AnimationCallback onUpdate,
        CompletionCallback onComplete = nullptr
    );

    /**
     * @brief Start animation sequence
     * @param sequenceId Sequence ID
     * @return True if started successfully
     */
    bool startSequence(int sequenceId);

    /**
     * @brief Stop animation by ID
     * @param animationId Animation ID
     */
    void stopAnimation(int animationId);

    /**
     * @brief Stop all animations
     */
    void stopAllAnimations();

    /**
     * @brief Pause animation by ID
     * @param animationId Animation ID
     */
    void pauseAnimation(int animationId);

    /**
     * @brief Resume animation by ID
     * @param animationId Animation ID
     */
    void resumeAnimation(int animationId);

    /**
     * @brief Check if animation is active
     * @param animationId Animation ID
     * @return True if animation is active
     */
    bool isAnimationActive(int animationId);

    /**
     * @brief Get animation progress
     * @param animationId Animation ID
     * @return Progress (0.0 to 1.0) or -1 if not found
     */
    float getAnimationProgress(int animationId);

    /**
     * @brief Get active animation count
     * @return Number of active animations
     */
    int getActiveAnimationCount();

    // ============================================================================
    // EASING FUNCTIONS
    // ============================================================================

    /**
     * @brief Linear easing (no acceleration)
     */
    static EasingFunction linear();

    /**
     * @brief Quadratic easing in
     */
    static EasingFunction quadIn();

    /**
     * @brief Quadratic easing out
     */
    static EasingFunction quadOut();

    /**
     * @brief Quadratic easing in-out
     */
    static EasingFunction quadInOut();

    /**
     * @brief Cubic easing in
     */
    static EasingFunction cubicIn();

    /**
     * @brief Cubic easing out
     */
    static EasingFunction cubicOut();

    /**
     * @brief Cubic easing in-out
     */
    static EasingFunction cubicInOut();

    /**
     * @brief Quartic easing in
     */
    static EasingFunction quartIn();

    /**
     * @brief Quartic easing out
     */
    static EasingFunction quartOut();

    /**
     * @brief Quartic easing in-out
     */
    static EasingFunction quartInOut();

    /**
     * @brief Quintic easing in
     */
    static EasingFunction quintIn();

    /**
     * @brief Quintic easing out
     */
    static EasingFunction quintOut();

    /**
     * @brief Quintic easing in-out
     */
    static EasingFunction quintInOut();

    /**
     * @brief Sine easing in
     */
    static EasingFunction sineIn();

    /**
     * @brief Sine easing out
     */
    static EasingFunction sineOut();

    /**
     * @brief Sine easing in-out
     */
    static EasingFunction sineInOut();

    /**
     * @brief Exponential easing in
     */
    static EasingFunction expoIn();

    /**
     * @brief Exponential easing out
     */
    static EasingFunction expoOut();

    /**
     * @brief Exponential easing in-out
     */
    static EasingFunction expoInOut();

    /**
     * @ Circular easing in
     */
    static EasingFunction circIn();

    /**
     * @brief Circular easing out
     */
    static EasingFunction circOut();

    /**
     * @brief Circular easing in-out
     */
    static EasingFunction circInOut();

    /**
     * @brief Back easing in
     */
    static EasingFunction backIn();

    /**
     * @brief Back easing out
     */
    static EasingFunction backOut();

    /**
     * @brief Back easing in-out
     */
    static EasingFunction backInOut();

    /**
     * @brief Elastic easing in
     */
    static EasingFunction elasticIn();

    /**
     * @brief Elastic easing out
     */
    static EasingFunction elasticOut();

    /**
     * @brief Elastic easing in-out
     */
    static EasingFunction elasticInOut();

    /**
     * @brief Bounce easing in
     */
    static EasingFunction bounceIn();

    /**
     * @brief Bounce easing out
     */
    static EasingFunction bounceOut();

    /**
     * @brief Bounce easing in-out
     */
    static EasingFunction bounceInOut();

    // ============================================================================
    // UTILITY FUNCTIONS
    // ============================================================================

    /**
     * @brief Interpolate between two float values
     * @param from Start value
     * @param to End value
     * @param t Interpolation factor (0.0 to 1.0)
     * @return Interpolated value
     */
    static float lerp(float from, float to, float t);

    /**
     * @brief Interpolate between two colors
     * @param fromColor Start color (RGB565)
     * @param toColor End color (RGB565)
     * @param t Interpolation factor (0.0 to 1.0)
     * @return Interpolated color
     */
    static uint16_t lerpColor(uint16_t fromColor, uint16_t toColor, float t);

    /**
     * @brief Map value from one range to another
     * @param value Input value
     * @param fromLow Input range minimum
     * @param fromHigh Input range maximum
     * @param toLow Output range minimum
     * @param toHigh Output range maximum
     * @return Mapped value
     */
    static float map(float value, float fromLow, float fromHigh, float toLow, float toHigh);

    /**
     * @brief Clamp value between min and max
     * @param value Input value
     * @param min Minimum value
     * @param max Maximum value
     * @return Clamped value
     */
    static float clamp(float value, float min, float max);

private:
    PropertyAnimation propertyAnimations[MAX_ANIMATIONS];
    TransformAnimation transformAnimations[MAX_ANIMATIONS];
    std::vector<AnimationSequence> sequences;
    int nextAnimationId;
    int nextSequenceId;

    /**
     * @brief Find next available animation slot
     * @return Available slot index or -1 if none available
     */
    int findAvailablePropertySlot();

    /**
     * @brief Find next available transform animation slot
     * @return Available slot index or -1 if none available
     */
    int findAvailableTransformSlot();

    /**
     * @brief Update property animation
     * @param anim Animation reference
     * @param deltaTime Time since last frame
     * @return True if animation is still active
     */
    bool updatePropertyAnimation(PropertyAnimation& anim, float deltaTime);

    /**
     * @brief Update transform animation
     * @param anim Animation reference
     * @param deltaTime Time since last frame
     * @return True if animation is still active
     */
    bool updateTransformAnimation(TransformAnimation& anim, float deltaTime);

    /**
     * @brief Update animation sequence
     * @param seq Sequence reference
     * @param deltaTime Time since last frame
     * @return True if sequence is still active
     */
    bool updateAnimationSequence(AnimationSequence& seq, float deltaTime);

    /**
     * @brief Apply easing to value
     * @param t Linear progress (0.0 to 1.0)
     * @param easing Easing function
     * @return Eased value
     */
    static float applyEasing(float t, EasingFunction easing);
};

#endif // ANIMATION_FRAMEWORK_H