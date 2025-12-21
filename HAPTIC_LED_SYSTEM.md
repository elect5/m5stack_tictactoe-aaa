# M5Stack AAA Gaming Platform - Haptic & LED System

## Overview
The enhanced M5Stack AAA Gaming Platform now includes a comprehensive haptic feedback and RGB LED system that provides immersive sensory feedback for all game interactions and events.

## Features

### Haptic Feedback System
- **Vibration Control**: Precise vibration motor control with adjustable intensity
- **Pattern Library**: Pre-defined haptic patterns for different game events
- **Battery-Aware**: Automatic intensity adjustment based on battery level
- **Low Power Mode**: Disables non-essential feedback to conserve power

### LED System
- **RGB Color Support**: Full RGB color spectrum with smooth transitions
- **Animation Library**: Multiple animation patterns (pulse, rainbow, chase, glow, etc.)
- **Game-Specific Lighting**: Different color schemes for each game
- **Visual Status Indicators**: Battery level and system status display

## Haptic Patterns

### Basic Feedback
- `TAP_FEEDBACK` (50ms, 180 intensity): Light tap for UI interactions
- `BUTTON_PRESS` (30ms, 120 intensity): Subtle button press feedback
- `QUICK_HAPTIC`: Custom intensity short vibration

### Game-Specific Patterns
- `PIECE_PLACE` (80ms, 150 intensity): Piece placement in games
- `LINE_CLEAR` (200ms, 255 intensity): Tetris line completion
- `FOOD_COLLECT` (60ms, 180 intensity): Snake food collection
- `BONUS_FOOD` (150ms, 255 intensity): Snake bonus food
- `COLLISION` (200ms, 220 intensity): Game collision events
- `LEVEL_UP` (250ms, 255 intensity): Level progression

### Emotional Feedback
- `WIN_FANFARE` (3-pattern sequence): Victory celebration
- `LOSE_BUZZ` (300ms, 100 intensity): Game over feedback

## LED Animations

### Animation Types
- `LED_OFF`: No lighting
- `LED_SOLID`: Constant color
- `LED_PULSE`: Breathing effect
- `LED_RAINBOW`: Color cycling
- `LED_CHASE`: Moving light pattern
- `LED_GLOW`: Soft glow effect
- `LED_PARTICLE`: Strobing effect
- `LED_AMBIENT`: Subtle ambient lighting
- `LED_FLASH`: Quick flashing

### Game-Specific Lighting
- **Menu**: Cyan ambient lighting
- **Tic-Tac-Toe**: Yellow pulsing
- **Tetris**: Lime green glow
- **Snake**: Green chase pattern
- **Info**: Rainbow cycling

## Battery Management

### Power Levels
- **Normal** (>20%): Full functionality
- **Low Power** (10-20%): Reduced haptic intensity, orange pulsing LED
- **Critical** (<10%): Essential feedback only, red solid LED

### Battery Monitoring
- Automatic battery level checking every 10 seconds
- Real-time voltage monitoring
- Visual battery indicator on screen
- Haptic feedback disabled in critical mode

## Visual Indicators

### On-Screen Display
- **LED Status**: Top-right corner shows current LED color
- **Battery Level**: Visual battery indicator with color coding
- **Haptic Status**: "H+" when enabled, "H-" when disabled
- **Corner Indicators**: Small LED simulation dots in screen corners

### Color Coding
- **Green**: Good battery level, positive events
- **Orange**: Low battery warning
- **Red**: Critical battery, game over, errors
- **Cyan**: Menu navigation
- **Yellow**: Tic-Tac-Toe events
- **Lime**: Tetris gameplay
- **Gold**: Special events, bonus items

## Implementation Details

### Hardware Integration
The system is designed for M5Stack Core2 with:
- Vibration motor on GPIO 2
- RGB LED strip support on GPIO 15
- Battery monitoring via AXP192 power management
- 320x240 LCD for visual feedback

### Performance Optimization
- 20 FPS LED animation updates
- Battery-aware intensity scaling
- Efficient haptic pattern execution
- Minimal impact on game performance

### Future Expansion
- Support for external RGB LED strips
- Custom haptic pattern creation
- Synchronized audio-visual feedback
- Multi-player feedback coordination

## Usage Examples

```cpp
// Trigger basic haptic feedback
triggerHaptic(TAP_FEEDBACK);

// Set game-specific LED animation
setGameSpecificFeedback(TETRIS);

// Trigger complex game event feedback
triggerGameFeedback(SNAKE, "bonus");

// Check battery level
updateBatteryLevel();
```

This haptic and LED system significantly enhances the gaming experience by providing intuitive, responsive feedback that makes interactions feel more professional and engaging.