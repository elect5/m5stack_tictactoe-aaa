/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    TICTACTOE ADVANCED AUDIO SYSTEM                            ║
 * ║                     Dynamic Sound & Music Engine                            ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Procedural audio generation for M5Stack                                ║
 * ║  • Dynamic music composition based on gameplay                            ║
 * ║  • Adaptive sound effects that respond to action intensity                ║
 * ║  • Audio visualization with waveforms                                      ║
 * ║  • Music themes for different game modes                                 ║
 * ║  • Haptic-synchronized audio feedback                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef TICTACTOE_AUDIO_SYSTEM_H
#define TICTACTOE_AUDIO_SYSTEM_H

#include <Arduino.h>
#include <M5Core2.h>
#include <vector>
#include <memory>
#include <array>

// Forward declarations
class TicTacToeGame;
class TicTacToeEnhancedModes;
class TicTacToeM5StackFeatures;

/**
 * @brief Audio effect types
 */
enum class AudioEffectType {
    NONE = 0,
    MOVE_PLACE,            // Piece placement sound
    WIN_FANFARE,           // Victory fanfare
    LOSS_TONE,             // Loss tone
    MENU_NAVIGATE,         // Menu navigation
    POWER_UP,              // Power-up activation
    COUNTDOWN_TICK,        // Countdown timer tick
    EXPLOSION,             // Explosion sound
    ELECTRIC_ZAP,          // Electric zap
    WATER_SPLASH,          // Water splash
    GLASS_SHATTER,         // Glass breaking
    WHOOSH,                // Whoosh effect
    CHIME,                 // Chime sound
    BUZZER,                // Buzzer sound
    CLICK,                 // Click sound
    ALARM,                 // Alarm sound
    EFFECT_COUNT
};

/**
 * @brief Music theme types
 */
enum class MusicTheme {
    NONE = 0,
    CLASSIC_CALM,          // Classic TicTacToe calm theme
    NEON_CYBERPUNK,        // Neon theme electronic music
    NATURE_AMBIENT,        // Nature theme ambient music
    EPIC_BATTLE,           // Battle/competitive theme
    PUZZLE_THINKING,       // Puzzle-solving theme
    CELEBRATION,           // Victory celebration music
    TENSION,               // Tension/suspense music
    RETRO_ARCADE,          // Retro arcade style
    MINIMALIST,            // Minimalist piano
    ORCHESTRAL,            // Orchestral epic
    THEME_COUNT
};

/**
 * @brief Sound synthesis parameters
 */
struct SynthParams {
    float frequency;               // Base frequency in Hz
    float amplitude;               // Amplitude (0.0 to 1.0)
    float duration;                // Duration in seconds
    float attack;                  // Attack time (ADSR envelope)
    float decay;                   // Decay time
    float sustain;                 // Sustain level
    float release;                 // Release time
    float modulation;              // Modulation depth
    float modulationFreq;          // Modulation frequency
    float noiseMix;                // Noise mix amount
    int waveType;                  // Wave type (0=sine, 1=square, 2=saw, 3=triangle)
    bool filterEnabled;            // Enable filter
    float filterCutoff;            // Filter cutoff frequency
    float filterResonance;         // Filter resonance

    SynthParams() : frequency(440.0f), amplitude(0.5f), duration(0.1f),
                   attack(0.01f), decay(0.1f), sustain(0.7f), release(0.1f),
                   modulation(0.0f), modulationFreq(5.0f), noiseMix(0.0f),
                   waveType(0), filterEnabled(false), filterCutoff(2000.0f),
                   filterResonance(0.5f) {}
};

/**
 * @brief Audio note structure
 */
struct AudioNote {
    float frequency;               // Note frequency
    float startTime;               // When note starts
    float duration;                // Note duration
    float volume;                  // Note volume (0.0 to 1.0)
    int instrument;                // Instrument type
    bool active;                   // Is note active

    AudioNote() : frequency(440.0f), startTime(0), duration(0.5f),
                 volume(0.5f), instrument(0), active(false) {}
};

/**
 * @brief Music pattern structure
 */
struct MusicPattern {
    std::vector<AudioNote> notes;  // Notes in pattern
    float tempo;                   // Tempo in BPM
    int timeSignature;             // Time signature (4=4/4, 3=3/4, etc.)
    bool looping;                  // Does pattern loop
    float volume;                  // Pattern volume
    int currentNoteIndex;          // Current playing note
    float patternStartTime;        // When pattern started

    MusicPattern() : tempo(120), timeSignature(4), looping(true),
                    volume(0.5f), currentNoteIndex(0), patternStartTime(0) {}
};

/**
 * @brief Dynamic audio mixer channel
 */
struct AudioChannel {
    bool active;                   // Is channel active
    float volume;                  // Channel volume
    float pan;                     // Stereo pan (-1.0 to 1.0)
    bool muted;                    // Is channel muted
    float lowPassFilter;           // Low pass filter frequency
    float highPassFilter;          // High pass filter frequency
    float pitchShift;              // Pitch shift in semitones
    bool reverbEnabled;            // Enable reverb
    float reverbMix;               // Reverb mix amount
    float reverbSize;              // Reverb room size

    AudioChannel() : active(false), volume(1.0f), pan(0.0f), muted(false),
                    lowPassFilter(20000.0f), highPassFilter(20.0f),
                    pitchShift(0.0f), reverbEnabled(false), reverbMix(0.3f),
                    reverbSize(0.5f) {}
};

/**
 * @brief Audio visualization data
 */
struct AudioVisualization {
    std::vector<float> waveform;  // Audio waveform data
    std::vector<float> spectrum;  // Frequency spectrum data
    float peakLevel;              // Current peak level
    float averageLevel;            // Average audio level
    float bassLevel;               // Bass frequency level
    float midLevel;                // Mid frequency level
    float trebleLevel;             // Treble frequency level
    bool beatDetected;             // Is beat detected
    float beatStrength;            // Beat strength indicator

    AudioVisualization() : peakLevel(0.0f), averageLevel(0.0f),
                          bassLevel(0.0f), midLevel(0.0f), trebleLevel(0.0f),
                          beatDetected(false), beatStrength(0.0f) {}
};

/**
 * @brief Advanced audio system for TicTacToe
 *
 * This class provides sophisticated audio capabilities including:
 * - Procedural sound synthesis
 * - Dynamic music generation
 * - Audio visualization
 * - Haptic synchronization
 * - Adaptive audio based on gameplay
 * - Multi-channel audio mixing
 */
class TicTacToeAudioSystem {
private:
    // Component references
    TicTacToeGame* parentGame;
    TicTacToeEnhancedModes* enhancedModes;
    TicTacToeM5StackFeatures* m5stackFeatures;

    // Audio system state
    bool audioEnabled;
    bool musicEnabled;
    bool soundEffectsEnabled;
    bool visualizationEnabled;
    float masterVolume;
    float musicVolume;
    float sfxVolume;

    // Synthesis system
    std::vector<SynthParams> presetSounds[AudioEffectType::EFFECT_COUNT];
    std::vector<AudioNote> activeNotes;
    int maxNotes;
    unsigned long sampleRate;
    std::vector<int16_t> audioBuffer;
    int bufferSize;

    // Music system
    MusicPattern currentMusic;
    MusicTheme currentTheme;
    std::vector<MusicPattern> musicThemes[MusicTheme::THEME_COUNT];
    float musicPosition;
    bool musicPlaying;

    // Audio mixer
    std::vector<AudioChannel> channels;
    int maxChannels;
    float* mixBuffer;
    int mixBufferSize;

    // Visualization
    AudioVisualization visualization;
    std::vector<float> fftBuffer;
    int fftSize;
    float beatSensitivity;

    // Haptic synchronization
    bool hapticSyncEnabled;
    float hapticIntensity;
    float hapticLowFreqThreshold;  // Frequency threshold for haptic feedback

    // Performance tracking
    unsigned long audioProcessTime;
    float cpuUsage;
    int activeEffects;
    int droppedFrames;

public:
    /**
     * @brief Constructor
     * @param game Reference to parent game
     * @param enhanced Reference to enhanced modes
     * @param m5stack Reference to M5Stack features
     */
    TicTacToeAudioSystem(TicTacToeGame* game, TicTacToeEnhancedModes* enhanced,
                        TicTacToeM5StackFeatures* m5stack);

    /**
     * @brief Initialize audio system
     * @return True if initialization successful
     */
    bool initialize();

    /**
     * @brief Update audio system
     * @param deltaTime Time since last frame
     */
    void update(float deltaTime);

    /**
     * @brief Process audio buffer
     * @param outputBuffer Output audio buffer
     * @param bufferSize Size of buffer
     */
    void processAudio(int16_t* outputBuffer, int bufferSize);

    /**
     * @brief Enable/disable audio
     * @param enabled Enable audio system
     */
    void setAudioEnabled(bool enabled);

    /**
     * @brief Set master volume
     * @param volume Volume level (0.0 to 1.0)
     */
    void setMasterVolume(float volume);

    /**
     * @brief Set music volume
     * @param volume Music volume (0.0 to 1.0)
     */
    void setMusicVolume(float volume);

    /**
     * @brief Set sound effects volume
     * @param volume SFX volume (0.0 to 1.0)
     */
    void setSFXVolume(float volume);

    // ============================================================================
    // SOUND EFFECTS
    // ============================================================================

    /**
     * @brief Play sound effect
     * @param effectType Effect type to play
     * @param pitchModulation Pitch modulation in semitones
     * @param volumeModulation Volume modulation (0.0 to 1.0)
     */
    void playSoundEffect(AudioEffectType effectType, float pitchModulation = 0.0f,
                        float volumeModulation = 1.0f);

    /**
     * @brief Play custom synthesized sound
     * @param params Synthesis parameters
     * @param channel Channel to play on
     */
    void playSynthSound(const SynthParams& params, int channel = 0);

    /**
     * @brief Play musical note
     * @param frequency Note frequency in Hz
     * @param duration Note duration in seconds
     * @param volume Note volume (0.0 to 1.0)
     * @param instrument Instrument type
     */
    void playNote(float frequency, float duration, float volume = 0.5f, int instrument = 0);

    /**
     * @brief Play chord
     * @param frequencies Chord frequencies
     * @param duration Chord duration
     * @param volume Chord volume
     */
    void playChord(const std::vector<float>& frequencies, float duration, float volume = 0.5f);

    /**
     * @brief Create procedural sound effect
     * @param effectName Name of effect to create
     * @param parameters Effect parameters
     * @return Synth parameters for effect
     */
    SynthParams createProceduralEffect(const String& effectName, const std::vector<float>& parameters);

    // ============================================================================
    // MUSIC SYSTEM
    // ============================================================================

    /**
     * @brief Set music theme
     * @param theme Music theme to play
     */
    void setMusicTheme(MusicTheme theme);

    /**
     * @brief Start playing music
     */
    void startMusic();

    /**
     * @brief Stop playing music
     */
    void stopMusic();

    /**
     * @brief Pause music playback
     */
    void pauseMusic();

    /**
     * @brief Resume music playback
     */
    void resumeMusic();

    /**
     * @brief Create music pattern from game state
     * @param intensity Game intensity (0.0 to 1.0)
     * @param tension Game tension (0.0 to 1.0)
     * @return Generated music pattern
     */
    MusicPattern generateMusicFromGameState(float intensity, float tension);

    /**
     * @brief Adapt music to gameplay
     * @param playerAdvantage Player advantage (-1.0 to 1.0)
     * @param timeRemaining Time remaining (normalized)
     * @param moveCount Number of moves played
     */
    void adaptMusicToGameplay(float playerAdvantage, float timeRemaining, int moveCount);

    // ============================================================================
    // AUDIO MIXER
    // ============================================================================

    /**
     * @brief Set channel volume
     * @param channel Channel index
     * @param volume Channel volume (0.0 to 1.0)
     */
    void setChannelVolume(int channel, float volume);

    /**
     * @brief Set channel pan
     * @param channel Channel index
     * @param pan Pan position (-1.0 to 1.0)
     */
    void setChannelPan(int channel, float pan);

    /**
     * @brief Mute/unmute channel
     * @param channel Channel index
     * @param muted Mute state
     */
    void setChannelMuted(int channel, bool muted);

    /**
     * @brief Apply audio filter to channel
     * @param channel Channel index
     * @param lowPass Low pass filter frequency
     * @param highPass High pass filter frequency
     */
    void applyChannelFilter(int channel, float lowPass, float highPass);

    /**
     * @brief Mix audio channels
     * @param outputBuffer Output buffer
     * @param bufferSize Buffer size
     */
    void mixChannels(int16_t* outputBuffer, int bufferSize);

    // ============================================================================
    // AUDIO VISUALIZATION
    // ============================================================================

    /**
     * @brief Update audio visualization
     */
    void updateVisualization();

    /**
     * @brief Get waveform data
     * @return Waveform samples
     */
    const std::vector<float>& getWaveform() const { return visualization.waveform; }

    /**
     * @brief Get frequency spectrum
     * @return Spectrum data
     */
    const std::vector<float>& getSpectrum() const { return visualization.spectrum; }

    /**
     * @brief Get audio levels
     * @return Audio levels [peak, average, bass, mid, treble]
     */
    std::vector<float> getAudioLevels() const;

    /**
     * @brief Is beat detected
     * @return True if beat detected
     */
    bool isBeatDetected() const { return visualization.beatDetected; }

    /**
     * @brief Get beat strength
     * @return Beat strength (0.0 to 1.0)
     */
    float getBeatStrength() const { return visualization.beatStrength; }

    /**
     * @brief Enable/disable visualization
     * @param enabled Enable visualization
     */
    void setVisualizationEnabled(bool enabled);

    // ============================================================================
    // HAPTIC SYNCHRONIZATION
    // ============================================================================

    /**
     * @brief Enable haptic synchronization
     * @param enabled Enable haptic sync
     * @param intensity Haptic intensity (0.0 to 1.0)
     */
    void setHapticSyncEnabled(bool enabled, float intensity = 0.5f);

    /**
     * @brief Set low frequency threshold for haptics
     * @param threshold Frequency threshold in Hz
     */
    void setHapticLowFreqThreshold(float threshold);

    /**
     * @brief Process haptic synchronization
     */
    void processHapticSync();

    // ============================================================================
    // PRESET SOUNDS AND THEMES
    // ============================================================================

    /**
     * @brief Initialize preset sounds
     */
    void initializePresetSounds();

    /**
     * @brief Initialize music themes
     */
    void initializeMusicThemes();

    /**
     * @brief Create sound preset
     * @param effectType Effect type
     * @param params Synthesis parameters
     */
    void createSoundPreset(AudioEffectType effectType, const SynthParams& params);

    /**
     * @brief Create music theme
     * @param theme Theme type
     * @param pattern Music pattern
     */
    void createMusicTheme(MusicTheme theme, const MusicPattern& pattern);

    // ============================================================================
    // ADVANCED FEATURES
    // ============================================================================

    /**
     * @brief Generate procedural music
     * @param seed Random seed
     * @param complexity Complexity level (0.0 to 1.0)
     * @param mood Mood parameter (0.0 to 1.0)
     * @return Generated music pattern
     */
    MusicPattern generateProceduralMusic(int seed, float complexity, float mood);

    /**
     * @brief Create atmospheric soundscape
     * @param atmosphere Atmosphere type
     * @param intensity Atmosphere intensity
     */
    void createAtmosphere(const String& atmosphere, float intensity);

    /**
     * @ Implement audio-reactive effects
     * @param bassLevel Bass frequency level
     * @param midLevel Mid frequency level
     * @param trebleLevel Treble frequency level
     */
    void implementAudioReactiveEffects(float bassLevel, float midLevel, float trebleLevel);

    /**
     * @brief Create dynamic transitions
     * @param fromTheme Source theme
     * @param toTheme Target theme
     * @param duration Transition duration
     */
    void createMusicTransition(MusicTheme fromTheme, MusicTheme toTheme, float duration);

    // ============================================================================
    // PERFORMANCE AND UTILITIES
    // ============================================================================

    /**
     * @brief Get audio performance metrics
     * @return Performance information
     */
    std::vector<float> getPerformanceMetrics() const;

    /**
     * @brief Get memory usage
     * @return Memory usage in bytes
     */
    uint32_t getMemoryUsage() const;

    /**
     * @brief Optimize audio for performance
     * @param targetCPUUsage Target CPU usage percentage
     */
    void optimizeForPerformance(float targetCPUUsage);

    /**
     * @brief Save audio settings
     */
    void saveAudioSettings();

    /**
     * @brief Load audio settings
     */
    void loadAudioSettings();

    /**
     * @brief Reset audio system
     */
    void reset();

private:
    // Helper methods
    float generateSample(float frequency, float time, const SynthParams& params);
    float applyEnvelope(float sample, float time, const SynthParams& params);
    float applyFilter(float sample, float frequency, float cutoff, float resonance);
    void updateMusic(float deltaTime);
    void updateNotes(float deltaTime);
    void performFFT(const std::vector<float>& input);
    void detectBeat();
    SynthParams getPresetForEffect(AudioEffectType effect);
    MusicPattern getPresetForTheme(MusicTheme theme);
    float midiToFrequency(int midiNote);
    void generateWaveform(int waveformType, float frequency, float* buffer, int size);
    void mixSamples(float* output, const float* input1, const float* input2, int size);
    void applyReverb(float* buffer, int size, float mix, float roomSize);
    void applyDelay(float* buffer, int size, float delayTime, float feedback);
    void processVisualization(float* audioBuffer, int size);
    float calculateRMS(const float* buffer, int size);
    float calculatePeak(const float* buffer, int size);
    void updateSpectrum(float* audioBuffer, int size);
};

#endif // TICTACTOE_AUDIO_SYSTEM_H