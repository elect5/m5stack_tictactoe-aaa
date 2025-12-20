/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    AUDIO/HAPTIC SYSTEM ENGINE COMPONENT                     ║
 * ║                     Reusable AAA Game Engine                               ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Sound effect management and playback                                    ║
 * ║  • Haptic feedback with configurable patterns                             ║
 * ║  • Audio/haptic synchronization                                            ║
 * ║  • Volume and intensity control                                            ║
 * ║  • Melody and sequence playback                                            ║
 * ║  • Low-latency audio processing                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef AUDIO_HAPTIC_SYSTEM_H
#define AUDIO_HAPTIC_SYSTEM_H

#include <Arduino.h>
#include <M5Core2.h>
#include <functional>
#include <vector>

/**
 * @brief Sound effect identifiers
 */
enum SoundId {
    SOUND_CLICK = 0,
    SOUND_PLACE,
    SOUND_WIN,
    SOUND_LOSE,
    SOUND_MENU,
    SOUND_ERROR,
    SOUND_LEVEL_UP,
    SOUND_POWER_UP,
    SOUND_EXPLOSION,
    SOUND_CUSTOM,
    SOUND_COUNT
};

/**
 * @brief Haptic pattern identifiers
 */
enum HapticPattern {
    HAPTIC_NONE = 0,
    HAPTIC_TAP,
    HAPTIC_BUMP,
    HAPTIC_BUZZ,
    HAPTIC_PULSE,
    HAPTIC_RUMBLE,
    HAPTIC_VICTORY,
    HAPTIC_WARNING,
    HAPTIC_NOTIFICATION,
    HAPTIC_CUSTOM
};

/**
 * @brief Audio configuration settings
 */
struct AudioConfig {
    bool enabled;                     // Audio system enabled
    float masterVolume;               // Master volume (0.0 to 1.0)
    int sampleRate;                  // Sample rate for audio
    bool useExternalSpeaker;         // Use external speaker if available
};

/**
 * @brief Haptic configuration settings
 */
struct HapticConfig {
    bool enabled;                     // Haptic system enabled
    float intensity;                 // Haptic intensity (0.0 to 1.0)
    int defaultDuration;             // Default haptic duration in ms
    bool enableAudioSync;           // Sync haptics with audio
};

/**
 * @brief Sound effect definition
 */
struct SoundEffect {
    const char* name;                // Sound name
    int frequency;                   // Base frequency in Hz
    int duration;                    // Duration in milliseconds
    bool hapticEnabled;              // Enable haptic with sound
    HapticPattern hapticPattern;     // Haptic pattern to use
    float volume;                    // Sound volume (0.0 to 1.0)
    bool loop;                       // Loop the sound
};

/**
 * @brief Haptic effect definition
 */
struct HapticEffect {
    const char* name;                // Effect name
    int duration;                    // Duration in ms
    int pattern[8];                  // Pattern array (on/off in ms)
    int patternLength;               // Number of pattern steps
    float intensity;                 // Effect intensity (0.0 to 1.0)
    bool repeat;                     // Repeat effect
};

/**
 * @brief Audio/haptic event callback
 */
typedef std::function<void(SoundId, HapticPattern)> AudioHapticCallback;

/**
 * @brief Comprehensive audio and haptic feedback system
 */
class AudioHapticSystem {
public:
    /**
     * @brief Construct audio/haptic system
     */
    AudioHapticSystem();

    /**
     * @brief Initialize audio/haptic system
     * @param audioConfig Audio configuration
     * @param hapticConfig Haptic configuration
     */
    void begin(const AudioConfig& audioConfig = AudioConfig(),
               const HapticConfig& hapticConfig = HapticConfig());

    /**
     * @brief Update audio/haptic system
     * @param currentTime Current time in milliseconds
     */
    void update(unsigned long currentTime);

    /**
     * @brief Play sound effect
     * @param soundId Sound identifier
     * @param volume Optional volume override
     * @return True if sound played successfully
     */
    bool playSound(SoundId soundId, float volume = -1.0f);

    /**
     * @brief Play custom sound with frequency and duration
     * @param frequency Sound frequency in Hz
     * @param duration Duration in milliseconds
     * @param volume Volume (0.0 to 1.0)
     * @param haptic Enable haptic feedback
     * @return True if sound played successfully
     */
    bool playCustomSound(int frequency, int duration, float volume = 1.0f, bool haptic = true);

    /**
     * @brief Play melody sequence
     * @param frequencies Array of frequencies in Hz
     * @param durations Array of durations in ms
     * @param length Number of notes
     * @param tempo Playback speed multiplier
     * @return True if melody started successfully
     */
    bool playMelody(const int* frequencies, const int* durations, int length, float tempo = 1.0f);

    /**
     * @brief Trigger haptic feedback
     * @param pattern Haptic pattern
     * @param intensity Optional intensity override
     * @param duration Optional duration override in ms
     * @return True if haptic triggered successfully
     */
    bool triggerHaptic(HapticPattern pattern, float intensity = -1.0f, int duration = -1);

    /**
     * @brief Play custom haptic pattern
     * @param pattern Array of on/off durations in ms
     * @param length Number of pattern steps
     * @param intensity Haptic intensity (0.0 to 1.0)
     * @return True if haptic played successfully
     */
    bool playCustomHaptic(const int* pattern, int length, float intensity = 1.0f);

    /**
     * @brief Play combined audio/haptic effect
     * @param soundId Sound identifier
     * @param hapticPattern Haptic pattern
     * @param syncTime Sync delay in ms
     * @return True if effect played successfully
     */
    bool playAudioHapticEffect(SoundId soundId, HapticPattern hapticPattern, int syncTime = 0);

    /**
     * @brief Stop all audio playback
     */
    void stopAllAudio();

    /**
     * @brief Stop all haptic feedback
     */
    void stopAllHaptic();

    /**
     * @brief Stop all audio/haptic effects
     */
    void stopAll();

    /**
     * @brief Check if sound is playing
     * @return True if any sound is playing
     */
    bool isSoundPlaying();

    /**
     * @brief Check if haptic is active
     * @return True if haptic feedback is active
     */
    bool isHapticActive();

    /**
     * @brief Set master audio volume
     * @param volume Volume level (0.0 to 1.0)
     */
    void setMasterVolume(float volume);

    /**
     * @brief Get master audio volume
     * @return Current volume level
     */
    float getMasterVolume();

    /**
     * @brief Set haptic intensity
     * @param intensity Intensity level (0.0 to 1.0)
     */
    void setHapticIntensity(float intensity);

    /**
     * @brief Get haptic intensity
     * @return Current intensity level
     */
    float getHapticIntensity();

    /**
     * @brief Enable/disable audio system
     * @param enabled Enable state
     */
    void setAudioEnabled(bool enabled);

    /**
     * @brief Check if audio is enabled
     * @return True if audio is enabled
     */
    bool isAudioEnabled();

    /**
     * @brief Enable/disable haptic system
     * @param enabled Enable state
     */
    void setHapticEnabled(bool enabled);

    /**
     * @brief Check if haptic is enabled
     * @return True if haptic is enabled
     */
    bool isHapticEnabled();

    /**
     * @brief Register custom sound effect
     * @param soundId Sound identifier
     * @param effect Sound effect definition
     * @return True if registered successfully
     */
    bool registerSoundEffect(SoundId soundId, const SoundEffect& effect);

    /**
     * @brief Register custom haptic effect
     * @param pattern Haptic pattern identifier
     * @param effect Haptic effect definition
     * @return True if registered successfully
     */
    bool registerHapticEffect(HapticPattern pattern, const HapticEffect& effect);

    /**
     * @brief Add audio/haptic event callback
     * @param callback Callback function
     */
    void addCallback(AudioHapticCallback callback);

    /**
     * @brief Remove audio/haptic event callback
     * @param callback Callback function to remove
     */
    void removeCallback(AudioHapticCallback callback);

    /**
     * @brief Get sound effect by ID
     * @param soundId Sound identifier
     * @return Sound effect pointer or nullptr
     */
    const SoundEffect* getSoundEffect(SoundId soundId);

    /**
     * @brief Get haptic effect by pattern
     * @param pattern Haptic pattern
     * @return Haptic effect pointer or nullptr
     */
    const HapticEffect* getHapticEffect(HapticPattern pattern);

    /**
     * @brief Create default audio configuration
     * @return Default audio config
     */
    static AudioConfig getDefaultAudioConfig();

    /**
     * @brief Create default haptic configuration
     * @return Default haptic config
     */
    static HapticConfig getDefaultHapticConfig();

private:
    AudioConfig audioConfig;                         // Audio configuration
    HapticConfig hapticConfig;                       // Haptic configuration
    SoundEffect soundEffects[SOUND_COUNT];           // Sound effect library
    std::vector<HapticEffect> hapticEffects;         // Haptic effect library
    std::vector<AudioHapticCallback> callbacks;      // Event callbacks

    // Playback state
    bool soundPlaying;                               // Sound playing flag
    unsigned long soundStartTime;                    // Sound start time
    unsigned long soundDuration;                     // Sound duration
    int currentMelodyNote;                           // Current melody note index
    std::vector<int> melodyFrequencies;              // Melody frequencies
    std::vector<int> melodyDurations;                // Melody durations
    float melodyTempo;                               // Melody tempo
    unsigned long lastNoteTime;                      // Last melody note time

    // Haptic state
    bool hapticActive;                               // Haptic active flag
    unsigned long hapticStartTime;                   // Haptic start time
    int currentHapticStep;                           // Current haptic pattern step
    std::vector<int> currentHapticPattern;           // Current haptic pattern
    float currentHapticIntensity;                    // Current haptic intensity

    /**
     * @brief Initialize default sound effects
     */
    void initializeDefaultSounds();

    /**
     * @brief Initialize default haptic effects
     */
    void initializeDefaultHaptics();

    /**
     * @brief Generate tone frequency
     * @param frequency Frequency in Hz
     * @param duration Duration in ms
     * @param volume Volume level (0.0 to 1.0)
     */
    void generateTone(int frequency, int duration, float volume);

    /**
     * @brief Stop tone generation
     */
    void stopTone();

    /**
     * @brief Process haptic pattern
     * @param currentTime Current time
     */
    void processHaptic(unsigned long currentTime);

    /**
     * @brief Process melody playback
     * @param currentTime Current time
     */
    void processMelody(unsigned long currentTime);

    /**
     * @brief Trigger haptic hardware
     * @param active Haptic on/off state
     */
    void setHapticHardware(bool active);

    /**
     * @brief Notify callbacks
     * @param soundId Sound identifier
     * @param hapticPattern Haptic pattern
     */
    void notifyCallbacks(SoundId soundId, HapticPattern hapticPattern);
};

#endif // AUDIO_HAPTIC_SYSTEM_H