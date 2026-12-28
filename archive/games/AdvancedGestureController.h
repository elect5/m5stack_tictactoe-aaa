/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              ADVANCED GESTURE CONTROLLER FOR SNAKE GAME                    ║
 * ║              Precision IMU Controls & Multi-Touch Recognition              ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Advanced IMU calibration with auto-baselining                          ║
 * ║  • Multi-touch gesture patterns (pinch, rotate, complex swipes)           ║
 * ║  • Adaptive dead zones and sensitivity adjustment                         ║
 * ║  • Gesture prediction and smoothing algorithms                           ║
 * ║  • Gesture fatigue detection and automatic adjustment                     ║
 * ║  • Custom gesture profiles for different play styles                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef ADVANCED_GESTURE_CONTROLLER_H
#define ADVANCED_GESTURE_CONTROLLER_H

#include "../engine/InputManager.h"
#include <vector>
#include <deque>
#include <functional>

namespace HiveGames {

/**
 * @brief Advanced gesture types beyond basic swipes
 */
enum class AdvancedGestureType {
    // Basic gestures (enhanced)
    SWIPE_UP_PRECISE,
    SWIPE_DOWN_PRECISE,
    SWIPE_LEFT_PRECISE,
    SWIPE_RIGHT_PRECISE,

    // Advanced gestures
    CIRCLE_CLOCKWISE,
    CIRCLE_COUNTER_CLOCKWISE,
    PINCH_IN,
    PINCH_OUT,
    ROTATE_CW,
    ROTATE_CCW,
    DOUBLE_SWIPE_UP,
    DOUBLE_SWIPE_DOWN,
    Z_SHAPE,
    S_SHAPE,

    // Pressure and duration gestures
    LIGHT_TAP,
    FIRM_TAP,
    LONG_SWIPE,
    QUICK_TAP,

    // Multi-finger gestures
    TWO_FINGER_SWIPE,
    THREE_FINGER_TAP,

    // Tilt gestures (advanced)
    TILT_GENTLE_LEFT,
    TILT_GENTLE_RIGHT,
    TILT_SHARP_LEFT,
    TILT_SHARP_RIGHT,
    TILT_FORWARD,
    TILT_BACKWARD,

    // Complex gestures
    SPIRAL_IN,
    SPIRAL_OUT,
    FIGURE_EIGHT,
    L_SHAPE,

    // Snake-specific gestures
    CURL_UP,
    CURL_DOWN,
    DASH_LEFT,
    DASH_RIGHT,
    BOOST_MODE
};

/**
 * @brief Gesture confidence level
 */
enum class GestureConfidence {
    LOW = 0,
    MEDIUM = 1,
    HIGH = 2,
    VERY_HIGH = 3
};

/**
 * @brief IMU calibration state
 */
enum class CalibrationState {
    UNCALIBRATED,
    CALIBRATING,
    CALIBRATED,
    RECALIBRATING_NEEDED
};

/**
 * @brief Touch point with extended data for advanced tracking
 */
struct AdvancedTouchPoint {
    int x, y;
    float pressure;              // Pressure sensitivity (0.0-1.0)
    float velocityX, velocityY;  // Velocity components
    float accelerationX, accelerationY; // Acceleration components
    unsigned long timestamp;
    int id;
    bool active;
    float size;                  // Touch area size
};

/**
 * @brief Gesture pattern point for complex gesture recognition
 */
struct GesturePatternPoint {
    float x, y;
    float timestamp;             // Normalized timestamp
    float pressure;
    float velocity;
};

/**
 * @brief Advanced gesture data
 */
struct AdvancedGesture {
    AdvancedGestureType type;
    GestureConfidence confidence;
    float centerX, centerY;      // Gesture center point
    float radius;                // Gesture radius (for circular gestures)
    float velocity;              // Overall gesture velocity
    float pressure;              // Average pressure
    unsigned long duration;
    std::vector<GesturePatternPoint> pattern;
    bool isValid;
};

/**
 * @brief IMU data with filtering
 */
struct AdvancedIMUData {
    float accelX, accelY, accelZ;
    float gyroX, gyroY, gyroZ;
    float magX, magY, magZ;
    float pitch, roll, yaw;
    unsigned long timestamp;
    bool isValid;
};

/**
 * @brief Adaptive calibration parameters
 */
struct CalibrationParams {
    float accelBaselineX, accelBaselineY, accelBaselineZ;
    float gyroBaselineX, gyroBaselineY, gyroBaselineZ;
    float deadZoneSize;
    float sensitivityMultiplier;
    float noiseThreshold;
    float driftCompensation;
    bool autoRecalibration;
    int calibrationSamples;
    float temperatureCompensation;
};

/**
 * @brief Gesture profile for different play styles
 */
struct GestureProfile {
    std::string name;
    float swipeThreshold;
    float swipeVelocityMin;
    float longPressTime;
    float doubleTapTime;
    float deadZoneTilt;
    float pinchThreshold;
    bool enableComplexGestures;
    bool enablePressureSensitivity;
    float gestureSmoothing;
};

/**
 * @brief Advanced gesture controller for Snake game
 */
class AdvancedGestureController {
private:
    // Core components
    std::unique_ptr<InputManager> inputManager;
    CalibrationState calibrationState;
    CalibrationParams calibration;

    // Touch tracking
    std::vector<AdvancedTouchPoint> touchPoints;
    std::deque<GesturePatternPoint> gestureHistory;
    int maxGestureHistorySize;

    // IMU data
    AdvancedIMUData currentIMUData;
    std::deque<AdvancedIMUData> imuHistory;
    int maxIMUHistorySize;

    // Gesture recognition
    std::vector<AdvancedGesture> recognizedGestures;
    GestureProfile currentProfile;

    // Performance tracking
    unsigned long lastUpdateTime;
    float gestureProcessingTime;
    int gestureCount;
    float gestureAccuracy;

    // Adaptive parameters
    float adaptiveThreshold;
    float gestureFatigue;
    unsigned long lastCalibrationTime;
    int consecutiveGestures;

public:
    /**
     * @brief Constructor
     */
    AdvancedGestureController();

    /**
     * @brief Initialize the advanced gesture controller
     */
    bool initialize();

    /**
     * @brief Update gesture processing
     */
    void update();

    /**
     * @brief Calibrate IMU with advanced algorithms
     */
    void calibrateIMU();

    /**
     * @brief Auto-recalibrate based on usage patterns
     */
    void autoRecalibrate();

    /**
     * @brief Process touch input for advanced gesture recognition
     */
    void processTouchInput();

    /**
     * @brief Process IMU data for advanced tilt controls
     */
    void processIMUData();

    /**
     * @brief Recognize complex gestures from pattern history
     */
    AdvancedGesture recognizeComplexGesture();

    /**
     * @brief Recognize basic gestures with enhanced precision
     */
    AdvancedGesture recognizeBasicGesture();

    /**
     * @brief Recognize tilt-based gestures
     */
    AdvancedGesture recognizeTiltGesture();

    /**
     * @brief Apply adaptive filters to gesture data
     */
    void applyAdaptiveFilters();

    /**
     * @brief Smooth gesture patterns to reduce noise
     */
    void smoothGesturePatterns();

    /**
     * @brief Detect gesture fatigue and adjust parameters
     */
    void detectGestureFatigue();

    /**
     * @brief Get recognized gestures
     */
    std::vector<AdvancedGesture> getRecognizedGestures();

    /**
     * @brief Get current calibration state
     */
    CalibrationState getCalibrationState() const;

    /**
     * @brief Set gesture profile
     */
    void setGestureProfile(const GestureProfile& profile);

    /**
     * @brief Get current gesture profile
     */
    const GestureProfile& getCurrentProfile() const;

    /**
     * @brief Create predefined gesture profiles
     */
    static std::vector<GestureProfile> createPredefinedProfiles();

    /**
     * @brief Get gesture type name
     */
    static std::string getGestureTypeName(AdvancedGestureType type);

    /**
     * @brief Check if gesture is valid for Snake game input
     */
    bool isValidSnakeGesture(const AdvancedGesture& gesture);

private:
    /**
     * @brief Update touch points with advanced tracking
     */
    void updateTouchPoints();

    /**
     * @brief Read and filter IMU data
     */
    void readIMUData();

    /**
     * @brief Apply Kalman filter to IMU data
     */
    void applyKalmanFilter(AdvancedIMUData& data);

    /**
     * @brief Calculate gesture confidence
     */
    GestureConfidence calculateGestureConfidence(const AdvancedGesture& gesture);

    /**
     * @brief Detect circular gestures
     */
    bool detectCircularGesture(const std::vector<GesturePatternPoint>& pattern, bool clockwise);

    /**
     * @brief Detect angular gestures (L-shape, Z-shape, etc.)
     */
    bool detectAngularGesture(const std::vector<GesturePatternPoint>& pattern, AdvancedGestureType type);

    /**
     * @brief Calculate distance between two points
     */
    float calculateDistance(float x1, float y1, float x2, float y2);

    /**
     * @brief Calculate angle between three points
     */
    float calculateAngle(float x1, float y1, float x2, float y2, float x3, float y3);

    /**
     * @brief Normalize gesture pattern
     */
    std::vector<GesturePatternPoint> normalizeGesturePattern(const std::deque<GesturePatternPoint>& history);

    /**
     * @brief Apply temporal smoothing to gesture data
     */
    void applyTemporalSmoothing();
};

} // namespace HiveGames

#endif // ADVANCED_GESTURE_CONTROLLER_H