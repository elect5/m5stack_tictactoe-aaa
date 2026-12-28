/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      GAME REGISTRATION HEADER                              ║
 * ║              Register Snake Game with Hive Engine Manager                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef GAME_REGISTRY_H
#define GAME_REGISTRY_H

#include <string>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Register all available games with the Hive Engine
 * This function should be called during engine initialization
 */
void RegisterHiveGames();

/**
 * @brief Check if gesture demonstration mode is active
 * @return True if gesture demo is currently active
 */
bool IsGestureDemoActive();

/**
 * @brief Configure Snake game demonstration mode
 * @param demoType Type of demonstration ("gesture_showcase", "tilt_controls", "hybrid_controls", "performance_demo")
 */
void ConfigureSnakeDemo(const char* demoType);

/**
 * @brief Get current Snake game performance metrics
 * @return JSON string containing performance data
 */
const char* GetSnakePerformanceMetrics();

/**
 * @brief Get gesture recognition statistics
 * @return JSON string containing gesture statistics
 */
const char* GetGestureStats();

#ifdef __cplusplus
}
#endif

#endif // GAME_REGISTRY_H