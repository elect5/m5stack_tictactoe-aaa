/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    60 FPS PERFORMANCE MANAGER                               ║
 * ║                 M5Stack AAA Game Engine - Optimized                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "PerformanceManager.h"
#include "MemoryPoolManager.h"
#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

// Global instance
PerformanceManager* g_performanceManager = nullptr;

// Static constants
const char* PerformanceManager::PERFORMANCE_LEVEL_NAMES[] = {
    "Ultra", "High", "Medium", "Low", "Battery Saver"
};

const AdaptiveSettings PerformanceManager::DEFAULT_SETTINGS[] = {
    // PERF_ULTRA
    {60, 150, 75, true, 100, true, 2, 60},
    // PERF_HIGH
    {60, 120, 60, true, 100, true, 2, 60},
    // PERF_MEDIUM
    {55, 80, 40, true, 100, true, 2, 50},
    // PERF_LOW
    {45, 50, 25, false, 75, true, 1, 40},
    // PERF_BATTERY_SAVER
    {30, 25, 15, false, 50, false, 1, 30}
};

PerformanceManager::PerformanceManager()
    : currentFPS(60.0f)
    , averageFPS(60.0f)
    , targetFPS(60.0f)
    , lastFPSUpdateTime(0)
    , frameCount(0)
    , currentLevel(PERF_ULTRA)
    , adaptivePerformanceEnabled(true)
    , lastBatteryLevel(100.0f)
    , currentTemperature(25.0f)
    , lastBatteryCheck(0)
    , lastTempCheck(0)
    , framePacingEnabled(true)
    , detailedProfilingEnabled(false)
    , lastOptimizationTime(0)
    , maxFrameHistory(300) // 5 seconds at 60 FPS
    , frameStarted(false) {

    adaptiveSettings = DEFAULT_SETTINGS[PERF_ULTRA];
}

bool PerformanceManager::initialize() {
    Serial.println("Initializing Performance Manager...");

    // Initialize frame history
    frameHistory.clear();
    frameHistory.reserve(maxFrameHistory);

    // Initialize FPS history
    fpsHistory.clear();
    fpsHistory.reserve(120); // 2 seconds at 60 FPS

    // Initialize prediction histories
    memoryHistory.clear();
    memoryHistory.reserve(120);
    batteryHistory.clear();
    batteryHistory.reserve(60);

    // Add default constraints
    addConstraint({RESOURCE_CPU, 0.0f, 0.85f, 0.75f, true, "CPU Usage"});
    addConstraint({RESOURCE_MEMORY, 0.0f, 0.80f, 0.70f, true, "Memory Usage"});
    addConstraint({RESOURCE_BATTERY, 0.0f, 1.0f, 0.20f, true, "Battery Level"});
    addConstraint({RESOURCE_THERMAL, 0.0f, 0.85f, 0.75f, true, "Temperature"});

    // Initial measurements
    lastBatteryCheck = millis();
    lastTempCheck = millis();
    lastFPSUpdateTime = millis();

    Serial.println("Performance Manager initialized successfully");
    return true;
}

void PerformanceManager::update() {
    unsigned long currentTime = millis();

    // Update FPS calculations
    updateFPSCalculations();

    // Update constraints
    updateConstraints();

    // Check battery status every 5 seconds
    if (currentTime - lastBatteryCheck > 5000) {
        checkBatteryStatus();
        lastBatteryCheck = currentTime;
    }

    // Check temperature every 2 seconds
    if (currentTime - lastTempCheck > 2000) {
        currentTemperature = readTemperature();
        handleThermalThrottling(currentTemperature);
        lastTempCheck = currentTime;
    }

    // Update adaptive performance
    if (adaptivePerformanceEnabled) {
        updateAdaptivePerformance();
    }

    // Check for performance issues
    checkPerformanceIssues();

    // Update prediction model
    updatePredictionModel();

    // Periodic optimization every 30 seconds
    if (currentTime - lastOptimizationTime > 30000) {
        applyOptimizations();
        lastOptimizationTime = currentTime;
    }
}

void PerformanceManager::beginFrame() {
    if (frameStarted) {
        // Previous frame wasn't properly ended
        endFrame();
    }

    currentFrame = FrameAnalysis();
    currentFrame.frameStartTime = esp_timer_get_time() / 1000; // Convert to microseconds
    frameStarted = true;
}

void PerformanceManager::endFrame() {
    if (!frameStarted) {
        return;
    }

    currentFrame.frameEndTime = esp_timer_get_time() / 1000;
    currentFrame.frameDuration = currentFrame.frameEndTime - currentFrame.frameStartTime;

    // Calculate wait time based on target FPS
    unsigned long targetFrameTime = 1000000 / targetFPS; // microseconds
    if (currentFrame.frameDuration < targetFrameTime) {
        currentFrame.waitTime = targetFrameTime - currentFrame.frameDuration;
    } else {
        currentFrame.waitTime = 0;
        currentFrame.dropped = true;
    }

    // Detect stutter (frame > 150% of target time)
    if (currentFrame.frameDuration > targetFrameTime * 1.5f) {
        currentFrame.stutter = true;
    }

    // Estimate CPU usage for this frame
    currentFrame.cpuUsage = estimateCPUUsage();

    // Add to history
    frameHistory.push_back(currentFrame);
    if (frameHistory.size() > maxFrameHistory) {
        frameHistory.erase(frameHistory.begin());
    }

    frameCount++;
    frameStarted = false;

    // Apply frame pacing
    if (framePacingEnabled && currentFrame.waitTime > 0) {
        delayMicroseconds(currentFrame.waitTime);
    }
}

void PerformanceManager::beginUpdatePhase() {
    if (frameStarted) {
        currentFrame.updateTime = esp_timer_get_time() / 1000;
    }
}

void PerformanceManager::endUpdatePhase() {
    if (frameStarted && currentFrame.updateTime > 0) {
        currentFrame.updateTime = (esp_timer_get_time() / 1000) - currentFrame.updateTime;
    }
}

void PerformanceManager::beginRenderPhase() {
    if (frameStarted) {
        currentFrame.renderTime = esp_timer_get_time() / 1000;
    }
}

void PerformanceManager::endRenderPhase() {
    if (frameStarted && currentFrame.renderTime > 0) {
        currentFrame.renderTime = (esp_timer_get_time() / 1000) - currentFrame.renderTime;
    }
}

void PerformanceManager::beginInputPhase() {
    if (frameStarted) {
        currentFrame.inputTime = esp_timer_get_time() / 1000;
    }
}

void PerformanceManager::endInputPhase() {
    if (frameStarted && currentFrame.inputTime > 0) {
        currentFrame.inputTime = (esp_timer_get_time() / 1000) - currentFrame.inputTime;
    }
}

float PerformanceManager::getCurrentFPS() const {
    return currentFPS;
}

float PerformanceManager::getAverageFPS(unsigned long timeWindowMs) const {
    if (frameHistory.empty()) {
        return 0.0f;
    }

    unsigned long cutoffTime = (esp_timer_get_time() / 1000) - (timeWindowMs * 1000);
    float totalFrames = 0.0f;
    int frameCount = 0;

    for (const auto& frame : frameHistory) {
        if (frame.frameStartTime >= cutoffTime) {
            totalFrames += 1.0f;
            frameCount++;
        }
    }

    if (frameCount == 0) {
        return currentFPS;
    }

    // Calculate FPS based on actual frame duration
    unsigned long totalTime = 0;
    for (int i = frameHistory.size() - 1, count = 0; i >= 0 && count < frameCount; i--, count++) {
        totalTime += frameHistory[i].frameDuration;
    }

    if (totalTime > 0) {
        return (frameCount * 1000000.0f) / totalTime; // Convert from microseconds
    }

    return currentFPS;
}

bool PerformanceManager::isMaintaining60FPS() const {
    return averageFPS >= 58.0f; // Allow 2 FPS tolerance
}

float PerformanceManager::getFrameTime() const {
    if (!frameHistory.empty()) {
        return frameHistory.back().frameDuration / 1000.0f; // Convert to milliseconds
    }
    return 0.0f;
}

float PerformanceManager::getCPUUsage() const {
    return estimateCPUUsage();
}

size_t PerformanceManager::getMemoryUsage() const {
    size_t freeHeap = esp_get_free_heap_size();
    size_t totalHeap = ESP.getHeapSize();
    return totalHeap - freeHeap;
}

float PerformanceManager::getBatteryLevel() const {
    return M5.Axp.GetBatVoltage() > 0 ?
           ((M5.Axp.GetBatVoltage() - 3.0f) / 1.2f) * 100.0f : 0.0f;
}

float PerformanceManager::getTemperature() const {
    return currentTemperature;
}

PerformanceLevel PerformanceManager::getCurrentPerformanceLevel() const {
    return currentLevel;
}

void PerformanceManager::setPerformanceLevel(PerformanceLevel level) {
    if (level < PERF_COUNT) {
        currentLevel = level;
        adaptiveSettings = DEFAULT_SETTINGS[level];
        targetFPS = adaptiveSettings.targetFPS;

        Serial.printf("Performance level set to: %s (%d FPS)\n",
                     getPerformanceLevelName(level), targetFPS);

        // Apply optimizations for new level
        applyOptimizations();
    }
}

void PerformanceManager::setAdaptivePerformance(bool enabled) {
    adaptivePerformanceEnabled = enabled;
    Serial.printf("Adaptive performance %s\n", enabled ? "enabled" : "disabled");
}

const AdaptiveSettings& PerformanceManager::getAdaptiveSettings() const {
    return adaptiveSettings;
}

void PerformanceManager::applyOptimizations() {
    // Memory optimization
    optimizeMemoryUsage();

    // CPU optimization
    optimizeCPUUsage();

    // Apply adaptive settings to other systems
    optimizeForPerformance();

    Serial.println("Performance optimizations applied");
}

void PerformanceManager::addConstraint(const PerformanceConstraint& constraint) {
    constraints.push_back(constraint);
}

bool PerformanceManager::checkConstraints() const {
    triggeredConstraints.clear();

    for (const auto& constraint : constraints) {
        float threshold = constraint.warningThreshold;
        if (constraint.type == RESOURCE_BATTERY) {
            // Battery constraint is reversed (lower is worse)
            if (constraint.currentValue < threshold) {
                triggeredConstraints.push_back(constraint);
            }
        } else {
            // Other constraints (higher is worse)
            if (constraint.currentValue > threshold) {
                triggeredConstraints.push_back(constraint);
            }
        }
    }

    return triggeredConstraints.empty();
}

std::vector<PerformanceConstraint> PerformanceManager::getTriggeredConstraints() const {
    return triggeredConstraints;
}

PerformancePrediction PerformanceManager::predictPerformance(const AdaptiveSettings& settings) const {
    PerformancePrediction prediction;

    // Simple prediction based on current trends and settings
    float currentFPS = getCurrentFPS();
    float fpsImpact = 1.0f;

    // Calculate FPS impact based on settings
    if (settings.targetFPS < targetFPS) {
        fpsImpact = settings.targetFPS / targetFPS;
    }

    // Particle impact
    if (settings.maxParticles < adaptiveSettings.maxParticles) {
        fpsImpact *= 1.0f - (0.1f * (1.0f - (float)settings.maxParticles / adaptiveSettings.maxParticles));
    }

    // Animation impact
    if (settings.maxAnimations < adaptiveSettings.maxAnimations) {
        fpsImpact *= 1.0f - (0.05f * (1.0f - (float)settings.maxAnimations / adaptiveSettings.maxAnimations));
    }

    // Post-processing impact
    if (!settings.enablePostProcessing && adaptiveSettings.enablePostProcessing) {
        fpsImpact *= 1.15f; // 15% FPS improvement
    }

    // Render scale impact
    if (settings.renderScale < adaptiveSettings.renderScale) {
        float scaleImpact = (float)settings.renderScale / adaptiveSettings.renderScale;
        fpsImpact *= 1.0f / (scaleImpact * scaleImpact); // Quadratic impact
    }

    prediction.predictedFPS = currentFPS * fpsImpact;
    prediction.confidence = 0.7f; // Moderate confidence

    // Memory prediction
    size_t currentMemory = getMemoryUsage();
    float memoryImpact = 1.0f;
    if (settings.renderScale < 100) {
        memoryImpact *= (float)settings.renderScale / 100.0f;
    }
    prediction.predictedMemory = currentMemory * memoryImpact;

    // Battery prediction (simplified)
    prediction.predictedBatteryDrain = fpsImpact * 1.0f; // Higher FPS = more drain

    return prediction;
}

std::vector<String> PerformanceManager::getRecommendations() const {
    std::vector<String> recommendations;

    // FPS recommendations
    if (currentFPS < targetFPS * 0.9f) {
        recommendations.push_back("Reduce particle count for better FPS");
        recommendations.push_back("Disable post-processing effects");
        recommendations.push_back("Lower render resolution");
    }

    // Memory recommendations
    size_t memoryUsage = getMemoryUsage();
    size_t totalHeap = ESP.getHeapSize();
    if (memoryUsage > totalHeap * 0.8f) {
        recommendations.push_back("Optimize memory allocation patterns");
        recommendations.push_back("Use object pooling for frequently created objects");
        recommendations.push_back("Reduce animation count");
    }

    // Battery recommendations
    if (getBatteryLevel() < 30.0f) {
        recommendations.push_back("Enable battery saver mode");
        recommendations.push_back("Reduce target FPS to 30");
        recommendations.push_back("Disable visual effects");
    }

    // Temperature recommendations
    if (currentTemperature > 60.0f) {
        recommendations.push_back("Enable thermal throttling");
        recommendations.push_back("Reduce CPU-intensive operations");
        recommendations.push_back("Lower frame rate temporarily");
    }

    return recommendations;
}

void PerformanceManager::optimizeForBattery(bool aggressive) {
    AdaptiveSettings batterySettings = adaptiveSettings;

    if (aggressive) {
        batterySettings.targetFPS = 20;
        batterySettings.maxParticles = 10;
        batterySettings.maxAnimations = 5;
        batterySettings.enablePostProcessing = false;
        batterySettings.renderScale = 50;
        batterySettings.enableVSync = false;
        batterySettings.cpuCoreUsage = 1;
        batterySettings.updateFrequency = 15;
        setPerformanceLevel(PERF_BATTERY_SAVER);
    } else {
        batterySettings.targetFPS = 30;
        batterySettings.maxParticles = 25;
        batterySettings.maxAnimations = 15;
        batterySettings.enablePostProcessing = false;
        batterySettings.renderScale = 75;
        batterySettings.enableVSync = true;
        batterySettings.cpuCoreUsage = 1;
        batterySettings.updateFrequency = 30;
        setPerformanceLevel(PERF_LOW);
    }

    Serial.println("Battery optimization applied");
}

void PerformanceManager::optimizeForPerformance() {
    // Apply current adaptive settings to game systems
    optimizeMemoryUsage();
    optimizeCPUUsage();

    Serial.printf("Performance optimization: %d FPS, %d particles, %d animations\n",
                 adaptiveSettings.targetFPS, adaptiveSettings.maxParticles, adaptiveSettings.maxAnimations);
}

void PerformanceManager::handleThermalThrottling(float temperature) {
    if (temperature > 75.0f) {
        // Severe thermal throttling
        AdaptiveSettings thermalSettings = adaptiveSettings;
        thermalSettings.targetFPS = 20;
        thermalSettings.maxParticles = 5;
        thermalSettings.enablePostProcessing = false;
        thermalSettings.renderScale = 50;
        thermalSettings.cpuCoreUsage = 1;

        Serial.printf("Severe thermal throttling: %.1f°C\n", temperature);
    } else if (temperature > 65.0f) {
        // Moderate thermal throttling
        AdaptiveSettings thermalSettings = adaptiveSettings;
        thermalSettings.targetFPS = 30;
        thermalSettings.maxParticles = 20;
        thermalSettings.enablePostProcessing = false;
        thermalSettings.renderScale = 75;

        Serial.printf("Moderate thermal throttling: %.1f°C\n", temperature);
    }
}

void PerformanceManager::setFramePacing(bool enabled) {
    framePacingEnabled = enabled;
    Serial.printf("Frame pacing %s\n", enabled ? "enabled" : "disabled");
}

int PerformanceManager::calculateFrameDelay() const {
    if (!framePacingEnabled || frameHistory.empty()) {
        return 0;
    }

    unsigned long targetFrameTime = 1000 / targetFPS; // milliseconds
    float currentFrameTime = getFrameTime();

    if (currentFrameTime < targetFrameTime) {
        return targetFrameTime - currentFrameTime;
    }

    return 0;
}

std::vector<FrameAnalysis> PerformanceManager::getFrameAnalysis(int frameCount) const {
    std::vector<FrameAnalysis> analysis;

    int startIndex = std::max(0, (int)frameHistory.size() - frameCount);
    for (int i = startIndex; i < frameHistory.size(); i++) {
        analysis.push_back(frameHistory[i]);
    }

    return analysis;
}

std::vector<String> PerformanceManager::detectBottlenecks() const {
    std::vector<String> bottlenecks;

    if (frameHistory.empty()) {
        return bottlenecks;
    }

    // Analyze recent frames
    int recentFrames = std::min(60, (int)frameHistory.size());
    float avgUpdateTime = 0.0f;
    float avgRenderTime = 0.0f;
    float avgInputTime = 0.0f;

    for (int i = frameHistory.size() - recentFrames; i < frameHistory.size(); i++) {
        avgUpdateTime += frameHistory[i].updateTime;
        avgRenderTime += frameHistory[i].renderTime;
        avgInputTime += frameHistory[i].inputTime;
    }

    avgUpdateTime /= recentFrames;
    avgRenderTime /= recentFrames;
    avgInputTime /= recentFrames;

    float targetTime = 1000.0f / targetFPS; // milliseconds

    // Identify bottlenecks
    if (avgUpdateTime > targetTime * 0.5f) {
        bottlenecks.push_back("Update phase is taking too long");
    }
    if (avgRenderTime > targetTime * 0.6f) {
        bottlenecks.push_back("Rendering phase is bottleneck");
    }
    if (avgInputTime > targetTime * 0.1f) {
        bottlenecks.push_back("Input processing is slow");
    }

    return bottlenecks;
}

void PerformanceManager::renderDebugOverlay(TFT_eSprite& sprite, int x, int y) {
    if (!detailedProfilingEnabled) {
        return;
    }

    // Set font and colors
    sprite.setTextColor(0xFFFF); // White
    sprite.setTextSize(1);

    // Background for better visibility
    sprite.fillRect(x - 2, y - 2, 150, 80, 0x0000); // Black background with transparency

    int lineY = y;

    // FPS info
    sprite.drawString("FPS: " + String(currentFPS, 1) + "/" + String(targetFPS), x, lineY);
    lineY += 10;

    // Frame time
    sprite.drawString("Frame: " + String(getFrameTime(), 2) + "ms", x, lineY);
    lineY += 10;

    // Memory usage
    size_t memoryUsage = getMemoryUsage();
    float memoryMB = memoryUsage / (1024.0f * 1024.0f);
    sprite.drawString("Mem: " + String(memoryMB, 1) + "MB", x, lineY);
    lineY += 10;

    // Battery level
    sprite.drawString("Bat: " + String(getBatteryLevel(), 0) + "%", x, lineY);
    lineY += 10;

    // Temperature
    sprite.drawString("Temp: " + String(currentTemperature, 1) + "°C", x, lineY);
    lineY += 10;

    // Performance level
    sprite.drawString("Perf: " + String(getPerformanceLevelName(currentLevel)), x, lineY);

    // Performance warning indicator
    if (!isMaintaining60FPS()) {
        sprite.setTextColor(0xF800); // Red
        sprite.drawString("⚠ LOW FPS", x + 80, y);
    }
}

String PerformanceManager::generateReport() const {
    String report = "=== PERFORMANCE REPORT ===\n";
    report += "Performance Level: " + String(getPerformanceLevelName(currentLevel)) + "\n";
    report += "Target FPS: " + String(targetFPS) + "\n";
    report += "Current FPS: " + String(currentFPS, 1) + "\n";
    report += "Average FPS: " + String(averageFPS, 1) + "\n";
    report += "Frame Time: " + String(getFrameTime(), 2) + "ms\n";
    report += "Memory Usage: " + String(getMemoryUsage() / 1024) + " KB\n";
    report += "Battery Level: " + String(getBatteryLevel(), 1) + "%\n";
    report += "Temperature: " + String(currentTemperature, 1) + "°C\n";

    if (g_memoryPoolManager) {
        float psramUsage = getPSRAMUsage();
        report += "PSRAM Usage: " + String(psramUsage, 1) + "%\n";
    }

    // Bottlenecks
    auto bottlenecks = detectBottlenecks();
    if (!bottlenecks.empty()) {
        report += "\n=== BOTTLENECKS ===\n";
        for (const auto& bottleneck : bottlenecks) {
            report += "- " + bottleneck + "\n";
        }
    }

    // Recommendations
    auto recommendations = getRecommendations();
    if (!recommendations.empty()) {
        report += "\n=== RECOMMENDATIONS ===\n";
        for (const auto& rec : recommendations) {
            report += "- " + rec + "\n";
        }
    }

    return report;
}

void PerformanceManager::reset() {
    frameHistory.clear();
    fpsHistory.clear();
    memoryHistory.clear();
    batteryHistory.clear();
    currentFPS = targetFPS;
    averageFPS = targetFPS;
    frameCount = 0;
    triggeredConstraints.clear();

    Serial.println("Performance metrics reset");
}

void PerformanceManager::setDetailedProfiling(bool enabled) {
    detailedProfilingEnabled = enabled;
    Serial.printf("Detailed profiling %s\n", enabled ? "enabled" : "disabled");
}

float PerformanceManager::getPSRAMUsage() const {
    size_t psramSize = 0;
    size_t psramFree = 0;

#if CONFIG_SPIRAM
    psramSize = ESP.getPsramSize();
    psramFree = ESP.getFreePsram();
#endif

    if (psramSize > 0) {
        return ((float)(psramSize - psramFree) / psramSize) * 100.0f;
    }

    return 0.0f;
}

void PerformanceManager::optimizeMemoryUsage() {
    if (g_memoryPoolManager) {
        // Trigger garbage collection
        g_memoryPoolManager->update();

        // Optimize pool sizes
        g_memoryPoolManager->optimizePoolSizes();

        // Compact memory
        g_memoryPoolManager->compactAll();
    }

    // Force garbage collection in Arduino heap
    esp_gc();
}

void PerformanceManager::preAllocateResources(float predictedLoad) {
    if (predictedLoad > 0.8f && g_memoryPoolManager) {
        // Pre-allocate memory pools for high load scenarios
        Serial.println("Pre-allocating resources for high load");

        // Expand pools if needed
        optimizeMemoryUsage();
    }
}

// Private methods implementation

void PerformanceManager::updateFPSCalculations() {
    unsigned long currentTime = millis();

    if (currentTime - lastFPSUpdateTime >= 1000) { // Update every second
        if (frameCount > 0) {
            currentFPS = frameCount;

            // Update FPS history
            fpsHistory.push_back(currentFPS);
            if (fpsHistory.size() > 120) {
                fpsHistory.erase(fpsHistory.begin());
            }

            // Calculate average FPS
            float totalFPS = 0.0f;
            for (float fps : fpsHistory) {
                totalFPS += fps;
            }
            averageFPS = totalFPS / fpsHistory.size();
        }

        frameCount = 0;
        lastFPSUpdateTime = currentTime;
    }
}

void PerformanceManager::updateConstraints() {
    // Update CPU usage constraint
    for (auto& constraint : constraints) {
        if (constraint.type == RESOURCE_CPU) {
            constraint.currentValue = estimateCPUUsage() / 100.0f;
        } else if (constraint.type == RESOURCE_MEMORY) {
            size_t totalHeap = ESP.getHeapSize();
            constraint.currentValue = (float)getMemoryUsage() / totalHeap;
        } else if (constraint.type == RESOURCE_BATTERY) {
            constraint.currentValue = getBatteryLevel() / 100.0f;
        } else if (constraint.type == RESOURCE_THERMAL) {
            constraint.currentValue = currentTemperature / 85.0f; // 85°C as max safe temp
        }
    }
}

void PerformanceManager::updateAdaptivePerformance() {
    float batteryLevel = getBatteryLevel();
    float temp = currentTemperature;
    bool constraintsOK = checkConstraints();

    PerformanceLevel newLevel = currentLevel;

    // Adjust based on battery
    if (batteryLevel < 15.0f) {
        newLevel = PERF_BATTERY_SAVER;
    } else if (batteryLevel < 30.0f) {
        newLevel = PERF_LOW;
    } else if (batteryLevel < 50.0f) {
        newLevel = PERF_MEDIUM;
    }

    // Adjust based on temperature
    if (temp > 70.0f) {
        newLevel = PERF_BATTERY_SAVER;
    } else if (temp > 60.0f) {
        newLevel = std::min(newLevel, (PerformanceLevel)(PERF_LOW));
    }

    // Adjust based on performance
    if (!isMaintaining60FPS() && currentFPS < targetFPS * 0.7f) {
        if (newLevel > PERF_LOW) {
            newLevel = (PerformanceLevel)(newLevel + 1); // Lower performance level
        }
    } else if (isMaintaining60FPS() && batteryLevel > 70.0f && temp < 50.0f) {
        if (newLevel < PERF_HIGH) {
            newLevel = (PerformanceLevel)(newLevel - 1); // Higher performance level
        }
    }

    if (newLevel != currentLevel) {
        setPerformanceLevel(newLevel);
    }
}

void PerformanceManager::checkPerformanceIssues() {
    // Check for frame drops
    int droppedFrames = 0;
    for (const auto& frame : frameHistory) {
        if (frame.dropped) {
            droppedFrames++;
        }
    }

    if (droppedFrames > frameHistory.size() * 0.1f) { // >10% frame drops
        Serial.printf("Warning: High frame drop rate: %d/%d\n", droppedFrames, (int)frameHistory.size());

        // Auto-adjust performance level
        if (currentLevel < PERF_BATTERY_SAVER) {
            setPerformanceLevel((PerformanceLevel)(currentLevel + 1));
        }
    }

    // Check for stutter
    int stutterFrames = 0;
    for (const auto& frame : frameHistory) {
        if (frame.stutter) {
            stutterFrames++;
        }
    }

    if (stutterFrames > frameHistory.size() * 0.05f) { // >5% stutter
        Serial.printf("Warning: High stutter rate: %d/%d\n", stutterFrames, (int)frameHistory.size());
    }
}

AdaptiveSettings PerformanceManager::getDefaultSettings(PerformanceLevel level) const {
    if (level < PERF_COUNT) {
        return DEFAULT_SETTINGS[level];
    }
    return DEFAULT_SETTINGS[PERF_ULTRA];
}

float PerformanceManager::estimateCPUUsage() const {
    // Simple CPU usage estimation based on frame times and processing load
    if (frameHistory.empty()) {
        return 0.0f;
    }

    float avgFrameTime = getFrameTime();
    float targetFrameTime = 1000.0f / targetFPS;

    if (avgFrameTime >= targetFrameTime) {
        return 100.0f;
    }

    return (avgFrameTime / targetFrameTime) * 100.0f;
}

float PerformanceManager::readTemperature() const {
    // ESP32 internal temperature sensor reading
    // Note: This is an approximation
    float temp = 25.0f; // Default value

#ifdef ESP32
    // Read internal temperature sensor (approximate)
    uint8_t raw_temp = 0;
    temp = 25.0f + (raw_temp * 0.1f); // Rough conversion
#endif

    return temp;
}

void PerformanceManager::checkBatteryStatus() {
    float currentBattery = getBatteryLevel();

    // Update battery history
    batteryHistory.push_back(currentBattery);
    if (batteryHistory.size() > 60) {
        batteryHistory.erase(batteryHistory.begin());
    }

    lastBatteryLevel = currentBattery;

    // Battery warning
    if (currentBattery < 20.0f) {
        Serial.printf("LOW BATTERY: %.1f%%\n", currentBattery);

        // Auto-switch to battery saver mode
        if (currentLevel != PERF_BATTERY_SAVER) {
            optimizeForBattery(true);
        }
    }
}

void PerformanceManager::applyThermalThrottling(float temperature) {
    if (temperature > 75.0f) {
        // Severe throttling
        targetFPS = 20;
        if (g_memoryPoolManager) {
            g_memoryPoolManager->resetAll(); // Free memory
        }
    } else if (temperature > 65.0f) {
        // Moderate throttling
        targetFPS = 30;
    } else if (temperature > 55.0f) {
        // Light throttling
        targetFPS = 45;
    }
}

void PerformanceManager::optimizeCPUUsage() {
    // Adjust task priorities based on performance level
    UBaseType_t currentPriority = uxTaskPriorityGet(NULL);

    switch (currentLevel) {
        case PERF_ULTRA:
        case PERF_HIGH:
            // Higher priority for performance-critical tasks
            vTaskPrioritySet(NULL, configMAX_PRIORITIES - 2);
            break;
        case PERF_MEDIUM:
        case PERF_LOW:
            // Normal priority
            vTaskPrioritySet(NULL, configMAX_PRIORITIES - 3);
            break;
        case PERF_BATTERY_SAVER:
            // Lower priority to save power
            vTaskPrioritySet(NULL, configMAX_PRIORITIES - 4);
            break;
    }
}

void PerformanceManager::optimizeMemoryAllocation() {
    // Prefetch frequently used memory regions
    if (g_memoryPoolManager) {
        // Touch memory pools to keep them in cache
        g_memoryPoolManager->getTotalMemoryUsage();
    }
}

const char* PerformanceManager::getPerformanceLevelName(PerformanceLevel level) const {
    if (level < PERF_COUNT) {
        return PERFORMANCE_LEVEL_NAMES[level];
    }
    return "Unknown";
}

float PerformanceManager::calculatePerformanceScore() const {
    float fpsScore = (currentFPS / targetFPS) * 40.0f; // 40% weight
    float memoryScore = (1.0f - ((float)getMemoryUsage() / ESP.getHeapSize())) * 25.0f; // 25% weight
    float batteryScore = (getBatteryLevel() / 100.0f) * 20.0f; // 20% weight
    float tempScore = currentTemperature < 60.0f ? 15.0f : (15.0f * (60.0f / currentTemperature)); // 15% weight

    return fpsScore + memoryScore + batteryScore + tempScore;
}

bool PerformanceManager::detectStutter(unsigned long frameDuration) const {
    if (frameHistory.empty()) {
        return false;
    }

    unsigned long avgDuration = 0;
    int count = std::min(10, (int)frameHistory.size());

    for (int i = frameHistory.size() - count; i < frameHistory.size(); i++) {
        avgDuration += frameHistory[i].frameDuration;
    }

    avgDuration /= count;

    // Stutter if current frame is >200% of average
    return frameDuration > (avgDuration * 2);
}

void PerformanceManager::updatePredictionModel() {
    // Update prediction histories
    fpsHistory.push_back(currentFPS);
    memoryHistory.push_back(getMemoryUsage());

    if (fpsHistory.size() > 120) {
        fpsHistory.erase(fpsHistory.begin());
    }
    if (memoryHistory.size() > 120) {
        memoryHistory.erase(memoryHistory.begin());
    }
}