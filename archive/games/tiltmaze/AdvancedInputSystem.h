/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  ADVANCED INPUT SYSTEM FOR TILT CONTROLS                       ║
 * ║          Multi-Point Calibration & Sensor Fusion with Noise Filtering          ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Kalman filtering for sensor noise reduction                              ║
 * ║  • Multi-point calibration with adaptive learning                           ║
 * ║  • Complementary filter for accelerometer/gyroscope fusion                   ║
 * ║  • Dead zone optimization with hysteresis                                  ║
 * ║  • Dynamic sensitivity adjustment based on gameplay                         ║
 * ║  • Motion prediction for reduced latency                                   ║
 * ║  • Auto-calibration with temperature compensation                          ║
 * ║  • Gesture recognition for special moves                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef ADVANCED_INPUT_SYSTEM_H
#define ADVANCED_INPUT_SYSTEM_H

#include "../TiltMazeGame.h"
#include <deque>
#include <array>
#include <vector>
#include <memory>

namespace HiveGames {

/**
 * @brief Input data structure with full IMU information
 */
struct IMUData {
    float accelX, accelY, accelZ;          // Accelerometer data (G)
    float gyroX, gyroY, gyroZ;              // Gyroscope data (deg/s)
    float magX, magY, magZ;                 // Magnetometer data (μT)
    float temperature;                      // Temperature (°C)
    uint32_t timestamp;                     // Timestamp in milliseconds
    bool isValid;                           // Data validity flag

    IMUData() : accelX(0), accelY(0), accelZ(0), gyroX(0), gyroY(0), gyroZ(0),
                magX(0), magY(0), magZ(0), temperature(0), timestamp(0), isValid(false) {}
};

/**
 * @brief Orientation data from sensor fusion
 */
struct OrientationData {
    float roll, pitch, yaw;                 // Euler angles (degrees)
    float quaternionW, quaternionX, quaternionY, quaternionZ; // Quaternion representation
    float rotationMatrix[3][3];             // 3x3 rotation matrix
    uint32_t timestamp;                     // Timestamp

    OrientationData() : roll(0), pitch(0), yaw(0), quaternionW(1), quaternionX(0),
                        quaternionY(0), quaternionZ(0), timestamp(0) {
        // Initialize rotation matrix as identity
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                rotationMatrix[i][j] = (i == j) ? 1.0f : 0.0f;
            }
        }
    }
};

/**
 * @brief Calibration point for multi-point calibration
 */
struct CalibrationPoint {
    Vector2D rawTilt;                       // Raw tilt reading
    Vector2D calibratedTilt;                // Expected/corrected tilt
    float temperature;                      // Temperature at calibration
    float confidence;                       // Confidence level (0-1)
    uint32_t timestamp;                     // When calibration was performed

    CalibrationPoint() : rawTilt(0, 0), calibratedTilt(0, 0), temperature(20.0f),
                        confidence(1.0f), timestamp(0) {}
};

/**
 * @brief Input gesture types
 */
enum class GestureType {
    NONE,
    SHAKE,                                   // Shake gesture
    TAP,                                     // Tap gesture
    DOUBLE_TAP,                              // Double tap
    SWIPE_UP,                                // Swipe up
    SWIPE_DOWN,                              // Swipe down
    SWIPE_LEFT,                              // Swipe left
    SWIPE_RIGHT,                             // Swipe right
    CIRCLE_CLOCKWISE,                        // Circle clockwise
    CIRCLE_COUNTER_CLOCKWISE,                // Circle counter-clockwise
    CALIBRATION_GESTURE                      // Special calibration gesture
};

/**
 * @brief Gesture data
 */
struct Gesture {
    GestureType type;
    float confidence;                        // Confidence in gesture recognition
    Vector2D direction;                      // Gesture direction (for swipes)
    float magnitude;                         // Gesture magnitude
    float duration;                          // Gesture duration
    uint32_t startTime;                      // Gesture start time
    uint32_t endTime;                        // Gesture end time

    Gesture() : type(GestureType::NONE), confidence(0), direction(0, 0),
                magnitude(0), duration(0), startTime(0), endTime(0) {}
};

/**
 * @brief Advanced input configuration
 */
struct InputConfig {
    // Calibration settings
    bool enableAutoCalibration;              // Enable continuous auto-calibration
    bool enableMultiPointCalibration;        // Enable multi-point calibration
    int maxCalibrationPoints;                // Maximum calibration points
    float calibrationDecayRate;              // How quickly old calibration data decays
    float temperatureCompensationFactor;     // Temperature compensation factor

    // Filtering settings
    bool enableKalmanFilter;                 // Enable Kalman filtering
    bool enableComplementaryFilter;          // Enable complementary filter
    float kalmanProcessNoise;                // Kalman filter process noise
    float kalmanMeasurementNoise;            // Kalman filter measurement noise
    float complementaryFilterAlpha;          // Complementary filter alpha (0-1)

    // Dead zone settings
    Vector2D deadZoneSize;                   // Dead zone size for X and Y
    Vector2D deadZoneHysteresis;             // Hysteresis for dead zone
    float adaptiveDeadZoneFactor;            // Adaptive dead zone factor

    // Sensitivity settings
    Vector2D baseSensitivity;                // Base sensitivity for X and Y
    Vector2D maxSensitivity;                 // Maximum sensitivity
    float sensitivitySmoothingFactor;        // Sensitivity smoothing
    bool enableDynamicSensitivity;           // Enable dynamic sensitivity adjustment

    // Prediction settings
    bool enableMotionPrediction;             // Enable motion prediction
    int predictionSamples;                   // Number of samples for prediction
    float predictionStrength;                // Prediction strength (0-1)

    // Gesture recognition
    bool enableGestureRecognition;           // Enable gesture recognition
    float gestureThreshold;                  // Minimum threshold for gesture detection
    int gestureHistorySize;                  // Size of gesture history buffer

    // Performance settings
    int smoothingBufferSize;                 // Size of smoothing buffer
    int calibrationBufferSize;               // Size of calibration buffer
    float updateFrequency;                   // IMU update frequency (Hz)

    InputConfig() : enableAutoCalibration(true), enableMultiPointCalibration(true),
                    maxCalibrationPoints(50), calibrationDecayRate(0.98f),
                    temperatureCompensationFactor(0.01f), enableKalmanFilter(true),
                    enableComplementaryFilter(true), kalmanProcessNoise(0.01f),
                    kalmanMeasurementNoise(0.1f), complementaryFilterAlpha(0.98f),
                    deadZoneSize(0.1f, 0.1f), deadZoneHysteresis(0.05f, 0.05f),
                    adaptiveDeadZoneFactor(0.5f), baseSensitivity(1.0f, 1.0f),
                    maxSensitivity(3.0f, 3.0f), sensitivitySmoothingFactor(0.9f),
                    enableDynamicSensitivity(true), enableMotionPrediction(true),
                    predictionSamples(3), predictionStrength(0.3f),
                    enableGestureRecognition(true), gestureThreshold(0.5f),
                    gestureHistorySize(20), smoothingBufferSize(10),
                    calibrationBufferSize(50), updateFrequency(100.0f) {}
};

/**
 * @brief Kalman filter implementation for sensor data
 */
class KalmanFilter {
private:
    std::array<std::array<float, 2>, 2> F;  // State transition matrix
    std::array<std::array<float, 2>, 2> H;  // Measurement matrix
    std::array<std::array<float, 2>, 2> Q;  // Process noise covariance
    std::array<std::array<float, 2>, 2> R;  // Measurement noise covariance
    std::array<std::array<float, 2>, 2> P;  // Error covariance matrix
    std::array<float, 2> state;             // State vector [position, velocity]
    std::array<float, 2> measurement;       // Measurement vector

    void matrixMultiply(const std::array<std::array<float, 2>, 2>& A,
                       const std::array<std::array<float, 2>, 2>& B,
                       std::array<std::array<float, 2>, 2>& C);
    void matrixVectorMultiply(const std::array<std::array<float, 2>, 2>& A,
                             const std::array<float, 2>& b,
                             std::array<float, 2>& result);

public:
    KalmanFilter(float processNoise = 0.01f, float measurementNoise = 0.1f);
    void reset();
    float update(float measurement, float dt);
    void setParameters(float processNoise, float measurementNoise);
};

/**
 * @brief Complementary filter for sensor fusion
 */
class ComplementaryFilter {
private:
    OrientationData orientation;
    float complementaryAlpha;                // Complementary filter alpha
    float gyroscopeErrorIntegralfactor;      // Gyroscope integration factor

    void updateQuaternion(float gx, float gy, float gz, float ax, float ay, float az, float dt);
    void quaternionToEuler();
    void updateRotationMatrix();

public:
    ComplementaryFilter(float alpha = 0.98f);
    void reset();
    OrientationData update(float gx, float gy, float gz, float ax, float ay, float az, float dt);
    void setAlpha(float alpha);
};

/**
 * @brief Adaptive dead zone implementation
 */
class AdaptiveDeadZone {
private:
    Vector2D center;                        // Dead zone center
    Vector2D size;                          // Current dead zone size
    Vector2D baseSize;                      // Base dead zone size
    Vector2D hysteresis;                    // Hysteresis size
    bool insideDeadZone[2];                 // Inside dead zone flags for X and Y

public:
    AdaptiveDeadZone(const Vector2D& baseSize, const Vector2D& hysteresis);
    void reset(const Vector2D& center);
    Vector2D applyDeadZone(const Vector2D& input);
    void updateSize(const Vector2D& newSize);
    void adaptBasedOnInput(const Vector2D& input, float adaptationRate);
};

/**
 * @brief Gesture recognition system
 */
class GestureRecognizer {
private:
    std::deque<Vector2D> inputHistory;       // Input history for gesture detection
    std::deque<IMUData> imuHistory;          // IMU history for gesture detection
    float gestureThreshold;                  // Threshold for gesture detection
    int historySize;                         // Maximum history size

    bool detectShake(const std::deque<IMUData>& history);
    bool detectTap(const std::deque<Vector2D>& history);
    bool detectSwipe(const std::deque<Vector2D>& history, GestureType& type, Vector2D& direction);
    bool detectCircle(const std::deque<Vector2D>& history, bool& clockwise);
    float calculateEnergy(const std::deque<Vector2D>& history);

public:
    GestureRecognizer(float threshold = 0.5f, int historySize = 20);
    void addInput(const Vector2D& input);
    void addIMUData(const IMUData& imuData);
    Gesture recognizeGesture();
    void reset();
};

/**
 * @brief Advanced input system main class
 */
class AdvancedInputSystem {
private:
    InputConfig config;

    // Data buffers
    std::deque<IMUData> imuDataBuffer;
    std::deque<Vector2D> tiltHistory;
    std::deque<OrientationData> orientationHistory;
    std::vector<CalibrationPoint> calibrationPoints;

    // Filters
    std::unique_ptr<KalmanFilter> kalmanFilterX;
    std::unique_ptr<KalmanFilter> kalmanFilterY;
    std::unique_ptr<ComplementaryFilter> complementaryFilter;

    // Dead zone
    std::unique_ptr<AdaptiveDeadZone> deadZone;

    // Gesture recognition
    std::unique_ptr<GestureRecognizer> gestureRecognizer;

    // Current state
    IMUData currentIMUData;
    OrientationData currentOrientation;
    Vector2D currentTilt;
    Vector2D filteredTilt;
    Vector2D calibratedTilt;
    Vector2D finalTilt;
    Gesture lastGesture;

    // Calibration state
    bool isCalibrating;
    bool isCalibrated;
    float calibrationTimer;
    Vector2D calibrationAccumulator;
    int calibrationSampleCount;
    Vector2D minCalibrationValue;
    Vector2D maxCalibrationValue;
    float calibrationTemperature;

    // Performance tracking
    uint32_t updateCount;
    float averageUpdateTime;
    uint32_t lastUpdateTime;

    // Internal methods
    void readIMUData();
    void processIMUData();
    void applySensorFusion();
    void applyKalmanFiltering();
    void applyComplementaryFiltering();
    void applyCalibration();
    void applyDeadZone();
    void applyMotionPrediction();
    void updateSensitivity();
    void detectGestures();
    void performAutoCalibration();
    void updateCalibrationDecay();

    // Calibration helpers
    void addCalibrationPoint(const Vector2D& rawTilt, const Vector2D& expectedTilt);
    void interpolateCalibration(const Vector2D& input, Vector2D& output) const;
    float applyTemperatureCompensation(float value, float temperature) const;
    void validateCalibration();

public:
    AdvancedInputSystem(const InputConfig& config = InputConfig());
    ~AdvancedInputSystem();

    // Main interface
    void update();
    void reset();
    void calibrate();
    bool isCalibrationComplete() const { return isCalibrated; }

    // Data accessors
    Vector2D getTilt() const { return finalTilt; }
    Vector2D getRawTilt() const { return currentTilt; }
    Vector2D getFilteredTilt() const { return filteredTilt; }
    OrientationData getOrientation() const { return currentOrientation; }
    IMUData getIMUData() const { return currentIMUData; }
    Gesture getLastGesture() const { return lastGesture; }

    // Configuration
    void setConfig(const InputConfig& newConfig);
    const InputConfig& getConfig() const { return config; }
    void setSensitivity(const Vector2D& sensitivity);
    void setDeadZone(const Vector2D& deadZoneSize);

    // Calibration management
    void addManualCalibrationPoint(const Vector2D& rawTilt, const Vector2D& expectedTilt);
    void clearCalibration();
    void loadCalibration();
    void saveCalibration();
    std::vector<CalibrationPoint> getCalibrationPoints() const { return calibrationPoints; }

    // Performance monitoring
    struct PerformanceStats {
        float averageUpdateTime;
        uint32_t updateCount;
        int calibrationPoints;
        bool isCalibrated;
        float currentTemperature;
        Vector2D currentTilt;
        Vector2D calibratedTilt;
    };

    PerformanceStats getPerformanceStats() const;
    void resetPerformanceStats();

    // Debug utilities
    void debugPrintIMUData() const;
    void debugPrintCalibration() const;
    void debugPrintFilters() const;
};

} // namespace HiveGames

#endif // ADVANCED_INPUT_SYSTEM_H