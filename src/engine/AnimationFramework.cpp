/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    ANIMATION FRAMEWORK ENGINE COMPONENT                    ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation:                                                            ║
 * ║  • Optimized animation update loop                                         ║
 * ║  • Memory-efficient animation pool                                         ║
 * ║  • Comprehensive easing function library                                  ║
 * ║  • High-performance interpolation algorithms                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "AnimationFramework.h"
#include <algorithm>
#include <cmath>

AnimationFramework::AnimationFramework()
    : nextAnimationId(0), nextSequenceId(0) {
    // Initialize all animations as inactive
    for (int i = 0; i < MAX_ANIMATIONS; i++) {
        propertyAnimations[i].active = false;
        transformAnimations[i].active = false;
    }
}

void AnimationFramework::begin() {
    // Clear all animations
    stopAllAnimations();
    sequences.clear();
    nextAnimationId = 0;
    nextSequenceId = 0;
}

void AnimationFramework::update(float deltaTime) {
    // Cap delta time to prevent huge jumps
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    // Update property animations
    for (int i = 0; i < MAX_ANIMATIONS; i++) {
        if (propertyAnimations[i].active) {
            updatePropertyAnimation(propertyAnimations[i], deltaTime);
        }
    }

    // Update transform animations
    for (int i = 0; i < MAX_ANIMATIONS; i++) {
        if (transformAnimations[i].active) {
            updateTransformAnimation(transformAnimations[i], deltaTime);
        }
    }

    // Update animation sequences
    for (auto it = sequences.begin(); it != sequences.end(); ) {
        if (!updateAnimationSequence(*it, deltaTime)) {
            it = sequences.erase(it);
        } else {
            ++it;
        }
    }
}

int AnimationFramework::animateProperty(
    float fromValue,
    float toValue,
    float duration,
    EasingFunction easing,
    AnimationCallback onUpdate,
    CompletionCallback onComplete,
    int loops,
    bool yoyo
) {
    int slot = findAvailablePropertySlot();
    if (slot == -1) return -1; // No available slots

    PropertyAnimation& anim = propertyAnimations[slot];
    anim.active = true;
    anim.duration = duration;
    anim.currentTime = 0.0f;
    anim.fromValue = fromValue;
    anim.toValue = toValue;
    anim.currentValue = fromValue;
    anim.easing = easing;
    anim.onUpdate = onUpdate;
    anim.onComplete = onComplete;
    anim.loops = loops > 0;
    anim.loopCount = loops;
    anim.currentLoop = 0;
    anim.yoyo = yoyo;
    anim.reversing = false;

    return slot;
}

int AnimationFramework::animateTransform(
    float fromX, float fromY,
    float toX, float toY,
    float fromScale, float toScale,
    float fromRotation, float toRotation,
    uint16_t fromColor, uint16_t toColor,
    float duration,
    EasingFunction easing,
    AnimationCallback onUpdate,
    CompletionCallback onComplete,
    int loops,
    bool yoyo
) {
    int slot = findAvailableTransformSlot();
    if (slot == -1) return -1; // No available slots

    TransformAnimation& anim = transformAnimations[slot];
    anim.active = true;
    anim.duration = duration;
    anim.currentTime = 0.0f;

    // Position
    anim.fromX = fromX;
    anim.fromY = fromY;
    anim.toX = toX;
    anim.toY = toY;
    anim.currentX = fromX;
    anim.currentY = fromY;
    anim.animatePosition = (fromX != toX || fromY != toY);

    // Scale
    anim.fromScale = fromScale;
    anim.toScale = toScale;
    anim.currentScale = fromScale;
    anim.animateScale = (fromScale != toScale);

    // Rotation
    anim.fromRotation = fromRotation;
    anim.toRotation = toRotation;
    anim.currentRotation = fromRotation;
    anim.animateRotation = (fromRotation != toRotation);

    // Color
    anim.fromColor = fromColor;
    anim.toColor = toColor;
    anim.currentColor = fromColor;
    anim.animateColor = (fromColor != toColor);

    anim.easing = easing;
    anim.onUpdate = onUpdate;
    anim.onComplete = onComplete;
    anim.loops = loops > 0;
    anim.loopCount = loops;
    anim.currentLoop = 0;
    anim.yoyo = yoyo;
    anim.reversing = false;

    return slot;
}

int AnimationFramework::createSequence(bool parallel, CompletionCallback onSequenceComplete) {
    AnimationSequence seq;
    seq.active = false;
    seq.currentAnimation = 0;
    seq.parallel = parallel;
    seq.onSequenceComplete = onSequenceComplete;

    sequences.push_back(seq);
    return sequences.size() - 1; // Return index as ID
}

bool AnimationFramework::addPropertyToSequence(
    int sequenceId,
    float fromValue,
    float toValue,
    float duration,
    EasingFunction easing,
    AnimationCallback onUpdate,
    CompletionCallback onComplete
) {
    if (sequenceId < 0 || sequenceId >= (int)sequences.size()) return false;

    PropertyAnimation anim;
    anim.active = false; // Will be activated by sequence
    anim.duration = duration;
    anim.currentTime = 0.0f;
    anim.fromValue = fromValue;
    anim.toValue = toValue;
    anim.currentValue = fromValue;
    anim.easing = easing;
    anim.onUpdate = onUpdate;
    anim.onComplete = onComplete;
    anim.loops = false;
    anim.loopCount = 0;
    anim.currentLoop = 0;
    anim.yoyo = false;
    anim.reversing = false;

    sequences[sequenceId].propertyAnimations.push_back(anim);
    return true;
}

bool AnimationFramework::startSequence(int sequenceId) {
    if (sequenceId < 0 || sequenceId >= (int)sequences.size()) return false;

    AnimationSequence& seq = sequences[sequenceId];
    seq.active = true;
    seq.currentAnimation = 0;

    // Start first animation or all if parallel
    if (seq.parallel) {
        // Activate all animations
        for (auto& anim : seq.propertyAnimations) {
            anim.active = true;
        }
        for (auto& anim : seq.transformAnimations) {
            anim.active = true;
        }
    } else {
        // Activate only first animation
        if (!seq.propertyAnimations.empty()) {
            seq.propertyAnimations[0].active = true;
        } else if (!seq.transformAnimations.empty()) {
            seq.transformAnimations[0].active = true;
        }
    }

    return true;
}

void AnimationFramework::stopAnimation(int animationId) {
    if (animationId >= 0 && animationId < MAX_ANIMATIONS) {
        propertyAnimations[animationId].active = false;
        transformAnimations[animationId].active = false;
    }
}

void AnimationFramework::stopAllAnimations() {
    for (int i = 0; i < MAX_ANIMATIONS; i++) {
        propertyAnimations[i].active = false;
        transformAnimations[i].active = false;
    }
    sequences.clear();
}

void AnimationFramework::pauseAnimation(int animationId) {
    // Pause functionality would require additional state tracking
    // For simplicity, this is a placeholder
}

void AnimationFramework::resumeAnimation(int animationId) {
    // Resume functionality would require additional state tracking
    // For simplicity, this is a placeholder
}

bool AnimationFramework::isAnimationActive(int animationId) {
    if (animationId >= 0 && animationId < MAX_ANIMATIONS) {
        return propertyAnimations[animationId].active || transformAnimations[animationId].active;
    }
    return false;
}

float AnimationFramework::getAnimationProgress(int animationId) {
    if (animationId >= 0 && animationId < MAX_ANIMATIONS) {
        if (propertyAnimations[animationId].active) {
            const auto& anim = propertyAnimations[animationId];
            return anim.duration > 0 ? anim.currentTime / anim.duration : 0.0f;
        }
        if (transformAnimations[animationId].active) {
            const auto& anim = transformAnimations[animationId];
            return anim.duration > 0 ? anim.currentTime / anim.duration : 0.0f;
        }
    }
    return -1.0f;
}

int AnimationFramework::getActiveAnimationCount() {
    int count = 0;
    for (int i = 0; i < MAX_ANIMATIONS; i++) {
        if (propertyAnimations[i].active) count++;
        if (transformAnimations[i].active) count++;
    }
    for (const auto& seq : sequences) {
        if (seq.active) count++;
    }
    return count;
}

int AnimationFramework::findAvailablePropertySlot() {
    for (int i = 0; i < MAX_ANIMATIONS; i++) {
        if (!propertyAnimations[i].active) return i;
    }
    return -1;
}

int AnimationFramework::findAvailableTransformSlot() {
    for (int i = 0; i < MAX_ANIMATIONS; i++) {
        if (!transformAnimations[i].active) return i;
    }
    return -1;
}

bool AnimationFramework::updatePropertyAnimation(PropertyAnimation& anim, float deltaTime) {
    if (!anim.active) return false;

    anim.currentTime += deltaTime;

    float progress = std::min(1.0f, anim.currentTime / anim.duration);

    // Apply easing and handle yoyo
    if (anim.yoyo && anim.reversing) {
        progress = 1.0f - progress;
    }
    float easedProgress = applyEasing(progress, anim.easing);

    // Interpolate value
    anim.currentValue = lerp(anim.fromValue, anim.toValue, easedProgress);

    // Call update callback
    if (anim.onUpdate) {
        anim.onUpdate(anim.currentValue);
    }

    // Check if animation complete
    if (anim.currentTime >= anim.duration) {
        if (anim.loops) {
            anim.currentLoop++;
            if (anim.loopCount > 0 && anim.currentLoop >= anim.loopCount) {
                // Animation complete
                anim.active = false;
                if (anim.onComplete) anim.onComplete();
                return false;
            } else {
                // Loop animation
                if (anim.yoyo) {
                    anim.reversing = !anim.reversing;
                }
                anim.currentTime = 0.0f;
                return true;
            }
        } else {
            // Animation complete
            anim.active = false;
            if (anim.onComplete) anim.onComplete();
            return false;
        }
    }

    return true;
}

bool AnimationFramework::updateTransformAnimation(TransformAnimation& anim, float deltaTime) {
    if (!anim.active) return false;

    anim.currentTime += deltaTime;

    float progress = std::min(1.0f, anim.currentTime / anim.duration);

    // Apply easing and handle yoyo
    if (anim.yoyo && anim.reversing) {
        progress = 1.0f - progress;
    }
    float easedProgress = applyEasing(progress, anim.easing);

    // Interpolate properties
    if (anim.animatePosition) {
        anim.currentX = lerp(anim.fromX, anim.toX, easedProgress);
        anim.currentY = lerp(anim.fromY, anim.toY, easedProgress);
    }
    if (anim.animateScale) {
        anim.currentScale = lerp(anim.fromScale, anim.toScale, easedProgress);
    }
    if (anim.animateRotation) {
        anim.currentRotation = lerp(anim.fromRotation, anim.toRotation, easedProgress);
    }
    if (anim.animateColor) {
        anim.currentColor = lerpColor(anim.fromColor, anim.toColor, easedProgress);
    }

    // Call update callback
    if (anim.onUpdate) {
        anim.onUpdate(easedProgress);
    }

    // Check if animation complete
    if (anim.currentTime >= anim.duration) {
        if (anim.loops) {
            anim.currentLoop++;
            if (anim.loopCount > 0 && anim.currentLoop >= anim.loopCount) {
                // Animation complete
                anim.active = false;
                if (anim.onComplete) anim.onComplete();
                return false;
            } else {
                // Loop animation
                if (anim.yoyo) {
                    anim.reversing = !anim.reversing;
                }
                anim.currentTime = 0.0f;
                return true;
            }
        } else {
            // Animation complete
            anim.active = false;
            if (anim.onComplete) anim.onComplete();
            return false;
        }
    }

    return true;
}

bool AnimationFramework::updateAnimationSequence(AnimationSequence& seq, float deltaTime) {
    if (!seq.active) return false;

    if (seq.parallel) {
        // Update all active animations
        bool anyActive = false;

        // Update property animations
        for (auto& anim : seq.propertyAnimations) {
            if (anim.active) {
                anyActive = true;
                updatePropertyAnimation(anim, deltaTime);
            }
        }

        // Update transform animations
        for (auto& anim : seq.transformAnimations) {
            if (anim.active) {
                anyActive = true;
                updateTransformAnimation(anim, deltaTime);
            }
        }

        if (!anyActive) {
            seq.active = false;
            if (seq.onSequenceComplete) seq.onSequenceComplete();
            return false;
        }
    } else {
        // Sequential execution
        bool currentComplete = true;

        // Check current property animation
        if (seq.currentAnimation < (int)seq.propertyAnimations.size()) {
            auto& anim = seq.propertyAnimations[seq.currentAnimation];
            if (anim.active) {
                currentComplete = !updatePropertyAnimation(anim, deltaTime);
            }
        }
        // Check current transform animation
        else if (seq.currentAnimation - (int)seq.propertyAnimations.size() < (int)seq.transformAnimations.size()) {
            int transformIndex = seq.currentAnimation - (int)seq.propertyAnimations.size();
            auto& anim = seq.transformAnimations[transformIndex];
            if (anim.active) {
                currentComplete = !updateTransformAnimation(anim, deltaTime);
            }
        }

        // Move to next animation if current is complete
        if (currentComplete) {
            seq.currentAnimation++;

            // Start next animation if available
            if (seq.currentAnimation < (int)(seq.propertyAnimations.size() + seq.transformAnimations.size())) {
                if (seq.currentAnimation < (int)seq.propertyAnimations.size()) {
                    seq.propertyAnimations[seq.currentAnimation].active = true;
                } else {
                    int transformIndex = seq.currentAnimation - (int)seq.propertyAnimations.size();
                    seq.transformAnimations[transformIndex].active = true;
                }
            } else {
                // Sequence complete
                seq.active = false;
                if (seq.onSequenceComplete) seq.onSequenceComplete();
                return false;
            }
        }
    }

    return true;
}

float AnimationFramework::applyEasing(float t, EasingFunction easing) {
    return easing ? easing(t) : t;
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

float AnimationFramework::lerp(float from, float to, float t) {
    return from + (to - from) * clamp(t, 0.0f, 1.0f);
}

uint16_t AnimationFramework::lerpColor(uint16_t fromColor, uint16_t toColor, float t) {
    if (t <= 0.0f) return fromColor;
    if (t >= 1.0f) return toColor;

    // Extract RGB components (RGB565)
    uint8_t r1 = (fromColor >> 11) & 0x1F;
    uint8_t g1 = (fromColor >> 5) & 0x3F;
    uint8_t b1 = fromColor & 0x1F;

    uint8_t r2 = (toColor >> 11) & 0x1F;
    uint8_t g2 = (toColor >> 5) & 0x3F;
    uint8_t b2 = toColor & 0x1F;

    // Blend
    uint8_t r = r1 + (uint8_t)((r2 - r1) * t);
    uint8_t g = g1 + (uint8_t)((g2 - g1) * t);
    uint8_t b = b1 + (uint8_t)((b2 - b1) * t);

    return (r << 11) | (g << 5) | b;
}

float AnimationFramework::map(float value, float fromLow, float fromHigh, float toLow, float toHigh) {
    return toLow + (value - fromLow) * (toHigh - toLow) / (fromHigh - fromLow);
}

float AnimationFramework::clamp(float value, float min, float max) {
    return std::max(min, std::min(max, value));
}

// ============================================================================
// EASING FUNCTIONS
// ============================================================================

EasingFunction AnimationFramework::linear() {
    return [](float t) { return t; };
}

EasingFunction AnimationFramework::quadIn() {
    return [](float t) { return t * t; };
}

EasingFunction AnimationFramework::quadOut() {
    return [](float t) { return 1 - (1 - t) * (1 - t); };
}

EasingFunction AnimationFramework::quadInOut() {
    return [](float t) {
        return t < 0.5f ? 2 * t * t : 1 - pow(-2 * t + 2, 2) / 2;
    };
}

EasingFunction AnimationFramework::cubicIn() {
    return [](float t) { return t * t * t; };
}

EasingFunction AnimationFramework::cubicOut() {
    return [](float t) { return 1 - pow(1 - t, 3); };
}

EasingFunction AnimationFramework::cubicInOut() {
    return [](float t) {
        return t < 0.5f ? 4 * t * t * t : 1 - pow(-2 * t + 2, 3) / 2;
    };
}

EasingFunction AnimationFramework::quartIn() {
    return [](float t) { return t * t * t * t; };
}

EasingFunction AnimationFramework::quartOut() {
    return [](float t) { return 1 - pow(1 - t, 4); };
}

EasingFunction AnimationFramework::quartInOut() {
    return [](float t) {
        return t < 0.5f ? 8 * t * t * t * t : 1 - pow(-2 * t + 2, 4) / 2;
    };
}

EasingFunction AnimationFramework::quintIn() {
    return [](float t) { return t * t * t * t * t; };
}

EasingFunction AnimationFramework::quintOut() {
    return [](float t) { return 1 - pow(1 - t, 5); };
}

EasingFunction AnimationFramework::quintInOut() {
    return [](float t) {
        return t < 0.5f ? 16 * t * t * t * t * t : 1 - pow(-2 * t + 2, 5) / 2;
    };
}

EasingFunction AnimationFramework::sineIn() {
    return [](float t) { return 1 - cos((t * PI) / 2); };
}

EasingFunction AnimationFramework::sineOut() {
    return [](float t) { return sin((t * PI) / 2); };
}

EasingFunction AnimationFramework::sineInOut() {
    return [](float t) { return -(cos(PI * t) - 1) / 2; };
}

EasingFunction AnimationFramework::expoIn() {
    return [](float t) { return t == 0 ? 0 : pow(2, 10 * t - 10); };
}

EasingFunction AnimationFramework::expoOut() {
    return [](float t) { return t == 1 ? 1 : 1 - pow(2, -10 * t); };
}

EasingFunction AnimationFramework::expoInOut() {
    return [](float t) {
        return t == 0 ? 0 : t == 1 ? 1 : t < 0.5f
            ? pow(2, 20 * t - 10) / 2
            : (2 - pow(2, -20 * t + 10)) / 2;
    };
}

EasingFunction AnimationFramework::circIn() {
    return [](float t) { return 1 - sqrt(1 - pow(t, 2)); };
}

EasingFunction AnimationFramework::circOut() {
    return [](float t) { return sqrt(1 - pow(t - 1, 2)); };
}

EasingFunction AnimationFramework::circInOut() {
    return [](float t) {
        return t < 0.5f
            ? (1 - sqrt(1 - pow(2 * t, 2))) / 2
            : (sqrt(1 - pow(-2 * t + 2, 2)) + 1) / 2;
    };
}

EasingFunction AnimationFramework::backIn() {
    return [](float t) {
        const float c1 = 1.70158f;
        const float c3 = c1 + 1;
        return c3 * t * t * t - c1 * t * t;
    };
}

EasingFunction AnimationFramework::backOut() {
    return [](float t) {
        const float c1 = 1.70158f;
        const float c3 = c1 + 1;
        return 1 + c3 * pow(t - 1, 3) + c1 * pow(t - 1, 2);
    };
}

EasingFunction AnimationFramework::backInOut() {
    return [](float t) {
        const float c1 = 1.70158f;
        const float c2 = c1 * 1.525f;
        return t < 0.5f
            ? (pow(2 * t, 2) * ((c2 + 1) * 2 * t - c2)) / 2
            : (pow(2 * t - 2, 2) * ((c2 + 1) * (t * 2 - 2) + c2) + 2) / 2;
    };
}

EasingFunction AnimationFramework::elasticIn() {
    return [](float t) {
        const float c4 = (2 * PI) / 3;
        return t == 0 ? 0 : t == 1 ? 1 : -pow(2, 10 * t - 10) * sin((t * 10 - 10.75f) * c4);
    };
}

EasingFunction AnimationFramework::elasticOut() {
    return [](float t) {
        const float c4 = (2 * PI) / 3;
        return t == 0 ? 0 : t == 1 ? 1 : pow(2, -10 * t) * sin((t * 10 - 0.75f) * c4) + 1;
    };
}

EasingFunction AnimationFramework::elasticInOut() {
    return [](float t) {
        const float c5 = (2 * PI) / 4.5f;
        return t == 0 ? 0 : t == 1 ? 1 : t < 0.5f
            ? -(pow(2, 20 * t - 10) * sin((20 * t - 11.125f) * c5)) / 2
            : (pow(2, -20 * t + 10) * sin((20 * t - 11.125f) * c5)) / 2 + 1;
    };
}

EasingFunction AnimationFramework::bounceIn() {
    return [](float t) { return 1 - bounceOut()(1 - t); };
}

EasingFunction AnimationFramework::bounceOut() {
    return [](float t) {
        const float n1 = 7.5625f;
        const float d1 = 2.75f;

        if (t < 1 / d1) {
            return n1 * t * t;
        } else if (t < 2 / d1) {
            return n1 * (t -= 1.5f / d1) * t + 0.75f;
        } else if (t < 2.5 / d1) {
            return n1 * (t -= 2.25f / d1) * t + 0.9375f;
        } else {
            return n1 * (t -= 2.625f / d1) * t + 0.984375f;
        }
    };
}

EasingFunction AnimationFramework::bounceInOut() {
    return [](float t) {
        return t < 0.5f
            ? (1 - bounceOut()(1 - 2 * t)) / 2
            : (1 + bounceOut()(2 * t - 1)) / 2;
    };
}