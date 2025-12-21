/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              ENHANCED AUDIO/HAPTIC SYSTEM ENGINE COMPONENT                  ║
 * ║                    Advanced Sensory Experience Engine                        ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation of advanced audio synthesis and haptic feedback              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "EnhancedAudioHapticSystem.h"
#include <algorithm>
#include <random>

// ============================================================================
// CONSTRUCTOR / DESTRUCTOR
// ============================================================================

EnhancedAudioHapticSystem::EnhancedAudioHapticSystem()
    : currentIntensity(0.0f)
    , powerSavingMode(false)
    , hapticOnlyMode(false)
    , enhancedSpatialAudio(true)
    , visualIndicatorsEnabled(false)
    , lastUpdateTime(0) {

    // Initialize with default configs
    audioConfig = getDefaultEnhancedAudioConfig();
    hapticConfig = getDefaultEnhancedHapticConfig();

    // Initialize game state
    memset(&currentGameState, 0, sizeof(currentGameState));

    // Initialize performance metrics
    performanceMetrics["audio_cpu_usage"] = 0.0f;
    performanceMetrics["haptic_cpu_usage"] = 0.0f;
    performanceMetrics["memory_usage"] = 0.0f;
    performanceMetrics["battery_drain"] = 0.0f;
}

EnhancedAudioHapticSystem::~EnhancedAudioHapticSystem() {
    // Cleanup resources
    activeSynths.clear();
    activePatterns.clear();
    enhancedCallbacks.clear();
}

// ============================================================================
// INITIALIZATION
// ============================================================================

void EnhancedAudioHapticSystem::begin(const EnhancedAudioConfig& audioConfig,
                                     const EnhancedHapticConfig& hapticConfig) {
    this->audioConfig = audioConfig;
    this->hapticConfig = hapticConfig;

    // Initialize effect libraries
    initializeEnhancedSounds();
    initializeAdvancedHaptics();
    initializeAudioThemes();

    // Reset state
    activeSynths.clear();
    activePatterns.clear();
    currentIntensity = 0.0f;
    powerSavingMode = false;

    lastUpdateTime = millis();
}

void EnhancedAudioHapticSystem::update(unsigned long currentTime) {
    if (!audioConfig.enabled && !hapticConfig.enabled) return;

    // Update performance metrics periodically
    if (currentTime - lastUpdateTime > 100) { // Every 100ms
        updatePerformanceMetrics();
        lastUpdateTime = currentTime;
    }

    // Process active procedural audio synthesizers
    for (auto it = activeSynths.begin(); it != activeSynths.end();) {
        AudioSynthState& synth = *it;
        unsigned long elapsed = currentTime - synth.startTime;

        if (elapsed >= synth.duration) {
            // Synth finished, remove it
            it = activeSynths.erase(it);
        } else {
            // Update synth phase
            float time = elapsed / 1000.0f;
            synth.phase += synth.phaseIncrement;
            synth.currentAmplitude = applyEnvelope(1.0f,
                enhancedSoundEffects[SOUND_CUSTOM].envelope, time, synth.duration / 1000.0f);
            ++it;
        }
    }

    // Process active haptic patterns
    for (auto it = activePatterns.begin(); it != activePatterns.end();) {
        HapticPatternState& pattern = *it;
        unsigned long elapsed = currentTime - pattern.startTime;

        // Check if pattern is complete
        unsigned long totalPatternTime = 0;
        for (int step : pattern.pattern) {
            totalPatternTime += step;
        }

        if (elapsed >= totalPatternTime) {
            // Pattern complete, check if it should repeat
            const AdvancedHapticEffect* effect = getAdvancedHapticEffect(pattern.basePattern);
            if (effect && effect->repeat && (effect->repeatCount == -1 || pattern.currentStep < effect->repeatCount)) {
                // Restart pattern
                pattern.startTime = currentTime;
                pattern.currentStep = 0;
                ++it;
            } else {
                // Remove completed pattern
                it = activePatterns.erase(it);
            }
        } else {
            // Process current step
            unsigned long stepTime = 0;
            for (int i = 0; i <= pattern.currentStep && i < (int)pattern.pattern.size(); i++) {
                if (i < pattern.currentStep) {
                    stepTime += pattern.pattern[i];
                } else {
                    // Check if we should advance to next step
                    if (elapsed >= stepTime + pattern.pattern[i]) {
                        pattern.currentStep++;
                        if (pattern.currentStep < (int)pattern.pattern.size()) {
                            // Apply haptic for next step
                            bool active = (pattern.pattern[pattern.currentStep] > 0);
                            float intensity = (pattern.currentStep < (int)pattern.intensities.size()) ?
                                            pattern.intensities[pattern.currentStep] : pattern.currentIntensity;
                            setEnhancedHapticHardware(active, intensity);
                        }
                    }
                    break;
                }
            }
            ++it;
        }
    }

    // Update game intensity if dynamic mode is enabled
    if (audioConfig.dynamicIntensityEnabled || hapticConfig.adaptiveIntensityEnabled) {
        float newIntensity = calculateGameIntensity(currentGameState);
        if (std::abs(newIntensity - currentIntensity) > 0.01f) {
            currentIntensity = newIntensity;
        }
    }

    // Apply power-saving optimizations if enabled
    if (powerSavingMode) {
        optimizeForPowerSaving(0.0f); // Will use actual battery level if available
    }
}

void EnhancedAudioHapticSystem::updateGameState(const GameState& state) {
    currentGameState = state;

    // Trigger intensity-based audio/haptic changes
    if (audioConfig.dynamicIntensityEnabled || hapticConfig.adaptiveIntensityEnabled) {
        float newIntensity = calculateGameIntensity(state);

        // Trigger intensity change notifications
        if (std::abs(newIntensity - currentIntensity) > 0.1f) {
            GameIntensity oldLevel = INTENSITY_MINIMAL;
            GameIntensity newLevel = INTENSITY_MINIMAL;

            if (currentIntensity > 0.75f) oldLevel = INTENSITY_HIGH;
            else if (currentIntensity > 0.5f) oldLevel = INTENSITY_MEDIUM;
            else if (currentIntensity > 0.25f) oldLevel = INTENSITY_LOW;

            if (newIntensity > 0.75f) newLevel = INTENSITY_HIGH;
            else if (newIntensity > 0.5f) newLevel = INTENSITY_MEDIUM;
            else if (newIntensity > 0.25f) newLevel = INTENSITY_LOW;

            if (oldLevel != newLevel) {
                // Play intensity change sound
                EnhancedSoundId intensitySound = SOUND_INTENSITY_LOW;
                if (newLevel == INTENSITY_HIGH) intensitySound = SOUND_INTENSITY_HIGH;
                else if (newLevel == INTENSITY_MEDIUM) intensitySound = SOUND_INTENSITY_MEDIUM;

                playEnhancedSound(intensitySound);
            }
        }

        currentIntensity = newIntensity;
    }

    // Handle game state-specific audio/haptic
    if (state.dangerMode && !powerSavingMode) {
        // Play danger warning if not already playing
        static bool dangerPlaying = false;
        if (!dangerPlaying) {
            playEnhancedSound(SOUND_DANGER_WARNING, 0.7f);
            playPhysiologicalHaptic(HAPTIC_HEARTBEAT_FAST, 2.0f, 0.8f, -1);
            dangerPlaying = true;
        }
    }

    if (state.celebrationMode) {
        // Play celebration effects
        playEnhancedSound(SOUND_CELEBRATION_LONG);
        triggerAdvancedHaptic(HAPTIC_CELEBRATION_FIREWORKS);
    }

    // Handle time pressure
    if (state.timeRemaining < 10.0f && state.timeRemaining > 0.0f) {
        // Increase tempo of warning sounds based on time remaining
        float urgency = 1.0f - (state.timeRemaining / 10.0f);
        triggerAdvancedHaptic(HAPTIC_HEARTBEAT_PANIC, 0.5f + urgency * 0.5f, 100);
    }
}

// ============================================================================
// ENHANCED AUDIO PLAYBACK
// ============================================================================

bool EnhancedAudioHapticSystem::playEnhancedSound(EnhancedSoundId soundId, float volume, GameIntensity intensity) {
    if (!audioConfig.enabled) return false;

    // In haptic-only mode, only trigger haptics
    if (hapticOnlyMode) {
        const EnhancedSoundEffect* effect = getEnhancedSoundEffect(soundId);
        if (effect && effect->hapticEnabled) {
            return triggerAdvancedHaptic(effect->hapticPattern, effect->hapticDelay);
        }
        return false;
    }

    const EnhancedSoundEffect* effect = getEnhancedSoundEffect(soundId);
    if (!effect) return false;

    // Apply intensity adaptation if requested
    float actualIntensity = (intensity == INTENSITY_DYNAMIC) ? currentIntensity : (intensity / 100.0f);
    EnhancedSoundEffect adaptedEffect = adaptSoundToIntensity(*effect, actualIntensity);

    // Apply theme modifications
    adaptedEffect = applyThemeModifications(adaptedEffect);

    float actualVolume = (volume >= 0.0f) ? volume : adaptedEffect.volume;
    actualVolume *= audioConfig.masterVolume;

    // Generate enhanced tone
    generateEnhancedTone(adaptedEffect, actualVolume, actualIntensity);

    // Trigger associated haptic if enabled
    if (hapticConfig.enabled && adaptedEffect.hapticEnabled) {
        triggerAdvancedHaptic(adaptedEffect.hapticPattern, -1.0f, -1);
    }

    // Notify callbacks
    notifyEnhancedCallbacks(soundId, adaptedEffect.hapticEnabled ? adaptedEffect.hapticPattern : HAPTIC_NONE, currentGameState);

    return true;
}

bool EnhancedAudioHapticSystem::playProceduralSound(const ProceduralAudioParams& params, int duration, float volume, bool haptic) {
    if (!audioConfig.enabled || !audioConfig.proceduralEnabled) return false;

    // In haptic-only mode, only trigger haptics
    if (hapticOnlyMode) {
        return haptic ? triggerAdvancedHaptic(HAPTIC_TAP) : false;
    }

    // Create synthesizer state
    AudioSynthState synth;
    synth.active = true;
    synth.startTime = millis();
    synth.duration = duration;
    synth.params = params;
    synth.phase = 0.0f;
    synth.phaseIncrement = params.baseFrequency / audioConfig.sampleRate;
    synth.currentAmplitude = 0.0f;

    // Add to active synthesizers
    if (activeSynths.size() < (size_t)audioConfig.maxConcurrentSounds) {
        activeSynths.push_back(synth);
    }

    // Trigger haptic if requested
    if (haptic && hapticConfig.enabled) {
        triggerAdvancedHaptic(HAPTIC_TAP);
    }

    return true;
}

bool EnhancedAudioHapticSystem::playAdaptiveMelody(const float* baseMelody, const int* baseDurations, int length, float adaptationLevel) {
    if (!audioConfig.enabled || !baseMelody || !baseDurations || length <= 0) return false;

    // Adapt melody based on game state
    std::vector<float> adaptedMelody;
    std::vector<int> adaptedDurations;

    for (int i = 0; i < length; i++) {
        float adaptedFreq = baseMelody[i];
        int adaptedDur = baseDurations[i];

        // Apply intensity-based adaptation
        if (adaptationLevel > 0.0f) {
            float intensityMultiplier = 1.0f + (currentIntensity - 0.5f) * adaptationLevel;
            adaptedFreq *= intensityMultiplier;

            // Adjust duration based on intensity (faster when more intense)
            float tempoMultiplier = 1.0f + currentIntensity * adaptationLevel * 0.5f;
            adaptedDur = (int)(adaptedDur / tempoMultiplier);
        }

        adaptedMelody.push_back(adaptedFreq);
        adaptedDurations.push_back(adaptedDur);
    }

    // Play adapted melody using existing system
    // Convert to expected format for playMelody
    std::vector<int> intMelody;
    for (float freq : adaptedMelody) {
        intMelody.push_back((int)freq);
    }

    // This would integrate with the base AudioHapticSystem::playMelody
    // For now, play as individual notes
    for (int i = 0; i < length; i++) {
        playProceduralSound({intMelody[i], 0.0f, 0.0f, 0, 0, false}, adaptedDurations[i], 0.7f, i == 0);
        delay(adaptedDurations[i] / 2); // Small delay between notes
    }

    return true;
}

bool EnhancedAudioHapticSystem::playSpatialSound(EnhancedSoundId soundId, float xPosition, float yPosition, float distance, float volume) {
    if (!audioConfig.enabled || !audioConfig.spatialAudioEnabled) {
        return playEnhancedSound(soundId, volume);
    }

    const EnhancedSoundEffect* effect = getEnhancedSoundEffect(soundId);
    if (!effect) return false;

    // Process spatial audio positioning
    auto spatialFreqs = processSpatialAudio(effect->baseFrequency, xPosition, yPosition, distance);

    // For M5Stack, we'll simulate spatial audio through volume and frequency adjustments
    float leftVolume = volume * audioConfig.masterVolume;
    float rightVolume = volume * audioConfig.masterVolume;

    // Adjust volumes based on spatial position
    leftVolume *= (1.0f - std::max(0.0f, -xPosition)); // Left side louder when x < 0
    rightVolume *= (1.0f - std::max(0.0f, xPosition));  // Right side louder when x > 0

    // Apply distance attenuation
    float distanceAttenuation = 1.0f - (distance * 0.5f); // Max 50% reduction at max distance
    leftVolume *= distanceAttenuation;
    rightVolume *= distanceAttenuation;

    // Generate spatial tones (simplified for mono output)
    float blendedFrequency = (spatialFreqs.first + spatialFreqs.second) / 2.0f;
    float blendedVolume = (leftVolume + rightVolume) / 2.0f;

    // Create procedural sound with spatial processing
    ProceduralAudioParams params;
    params.baseFrequency = blendedFrequency;
    params.modulationDepth = 0.1f * currentIntensity;
    params.modulationRate = 5.0f;
    params.noiseAmount = 0.05f;
    params.distortionAmount = 0.0f;
    params.harmonics = 2;
    params.harmonicSpread = 0.5f;
    params.randomizePhase = true;

    bool result = playProceduralSound(params, effect->duration, blendedVolume, effect->hapticEnabled);

    // Trigger spatial haptic if enabled
    if (hapticConfig.enabled && effect->hapticEnabled) {
        // Use directional haptic for spatial audio
        playDirectionalHaptic(effect->hapticPattern, xPosition, yPosition);
    }

    return result;
}

// ============================================================================
// ADVANCED HAPTIC FEEDBACK
// ============================================================================

bool EnhancedAudioHapticSystem::triggerAdvancedHaptic(AdvancedHapticPattern pattern, float intensity, int duration, float directionalAngle) {
    if (!hapticConfig.enabled) return false;

    const AdvancedHapticEffect* effect = getAdvancedHapticEffect(pattern);
    if (!effect) return false;

    float actualIntensity = (intensity >= 0.0f) ? intensity : effect->overallIntensity;
    actualIntensity *= hapticConfig.intensity;
    int actualDuration = (duration > 0) ? duration : effect->duration;

    // Adapt haptic based on current intensity if adaptive mode is enabled
    AdvancedHapticEffect adaptedEffect = *effect;
    if (hapticConfig.adaptiveIntensityEnabled) {
        adaptedEffect = adaptHapticToIntensity(*effect, currentIntensity);
    }

    // Apply power-saving optimizations if enabled
    if (powerSavingMode) {
        actualIntensity *= 0.7f; // Reduce intensity for power saving
        actualDuration = std::min(actualDuration, 200); // Cap duration
    }

    if (directionalAngle >= 0.0f || adaptedEffect.directional) {
        // Process directional haptic
        float dirX = std::cos(directionalAngle * M_PI / 180.0f);
        float dirY = std::sin(directionalAngle * M_PI / 180.0f);
        return playDirectionalHaptic(pattern, dirX, dirY, actualIntensity);
    } else if (adaptedEffect.physiological) {
        // Process physiological haptic
        return playPhysiologicalHaptic(pattern, adaptedEffect.physiologicalRate, actualIntensity, actualDuration);
    } else {
        // Standard haptic pattern processing
        HapticPatternState patternState;
        patternState.active = true;
        patternState.startTime = millis();
        patternState.currentStep = 0;
        patternState.pattern = adaptedEffect.pattern;
        patternState.intensities = adaptedEffect.intensities;
        patternState.currentIntensity = actualIntensity;
        patternState.basePattern = pattern;
        patternState.adaptationLevel = currentIntensity;

        // Add to active patterns
        if (activePatterns.size() < (size_t)hapticConfig.maxConcurrentPatterns) {
            activePatterns.push_back(patternState);

            // Start first step
            if (!patternState.pattern.empty() && patternState.pattern[0] > 0) {
                float firstIntensity = (patternState.intensities.size() > 0) ?
                                     patternState.intensities[0] * actualIntensity : actualIntensity;
                setEnhancedHapticHardware(true, firstIntensity);
            }
        }

        return true;
    }
}

bool EnhancedAudioHapticSystem::playPhysiologicalHaptic(AdvancedHapticPattern pattern, float rate, float intensity, int duration) {
    if (!hapticConfig.enabled || !hapticConfig.physiologicalPatternsEnabled) return false;

    const AdvancedHapticEffect* baseEffect = getAdvancedHapticEffect(pattern);
    if (!baseEffect) return false;

    // Process physiological pattern
    std::vector<int> physiologicalPattern = processPhysiologicalPattern(*baseEffect, rate, duration);

    // Create temporary effect for physiological pattern
    AdvancedHapticEffect physiologicalEffect = *baseEffect;
    physiologicalEffect.pattern = physiologicalPattern;
    physiologicalEffect.physiologicalRate = rate;

    // Use existing haptic triggering mechanism
    HapticPatternState patternState;
    patternState.active = true;
    patternState.startTime = millis();
    patternState.currentStep = 0;
    patternState.pattern = physiologicalPattern;
    patternState.intensities = std::vector<float>(physiologicalPattern.size(), intensity);
    patternState.currentIntensity = intensity * hapticConfig.intensity;
    patternState.basePattern = pattern;
    patternState.adaptationLevel = currentIntensity;

    // Add to active patterns
    if (activePatterns.size() < (size_t)hapticConfig.maxConcurrentPatterns) {
        activePatterns.push_back(patternState);

        // Start first step
        if (!patternState.pattern.empty() && patternState.pattern[0] > 0) {
            setEnhancedHapticHardware(true, patternState.currentIntensity);
        }
    }

    return true;
}

bool EnhancedAudioHapticSystem::playDirectionalHaptic(AdvancedHapticPattern pattern, float directionX, float directionY, float intensity) {
    if (!hapticConfig.enabled || !hapticConfig.directionalPatternsEnabled) {
        return triggerAdvancedHaptic(pattern, intensity);
    }

    const AdvancedHapticEffect* baseEffect = getAdvancedHapticEffect(pattern);
    if (!baseEffect) return false;

    // Process directional haptic
    std::vector<int> directionalPattern = processDirectionalHaptic(*baseEffect, directionX, directionY);

    // Create temporary effect for directional pattern
    AdvancedHapticEffect directionalEffect = *baseEffect;
    directionalEffect.pattern = directionalPattern;
    directionalEffect.directional = true;
    directionalEffect.directionAngle = std::atan2(directionY, directionX) * 180.0f / M_PI;

    // Use existing haptic triggering mechanism
    HapticPatternState patternState;
    patternState.active = true;
    patternState.startTime = millis();
    patternState.currentStep = 0;
    patternState.pattern = directionalPattern;
    patternState.intensities = std::vector<float>(directionalPattern.size(), intensity);
    patternState.currentIntensity = intensity * hapticConfig.intensity;
    patternState.basePattern = pattern;
    patternState.adaptationLevel = currentIntensity;

    // Add to active patterns
    if (activePatterns.size() < (size_t)hapticConfig.maxConcurrentPatterns) {
        activePatterns.push_back(patternState);

        // Start first step
        if (!patternState.pattern.empty() && patternState.pattern[0] > 0) {
            setEnhancedHapticHardware(true, patternState.currentIntensity);
        }
    }

    return true;
}

bool EnhancedAudioHapticSystem::playAccessibilityEffect(int effectType, float severity, bool isHapticPrimary) {
    if (!audioConfig.accessibilityEnabled && !hapticConfig.accessibilityEnabled) return false;

    switch (effectType) {
        case 0: // Warning/Alert
            if (isHapticPrimary || hapticOnlyMode) {
                // Haptic-only warning pattern
                triggerAdvancedHaptic(HAPTIC_NOTIFICATION_INSISTENT, severity);
            } else {
                // Audio warning with haptic
                playEnhancedSound(SOUND_WARNING, severity);
                triggerAdvancedHaptic(HAPTIC_BUZZ, severity * 0.7f);
            }
            break;

        case 1: // Success/Confirmation
            if (isHapticPrimary || hapticOnlyMode) {
                triggerAdvancedHaptic(HAPTIC_CELEBRATION_SHORT, severity);
            } else {
                playEnhancedSound(SOUND_LEVEL_UP, severity);
                triggerAdvancedHaptic(HAPTIC_PULSE, severity * 0.8f);
            }
            break;

        case 2: // Error/Invalid action
            if (isHapticPrimary || hapticOnlyMode) {
                triggerAdvancedHaptic(HAPTIC_IMPACT_HARD, severity);
            } else {
                playEnhancedSound(SOUND_ERROR, severity);
                triggerAdvancedHaptic(HAPTIC_IMPACT_MEDIUM, severity);
            }
            break;

        case 3: // Direction indicator (for spatial awareness)
            if (isHapticPrimary || hapticOnlyMode) {
                // Use directional haptic to indicate direction
                float angle = severity * 360.0f; // Severity maps to angle
                playDirectionalHaptic(HAPTIC_SWIPE_RIGHT, std::cos(angle * M_PI / 180.0f),
                                     std::sin(angle * M_PI / 180.0f), 0.8f);
            } else {
                // Use spatial audio
                float x = std::cos(severity * 2 * M_PI);
                float y = std::sin(severity * 2 * M_PI);
                playSpatialSound(SOUND_CLICK, x, y, 0.0f, severity);
            }
            break;

        case 4: // Proximity indicator
            if (isHapticPrimary || hapticOnlyMode) {
                // Haptic proximity pulse (faster = closer)
                float rate = 0.5f + severity * 3.0f; // 0.5Hz to 3.5Hz
                playPhysiologicalHaptic(HAPTIC_HEARTBEAT_NORMAL, rate, severity, 500);
            } else {
                // Audio proximity indicator (higher pitch = closer)
                float frequency = 200.0f + severity * 800.0f; // 200Hz to 1000Hz
                playProceduralSound({frequency, 0.0f, 0.0f, 0, 0, false}, 100 + severity * 200, severity, true);
            }
            break;

        default:
            return false;
    }

    return true;
}

// ============================================================================
// UTILITY AND CONFIGURATION METHODS
// ============================================================================

std::vector<int> EnhancedAudioHapticSystem::createDynamicPattern(AdvancedHapticPattern basePattern, float adaptationLevel) {
    const AdvancedHapticEffect* baseEffect = getAdvancedHapticEffect(basePattern);
    if (!baseEffect) return {};

    // Adapt pattern based on current intensity and adaptation level
    AdvancedHapticEffect adaptedEffect = adaptHapticToIntensity(*baseEffect, currentIntensity * adaptationLevel);
    return adaptedEffect.pattern;
}

bool EnhancedAudioHapticSystem::setAudioTheme(const String& themeName) {
    if (themeModifications.find(themeName) == themeModifications.end()) {
        return false; // Theme not found
    }

    currentTheme = themeName;
    return true;
}

void EnhancedAudioHapticSystem::setPowerSavingMode(bool enabled, float batteryLevel) {
    powerSavingMode = enabled;

    if (enabled) {
        optimizeForPowerSaving(batteryLevel);
    }
}

void EnhancedAudioHapticSystem::configureAccessibility(bool hapticOnlyMode, bool enhancedSpatial, bool visualIndicators) {
    this->hapticOnlyMode = hapticOnlyMode;
    this->enhancedSpatialAudio = enhancedSpatial;
    this->visualIndicatorsEnabled = visualIndicators;

    // Update configurations
    audioConfig.accessibilityEnabled = true;
    hapticConfig.accessibilityEnabled = true;
    audioConfig.spatialAudioEnabled = enhancedSpatial;
}

// ============================================================================
// PRIVATE IMPLEMENTATION
// ============================================================================

void EnhancedAudioHapticSystem::initializeEnhancedSounds() {
    // Initialize default envelope
    AudioEnvelope defaultEnvelope = {
        ENVELOPE_ADSR,
        0.01f,  // 10ms attack
        0.1f,   // 100ms decay
        0.7f,   // 70% sustain
        0.2f,   // 200ms release
        1.0f,   // Linear attack
        1.0f,   // Linear decay
        1.0f    // Linear release
    };

    // Initialize default filter
    AudioFilter defaultFilter = {
        FILTER_LOWPASS,
        2000.0f, // 2kHz cutoff
        0.1f,    // Light resonance
        0.0f     // No modulation
    };

    // Basic click sound (enhanced)
    EnhancedSoundEffect click = {
        "Click",
        800.0f,              // baseFrequency
        0.0f,                // frequencyModulation
        50,                  // duration
        defaultEnvelope,     // envelope
        defaultFilter,       // filter
        0.3f,                // volume
        false,               // spatialEnabled
        0.0f,                // panPosition
        true,                // hapticEnabled
        HAPTIC_TAP,          // hapticPattern
        0.0f,                // hapticDelay
        false,               // procedural
        INTENSITY_LOW,       // intensityLevel
        false,               // loop
        1                    // priority
    };
    enhancedSoundEffects[SOUND_CLICK] = click;

    // Move sound with directional feedback
    EnhancedSoundEffect moveStart = {
        "Move Start",
        400.0f,
        0.1f,
        80,
        defaultEnvelope,
        defaultFilter,
        0.4f,
        true,                // spatialEnabled
        0.0f,                // panPosition (center)
        true,
        HAPTIC_BUMP,
        10.0f,               // hapticDelay
        false,
        INTENSITY_LOW,
        false,
        2
    };
    enhancedSoundEffects[SOUND_MOVE_START] = moveStart;

    // Intensity-based sounds
    EnhancedSoundEffect intensityLow = {
        "Intensity Low",
        300.0f,
        0.0f,
        100,
        defaultEnvelope,
        defaultFilter,
        0.2f,
        false,
        0.0f,
        true,
        HAPTIC_PULSE,
        0.0f,
        false,
        INTENSITY_LOW,
        false,
        5
    };
    enhancedSoundEffects[SOUND_INTENSITY_LOW] = intensityLow;

    EnhancedSoundEffect intensityHigh = {
        "Intensity High",
        800.0f,
        0.2f,
        150,
        defaultEnvelope,
        defaultFilter,
        0.7f,
        false,
        0.0f,
        true,
        HAPTIC_RUMBLE,
        0.0f,
        false,
        INTENSITY_HIGH,
        false,
        8
    };
    enhancedSoundEffects[SOUND_INTENSITY_HIGH] = intensityHigh;

    // Danger warning sound
    EnhancedSoundEffect dangerWarning = {
        "Danger Warning",
        150.0f,
        0.3f,
        200,
        defaultEnvelope,
        defaultFilter,
        0.8f,
        false,
        0.0f,
        true,
        HAPTIC_WARNING,
        0.0f,
        false,
        INTENSITY_HIGH,
        true,                // loop
        10                   // high priority
    };
    enhancedSoundEffects[SOUND_DANGER_WARNING] = dangerWarning;

    // Time running out sound
    EnhancedSoundEffect timeRunningOut = {
        "Time Running Out",
        600.0f,
        0.4f,
        100,
        defaultEnvelope,
        defaultFilter,
        0.9f,
        false,
        0.0f,
        true,
        HAPTIC_HEARTBEAT_FAST,
        0.0f,
        false,
        INTENSITY_CRITICAL,
        false,
        9
    };
    enhancedSoundEffects[SOUND_TIME_RUNNING_OUT] = timeRunningOut;

    // Celebration sound
    EnhancedSoundEffect celebrationLong = {
        "Celebration Long",
        1200.0f,
        0.1f,
        500,
        defaultEnvelope,
        defaultFilter,
        1.0f,
        true,
        0.0f,
        true,
        HAPTIC_CELEBRATION_LONG,
        50.0f,
        false,
        INTENSITY_MAXIMUM,
        false,
        7
    };
    enhancedSoundEffects[SOUND_CELEBRATION_LONG] = celebrationLong;

    // Initialize remaining sounds with default values
    for (int i = SOUND_PLACE; i <= SOUND_CUSTOM; i++) {
        if (enhancedSoundEffects.find((EnhancedSoundId)i) == enhancedSoundEffects.end()) {
            EnhancedSoundEffect defaultSound = {
                "Default Sound",
                440.0f,
                0.0f,
                100,
                defaultEnvelope,
                defaultFilter,
                0.5f,
                false,
                0.0f,
                true,
                HAPTIC_TAP,
                0.0f,
                false,
                INTENSITY_MEDIUM,
                false,
                5
            };
            enhancedSoundEffects[(EnhancedSoundId)i] = defaultSound;
        }
    }
}

void EnhancedAudioHapticSystem::initializeAdvancedHaptics() {
    // Basic tap effect
    AdvancedHapticEffect tap = {
        "Tap",
        30,
        {30, 0},                           // pattern
        {1.0f},                           // intensities
        1.0f,                             // overallIntensity
        false,                            // repeat
        1,                                // repeatCount
        0.0f,                             // fadeInTime
        0.0f,                             // fadeOutTime
        false,                            // directional
        0.0f,                             // directionAngle
        false,                            // physiological
        0.0f,                             // physiologicalRate
        false,                            // adaptive
        INTENSITY_LOW
    };
    advancedHapticEffects[HAPTIC_TAP] = tap;

    // Heartbeat slow (calm)
    AdvancedHapticEffect heartbeatSlow = {
        "Heartbeat Slow",
        1000,                              // duration
        {40, 480, 40, 440},               // pattern: beat-pause-beat-pause (60 BPM)
        {1.0f, 0.0f, 1.0f, 0.0f},         // intensities
        0.6f,                              // overallIntensity
        true,                              // repeat
        -1,                                // repeatCount (infinite)
        0.0f,                              // fadeInTime
        0.0f,                              // fadeOutTime
        false,                             // directional
        0.0f,                              // directionAngle
        true,                              // physiological
        1.0f,                              // physiologicalRate (1 Hz)
        true,                              // adaptive
        INTENSITY_LOW
    };
    advancedHapticEffects[HAPTIC_HEARTBEAT_SLOW] = heartbeatSlow;

    // Heartbeat fast (panic)
    AdvancedHapticEffect heartbeatFast = {
        "Heartbeat Fast",
        600,                               // duration
        {30, 150, 30, 120},                // pattern: beat-pause-beat-pause (120 BPM)
        {1.0f, 0.0f, 1.0f, 0.0f},         // intensities
        1.0f,                              // overallIntensity
        true,                              // repeat
        -1,                                // repeatCount (infinite)
        0.0f,                              // fadeInTime
        0.0f,                              // fadeOutTime
        false,                             // directional
        0.0f,                              // directionAngle
        true,                              // physiological
        2.0f,                              // physiologicalRate (2 Hz)
        true,                              // adaptive
        INTENSITY_HIGH
    };
    advancedHapticEffects[HAPTIC_HEARTBEAT_FAST] = heartbeatFast;

    // Impact hard
    AdvancedHapticEffect impactHard = {
        "Impact Hard",
        150,
        {80, 40, 30, 20, 10},             // pattern: decreasing impact
        {1.0f, 0.8f, 0.6f, 0.4f, 0.2f},   // intensities
        1.0f,                              // overallIntensity
        false,                             // repeat
        1,                                 // repeatCount
        0.0f,                              // fadeInTime
        50.0f,                             // fadeOutTime
        false,                             // directional
        0.0f,                              // directionAngle
        false,                             // physiological
        0.0f,                              // physiologicalRate
        false,                             // adaptive
        INTENSITY_HIGH
    };
    advancedHapticEffects[HAPTIC_IMPACT_HARD] = impactHard;

    // Swipe right (directional)
    AdvancedHapticEffect swipeRight = {
        "Swipe Right",
        200,
        {20, 20, 20, 20, 20, 20, 20, 20},  // pattern: continuous vibration
        {0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f}, // increasing intensity
        0.8f,                              // overallIntensity
        false,                             // repeat
        1,                                 // repeatCount
        0.0f,                              // fadeInTime
        0.0f,                              // fadeOutTime
        true,                              // directional
        0.0f,                              // directionAngle (will be overridden)
        false,                             // physiological
        0.0f,                              // physiologicalRate
        false,                             // adaptive
        INTENSITY_MEDIUM
    };
    advancedHapticEffects[HAPTIC_SWIPE_RIGHT] = swipeRight;

    // Celebration fireworks
    AdvancedHapticEffect fireworks = {
        "Fireworks",
        800,
        {20, 30, 20, 50, 20, 30, 20, 40, 20, 30, 20, 100, 50, 100, 80}, // irregular pattern
        {0.8f, 0.6f, 0.7f, 1.0f, 0.5f, 0.9f, 0.6f, 0.8f, 0.7f, 0.5f, 0.9f, 0.3f, 1.0f, 0.4f, 0.2f},
        1.0f,                              // overallIntensity
        false,                             // repeat
        1,                                 // repeatCount
        0.0f,                              // fadeInTime
        100.0f,                            // fadeOutTime
        false,                             // directional
        0.0f,                              // directionAngle
        false,                             // physiological
        0.0f,                              // physiologicalRate
        false,                             // adaptive
        INTENSITY_MAXIMUM
    };
    advancedHapticEffects[HAPTIC_CELEBRATION_FIREWORKS] = fireworks;

    // Notification insistent
    AdvancedHapticEffect notificationInsistent = {
        "Notification Insistent",
        400,
        {30, 70, 30, 70, 30, 70, 30},      // pattern: repeating notification
        {1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f},
        0.9f,                              // overallIntensity
        true,                              // repeat
        3,                                 // repeatCount
        0.0f,                              // fadeInTime
        0.0f,                              // fadeOutTime
        false,                             // directional
        0.0f,                              // directionAngle
        false,                             // physiological
        0.0f,                              // physiologicalRate
        false,                             // adaptive
        INTENSITY_HIGH
    };
    advancedHapticEffects[HAPTIC_NOTIFICATION_INSISTENT] = notificationInsistent;

    // Initialize remaining patterns with default values
    for (int i = HAPTIC_BUMP; i <= HAPTIC_ADVANCED_COUNT; i++) {
        if (advancedHapticEffects.find((AdvancedHapticPattern)i) == advancedHapticEffects.end()) {
            AdvancedHapticEffect defaultPattern = {
                "Default Pattern",
                50,
                {50, 0},
                {1.0f, 0.0f},
                1.0f,
                false,
                1,
                0.0f,
                0.0f,
                false,
                0.0f,
                false,
                0.0f,
                false,
                INTENSITY_MEDIUM
            };
            advancedHapticEffects[(AdvancedHapticPattern)i] = defaultPattern;
        }
    }
}

void EnhancedAudioHapticSystem::initializeAudioThemes() {
    // Create default theme modifications
    std::map<EnhancedSoundId, float> arcadeTheme;
    arcadeTheme[SOUND_CLICK] = 1.1f;      // Slightly higher pitch
    arcadeTheme[SOUND_PLACE] = 0.9f;      // Lower pitch
    arcadeTheme[SOUND_WIN] = 1.2f;        // Higher pitch celebration
    arcadeTheme[SOUND_MOVE_START] = 1.15f;
    themeModifications["arcade"] = arcadeTheme;

    std::map<EnhancedSoundId, float> realisticTheme;
    realisticTheme[SOUND_CLICK] = 0.8f;   // Lower, more subdued
    realisticTheme[SOUND_PLACE] = 1.0f;   // Normal
    realisticTheme[SOUND_IMPACT_HARD] = 1.3f; // Emphasize impacts
    themeModifications["realistic"] = realisticTheme;

    std::map<EnhancedSoundId, float> ambientTheme;
    ambientTheme[SOUND_CLICK] = 0.7f;     // Very soft
    ambientTheme[SOUND_PLACE] = 0.9f;
    ambientTheme[SOUND_AMBIENT_CALM] = 1.0f;
    themeModifications["ambient"] = ambientTheme;

    currentTheme = "arcade"; // Default theme
}

float EnhancedAudioHapticSystem::calculateGameIntensity(const GameState& state) {
    float intensity = 0.0f;
    int factors = 0;

    // Score-based intensity
    if (state.score > 0) {
        float scoreIntensity = std::min(1.0f, state.score / 1000.0f);
        intensity += scoreIntensity * 0.2f;
        factors++;
    }

    // Time pressure
    if (state.timeRemaining > 0 && state.timeRemaining < 60.0f) {
        float timeIntensity = 1.0f - std::min(1.0f, state.timeRemaining / 60.0f);
        intensity += timeIntensity * 0.3f;
        factors++;
    }

    // Level-based intensity
    if (state.level > 1) {
        float levelIntensity = std::min(1.0f, (state.level - 1) / 10.0f);
        intensity += levelIntensity * 0.2f;
        factors++;
    }

    // Combo intensity
    if (state.comboCount > 1) {
        float comboIntensity = std::min(1.0f, state.comboCount / 10.0f);
        intensity += comboIntensity * 0.2f;
        factors++;
    }

    // Health/safety factor
    if (state.playerHealth >= 0) {
        float healthIntensity = 1.0f - state.playerHealth;
        intensity += healthIntensity * 0.1f;
        factors++;
    }

    // Mode modifiers
    if (state.dangerMode) {
        intensity += 0.3f;
        factors++;
    }
    if (state.celebrationMode) {
        intensity += 0.4f;
        factors++;
    }

    // Calculate average intensity
    return (factors > 0) ? (intensity / factors) : 0.1f; // Minimum 0.1 intensity
}

EnhancedSoundEffect EnhancedAudioHapticSystem::adaptSoundToIntensity(const EnhancedSoundEffect& baseEffect, float intensity) {
    EnhancedSoundEffect adapted = baseEffect;

    // Adapt frequency based on intensity
    float frequencyMultiplier = 1.0f + (intensity - 0.5f) * 0.5f; // ±25% frequency variation
    adapted.baseFrequency *= frequencyMultiplier;

    // Adapt modulation depth
    adapted.frequencyModulation = baseEffect.frequencyModulation * (1.0f + intensity * 0.5f);

    // Adapt duration
    float durationMultiplier = 1.0f - intensity * 0.3f; // Faster sounds at higher intensity
    adapted.duration = (int)(baseEffect.duration * durationMultiplier);

    // Adapt envelope
    adapted.envelope.attackTime = baseEffect.envelope.attackTime * (1.0f - intensity * 0.5f);
    adapted.envelope.decayTime = baseEffect.envelope.decayTime * (1.0f - intensity * 0.3f);
    adapted.envelope.sustainLevel = baseEffect.envelope.sustainLevel * (1.0f + intensity * 0.2f);

    // Adapt volume slightly
    adapted.volume = baseEffect.volume * (1.0f + intensity * 0.1f);

    return adapted;
}

AdvancedHapticEffect EnhancedAudioHapticSystem::adaptHapticToIntensity(const AdvancedHapticEffect& basePattern, float intensity) {
    AdvancedHapticEffect adapted = basePattern;

    // Adapt overall intensity
    adapted.overallIntensity = basePattern.overallIntensity * (0.5f + intensity * 0.5f);

    // Adapt pattern timing (faster at higher intensity)
    float timingMultiplier = 1.0f - intensity * 0.4f;
    adapted.duration = (int)(basePattern.duration * timingMultiplier);
    for (size_t i = 0; i < basePattern.pattern.size(); i++) {
        adapted.pattern[i] = (int)(basePattern.pattern[i] * timingMultiplier);
    }

    // Adapt individual intensities
    for (size_t i = 0; i < basePattern.intensities.size(); i++) {
        adapted.intensities[i] = basePattern.intensities[i] * (0.7f + intensity * 0.3f);
    }

    // Adapt physiological rate if applicable
    if (basePattern.physiological) {
        adapted.physiologicalRate = basePattern.physiologicalRate * (1.0f + intensity * 1.5f);
    }

    return adapted;
}

float EnhancedAudioHapticSystem::generateProceduralSample(const ProceduralAudioParams& params, float time) {
    float sample = 0.0f;

    // Generate base tone
    sample += std::sin(2.0f * M_PI * params.baseFrequency * time);

    // Add harmonics
    for (int h = 1; h <= params.harmonics; h++) {
        float harmonicFreq = params.baseFrequency * (1.0f + h * params.harmonicSpread);
        float harmonicAmp = 1.0f / (h + 1); // Decreasing amplitude for higher harmonics
        sample += harmonicAmp * std::sin(2.0f * M_PI * harmonicFreq * time);
    }

    // Apply frequency modulation
    if (params.modulationDepth > 0.0f) {
        float modulation = std::sin(2.0f * M_PI * params.modulationRate * time);
        sample = std::sin(2.0f * M_PI * params.baseFrequency * time * (1.0f + params.modulationDepth * modulation));
    }

    // Add noise
    if (params.noiseAmount > 0.0f) {
        static unsigned int seed = 12345;
        float noise = ((float)rand_r(&seed) / RAND_MAX - 0.5f) * 2.0f;
        sample += noise * params.noiseAmount;
    }

    // Apply distortion
    if (params.distortionAmount > 0.0f) {
        sample = std::tanh(sample * (1.0f + params.distortionAmount * 5.0f));
    }

    // Normalize to [-1, 1] range
    return std::max(-1.0f, std::min(1.0f, sample));
}

float EnhancedAudioHapticSystem::applyEnvelope(float sample, const AudioEnvelope& envelope, float time, float duration) {
    if (time >= duration) return 0.0f;

    float amplitude = 1.0f;
    float relativeTime = time / duration;

    if (relativeTime < envelope.attackTime / duration) {
        // Attack phase
        float attackProgress = relativeTime / (envelope.attackTime / duration);
        amplitude = std::pow(attackProgress, envelope.attackCurve);
    } else if (relativeTime < (envelope.attackTime + envelope.decayTime) / duration) {
        // Decay phase
        float decayProgress = (relativeTime - envelope.attackTime / duration) / (envelope.decayTime / duration);
        amplitude = 1.0f - (1.0f - envelope.sustainLevel) * std::pow(decayProgress, envelope.decayCurve);
    } else if (relativeTime < 1.0f - envelope.releaseTime / duration) {
        // Sustain phase
        amplitude = envelope.sustainLevel;
    } else {
        // Release phase
        float releaseProgress = (relativeTime - (1.0f - envelope.releaseTime / duration)) / (envelope.releaseTime / duration);
        amplitude = envelope.sustainLevel * std::pow(1.0f - releaseProgress, envelope.releaseCurve);
    }

    return sample * amplitude;
}

float EnhancedAudioHapticSystem::applyFilter(float sample, const AudioFilter& filter, float sampleRate) {
    // Simplified filter implementation
    // In a full implementation, you would use proper digital filter algorithms

    switch (filter.type) {
        case FILTER_NONE:
            return sample;

        case FILTER_LOWPASS:
            // Simple low-pass effect (reduces high frequencies)
            return sample * (1.0f - filter.resonance * 0.5f);

        case FILTER_HIGHPASS:
            // Simple high-pass effect (attenuates low frequencies)
            return sample * (0.5f + filter.resonance * 0.5f);

        case FILTER_BANDPASS:
            // Simple band-pass effect
            return sample * (0.7f + filter.resonance * 0.3f);

        default:
            return sample;
    }
}

std::vector<int> EnhancedAudioHapticSystem::processDirectionalHaptic(const AdvancedHapticEffect& pattern, float directionX, float directionY) {
    std::vector<int> directionalPattern = pattern.pattern;

    // Simulate directional feedback through pattern modification
    float directionMagnitude = std::sqrt(directionX * directionX + directionY * directionY);
    if (directionMagnitude > 0.0f) {
        // Normalize direction
        float normX = directionX / directionMagnitude;
        float normY = directionY / directionMagnitude;

        // Modify pattern based on direction
        for (size_t i = 0; i < directionalPattern.size(); i++) {
            float modifier = 1.0f;

            if (normX > 0.5f) {
                // Right direction - emphasize later parts
                modifier *= 1.0f + (i / (float)directionalPattern.size()) * 0.3f;
            } else if (normX < -0.5f) {
                // Left direction - emphasize earlier parts
                modifier *= 1.0f + (1.0f - i / (float)directionalPattern.size()) * 0.3f;
            }

            if (normY > 0.5f) {
                // Up direction - shorter, sharper pulses
                modifier *= 0.8f;
            } else if (normY < -0.5f) {
                // Down direction - longer, sustained pulses
                modifier *= 1.2f;
            }

            directionalPattern[i] = (int)(directionalPattern[i] * modifier);
        }
    }

    return directionalPattern;
}

std::vector<int> EnhancedAudioHapticSystem::processPhysiologicalPattern(const AdvancedHapticEffect& pattern, float rate, int duration) {
    std::vector<int> physiologicalPattern;

    if (pattern.duration > 0) {
        // Calculate pattern based on physiological rate
        float beatInterval = 1000.0f / rate; // Convert Hz to ms
        int beatDuration = (int)(beatInterval * 0.3f); // 30% duty cycle
        int pauseDuration = (int)(beatInterval * 0.7f); // 70% pause

        // Calculate number of beats that fit in duration
        int numBeats = (int)(duration / beatInterval);

        for (int i = 0; i < numBeats; i++) {
            physiologicalPattern.push_back(beatDuration);
            physiologicalPattern.push_back(pauseDuration);
        }
    } else {
        // Continuous pattern for infinite duration
        float beatInterval = 1000.0f / rate;
        physiologicalPattern.push_back((int)(beatInterval * 0.3f)); // Beat
        physiologicalPattern.push_back((int)(beatInterval * 0.7f)); // Pause
    }

    return physiologicalPattern;
}

void EnhancedAudioHapticSystem::optimizeForPowerSaving(float batteryLevel) {
    if (!powerSavingMode) return;

    // Adjust audio settings based on battery level
    float audioReduction = 1.0f;
    float hapticReduction = 1.0f;

    if (batteryLevel > 0.0f && batteryLevel < 0.2f) {
        // Critical battery level (<20%)
        audioReduction = 0.5f;
        hapticReduction = 0.6f;

        // Disable non-essential features
        audioConfig.spatialAudioEnabled = false;
        audioConfig.proceduralEnabled = false;
        hapticConfig.physiologicalPatternsEnabled = false;
        hapticConfig.directionalPatternsEnabled = false;

    } else if (batteryLevel < 0.4f) {
        // Low battery level (<40%)
        audioReduction = 0.7f;
        hapticReduction = 0.8f;

        // Reduce concurrent sounds
        audioConfig.maxConcurrentSounds = 2;
        hapticConfig.maxConcurrentPatterns = 2;
    }

    // Apply reductions
    audioConfig.masterVolume *= audioReduction;
    hapticConfig.intensity *= hapticReduction;
}

void EnhancedAudioHapticSystem::generateEnhancedTone(const EnhancedSoundEffect& effect, float volume, float intensity) {
    // Generate enhanced tone with synthesis
    if (effect.procedural) {
        ProceduralAudioParams params;
        params.baseFrequency = effect.baseFrequency;
        params.modulationDepth = effect.frequencyModulation;
        params.modulationRate = 5.0f * intensity;
        params.noiseAmount = 0.05f;
        params.distortionAmount = 0.0f;
        params.harmonics = 2 + (int)(intensity * 3);
        params.harmonicSpread = 0.5f * intensity;
        params.randomizePhase = true;

        playProceduralSound(params, effect.duration, volume, effect.hapticEnabled);
    } else {
        // Enhanced tone generation with ADSR and filtering
        // In a full implementation, this would use proper audio synthesis
        // For now, we'll use the basic tone generation with modifications

        float adjustedFrequency = effect.baseFrequency;
        if (effect.spatialEnabled) {
            auto spatialFreqs = processSpatialAudio(effect.baseFrequency, effect.panPosition, 0.0f, 0.0f);
            adjustedFrequency = (spatialFreqs.first + spatialFreqs.second) / 2.0f;
        }

        // Apply intensity-based frequency modulation
        adjustedFrequency *= (1.0f + intensity * 0.2f);

        // Generate tone (placeholder implementation)
        // In a real implementation, this would use proper audio hardware
        // For M5Stack Core2, this would involve PWM or external DAC
    }
}

std::pair<float, float> EnhancedAudioHapticSystem::processSpatialAudio(float baseFrequency, float xPosition, float yPosition, float distance) {
    // Simulate spatial audio through frequency and amplitude adjustments
    float leftFreq = baseFrequency;
    float rightFreq = baseFrequency;

    // Adjust frequencies based on spatial position (simplified HRTF simulation)
    float xEffect = xPosition * 0.1f; // ±10% frequency shift
    float yEffect = yPosition * 0.05f; // ±5% frequency shift

    leftFreq *= (1.0f - xEffect + yEffect); // Left ear hears different frequencies
    rightFreq *= (1.0f + xEffect + yEffect); // Right ear hears different frequencies

    // Apply distance-based attenuation
    float distanceAttenuation = 1.0f - (distance * 0.3f); // Max 30% reduction
    leftFreq *= distanceAttenuation;
    rightFreq *= distanceAttenuation;

    return std::make_pair(leftFreq, rightFreq);
}

void EnhancedAudioHapticSystem::setEnhancedHapticHardware(bool active, float intensity, float directionalAngle) {
    // Enhanced haptic hardware control for M5Stack Core2
    if (active) {
        // Apply intensity scaling
        float scaledIntensity = std::max(0.0f, std::min(1.0f, intensity * hapticConfig.intensity));

        // Apply power-saving reduction if enabled
        if (powerSavingMode) {
            scaledIntensity *= 0.8f;
        }

        // For M5Stack Core2, we use PWM control through AXP192
        // This is a simplified implementation
        if (scaledIntensity > 0.7f) {
            M5.Axp.SetLDOEnable(3, true);  // Full power
        } else if (scaledIntensity > 0.4f) {
            // Medium intensity - would use PWM in full implementation
            M5.Axp.SetLDOEnable(3, true);
            delay(10);
            M5.Axp.SetLDOEnable(3, false);
            delay(5);
            M5.Axp.SetLDOEnable(3, true);
        } else if (scaledIntensity > 0.1f) {
            // Low intensity
            M5.Axp.SetLDOEnable(3, true);
            delay(5);
            M5.Axp.SetLDOEnable(3, false);
        } else {
            // Very low intensity
            M5.Axp.SetLDOEnable(3, true);
            delay(2);
            M5.Axp.SetLDOEnable(3, false);
        }
    } else {
        M5.Axp.SetLDOEnable(3, false);
    }
}

void EnhancedAudioHapticSystem::notifyEnhancedCallbacks(EnhancedSoundId soundId, AdvancedHapticPattern hapticPattern, const GameState& state) {
    for (auto& callback : enhancedCallbacks) {
        if (callback) {
            callback(soundId, hapticPattern, state);
        }
    }
}

void EnhancedAudioHapticSystem::updatePerformanceMetrics() {
    // Update CPU usage estimates
    float audioCPU = (activeSynths.size() / (float)audioConfig.maxConcurrentSounds) * 0.3f;
    float hapticCPU = (activePatterns.size() / (float)hapticConfig.maxConcurrentPatterns) * 0.2f;

    performanceMetrics["audio_cpu_usage"] = audioCPU;
    performanceMetrics["haptic_cpu_usage"] = hapticCPU;

    // Estimate memory usage
    size_t memoryUsage = activeSynths.size() * sizeof(AudioSynthState) +
                        activePatterns.size() * sizeof(HapticPatternState) +
                        enhancedSoundEffects.size() * sizeof(EnhancedSoundEffect) +
                        advancedHapticEffects.size() * sizeof(AdvancedHapticEffect);

    performanceMetrics["memory_usage"] = memoryUsage / 1024.0f; // KB

    // Estimate battery drain
    float batteryDrain = audioCPU * 0.1f + hapticCPU * 0.05f; // Arbitrary units
    if (powerSavingMode) batteryDrain *= 0.7f;
    performanceMetrics["battery_drain"] = batteryDrain;
}

EnhancedSoundEffect EnhancedAudioHapticSystem::applyThemeModifications(const EnhancedSoundEffect& effect) {
    if (currentTheme.empty() || themeModifications.find(currentTheme) == themeModifications.end()) {
        return effect;
    }

    EnhancedSoundEffect themedEffect = effect;
    const auto& themeMap = themeModifications[currentTheme];

    if (themeMap.find(effect.name) != themeMap.end()) {
        float frequencyMultiplier = themeMap.at(effect.name);
        themedEffect.baseFrequency *= frequencyMultiplier;
    }

    return themedEffect;
}

// ============================================================================
// CONFIGURATION AND UTILITY METHODS
// ============================================================================

bool EnhancedAudioHapticSystem::registerEnhancedSoundEffect(EnhancedSoundId soundId, const EnhancedSoundEffect& effect) {
    enhancedSoundEffects[soundId] = effect;
    return true;
}

bool EnhancedAudioHapticSystem::registerAdvancedHapticEffect(AdvancedHapticPattern pattern, const AdvancedHapticEffect& effect) {
    advancedHapticEffects[pattern] = effect;
    return true;
}

void EnhancedAudioHapticSystem::addEnhancedCallback(EnhancedAudioHapticCallback callback) {
    enhancedCallbacks.push_back(callback);
}

void EnhancedAudioHapticSystem::removeEnhancedCallback(EnhancedAudioHapticCallback callback) {
    enhancedCallbacks.erase(
        std::remove(enhancedCallbacks.begin(), enhancedCallbacks.end(), callback),
        enhancedCallbacks.end()
    );
}

const EnhancedSoundEffect* EnhancedAudioHapticSystem::getEnhancedSoundEffect(EnhancedSoundId soundId) {
    auto it = enhancedSoundEffects.find(soundId);
    return (it != enhancedSoundEffects.end()) ? &it->second : nullptr;
}

const AdvancedHapticEffect* EnhancedAudioHapticSystem::getAdvancedHapticEffect(AdvancedHapticPattern pattern) {
    auto it = advancedHapticEffects.find(pattern);
    return (it != advancedHapticEffects.end()) ? &it->second : nullptr;
}

const GameState& EnhancedAudioHapticSystem::getCurrentGameState() const {
    return currentGameState;
}

float EnhancedAudioHapticSystem::getCurrentIntensity() const {
    return currentIntensity;
}

bool EnhancedAudioHapticSystem::isPowerSavingMode() const {
    return powerSavingMode;
}

std::map<String, float> EnhancedAudioHapticSystem::getPerformanceMetrics() const {
    return performanceMetrics;
}

// ============================================================================
// STATIC CONFIGURATION METHODS
// ============================================================================

EnhancedAudioConfig EnhancedAudioHapticSystem::getDefaultEnhancedAudioConfig() {
    EnhancedAudioConfig config;
    config.enabled = true;
    config.masterVolume = 0.7f;
    config.sampleRate = 22050;
    config.useExternalSpeaker = false;
    config.proceduralEnabled = true;
    config.proceduralIntensity = 1.0f;
    config.dynamicIntensityEnabled = true;
    config.accessibilityEnabled = true;
    config.powerSavingEnabled = true;
    config.batteryThreshold = 0.2f;
    config.defaultEnvelope = ENVELOPE_ADSR;
    config.defaultFilter = FILTER_LOWPASS;
    config.maxConcurrentSounds = 4;
    config.spatialAudioEnabled = true;
    return config;
}

EnhancedHapticConfig EnhancedAudioHapticSystem::getDefaultEnhancedHapticConfig() {
    EnhancedHapticConfig config;
    config.enabled = true;
    config.intensity = 0.8f;
    config.defaultDuration = 50;
    config.enableAudioSync = true;
    config.accessibilityEnabled = true;
    config.powerSavingEnabled = true;
    config.batteryThreshold = 0.2f;
    config.physiologicalPatternsEnabled = true;
    config.directionalPatternsEnabled = true;
    config.maxConcurrentPatterns = 3;
    config.adaptiveIntensityEnabled = true;
    return config;
}