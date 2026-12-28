/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              ENHANCED AUDIO/HAPTIC SYSTEM ENGINE COMPONENT                  ║
 * ║                    Advanced Sensory Experience Engine                        ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Enhanced Features:                                                         ║
 * ║  • Procedural audio generation based on game state                          ║
 * ║  • Advanced haptic patterns (heartbeat, impacts, celebrations)             ║
 * ║  • Dynamic audio that responds to gameplay intensity                       ║
 * ║  • Haptic accessibility features for hearing-impaired users                ║
 * ║  • Power-efficient audio synthesis                                         ║
 * ║  • Cross-game audio consistency and theme integration                      ║
 * ║  • ADSR envelopes, filters, and modulation effects                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef ENHANCED_AUDIO_HAPTIC_SYSTEM_H
#define ENHANCED_AUDIO_HAPTIC_SYSTEM_H

#include <Arduino.h>
#include <M5Core2.h>
#include <functional>
#include <vector>
#include <map>
#include <cmath>

// Forward declarations
class AudioHapticSystem;

/**
 * @brief Enhanced sound identifiers with game-specific variations
 */
enum EnhancedSoundId {
    // Basic sounds (inherited from original)
    SOUND_CLICK = 0,
    SOUND_PLACE,
    SOUND_WIN,
    SOUND_LOSE,
    SOUND_MENU,
    SOUND_ERROR,
    SOUND_LEVEL_UP,
    SOUND_POWER_UP,
    SOUND_EXPLOSION,

    // Enhanced gameplay sounds
    SOUND_MOVE_START,
    SOUND_MOVE_CONTINUE,
    SOUND_MOVE_END,
    SOUND_ROTATE,
    SOUND_LAND,
    SOUND_LINE_CLEAR,
    SOUND_COMBO_INCREASING,
    SOUND_COMBO_MAX,
    SOUND_DANGER_WARNING,
    SOUND_TIME_RUNNING_OUT,
    SOUND_ACHIEVEMENT_UNLOCK,
    SOUND_STREAK_MILESTONE,

    // Dynamic intensity sounds
    SOUND_INTENSITY_LOW,
    SOUND_INTENSITY_MEDIUM,
    SOUND_INTENSITY_HIGH,
    SOUND_INTENSITY_CRITICAL,

    // Ambient and atmospheric sounds
    SOUND_AMBIENT_CALM,
    SOUND_AMBIENT_TENSE,
    SOUND_AMBIENT_CELEBRATION,

    // Accessibility-focused sounds
    SOUND_SPATIAL_LEFT,
    SOUND_SPATIAL_RIGHT,
    SOUND_SPATIAL_CENTER,
    SOUND_PROXIMITY_NEAR,
    SOUND_PROXIMITY_FAR,

    // Haptic-only indicators (high frequency, low volume)
    SOUND_HAPTIC_INDICATOR_SOFT,
    SOUND_HAPTIC_INDICATOR_MEDIUM,
    SOUND_HAPTIC_INDICATOR_STRONG,

    SOUND_ENHANCED_COUNT,
    SOUND_CUSTOM = 999
};

/**
 * @brief Advanced haptic pattern identifiers
 */
enum AdvancedHapticPattern {
    HAPTIC_NONE = 0,

    // Basic patterns (inherited)
    HAPTIC_TAP,
    HAPTIC_BUMP,
    HAPTIC_BUZZ,
    HAPTIC_PULSE,
    HAPTIC_RUMBLE,
    HAPTIC_VICTORY,
    HAPTIC_WARNING,
    HAPTIC_NOTIFICATION,

    // Advanced physiological patterns
    HAPTIC_HEARTBEAT_SLOW,
    HAPTIC_HEARTBEAT_NORMAL,
    HAPTIC_HEARTBEAT_FAST,
    HAPTIC_HEARTBEAT_PANIC,
    HAPTIC_BREATHING_CALM,
    HAPTIC_BREATHING_TENSE,

    // Impact and texture patterns
    HAPTIC_IMPACT_SOFT,
    HAPTIC_IMPACT_MEDIUM,
    HAPTIC_IMPACT_HARD,
    HAPTIC_TEXTURE_ROUGH,
    HAPTIC_TEXTURE_SMOOTH,
    HAPTIC_TEXTURE_BOUNCY,

    // Directional patterns
    HAPTIC_SWIPE_LEFT,
    HAPTIC_SWIPE_RIGHT,
    HAPTIC_SWIPE_UP,
    HAPTIC_SWIPE_DOWN,
    HAPTIC_CIRCLE_CLOCKWISE,
    HAPTIC_CIRCLE_COUNTER_CLOCKWISE,

    // Complex celebration patterns
    HAPTIC_CELEBRATION_SHORT,
    HAPTIC_CELEBRATION_MEDIUM,
    HAPTIC_CELEBRATION_LONG,
    HAPTIC_CELEBRATION_FIREWORKS,
    HAPTIC_CELEBRATION_CASCADE,

    // Notification patterns
    HAPTIC_NOTIFICATION_GENTLE,
    HAPTIC_NOTIFICATION_INSISTENT,
    HAPTIC_NOTIFICATION_URGENT,
    HAPTIC_NOTIFICATION_PERSISTENT,

    // Accessibility patterns
    HAPTIC_MORSE_DOT,
    HAPTIC_MORSE_DASH,
    HAPTIC_BRAILLE_PATTERN,
    HAPTIC_PROXIMITY_PULSE,

    // Dynamic patterns
    HAPTIC_DYNAMIC_ESCALATING,
    HAPTIC_DYNAMIC_DESCENDING,
    HAPTIC_DYNAMIC_RHYTHMIC,
    HAPTIC_DYNAMIC_RANDOM,

    HAPTIC_ADVANCED_COUNT,
    HAPTIC_CUSTOM = 999
};

/**
 * @brief Audio synthesis envelope types
 */
enum EnvelopeType {
    ENVELOPE_ADSR,        // Attack, Decay, Sustain, Release
    ENVELOPE_ASR,         // Attack, Sustain, Release
    ENVELOPE_AD,          // Attack, Decay
    ENVELOPE_LINEAR,      // Linear fade in/out
    ENVELOPE_EXPONENTIAL, // Exponential curves
    ENVELOPE_LOGARITHMIC  // Logarithmic curves
};

/**
 * @brief Audio filter types
 */
enum FilterType {
    FILTER_NONE,
    FILTER_LOWPASS,
    FILTER_HIGHPASS,
    FILTER_BANDPASS,
    FILTER_NOTCH,
    FILTER_RESONANCE
};

/**
 * @brief Game intensity levels for dynamic audio
 */
enum GameIntensity {
    INTENSITY_MINIMAL = 0,
    INTENSITY_LOW = 25,
    INTENSITY_MEDIUM = 50,
    INTENSITY_HIGH = 75,
    INTENSITY_MAXIMUM = 100,
    INTENSITY_DYNAMIC = -1  // Auto-calculate based on game state
};

/**
 * @brief Enhanced audio configuration
 */
struct EnhancedAudioConfig {
    bool enabled;                           // Audio system enabled
    float masterVolume;                     // Master volume (0.0 to 1.0)
    int sampleRate;                        // Sample rate for audio
    bool useExternalSpeaker;               // Use external speaker if available
    bool proceduralEnabled;                // Enable procedural audio generation
    float proceduralIntensity;             // Procedural audio intensity multiplier
    bool dynamicIntensityEnabled;          // Enable intensity-based audio adaptation
    bool accessibilityEnabled;             // Enable accessibility audio features
    bool powerSavingEnabled;               // Enable power-saving optimizations
    float batteryThreshold;                // Battery level for power-saving (0.0-1.0)
    EnvelopeType defaultEnvelope;          // Default ADSR envelope type
    FilterType defaultFilter;              // Default audio filter
    int maxConcurrentSounds;               // Maximum simultaneous sounds
    bool spatialAudioEnabled;              // Enable spatial audio positioning
};

/**
 * @brief Enhanced haptic configuration
 */
struct EnhancedHapticConfig {
    bool enabled;                          // Haptic system enabled
    float intensity;                       // Haptic intensity (0.0 to 1.0)
    int defaultDuration;                   // Default haptic duration in ms
    bool enableAudioSync;                  // Sync haptics with audio
    bool accessibilityEnabled;             // Enable accessibility haptic features
    bool powerSavingEnabled;               // Enable power-saving optimizations
    float batteryThreshold;                // Battery level for power-saving (0.0-1.0)
    bool physiologicalPatternsEnabled;     // Enable heartbeat/breathing patterns
    bool directionalPatternsEnabled;       // Enable directional haptic feedback
    int maxConcurrentPatterns;             // Maximum simultaneous haptic patterns
    bool adaptiveIntensityEnabled;         // Enable adaptive haptic intensity
};

/**
 * @brief Audio envelope parameters (ADSR)
 */
struct AudioEnvelope {
    EnvelopeType type;
    float attackTime;      // Attack time in seconds
    float decayTime;       // Decay time in seconds
    float sustainLevel;    // Sustain level (0.0 to 1.0)
    float releaseTime;     // Release time in seconds
    float attackCurve;     // Attack curve factor (1.0 = linear)
    float decayCurve;      // Decay curve factor (1.0 = linear)
    float releaseCurve;    // Release curve factor (1.0 = linear)
};

/**
 * @brief Audio filter parameters
 */
struct AudioFilter {
    FilterType type;
    float cutoffFrequency; // Cutoff frequency in Hz
    float resonance;       // Resonance/Q factor (0.0 to 1.0)
    float depth;           // Filter depth/modulation amount
};

/**
 * @brief Enhanced sound effect definition
 */
struct EnhancedSoundEffect {
    const char* name;                    // Sound name
    float baseFrequency;                 // Base frequency in Hz
    float frequencyModulation;           // Frequency modulation amount
    int duration;                        // Duration in milliseconds
    AudioEnvelope envelope;              // ADSR envelope
    AudioFilter filter;                  // Audio filter
    float volume;                        // Sound volume (0.0 to 1.0)
    bool spatialEnabled;                 // Enable spatial positioning
    float panPosition;                   // Pan position (-1.0 left to 1.0 right)
    bool hapticEnabled;                  // Enable haptic with sound
    AdvancedHapticPattern hapticPattern; // Haptic pattern to use
    float hapticDelay;                   // Haptic delay in ms
    bool procedural;                     // Use procedural generation
    GameIntensity intensityLevel;        // Intensity level for dynamic audio
    bool loop;                           // Loop the sound
    int priority;                        // Sound priority (higher = more important)
};

/**
 * @brief Advanced haptic effect definition
 */
struct AdvancedHapticEffect {
    const char* name;                    // Effect name
    int duration;                        // Duration in ms
    std::vector<int> pattern;            // Pattern array (on/off in ms)
    std::vector<float> intensities;      // Intensity variations for each step
    float overallIntensity;              // Overall intensity multiplier (0.0 to 1.0)
    bool repeat;                         // Repeat effect
    int repeatCount;                     // Number of repetitions (-1 = infinite)
    float fadeInTime;                    // Fade in time in ms
    float fadeOutTime;                   // Fade out time in ms
    bool directional;                    // Enable directional feedback
    float directionAngle;                // Direction angle in degrees
    bool physiological;                  // Physiological pattern (heartbeat, etc.)
    float physiologicalRate;             // Rate for physiological patterns
    bool adaptive;                       // Adapt to game state/intensity
    GameIntensity intensityLevel;        // Intensity level for dynamic haptics
};

/**
 * @brief Game state for dynamic audio/haptic adaptation
 */
struct GameState {
    int score;                           // Current score
    int level;                           // Current level
    float timeRemaining;                 // Time remaining in seconds
    float intensity;                     // Current intensity (0.0 to 1.0)
    bool dangerMode;                     // Is game in danger/critical mode
    bool celebrationMode;                // Is game in celebration mode
    int comboCount;                      // Current combo count
    float playerHealth;                  // Player health (0.0 to 1.0)
    bool isPaused;                       // Game is paused
    bool isMenuActive;                   // Menu is active
    std::map<String, float> customData;  // Custom game-specific data
};

/**
 * @brief Audio/haptic event callback with enhanced data
 */
typedef std::function<void(EnhancedSoundId, AdvancedHapticPattern, const GameState&)> EnhancedAudioHapticCallback;

/**
 * @brief Procedural audio parameters
 */
struct ProceduralAudioParams {
    float baseFrequency;                 // Base frequency in Hz
    float modulationDepth;               // Frequency modulation depth
    float modulationRate;                // Modulation rate in Hz
    float noiseAmount;                   // Noise amount (0.0 to 1.0)
    float distortionAmount;              // Distortion amount (0.0 to 1.0)
    int harmonics;                       // Number of harmonics
    float harmonicSpread;                // Harmonic frequency spread
    bool randomizePhase;                 // Randomize starting phase
};

/**
 * @brief Enhanced audio and haptic feedback system with advanced features
 */
class EnhancedAudioHapticSystem {
public:
    /**
     * @brief Construct enhanced audio/haptic system
     */
    EnhancedAudioHapticSystem();

    /**
     * @brief Destructor
     */
    ~EnhancedAudioHapticSystem();

    /**
     * @brief Initialize enhanced audio/haptic system
     * @param audioConfig Enhanced audio configuration
     * @param hapticConfig Enhanced haptic configuration
     */
    void begin(const EnhancedAudioConfig& audioConfig = EnhancedAudioConfig(),
               const EnhancedHapticConfig& hapticConfig = EnhancedHapticConfig());

    /**
     * @brief Update audio/haptic system
     * @param currentTime Current time in milliseconds
     */
    void update(unsigned long currentTime);

    /**
     * @brief Update game state for dynamic adaptation
     * @param state Current game state
     */
    void updateGameState(const GameState& state);

    /**
     * @brief Play enhanced sound effect
     * @param soundId Enhanced sound identifier
     * @param volume Optional volume override
     * @param intensity Optional intensity override for dynamic adaptation
     * @return True if sound played successfully
     */
    bool playEnhancedSound(EnhancedSoundId soundId, float volume = -1.0f, GameIntensity intensity = INTENSITY_DYNAMIC);

    /**
     * @brief Play procedural sound effect
     * @param params Procedural audio parameters
     * @param duration Duration in milliseconds
     * @param volume Volume (0.0 to 1.0)
     * @param haptic Enable haptic feedback
     * @return True if sound played successfully
     */
    bool playProceduralSound(const ProceduralAudioParams& params, int duration, float volume = 1.0f, bool haptic = true);

    /**
     * @brief Play adaptive melody based on game state
     * @param baseMelody Base melody frequencies
     * @param baseDurations Base note durations
     * @param length Number of notes
     * @param adaptationLevel How much to adapt to game state (0.0 to 1.0)
     * @return True if melody started successfully
     */
    bool playAdaptiveMelody(const float* baseMelody, const int* baseDurations, int length, float adaptationLevel = 0.5f);

    /**
     * @brief Play spatial audio effect
     * @param soundId Sound identifier
     * @param xPosition X position for spatial audio (-1.0 to 1.0)
     * @param yPosition Y position for spatial audio (-1.0 to 1.0)
     * @param distance Distance factor (0.0 = near, 1.0 = far)
     * @param volume Optional volume override
     * @return True if sound played successfully
     */
    bool playSpatialSound(EnhancedSoundId soundId, float xPosition, float yPosition, float distance = 0.0f, float volume = -1.0f);

    /**
     * @brief Trigger advanced haptic pattern
     * @param pattern Advanced haptic pattern
     * @param intensity Optional intensity override
     * @param duration Optional duration override in ms
     * @param directionalAngle Optional direction angle in degrees
     * @return True if haptic triggered successfully
     */
    bool triggerAdvancedHaptic(AdvancedHapticPattern pattern, float intensity = -1.0f, int duration = -1, float directionalAngle = -1.0f);

    /**
     * @brief Play physiological haptic pattern
     * @param pattern Physiological pattern (heartbeat, breathing)
     * @param rate Pattern rate in Hz
     * @param intensity Pattern intensity (0.0 to 1.0)
     * @param duration Duration in ms (-1 for continuous)
     * @return True if pattern started successfully
     */
    bool playPhysiologicalHaptic(AdvancedHapticPattern pattern, float rate, float intensity = 1.0f, int duration = -1);

    /**
     * @brief Play directional haptic feedback
     * @param pattern Haptic pattern
     * @param directionX X direction component (-1.0 to 1.0)
     * @param directionY Y direction component (-1.0 to 1.0)
     * @param intensity Feedback intensity (0.0 to 1.0)
     * @return True if directional haptic played successfully
     */
    bool playDirectionalHaptic(AdvancedHapticPattern pattern, float directionX, float directionY, float intensity = 1.0f);

    /**
     * @brief Play accessibility-focused audio/haptic effect
     * @param effectType Type of accessibility effect
     * @param severity Effect severity (0.0 to 1.0)
     * @param isHapticPrimary Whether haptic is the primary feedback modality
     * @return True if accessibility effect played successfully
     */
    bool playAccessibilityEffect(int effectType, float severity = 1.0f, bool isHapticPrimary = false);

    /**
     * @brief Create dynamic haptic pattern based on game state
     * @param basePattern Base pattern to modify
     * @param adaptationLevel How much to adapt (0.0 to 1.0)
     * @return Created dynamic pattern
     */
    std::vector<int> createDynamicPattern(AdvancedHapticPattern basePattern, float adaptationLevel = 1.0f);

    /**
     * @brief Set audio theme for cross-game consistency
     * @param themeName Name of the audio theme
     * @return True if theme applied successfully
     */
    bool setAudioTheme(const String& themeName);

    /**
     * @brief Enable/disable power-saving mode
     * @param enabled Enable power-saving mode
     * @param batteryLevel Current battery level (0.0 to 1.0)
     */
    void setPowerSavingMode(bool enabled, float batteryLevel = 0.0f);

    /**
     * @brief Configure accessibility settings
     * @param hapticOnlyMode Use haptic-only feedback for hearing-impaired users
     * @param enhancedSpatial Enable enhanced spatial audio
     * @param visualIndicators Enable visual indicators for audio events
     */
    void configureAccessibility(bool hapticOnlyMode, bool enhancedSpatial = true, bool visualIndicators = false);

    /**
     * @brief Register enhanced sound effect
     * @param soundId Sound identifier
     * @param effect Enhanced sound effect definition
     * @return True if registered successfully
     */
    bool registerEnhancedSoundEffect(EnhancedSoundId soundId, const EnhancedSoundEffect& effect);

    /**
     * @brief Register advanced haptic effect
     * @param pattern Advanced haptic pattern identifier
     * @param effect Advanced haptic effect definition
     * @return True if registered successfully
     */
    bool registerAdvancedHapticEffect(AdvancedHapticPattern pattern, const AdvancedHapticEffect& effect);

    /**
     * @brief Add enhanced audio/haptic event callback
     * @param callback Callback function
     */
    void addEnhancedCallback(EnhancedAudioHapticCallback callback);

    /**
     * @brief Remove enhanced audio/haptic event callback
     * @param callback Callback function to remove
     */
    void removeEnhancedCallback(EnhancedAudioHapticCallback callback);

    /**
     * @brief Get enhanced sound effect by ID
     * @param soundId Sound identifier
     * @return Enhanced sound effect pointer or nullptr
     */
    const EnhancedSoundEffect* getEnhancedSoundEffect(EnhancedSoundId soundId);

    /**
     * @brief Get advanced haptic effect by pattern
     * @param pattern Advanced haptic pattern
     * @return Advanced haptic effect pointer or nullptr
     */
    const AdvancedHapticEffect* getAdvancedHapticEffect(AdvancedHapticPattern pattern);

    /**
     * @brief Get current game state
     * @return Current game state
     */
    const GameState& getCurrentGameState() const;

    /**
     * @brief Get current intensity level
     * @return Current intensity level (0.0 to 1.0)
     */
    float getCurrentIntensity() const;

    /**
     * @brief Is power-saving mode active?
     * @return True if power-saving mode is active
     */
    bool isPowerSavingMode() const;

    /**
     * @brief Get system performance metrics
     * @return Map of performance metrics
     */
    std::map<String, float> getPerformanceMetrics() const;

    /**
     * @brief Create default enhanced audio configuration
     * @return Default enhanced audio config
     */
    static EnhancedAudioConfig getDefaultEnhancedAudioConfig();

    /**
     * @brief Create default enhanced haptic configuration
     * @return Default enhanced haptic config
     */
    static EnhancedHapticConfig getDefaultEnhancedHapticConfig();

private:
    // Configuration
    EnhancedAudioConfig audioConfig;
    EnhancedHapticConfig hapticConfig;

    // Enhanced effect libraries
    std::map<EnhancedSoundId, EnhancedSoundEffect> enhancedSoundEffects;
    std::map<AdvancedHapticPattern, AdvancedHapticEffect> advancedHapticEffects;

    // Game state and dynamic adaptation
    GameState currentGameState;
    float currentIntensity;
    bool powerSavingMode;

    // Audio synthesis
    struct AudioSynthState {
        bool active;
        float phase;
        float phaseIncrement;
        float currentAmplitude;
        unsigned long startTime;
        unsigned long duration;
        ProceduralAudioParams params;
    };
    std::vector<AudioSynthState> activeSynths;

    // Haptic pattern processing
    struct HapticPatternState {
        bool active;
        unsigned long startTime;
        int currentStep;
        std::vector<int> pattern;
        std::vector<float> intensities;
        float currentIntensity;
        AdvancedHapticPattern basePattern;
        float adaptationLevel;
    };
    std::vector<HapticPatternState> activePatterns;

    // Callbacks and events
    std::vector<EnhancedAudioHapticCallback> enhancedCallbacks;

    // Theme management
    String currentTheme;
    std::map<String, std::map<EnhancedSoundId, float>> themeModifications;

    // Accessibility settings
    bool hapticOnlyMode;
    bool enhancedSpatialAudio;
    bool visualIndicatorsEnabled;

    // Performance tracking
    std::map<String, float> performanceMetrics;
    unsigned long lastUpdateTime;

    /**
     * @brief Initialize enhanced sound effects
     */
    void initializeEnhancedSounds();

    /**
     * @brief Initialize advanced haptic effects
     */
    void initializeAdvancedHaptics();

    /**
     * @brief Initialize audio themes
     */
    void initializeAudioThemes();

    /**
     * @brief Calculate game intensity from game state
     * @param state Game state to analyze
     * @return Calculated intensity (0.0 to 1.0)
     */
    float calculateGameIntensity(const GameState& state);

    /**
     * @brief Adapt sound effect based on intensity
     * @param baseEffect Base sound effect
     * @param intensity Intensity level (0.0 to 1.0)
     * @return Adapted sound effect
     */
    EnhancedSoundEffect adaptSoundToIntensity(const EnhancedSoundEffect& baseEffect, float intensity);

    /**
     * @brief Adapt haptic pattern based on intensity
     * @param basePattern Base haptic pattern
     * @param intensity Intensity level (0.0 to 1.0)
     * @return Adapted haptic pattern
     */
    AdvancedHapticEffect adaptHapticToIntensity(const AdvancedHapticEffect& basePattern, float intensity);

    /**
     * @brief Generate procedural audio sample
     * @param params Procedural parameters
     * @param time Current time in samples
     * @return Generated audio sample
     */
    float generateProceduralSample(const ProceduralAudioParams& params, float time);

    /**
     * @brief Apply ADSR envelope to audio sample
     * @param sample Input audio sample
     * @param envelope ADSR envelope
     * @param time Current time in seconds
     * @param duration Total duration in seconds
     * @return Envelope-modified sample
     */
    float applyEnvelope(float sample, const AudioEnvelope& envelope, float time, float duration);

    /**
     * @brief Apply audio filter to sample
     * @param sample Input audio sample
     * @param filter Audio filter
     * @param sampleRate Sample rate
     * @return Filter-modified sample
     */
    float applyFilter(float sample, const AudioFilter& filter, float sampleRate);

    /**
     * @brief Process directional haptic feedback
     * @param pattern Haptic pattern
     * @param directionX X direction component
     * @param directionY Y direction component
     * @return Processed haptic pattern
     */
    std::vector<int> processDirectionalHaptic(const AdvancedHapticEffect& pattern, float directionX, float directionY);

    /**
     * @brief Process physiological haptic pattern
     * @param pattern Physiological pattern
     * @param rate Pattern rate in Hz
     * @param duration Duration in ms
     * @return Processed haptic pattern
     */
    std::vector<int> processPhysiologicalPattern(const AdvancedHapticEffect& pattern, float rate, int duration);

    /**
     * @brief Optimize for power saving
     * @param batteryLevel Current battery level (0.0 to 1.0)
     */
    void optimizeForPowerSaving(float batteryLevel);

    /**
     * @brief Generate enhanced tone with synthesis
     * @param effect Enhanced sound effect
     * @param volume Volume level (0.0 to 1.0)
     * @param intensity Intensity level (0.0 to 1.0)
     */
    void generateEnhancedTone(const EnhancedSoundEffect& effect, float volume, float intensity);

    /**
     * @brief Process spatial audio positioning
     * @param baseFrequency Base frequency
     * @param xPosition X position (-1.0 to 1.0)
     * @param yPosition Y position (-1.0 to 1.0)
     * @param distance Distance factor (0.0 to 1.0)
     * @return Spatially processed frequencies (left, right)
     */
    std::pair<float, float> processSpatialAudio(float baseFrequency, float xPosition, float yPosition, float distance);

    /**
     * @brief Set enhanced haptic hardware
     * @param active Haptic on/off state
     * @param intensity Haptic intensity (0.0 to 1.0)
     * @param directionalAngle Direction angle for directional feedback
     */
    void setEnhancedHapticHardware(bool active, float intensity = 1.0f, float directionalAngle = -1.0f);

    /**
     * @brief Notify enhanced callbacks
     * @param soundId Sound identifier
     * @param hapticPattern Haptic pattern
     * @param state Current game state
     */
    void notifyEnhancedCallbacks(EnhancedSoundId soundId, AdvancedHapticPattern hapticPattern, const GameState& state);

    /**
     * @brief Update performance metrics
     */
    void updatePerformanceMetrics();

    /**
     * @brief Apply audio theme modifications
     * @param effect Base sound effect
     * @return Theme-modified sound effect
     */
    EnhancedSoundEffect applyThemeModifications(const EnhancedSoundEffect& effect);
};

#endif // ENHANCED_AUDIO_HAPTIC_SYSTEM_H