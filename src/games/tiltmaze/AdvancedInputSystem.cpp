/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  ADVANCED INPUT SYSTEM IMPLEMENTATION                         ║
 * ║          Multi-Point Calibration & Sensor Fusion with Noise Filtering          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "AdvancedInputSystem.h"
#include <cmath>
#include <algorithm>
#include <numeric>
#include <cassert>

namespace HiveGames {

// ============================================================================
// KALMAN FILTER IMPLEMENTATION
// ============================================================================

KalmanFilter::KalmanFilter(float processNoise, float measurementNoise) {
    // Initialize state transition matrix (predicts position and velocity)
    F = {{{1.0f, 1.0f},
          {0.0f, 1.0f}}};

    // Initialize measurement matrix (measures position only)
    H = {{{1.0f, 0.0f},
          {0.0f, 1.0f}}};

    // Set noise covariances
    Q = {{{processNoise, 0.0f},
          {0.0f, processNoise}}};

    R = {{{measurementNoise, 0.0f},
          {0.0f, measurementNoise}}};

    // Initialize error covariance
    P = {{{1.0f, 0.0f},
          {0.0f, 1.0f}}};

    // Initialize state
    state = {0.0f, 0.0f};
}

void KalmanFilter::reset() {
    state = {0.0f, 0.0f};
    P = {{{1.0f, 0.0f},
          {0.0f, 1.0f}}};
}

float KalmanFilter::update(float measurementValue, float dt) {
    // Prediction step
    // Update state transition matrix based on time step
    F[0][1] = dt;

    // Predict new state
    std::array<float, 2> newState;
    matrixVectorMultiply(F, state, newState);

    // Predict new error covariance
    std::array<std::array<float, 2>, 2> FT;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            FT[i][j] = F[j][i];
        }
    }

    std::array<std::array<float, 2>, 2> FPQ;
    matrixMultiply(F, P, FPQ);
    std::array<std::array<float, 2>, 2> P_pred;
    matrixMultiply(FPQ, FT, P_pred);

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            P_pred[i][j] += Q[i][j];
        }
    }

    // Update step
    measurement = {measurementValue, (measurementValue - state[0]) / dt};

    // Calculate Kalman gain
    std::array<std::array<float, 2>, 2> HP;
    matrixMultiply(H, P_pred, HP);
    float denominator = HP[0][0] + R[0][0];
    float kalmanGain = denominator != 0.0f ? HP[0][0] / denominator : 0.0f;

    // Update state estimate
    float innovation = measurement[0] - newState[0];
    state[0] = newState[0] + kalmanGain * innovation;
    state[1] = newState[1] + kalmanGain * (measurement[1] - newState[1]);

    // Update error covariance
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            P[i][j] = P_pred[i][j] * (1.0f - kalmanGain);
        }
    }

    return state[0];
}

void KalmanFilter::setParameters(float processNoise, float measurementNoise) {
    Q[0][0] = processNoise;
    Q[1][1] = processNoise;
    R[0][0] = measurementNoise;
    R[1][1] = measurementNoise;
}

void KalmanFilter::matrixMultiply(const std::array<std::array<float, 2>, 2>& A,
                                 const std::array<std::array<float, 2>, 2>& B,
                                 std::array<std::array<float, 2>, 2>& C) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            C[i][j] = 0.0f;
            for (int k = 0; k < 2; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

void KalmanFilter::matrixVectorMultiply(const std::array<std::array<float, 2>, 2>& A,
                                      const std::array<float, 2>& b,
                                      std::array<float, 2>& result) {
    for (int i = 0; i < 2; i++) {
        result[i] = 0.0f;
        for (int j = 0; j < 2; j++) {
            result[i] += A[i][j] * b[j];
        }
    }
}

// ============================================================================
// COMPLEMENTARY FILTER IMPLEMENTATION
// ============================================================================

ComplementaryFilter::ComplementaryFilter(float alpha) : complementaryAlpha(alpha) {
    reset();
}

void ComplementaryFilter::reset() {
    orientation = OrientationData();
}

OrientationData ComplementaryFilter::update(float gx, float gy, float gz,
                                          float ax, float ay, float az, float dt) {
    // Convert gyroscope to radians per second
    gx *= M_PI / 180.0f;
    gy *= M_PI / 180.0f;
    gz *= M_PI / 180.0f;

    updateQuaternion(gx, gy, gz, ax, ay, az, dt);
    quaternionToEuler();
    updateRotationMatrix();

    return orientation;
}

void ComplementaryFilter::updateQuaternion(float gx, float gy, float gz,
                                         float ax, float ay, float az, float dt) {
    // Integrate gyroscope data
    float gx_half = gx * dt * 0.5f;
    float gy_half = gy * dt * 0.5f;
    float gz_half = gz * dt * 0.5f;

    // Create quaternion from gyroscope
    float qw = orientation.quaternionW - orientation.quaternionX * gx_half -
               orientation.quaternionY * gy_half - orientation.quaternionZ * gz_half;
    float qx = orientation.quaternionX + orientation.quaternionW * gx_half +
               orientation.quaternionY * gz_half - orientation.quaternionZ * gy_half;
    float qy = orientation.quaternionY + orientation.quaternionW * gy_half -
               orientation.quaternionX * gz_half + orientation.quaternionZ * gx_half;
    float qz = orientation.quaternionZ + orientation.quaternionW * gz_half +
               orientation.quaternionX * gy_half - orientation.quaternionY * gx_half;

    // Normalize quaternion
    float norm = sqrt(qw * qw + qx * qx + qy * qy + qz * qz);
    if (norm > 0.0f) {
        qw /= norm;
        qx /= norm;
        qy /= norm;
        qz /= norm;
    }

    // Calculate accelerometer-derived tilt (pitch and roll only)
    float accelMag = sqrt(ax * ax + ay * ay + az * az);
    if (accelMag > 0.0f) {
        ax /= accelMag;
        ay /= accelMag;
        az /= accelMag;

        // Estimate pitch and roll from accelerometer
        float accelPitch = atan2(ay, sqrt(ax * ax + az * az));
        float accelRoll = atan2(-ax, az);

        // Convert to quaternion
        float accelQw = cos(accelRoll * 0.5f) * cos(accelPitch * 0.5f);
        float accelQx = sin(accelRoll * 0.5f) * cos(accelPitch * 0.5f);
        float accelQy = cos(accelRoll * 0.5f) * sin(accelPitch * 0.5f);
        float accelQz = sin(accelRoll * 0.5f) * sin(accelPitch * 0.5f);

        // Complementary filter
        orientation.quaternionW = complementaryAlpha * qw + (1.0f - complementaryAlpha) * accelQw;
        orientation.quaternionX = complementaryAlpha * qx + (1.0f - complementaryAlpha) * accelQx;
        orientation.quaternionY = complementaryAlpha * qy + (1.0f - complementaryAlpha) * accelQy;
        orientation.quaternionZ = complementaryAlpha * qz + (1.0f - complementaryAlpha) * accelQz;

        // Normalize final quaternion
        norm = sqrt(orientation.quaternionW * orientation.quaternionW +
                    orientation.quaternionX * orientation.quaternionX +
                    orientation.quaternionY * orientation.quaternionY +
                    orientation.quaternionZ * orientation.quaternionZ);
        if (norm > 0.0f) {
            orientation.quaternionW /= norm;
            orientation.quaternionX /= norm;
            orientation.quaternionY /= norm;
            orientation.quaternionZ /= norm;
        }
    } else {
        // No accelerometer data, use gyroscope only
        orientation.quaternionW = qw;
        orientation.quaternionX = qx;
        orientation.quaternionY = qy;
        orientation.quaternionZ = qz;
    }
}

void ComplementaryFilter::quaternionToEuler() {
    float qw = orientation.quaternionW;
    float qx = orientation.quaternionX;
    float qy = orientation.quaternionY;
    float qz = orientation.quaternionZ;

    // Roll (x-axis rotation)
    float sinr_cosp = 2.0f * (qw * qx + qy * qz);
    float cosr_cosp = 1.0f - 2.0f * (qx * qx + qy * qy);
    orientation.roll = atan2(sinr_cosp, cosr_cosp) * 180.0f / M_PI;

    // Pitch (y-axis rotation)
    float sinp = 2.0f * (qw * qy - qz * qx);
    if (fabs(sinp) >= 1.0f) {
        orientation.pitch = copysign(M_PI / 2.0f, sinp) * 180.0f / M_PI; // Use 90 degrees if out of range
    } else {
        orientation.pitch = asin(sinp) * 180.0f / M_PI;
    }

    // Yaw (z-axis rotation)
    float siny_cosp = 2.0f * (qw * qz + qx * qy);
    float cosy_cosp = 1.0f - 2.0f * (qy * qy + qz * qz);
    orientation.yaw = atan2(siny_cosp, cosy_cosp) * 180.0f / M_PI;
}

void ComplementaryFilter::updateRotationMatrix() {
    float qw = orientation.quaternionW;
    float qx = orientation.quaternionX;
    float qy = orientation.quaternionY;
    float qz = orientation.quaternionZ;

    // First row
    orientation.rotationMatrix[0][0] = 1.0f - 2.0f * (qy * qy + qz * qz);
    orientation.rotationMatrix[0][1] = 2.0f * (qx * qy - qz * qw);
    orientation.rotationMatrix[0][2] = 2.0f * (qx * qz + qy * qw);

    // Second row
    orientation.rotationMatrix[1][0] = 2.0f * (qx * qy + qz * qw);
    orientation.rotationMatrix[1][1] = 1.0f - 2.0f * (qx * qx + qz * qz);
    orientation.rotationMatrix[1][2] = 2.0f * (qy * qz - qx * qw);

    // Third row
    orientation.rotationMatrix[2][0] = 2.0f * (qx * qz - qy * qw);
    orientation.rotationMatrix[2][1] = 2.0f * (qy * qz + qx * qw);
    orientation.rotationMatrix[2][2] = 1.0f - 2.0f * (qx * qx + qy * qy);
}

void ComplementaryFilter::setAlpha(float alpha) {
    complementaryAlpha = constrain(alpha, 0.0f, 1.0f);
}

// ============================================================================
// ADAPTIVE DEAD ZONE IMPLEMENTATION
// ============================================================================

AdaptiveDeadZone::AdaptiveDeadZone(const Vector2D& baseSize, const Vector2D& hysteresis)
    : baseSize(baseSize), size(baseSize), hysteresis(hysteresis) {
    reset(Vector2D(0, 0));
}

void AdaptiveDeadZone::reset(const Vector2D& newCenter) {
    center = newCenter;
    size = baseSize;
    insideDeadZone[0] = false; // X axis
    insideDeadZone[1] = false; // Y axis
}

Vector2D AdaptiveDeadZone::applyDeadZone(const Vector2D& input) {
    Vector2D output = input;
    Vector2D diff = input - center;

    // Apply hysteresis
    if (insideDeadZone[0]) {
        // Currently inside X dead zone, need to exit hysteresis zone
        if (fabs(diff.x) > size.x + hysteresis.x) {
            insideDeadZone[0] = false;
            output.x = center.x + (diff.x > 0 ? size.x + hysteresis.x : -(size.x + hysteresis.x));
        } else {
            output.x = center.x;
        }
    } else {
        // Currently outside X dead zone, check if entering
        if (fabs(diff.x) < size.x) {
            insideDeadZone[0] = true;
            output.x = center.x;
        }
    }

    if (insideDeadZone[1]) {
        // Currently inside Y dead zone, need to exit hysteresis zone
        if (fabs(diff.y) > size.y + hysteresis.y) {
            insideDeadZone[1] = false;
            output.y = center.y + (diff.y > 0 ? size.y + hysteresis.y : -(size.y + hysteresis.y));
        } else {
            output.y = center.y;
        }
    } else {
        // Currently outside Y dead zone, check if entering
        if (fabs(diff.y) < size.y) {
            insideDeadZone[1] = true;
            output.y = center.y;
        }
    }

    return output;
}

void AdaptiveDeadZone::updateSize(const Vector2D& newSize) {
    size = newSize;
}

void AdaptiveDeadZone::adaptBasedOnInput(const Vector2D& input, float adaptationRate) {
    Vector2D diff = input - center;
    Vector2D targetSize = baseSize;

    // Increase dead zone if input is small (user holding steady)
    if (fabs(diff.x) < baseSize.x * 0.5f) {
        targetSize.x = baseSize.x * 1.5f;
    }
    if (fabs(diff.y) < baseSize.y * 0.5f) {
        targetSize.y = baseSize.y * 1.5f;
    }

    // Smooth adaptation
    size.x = size.x * (1.0f - adaptationRate) + targetSize.x * adaptationRate;
    size.y = size.y * (1.0f - adaptationRate) + targetSize.y * adaptationRate;

    // Clamp to reasonable bounds
    size.x = constrain(size.x, baseSize.x * 0.5f, baseSize.x * 3.0f);
    size.y = constrain(size.y, baseSize.y * 0.5f, baseSize.y * 3.0f);
}

// ============================================================================
// GESTURE RECOGNIZER IMPLEMENTATION
// ============================================================================

GestureRecognizer::GestureRecognizer(float threshold, int historySize)
    : gestureThreshold(threshold), historySize(historySize) {
    inputHistory.reserve(historySize);
    imuHistory.reserve(historySize);
}

void GestureRecognizer::addInput(const Vector2D& input) {
    inputHistory.push_back(input);
    if (inputHistory.size() > historySize) {
        inputHistory.pop_front();
    }
}

void GestureRecognizer::addIMUData(const IMUData& imuData) {
    imuHistory.push_back(imuData);
    if (imuHistory.size() > historySize) {
        imuHistory.pop_front();
    }
}

Gesture GestureRecognizer::recognizeGesture() {
    Gesture gesture;

    if (inputHistory.size() < 5) {
        return gesture; // Not enough data
    }

    // Detect shake
    if (detectShake(imuHistory)) {
        gesture.type = GestureType::SHAKE;
        gesture.confidence = 0.8f;
        gesture.startTime = imuHistory.front().timestamp;
        gesture.endTime = imuHistory.back().timestamp;
        gesture.duration = gesture.endTime - gesture.startTime;
        return gesture;
    }

    // Detect tap
    if (detectTap(inputHistory)) {
        gesture.type = GestureType::TAP;
        gesture.confidence = 0.7f;
        gesture.startTime = inputHistory.front().timestamp;
        gesture.endTime = inputHistory.back().timestamp;
        gesture.duration = gesture.endTime - gesture.startTime;
        return gesture;
    }

    // Detect swipe
    Vector2D direction;
    GestureType swipeType;
    if (detectSwipe(inputHistory, swipeType, direction)) {
        gesture.type = swipeType;
        gesture.direction = direction;
        gesture.confidence = 0.6f;
        gesture.startTime = inputHistory.front().timestamp;
        gesture.endTime = inputHistory.back().timestamp;
        gesture.duration = gesture.endTime - gesture.startTime;
        gesture.magnitude = inputHistory.back().magnitude() - inputHistory.front().magnitude();
        return gesture;
    }

    // Detect circular motion
    bool clockwise;
    if (detectCircle(inputHistory, clockwise)) {
        gesture.type = clockwise ? GestureType::CIRCLE_CLOCKWISE : GestureType::CIRCLE_COUNTER_CLOCKWISE;
        gesture.confidence = 0.5f;
        gesture.startTime = inputHistory.front().timestamp;
        gesture.endTime = inputHistory.back().timestamp;
        gesture.duration = gesture.endTime - gesture.startTime;
        return gesture;
    }

    return gesture;
}

bool GestureRecognizer::detectShake(const std::deque<IMUData>& history) {
    if (history.size() < 10) return false;

    float totalEnergy = 0.0f;
    for (const auto& data : history) {
        float accelMag = sqrt(data.accelX * data.accelX + data.accelY * data.accelY + data.accelZ * data.accelZ);
        totalEnergy += fabs(accelMag - 1.0f); // Deviation from 1G
    }

    float averageEnergy = totalEnergy / history.size();
    return averageEnergy > gestureThreshold;
}

bool GestureRecognizer::detectTap(const std::deque<Vector2D>& history) {
    if (history.size() < 5) return false;

    // Look for quick acceleration followed by deceleration
    Vector2D startVel = history[1] - history[0];
    Vector2D midVel = history[history.size()/2] - history[history.size()/2 - 1];
    Vector2D endVel = history.back() - history[history.size() - 2];

    float startSpeed = startVel.magnitude();
    float midSpeed = midVel.magnitude();
    float endSpeed = endVel.magnitude();

    // Tap pattern: slow -> fast -> slow
    return (startSpeed < gestureThreshold) &&
           (midSpeed > gestureThreshold * 3.0f) &&
           (endSpeed < gestureThreshold);
}

bool GestureRecognizer::detectSwipe(const std::deque<Vector2D>& history, GestureType& type, Vector2D& direction) {
    if (history.size() < 5) return false;

    Vector2D start = history[0];
    Vector2D end = history.back();
    Vector2D delta = end - start;

    float distance = delta.magnitude();
    if (distance < gestureThreshold * 5.0f) return false;

    // Determine direction
    float absX = fabs(delta.x);
    float absY = fabs(delta.y);

    if (absX > absY * 1.5f) {
        // Horizontal swipe
        type = delta.x > 0 ? GestureType::SWIPE_RIGHT : GestureType::SWIPE_LEFT;
        direction = Vector2D(delta.x > 0 ? 1 : -1, 0);
    } else if (absY > absX * 1.5f) {
        // Vertical swipe
        type = delta.y > 0 ? GestureType::SWIPE_DOWN : GestureType::SWIPE_UP;
        direction = Vector2D(0, delta.y > 0 ? 1 : -1);
    } else {
        return false; // Diagonal, not a clear swipe
    }

    return true;
}

bool GestureRecognizer::detectCircle(const std::deque<Vector2D>& history, bool& clockwise) {
    if (history.size() < 10) return false;

    // Calculate cumulative angle change
    float totalAngle = 0.0f;
    Vector2D center = history[0];

    // Estimate center as average of points
    for (const auto& point : history) {
        center = center + point;
    }
    center = center * (1.0f / history.size());

    Vector2D prevPoint = history[0] - center;
    float prevAngle = atan2(prevPoint.y, prevPoint.x);

    for (size_t i = 1; i < history.size(); i++) {
        Vector2D currPoint = history[i] - center;
        float currAngle = atan2(currPoint.y, currPoint.x);

        float angleDiff = currAngle - prevAngle;

        // Handle angle wrapping
        if (angleDiff > M_PI) {
            angleDiff -= 2 * M_PI;
        } else if (angleDiff < -M_PI) {
            angleDiff += 2 * M_PI;
        }

        totalAngle += angleDiff;
        prevAngle = currAngle;
    }

    // Check if we made approximately a full circle
    bool isCircle = fabs(totalAngle) > (M_PI * 1.5f);
    clockwise = totalAngle < 0;

    return isCircle;
}

float GestureRecognizer::calculateEnergy(const std::deque<Vector2D>& history) {
    float totalEnergy = 0.0f;

    for (size_t i = 1; i < history.size(); i++) {
        Vector2D diff = history[i] - history[i-1];
        totalEnergy += diff.magnitude();
    }

    return totalEnergy;
}

void GestureRecognizer::reset() {
    inputHistory.clear();
    imuHistory.clear();
}

// ============================================================================
// ADVANCED INPUT SYSTEM IMPLEMENTATION
// ============================================================================

AdvancedInputSystem::AdvancedInputSystem(const InputConfig& config) : config(config) {
    // Initialize filters
    kalmanFilterX = std::make_unique<KalmanFilter>(config.kalmanProcessNoise, config.kalmanMeasurementNoise);
    kalmanFilterY = std::make_unique<KalmanFilter>(config.kalmanProcessNoise, config.kalmanMeasurementNoise);
    complementaryFilter = std::make_unique<ComplementaryFilter>(config.complementaryFilterAlpha);

    // Initialize dead zone
    deadZone = std::make_unique<AdaptiveDeadZone>(config.deadZoneSize, config.deadZoneHysteresis);

    // Initialize gesture recognizer
    gestureRecognizer = std::make_unique<GestureRecognizer>(config.gestureThreshold, config.gestureHistorySize);

    // Initialize buffers
    imuDataBuffer.reserve(config.calibrationBufferSize);
    tiltHistory.reserve(config.smoothingBufferSize);
    orientationHistory.reserve(config.smoothingBufferSize);
    calibrationPoints.reserve(config.maxCalibrationPoints);

    // Reset state
    reset();

    lastUpdateTime = millis();
}

AdvancedInputSystem::~AdvancedInputSystem() {
    // Smart pointers will automatically clean up
}

void AdvancedInputSystem::update() {
    uint32_t currentTime = millis();
    float deltaTime = (currentTime - lastUpdateTime) / 1000.0f;
    lastUpdateTime = currentTime;

    // Update performance metrics
    updateCount++;
    averageUpdateTime = averageUpdateTime * 0.99f + deltaTime * 0.01f;

    // Read and process IMU data
    readIMUData();
    processIMUData();

    // Apply sensor fusion
    if (config.enableComplementaryFilter) {
        applyComplementaryFiltering();
    }

    // Apply filtering
    if (config.enableKalmanFilter) {
        applyKalmanFiltering();
    }

    // Apply calibration
    applyCalibration();

    // Apply dead zone
    applyDeadZone();

    // Apply motion prediction
    if (config.enableMotionPrediction) {
        applyMotionPrediction();
    }

    // Update sensitivity
    if (config.enableDynamicSensitivity) {
        updateSensitivity();
    }

    // Detect gestures
    if (config.enableGestureRecognition) {
        detectGestures();
    }

    // Auto-calibration
    if (config.enableAutoCalibration && !isCalibrating) {
        performAutoCalibration();
    }

    // Update calibration decay
    updateCalibrationDecay();
}

void AdvancedInputSystem::reset() {
    // Reset filters
    kalmanFilterX->reset();
    kalmanFilterY->reset();
    complementaryFilter->reset();

    // Reset dead zone
    deadZone->reset(Vector2D(0, 0));

    // Clear buffers
    imuDataBuffer.clear();
    tiltHistory.clear();
    orientationHistory.clear();

    // Reset calibration state
    isCalibrating = false;
    isCalibrated = false;
    calibrationTimer = 0.0f;
    calibrationSampleCount = 0;
    calibrationAccumulator = Vector2D(0, 0);
    minCalibrationValue = Vector2D(999, 999);
    maxCalibrationValue = Vector2D(-999, -999);

    // Reset current state
    currentIMUData = IMUData();
    currentOrientation = OrientationData();
    currentTilt = Vector2D(0, 0);
    filteredTilt = Vector2D(0, 0);
    calibratedTilt = Vector2D(0, 0);
    finalTilt = Vector2D(0, 0);
    lastGesture = Gesture();

    updateCount = 0;
    averageUpdateTime = 0.0f;
}

void AdvancedInputSystem::readIMUData() {
    // Read raw IMU data from M5Stack
    IMUData newData;
    newData.timestamp = millis();

    // This would use M5.IMU.getAccelData(), M5.IMU.getGyroData(), etc.
    // For now, we'll simulate with placeholder values
    if (M5.Imu.getAccelData(&newData.accelX, &newData.accelY, &newData.accelZ)) {
        newData.isValid = true;
        M5.Imu.getGyroData(&newData.gyroX, &newData.gyroY, &newData.gyroZ);
        newData.temperature = 20.0f; // Placeholder
    } else {
        newData.isValid = false;
    }

    currentIMUData = newData;

    // Add to buffer
    imuDataBuffer.push_back(newData);
    if (imuDataBuffer.size() > config.calibrationBufferSize) {
        imuDataBuffer.pop_front();
    }
}

void AdvancedInputSystem::processIMUData() {
    if (!currentIMUData.isValid) return;

    // Convert accelerometer data to tilt angles
    // This is a simplified conversion - the complementary filter will do proper sensor fusion
    float tiltX = atan2(currentIMUData.accelY, sqrt(currentIMUData.accelX * currentIMUData.accelX + currentIMUData.accelZ * currentIMUData.accelZ)) * 180.0f / M_PI;
    float tiltY = atan2(-currentIMUData.accelX, sqrt(currentIMUData.accelY * currentIMUData.accelY + currentIMUData.accelZ * currentIMUData.accelZ)) * 180.0f / M_PI;

    currentTilt = Vector2D(tiltY, tiltX); // Swap and invert for intuitive controls

    // Add to history
    tiltHistory.push_back(currentTilt);
    if (tiltHistory.size() > config.smoothingBufferSize) {
        tiltHistory.pop_front();
    }
}

void AdvancedInputSystem::applyComplementaryFiltering() {
    if (!currentIMUData.isValid) return;

    float dt = 1.0f / config.updateFrequency;
    currentOrientation = complementaryFilter->update(
        currentIMUData.gyroX, currentIMUData.gyroY, currentIMUData.gyroZ,
        currentIMUData.accelX, currentIMUData.accelY, currentIMUData.accelZ,
        dt
    );

    // Convert orientation to tilt (using pitch and roll)
    currentTilt = Vector2D(currentOrientation.roll, currentOrientation.pitch);

    // Add to history
    orientationHistory.push_back(currentOrientation);
    if (orientationHistory.size() > config.smoothingBufferSize) {
        orientationHistory.pop_front();
    }
}

void AdvancedInputSystem::applyKalmanFiltering() {
    if (tiltHistory.size() < 2) return;

    float dt = 1.0f / config.updateFrequency;

    // Apply Kalman filter to X and Y components
    float filteredX = kalmanFilterX->update(currentTilt.x, dt);
    float filteredY = kalmanFilterY->update(currentTilt.y, dt);

    filteredTilt = Vector2D(filteredX, filteredY);
}

void AdvancedInputSystem::applyCalibration() {
    if (calibrationPoints.empty()) {
        calibratedTilt = filteredTilt;
        return;
    }

    // Apply temperature compensation
    float tempCompX = applyTemperatureCompensation(filteredTilt.x, currentIMUData.temperature);
    float tempCompY = applyTemperatureCompensation(filteredTilt.y, currentIMUData.temperature);
    Vector2D tempCompTilt(tempCompX, tempCompY);

    // Interpolate calibration
    interpolateCalibration(tempCompTilt, calibratedTilt);
}

void AdvancedInputSystem::applyDeadZone() {
    finalTilt = deadZone->applyDeadZone(calibratedTilt);

    // Adapt dead zone based on input
    if (config.adaptiveDeadZoneFactor > 0) {
        deadZone->adaptBasedOnInput(calibratedTilt, config.adaptiveDeadZoneFactor * 0.01f);
    }
}

void AdvancedInputSystem::applyMotionPrediction() {
    if (tiltHistory.size() < config.predictionSamples) {
        return;
    }

    // Simple linear prediction based on recent samples
    Vector2D prediction(0, 0);
    int samples = std::min(config.predictionSamples, static_cast<int>(tiltHistory.size()));

    for (int i = samples - 1; i > 0; i--) {
        Vector2D diff = tiltHistory[i] - tiltHistory[i-1];
        prediction = prediction + diff * (samples - i);
    }

    if (samples > 1) {
        prediction = prediction * (1.0f / (samples - 1));
    }

    // Apply prediction with strength factor
    finalTilt = finalTilt + prediction * config.predictionStrength;
}

void AdvancedInputSystem::updateSensitivity() {
    if (!config.enableDynamicSensitivity) return;

    // Calculate input velocity
    if (tiltHistory.size() >= 2) {
        Vector2D recentTilt = tiltHistory.back();
        Vector2D oldTilt = tiltHistory[tiltHistory.size() - 2];
        Vector2D velocity = recentTilt - oldTilt;

        // Adjust sensitivity based on velocity
        float speed = velocity.magnitude();
        float adaptationFactor = constrain(speed * 0.1f, 0.5f, 2.0f);

        Vector2D newSensitivity = config.baseSensitivity * adaptationFactor;
        newSensitivity.x = constrain(newSensitivity.x, config.baseSensitivity.x, config.maxSensitivity.x);
        newSensitivity.y = constrain(newSensitivity.y, config.baseSensitivity.y, config.maxSensitivity.y);

        // Smooth sensitivity changes
        static Vector2D currentSensitivity = config.baseSensitivity;
        currentSensitivity.x = currentSensitivity.x * config.sensitivitySmoothingFactor +
                              newSensitivity.x * (1.0f - config.sensitivitySmoothingFactor);
        currentSensitivity.y = currentSensitivity.y * config.sensitivitySmoothingFactor +
                              newSensitivity.y * (1.0f - config.sensitivitySmoothingFactor);

        // Apply sensitivity
        finalTilt = finalTilt * currentSensitivity;
    }
}

void AdvancedInputSystem::detectGestures() {
    if (!config.enableGestureRecognition) return;

    // Add current data to gesture recognizer
    gestureRecognizer->addInput(finalTilt);
    gestureRecognizer->addIMUData(currentIMUData);

    // Recognize gestures
    lastGesture = gestureRecognizer->recognizeGesture();
}

void AdvancedInputSystem::performAutoCalibration() {
    // Simple auto-calibration: assume device should be level when tilt is minimal
    if (tiltHistory.size() >= 10) {
        // Calculate variance of recent tilts
        float sumX = 0, sumY = 0;
        float sumSqX = 0, sumSqY = 0;
        int count = 0;

        for (const auto& tilt : tiltHistory) {
            sumX += tilt.x;
            sumY += tilt.y;
            sumSqX += tilt.x * tilt.x;
            sumSqY += tilt.y * tilt.y;
            count++;
        }

        if (count > 0) {
            float meanX = sumX / count;
            float meanY = sumY / count;
            float varianceX = (sumSqX / count) - (meanX * meanX);
            float varianceY = (sumSqY / count) - (meanY * meanY);

            // If variance is low, assume device is stable and update calibration
            if (varianceX < 0.1f && varianceY < 0.1f) {
                CalibrationPoint point;
                point.rawTilt = currentTilt;
                point.calibratedTilt = Vector2D(0, 0); // Should be level
                point.temperature = currentIMUData.temperature;
                point.confidence = 0.5f; // Lower confidence for auto-calibration
                point.timestamp = millis();

                addCalibrationPoint(point.rawTilt, point.calibratedTilt);
            }
        }
    }
}

void AdvancedInputSystem::updateCalibrationDecay() {
    if (!config.enableMultiPointCalibration || calibrationPoints.empty()) {
        return;
    }

    // Decay calibration point confidence over time
    uint32_t currentTime = millis();
    float decayRate = config.calibrationDecayRate;

    for (auto& point : calibrationPoints) {
        float age = (currentTime - point.timestamp) / 1000.0f; // Age in seconds
        point.confidence *= pow(decayRate, age / 60.0f); // Decay per minute
    }

    // Remove very low confidence points
    calibrationPoints.erase(
        std::remove_if(calibrationPoints.begin(), calibrationPoints.end(),
                      [](const CalibrationPoint& p) { return p.confidence < 0.1f; }),
        calibrationPoints.end()
    );
}

void AdvancedInputSystem::addCalibrationPoint(const Vector2D& rawTilt, const Vector2D& expectedTilt) {
    CalibrationPoint point;
    point.rawTilt = rawTilt;
    point.calibratedTilt = expectedTilt;
    point.temperature = currentIMUData.temperature;
    point.confidence = 1.0f;
    point.timestamp = millis();

    calibrationPoints.push_back(point);

    // Limit number of calibration points
    if (calibrationPoints.size() > config.maxCalibrationPoints) {
        calibrationPoints.erase(calibrationPoints.begin());
    }

    isCalibrated = true;
}

void AdvancedInputSystem::interpolateCalibration(const Vector2D& input, Vector2D& output) const {
    if (calibrationPoints.empty()) {
        output = input;
        return;
    }

    // Find nearest calibration points and interpolate
    float totalWeight = 0.0f;
    Vector2D weightedCorrection(0, 0);

    for (const auto& point : calibrationPoints) {
        float distance = (input - point.rawTilt).magnitude();
        float weight = point.confidence / (distance + 0.1f); // Add small value to avoid division by zero

        Vector2D correction = point.calibratedTilt - point.rawTilt;
        weightedCorrection = weightedCorrection + correction * weight;
        totalWeight += weight;
    }

    if (totalWeight > 0.0f) {
        weightedCorrection = weightedCorrection * (1.0f / totalWeight);
        output = input + weightedCorrection;
    } else {
        output = input;
    }
}

float AdvancedInputSystem::applyTemperatureCompensation(float value, float temperature) const {
    float referenceTemp = 20.0f; // Reference temperature
    float tempDiff = temperature - referenceTemp;
    float compensation = config.temperatureCompensationFactor * tempDiff;
    return value * (1.0f + compensation);
}

void AdvancedInputSystem::validateCalibration() {
    // Validate calibration points for consistency
    // This would check for outliers and conflicting calibration data
    // Implementation depends on specific requirements
}

void AdvancedInputSystem::calibrate() {
    isCalibrating = true;
    calibrationTimer = 0.0f;
    calibrationSampleCount = 0;
    calibrationAccumulator = Vector2D(0, 0);
    minCalibrationValue = Vector2D(999, 999);
    maxCalibrationValue = Vector2D(-999, -999);
    calibrationTemperature = currentIMUData.temperature;

    reset(); // Reset current calibration state
}

void AdvancedInputSystem::setConfig(const InputConfig& newConfig) {
    config = newConfig;

    // Reinitialize components with new config
    kalmanFilterX = std::make_unique<KalmanFilter>(config.kalmanProcessNoise, config.kalmanMeasurementNoise);
    kalmanFilterY = std::make_unique<KalmanFilter>(config.kalmanProcessNoise, config.kalmanMeasurementNoise);
    complementaryFilter = std::make_unique<ComplementaryFilter>(config.complementaryFilterAlpha);
    deadZone = std::make_unique<AdaptiveDeadZone>(config.deadZoneSize, config.deadZoneHysteresis);
    gestureRecognizer = std::make_unique<GestureRecognizer>(config.gestureThreshold, config.gestureHistorySize);

    // Resize buffers
    imuDataBuffer.reserve(config.calibrationBufferSize);
    tiltHistory.reserve(config.smoothingBufferSize);
    orientationHistory.reserve(config.smoothingBufferSize);
    calibrationPoints.reserve(config.maxCalibrationPoints);
}

void AdvancedInputSystem::setSensitivity(const Vector2D& sensitivity) {
    config.baseSensitivity = sensitivity;
    config.maxSensitivity = sensitivity * 3.0f; // Max is 3x base
}

void AdvancedInputSystem::setDeadZone(const Vector2D& deadZoneSize) {
    config.deadZoneSize = deadZoneSize;
    deadZone->updateSize(deadZoneSize);
}

void AdvancedInputSystem::addManualCalibrationPoint(const Vector2D& rawTilt, const Vector2D& expectedTilt) {
    addCalibrationPoint(rawTilt, expectedTilt);
}

void AdvancedInputSystem::clearCalibration() {
    calibrationPoints.clear();
    isCalibrated = false;
}

void AdvancedInputSystem::loadCalibration() {
    // Load calibration from persistent storage (SPIFFS, NVS, etc.)
    // Implementation depends on storage system
}

void AdvancedInputSystem::saveCalibration() {
    // Save calibration to persistent storage
    // Implementation depends on storage system
}

AdvancedInputSystem::PerformanceStats AdvancedInputSystem::getPerformanceStats() const {
    PerformanceStats stats;
    stats.averageUpdateTime = averageUpdateTime;
    stats.updateCount = updateCount;
    stats.calibrationPoints = calibrationPoints.size();
    stats.isCalibrated = isCalibrated;
    stats.currentTemperature = currentIMUData.temperature;
    stats.currentTilt = currentTilt;
    stats.calibratedTilt = calibratedTilt;

    return stats;
}

void AdvancedInputSystem::resetPerformanceStats() {
    updateCount = 0;
    averageUpdateTime = 0.0f;
}

void AdvancedInputSystem::debugPrintIMUData() const {
    // Print current IMU data for debugging
    // Implementation would use Serial.println() or similar
}

void AdvancedInputSystem::debugPrintCalibration() const {
    // Print calibration information for debugging
}

void AdvancedInputSystem::debugPrintFilters() const {
    // Print filter states for debugging
}

} // namespace HiveGames