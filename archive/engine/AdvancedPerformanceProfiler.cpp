/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                ADVANCED PERFORMANCE PROFILING SYSTEM                        ║
 * ║                     M5Stack AAA Game Engine                                ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Implementation:                                                            ║
 * ║  • High-precision timing with microsecond resolution                       ║
 * ║  • Real-time memory tracking and leak detection                            ║
 * ║  • Battery optimization recommendations                                    ║
 * ║  • Performance bottleneck identification                                   ║
 * ║  • Automatic regression detection                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "AdvancedPerformanceProfiler.h"
#include <algorithm>
#include <cstring>

// Zone and metric names
const char* AdvancedPerformanceProfiler::ZONE_NAMES[] = {
    "Game Loop",
    "Rendering",
    "Particles",
    "Animations",
    "Input",
    "Audio",
    "Memory Alloc",
    "Physics",
    "UI"
};

const char* AdvancedPerformanceProfiler::METRIC_NAMES[] = {
    "Frame Time",
    "Render Time",
    "Update Time",
    "Input Time",
    "Particle Time",
    "Animation Time",
    "Audio Time",
    "Memory Usage",
    "CPU Usage",
    "Battery Level",
    "Battery Drain",
    "Cache Hit Rate"
};

AdvancedPerformanceProfiler::AdvancedPerformanceProfiler(int historySize)
    : totalAllocatedMemory(0), peakMemoryUsage(0), frameStartTime(0),
      lastFrameTime(0), historySize(historySize), detailedTracking(false),
      lastBatteryLevel(100.0f), lastBatteryTime(0), batteryDrainRate(0.0f),
      currentFPS(0.0f), averageFPS(0.0f), frameCount(0) {

    activeTimings.reserve(16);
    zoneTimings.reserve(historySize);
    allocations.reserve(64);

    // Initialize metric stats
    for (int i = 0; i < METRIC_COUNT; i++) {
        metricStats[i] = MetricStats();
        metricHistory[i].reserve(historySize);
    }
}

void AdvancedPerformanceProfiler::begin() {
    frameStartTime = millis();
    lastFrameTime = frameStartTime;
    lastBatteryTime = frameStartTime;
    lastBatteryLevel = M5.Axp.GetBatteryLevel();
}

void AdvancedPerformanceProfiler::update() {
    unsigned long currentTime = millis();

    // Update frame timing
    if (lastFrameTime > 0) {
        float frameTime = (currentTime - lastFrameTime);
        recordMetric(METRIC_FRAME_TIME, frameTime);
    }

    lastFrameTime = currentTime;
    frameStartTime = currentTime;

    // Update metrics
    updateFPSCalculations();
    updateBatteryMetrics();
    checkAlerts();

    frameCount++;
}

int AdvancedPerformanceProfiler::startTiming(PerformanceZone zone, const char* name) {
    if (!detailedTracking) return -1;

    TimingMeasurement measurement;
    measurement.startTime = micros();
    measurement.endTime = 0;
    measurement.duration = 0;
    measurement.zone = zone;
    measurement.name = name ? name : getZoneName(zone);
    measurement.active = true;

    activeTimings.push_back(measurement);
    return activeTimings.size() - 1;
}

void AdvancedPerformanceProfiler::endTiming(int measurementId) {
    if (measurementId < 0 || measurementId >= activeTimings.size()) return;

    TimingMeasurement& measurement = activeTimings[measurementId];
    if (!measurement.active) return;

    measurement.endTime = micros();
    measurement.duration = measurement.endTime - measurement.startTime;
    measurement.active = false;

    // Convert microseconds to milliseconds for recording
    float durationMs = measurement.duration / 1000.0f;
    recordMetric(static_cast<MetricType>(METRIC_RENDER_TIME + measurement.zone), durationMs);

    // Store zone timing for critical path analysis
    zoneTimings.push_back(std::make_pair(measurement.zone, durationMs));
    if (zoneTimings.size() > historySize) {
        zoneTimings.erase(zoneTimings.begin());
    }
}

void AdvancedPerformanceProfiler::recordMetric(MetricType type, float value) {
    if (type >= METRIC_COUNT) return;

    MetricData data(value, type);
    metricHistory[type].push_back(data);

    // Limit history size
    if (metricHistory[type].size() > historySize) {
        metricHistory[type].erase(metricHistory[type].begin());
    }

    updateMetricStats(type, value);
}

void AdvancedPerformanceProfiler::trackAllocation(void* ptr, size_t size, const char* file, int line) {
    if (!ptr || !detailedTracking) return;

    MemoryAllocation alloc;
    alloc.ptr = ptr;
    alloc.size = size;
    alloc.file = file;
    alloc.line = line;
    alloc.timestamp = millis();
    alloc.active = true;

    allocations.push_back(alloc);
    totalAllocatedMemory += size;

    if (totalAllocatedMemory > peakMemoryUsage) {
        peakMemoryUsage = totalAllocatedMemory;
    }

    recordMetric(METRIC_MEMORY_USAGE, totalAllocatedMemory);
}

void AdvancedPerformanceProfiler::trackDeallocation(void* ptr) {
    if (!ptr || !detailedTracking) return;

    for (auto it = allocations.begin(); it != allocations.end(); ++it) {
        if (it->ptr == ptr && it->active) {
            totalAllocatedMemory -= it->size;
            it->active = false;
            recordMetric(METRIC_MEMORY_USAGE, totalAllocatedMemory);
            break;
        }
    }
}

const MetricStats& AdvancedPerformanceProfiler::getMetricStats(MetricType type) const {
    if (type >= METRIC_COUNT) return metricStats[0];
    return metricStats[type];
}

float AdvancedPerformanceProfiler::getCurrentFPS() const {
    return currentFPS;
}

float AdvancedPerformanceProfiler::getAverageFPS() const {
    return averageFPS;
}

size_t AdvancedPerformanceProfiler::getMemoryUsage() const {
    return totalAllocatedMemory;
}

float AdvancedPerformanceProfiler::getBatteryLevel() const {
    return lastBatteryLevel;
}

float AdvancedPerformanceProfiler::getBatteryDrainRate() const {
    return batteryDrainRate;
}

bool AdvancedPerformanceProfiler::isMeetingTargets(float targetFPS, float targetMemoryMB) const {
    return (currentFPS >= targetFPS * 0.95f) &&
           (totalAllocatedMemory <= targetMemoryMB * 1024 * 1024);
}

std::vector<String> AdvancedPerformanceProfiler::getRecommendations() const {
    std::vector<String> recommendations;

    // FPS recommendations
    if (currentFPS < 30.0f) {
        recommendations.push_back("Critical: FPS below 30 - reduce particle count");
        recommendations.push_back("Consider disabling animations during gameplay");
        recommendations.push_back("Optimize rendering with dirty rectangles");
    } else if (currentFPS < 40.0f) {
        recommendations.push_back("Moderate: FPS below 40 - optimize game loop");
        recommendations.push_back("Reduce update frequency for non-critical systems");
    }

    // Memory recommendations
    float memoryMB = totalAllocatedMemory / (1024.0f * 1024.0f);
    if (memoryMB > 25.0f) {
        recommendations.push_back("High memory usage - implement object pooling");
        recommendations.push_back("Reduce particle system maximum count");
        recommendations.push_back("Clear unused animations and textures");
    }

    // Battery recommendations
    if (batteryDrainRate > 25.0f) {
        recommendations.push_back("High battery drain - reduce CPU usage");
        recommendations.push_back("Lower frame rate to 30 FPS when battery < 20%");
        recommendations.push_back("Disable haptic feedback on low battery");
    }

    // Zone-specific recommendations
    const MetricStats& renderStats = metricStats[METRIC_RENDER_TIME];
    if (renderStats.average > 10.0f) {
        recommendations.push_back("Render time high - optimize drawing operations");
        recommendations.push_back("Use sprite batching and dirty rectangles");
    }

    const MetricStats& particleStats = metricStats[METRIC_PARTICLE_TIME];
    if (particleStats.average > 3.0f) {
        recommendations.push_back("Particle system slow - reduce effects");
        recommendations.push_back("Implement particle culling");
    }

    return recommendations;
}

void AdvancedPerformanceProfiler::addAlert(const PerformanceAlert& alert) {
    alerts.push_back(alert);
}

std::vector<PerformanceAlert> AdvancedPerformanceProfiler::getTriggeredAlerts() const {
    std::vector<PerformanceAlert> triggered;
    for (const auto& alert : alerts) {
        if (alert.triggered) {
            triggered.push_back(alert);
        }
    }
    return triggered;
}

void AdvancedPerformanceProfiler::renderDebugOverlay(TFT_eSprite& sprite, int x, int y) {
    sprite.setTextColor(TFT_WHITE);
    sprite.setTextSize(1);

    int lineY = y;
    int lineHeight = 12;

    // FPS
    sprite.drawString("FPS: " + String(currentFPS, 1) + " (Avg: " + String(averageFPS, 1) + ")", x, lineY);
    lineY += lineHeight;

    // Memory
    float memoryMB = totalAllocatedMemory / (1024.0f * 1024.0f);
    sprite.drawString("Mem: " + String(memoryMB, 1) + "MB (Peak: " + String(peakMemoryUsage / (1024.0f * 1024.0f), 1) + "MB)", x, lineY);
    lineY += lineHeight;

    // Battery
    sprite.drawString("Battery: " + String(lastBatteryLevel, 1) + "% (Drain: " + String(batteryDrainRate, 1) + "%/hr)", x, lineY);
    lineY += lineHeight;

    // Frame time
    const MetricStats& frameStats = metricStats[METRIC_FRAME_TIME];
    sprite.drawString("Frame: " + String(frameStats.current, 1) + "ms (P95: " + String(frameStats.p95, 1) + "ms)", x, lineY);
    lineY += lineHeight;

    // Critical path
    if (!zoneTimings.empty()) {
        sprite.drawString("Critical Path:", x, lineY);
        lineY += lineHeight;

        // Show top 3 slowest zones
        std::vector<std::pair<PerformanceZone, float>> sortedZones = zoneTimings;
        std::sort(sortedZones.begin(), sortedZones.end(),
                 [](const auto& a, const auto& b) { return a.second > b.second; });

        for (int i = 0; i < std::min(3, (int)sortedZones.size()); i++) {
            sprite.drawString("  " + String(getZoneName(sortedZones[i].first)) + ": " + String(sortedZones[i].second, 1) + "ms",
                           x + 10, lineY);
            lineY += lineHeight;
        }
    }

    // Alerts
    auto triggeredAlerts = getTriggeredAlerts();
    if (!triggeredAlerts.empty()) {
        sprite.setTextColor(TFT_RED);
        sprite.drawString("ALERTS:", x, lineY);
        lineY += lineHeight;

        for (const auto& alert : triggeredAlerts) {
            sprite.drawString("  " + String(alert.message), x + 10, lineY);
            lineY += lineHeight;
        }
        sprite.setTextColor(TFT_WHITE);
    }
}

String AdvancedPerformanceProfiler::generateReport() const {
    String report = "=== PERFORMANCE REPORT ===\n\n";

    report += "Timing:\n";
    report += "  Current FPS: " + String(currentFPS, 1) + "\n";
    report += "  Average FPS: " + String(averageFPS, 1) + "\n";

    const MetricStats& frameStats = metricStats[METRIC_FRAME_TIME];
    report += "  Frame Time: " + String(frameStats.current, 1) + "ms (Avg: " + String(frameStats.average, 1) + "ms)\n";
    report += "  Frame Time P95: " + String(frameStats.p95, 1) + "ms\n";
    report += "  Frame Time P99: " + String(frameStats.p99, 1) + "ms\n\n";

    report += "Memory:\n";
    report += "  Current Usage: " + String(totalAllocatedMemory / 1024.0f, 1) + "KB\n";
    report += "  Peak Usage: " + String(peakMemoryUsage / 1024.0f, 1) + "KB\n";
    report += "  Allocations: " + String(allocations.size()) + "\n\n";

    report += "Battery:\n";
    report += "  Current Level: " + String(lastBatteryLevel, 1) + "%\n";
    report += "  Drain Rate: " + String(batteryDrainRate, 1) + "%/hr\n\n";

    report += "Zone Performance:\n";
    for (int zone = ZONE_GAME_LOOP; zone < ZONE_COUNT; zone++) {
        MetricType metricType = static_cast<MetricType>(METRIC_RENDER_TIME + zone);
        const MetricStats& stats = metricStats[metricType];
        if (stats.sampleCount > 0) {
            report += "  " + String(getZoneName(static_cast<PerformanceZone>(zone))) + ": " +
                     String(stats.average, 2) + "ms\n";
        }
    }

    report += "\nRecommendations:\n";
    auto recommendations = getRecommendations();
    for (const auto& rec : recommendations) {
        report += "  • " + rec + "\n";
    }

    return report;
}

void AdvancedPerformanceProfiler::reset() {
    // Reset all metrics
    for (int i = 0; i < METRIC_COUNT; i++) {
        metricHistory[i].clear();
        metricStats[i] = MetricStats();
    }

    // Reset tracking
    activeTimings.clear();
    zoneTimings.clear();
    allocations.clear();
    totalAllocatedMemory = 0;
    peakMemoryUsage = 0;
    frameCount = 0;
    currentFPS = 0.0f;
    averageFPS = 0.0f;
    batteryDrainRate = 0.0f;

    // Reset alerts
    for (auto& alert : alerts) {
        alert.triggered = false;
        alert.lastTriggered = 0;
    }
}

void AdvancedPerformanceProfiler::setDetailedTracking(bool enabled) {
    detailedTracking = enabled;
}

std::vector<std::pair<PerformanceZone, float>> AdvancedPerformanceProfiler::getCriticalPathBreakdown() const {
    // Calculate average timing per zone
    std::vector<std::pair<PerformanceZone, float>> zoneAverages(ZONE_COUNT);

    for (int zone = ZONE_GAME_LOOP; zone < ZONE_COUNT; zone++) {
        zoneAverages[zone] = std::make_pair(static_cast<PerformanceZone>(zone), 0.0f);
    }

    for (const auto& timing : zoneTimings) {
        zoneAverages[timing.first].second += timing.second;
    }

    for (auto& zoneAvg : zoneAverages) {
        if (!zoneTimings.empty()) {
            zoneAvg.second /= zoneTimings.size();
        }
    }

    // Sort by time (slowest first)
    std::sort(zoneAverages.begin(), zoneAverages.end(),
             [](const auto& a, const auto& b) { return a.second > b.second; });

    return zoneAverages;
}

bool AdvancedPerformanceProfiler::detectRegression(float baselineFPS) const {
    return currentFPS < baselineFPS * 0.8f;  // 20% degradation threshold
}

std::vector<String> AdvancedPerformanceProfiler::getOptimizationSuggestions() const {
    std::vector<String> suggestions;

    // Analyze critical path
    auto breakdown = getCriticalPathBreakdown();
    if (!breakdown.empty() && breakdown[0].second > 5.0f) {
        suggestions.push_back("Optimize " + String(getZoneName(breakdown[0].first)) +
                            " (uses " + String(breakdown[0].second, 1) + "ms)");
    }

    // Memory fragmentation check
    int activeAllocs = 0;
    size_t totalFreed = 0;
    for (const auto& alloc : allocations) {
        if (alloc.active) activeAllocs++;
        else totalFreed += alloc.size;
    }

    if (activeAllocs > 50) {
        suggestions.push_back("High allocation count - implement pooling");
    }

    // Frame time variance
    const MetricStats& frameStats = metricStats[METRIC_FRAME_TIME];
    if (frameStats.p99 > frameStats.p95 * 2.0f) {
        suggestions.push_back("High frame time variance - investigate spikes");
    }

    return suggestions;
}

void AdvancedPerformanceProfiler::updateMetricStats(MetricType type, float value) {
    MetricStats& stats = metricStats[type];

    stats.current = value;
    stats.sampleCount++;
    stats.lastUpdate = millis();

    if (stats.sampleCount == 1) {
        stats.min = stats.max = stats.average = value;
    } else {
        if (value < stats.min) stats.min = value;
        if (value > stats.max) stats.max = value;

        // Running average
        stats.average = (stats.average * (stats.sampleCount - 1) + value) / stats.sampleCount;
    }

    // Calculate percentiles periodically
    if (stats.sampleCount % 10 == 0) {
        calculatePercentiles(type);
    }
}

void AdvancedPerformanceProfiler::calculatePercentiles(MetricType type) {
    const auto& history = metricHistory[type];
    if (history.size() < 2) return;

    std::vector<float> values;
    values.reserve(history.size());

    for (const auto& data : history) {
        values.push_back(data.value);
    }

    std::sort(values.begin(), values.end());

    MetricStats& stats = metricStats[type];
    int p95Index = static_cast<int>(values.size() * 0.95f);
    int p99Index = static_cast<int>(values.size() * 0.99f);

    stats.p95 = values[p95Index];
    stats.p99 = values[p99Index];
}

void AdvancedPerformanceProfiler::updateBatteryMetrics() {
    unsigned long currentTime = millis();
    if (currentTime - lastBatteryTime < 5000) return; // Update every 5 seconds

    float currentBattery = M5.Axp.GetBatteryLevel();

    if (lastBatteryTime > 0) {
        float timeDeltaHours = (currentTime - lastBatteryTime) / 3600000.0f;
        float batteryDelta = lastBatteryLevel - currentBattery;

        if (timeDeltaHours > 0) {
            batteryDrainRate = batteryDelta / timeDeltaHours;
        }
    }

    lastBatteryLevel = currentBattery;
    lastBatteryTime = currentTime;

    recordMetric(METRIC_BATTERY_LEVEL, currentBattery);
    recordMetric(METRIC_BATTERY_DRAIN, batteryDrainRate);
}

void AdvancedPerformanceProfiler::updateFPSCalculations() {
    const MetricStats& frameStats = metricStats[METRIC_FRAME_TIME];
    if (frameStats.average > 0) {
        currentFPS = 1000.0f / frameStats.current;
        averageFPS = 1000.0f / frameStats.average;
    }
}

void AdvancedPerformanceProfiler::checkAlerts() {
    unsigned long currentTime = millis();

    for (auto& alert : alerts) {
        if (currentTime - alert.lastTriggered < alert.cooldownMs) {
            continue; // Still in cooldown
        }

        const MetricStats& stats = metricStats[alert.metric];
        bool shouldTrigger = alert.aboveThreshold ?
                           (stats.current > alert.threshold) :
                           (stats.current < alert.threshold);

        if (shouldTrigger != alert.triggered) {
            alert.triggered = shouldTrigger;
            alert.lastTriggered = currentTime;
        }
    }
}

const char* AdvancedPerformanceProfiler::getZoneName(PerformanceZone zone) const {
    if (zone >= 0 && zone < ZONE_COUNT) {
        return ZONE_NAMES[zone];
    }
    return "Unknown";
}

const char* AdvancedPerformanceProfiler::getMetricName(MetricType type) const {
    if (type >= 0 && type < METRIC_COUNT) {
        return METRIC_NAMES[type];
    }
    return "Unknown";
}

String AdvancedPerformanceProfiler::formatValue(float value, MetricType type) const {
    switch (type) {
        case METRIC_FRAME_TIME:
        case METRIC_RENDER_TIME:
        case METRIC_UPDATE_TIME:
        case METRIC_INPUT_TIME:
        case METRIC_PARTICLE_TIME:
        case METRIC_ANIMATION_TIME:
        case METRIC_AUDIO_TIME:
            return String(value, 2) + "ms";

        case METRIC_MEMORY_USAGE:
            return String(value / 1024.0f, 1) + "KB";

        case METRIC_CPU_USAGE:
        case METRIC_BATTERY_LEVEL:
        case METRIC_BATTERY_DRAIN:
        case METRIC_CACHE_HIT_RATE:
            return String(value, 1) + "%";

        default:
            return String(value, 2);
    }
}