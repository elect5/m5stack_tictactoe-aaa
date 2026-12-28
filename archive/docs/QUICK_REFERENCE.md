# Hive Multi-Game Platform - Quick Reference Guide

## Essential Commands & Information

### Development Commands
```bash
# Build project
pio run

# Build specific environment
pio run -e m5stack-core2-hive

# Upload to device
pio run --target upload

# Monitor serial output
pio device monitor --port /dev/ttyUSB0 --baud 115200

# Clean and rebuild
pio run --target clean && pio run

# Run tests
pio test

# Check dependencies
pio lib install
```

### Hardware Requirements
- **Device**: M5Stack Core2
- **Connection**: USB-C (data-capable cable)
- **Power**: 390mAh LiPo battery
- **Display**: 2.0" LCD (320x240)
- **Storage**: 16MB flash + 8MB PSRAM

### Essential Controls
- **Button A**: Select/Confirm
- **Button B**: Pause/Resume
- **Button C**: Return to menu
- **Long Press A**: System menu
- **Touch**: Navigate & play

### Game Quick Start

#### Tic-Tac-Toe
1. Touch grid cells to make moves
2. Press Button A to change AI difficulty
3. Press Button B for new game
4. First to get 3 in a row wins

#### Snake
1. Swipe to control snake direction
2. Eat red food to grow
3. Avoid walls and your own body
4. Score increases with length

#### Tetris
1. Swipe left/right to move pieces
2. Tap to rotate
3. Swipe down for soft drop
4. Button A for hard drop
5. Complete lines to clear them

#### Tilt Maze
1. Tilt device to move ball
2. Navigate to green goal
3. Avoid red holes
4. Button A to reset ball position

### Configuration Files
```
platformio.ini          # Build configuration
/src/main.cpp           # Main application
/include/               # Header files
/docs/                  # Documentation
/memory/                # Collective memory storage
```

### Common Issues & Solutions

#### Device Not Recognized
```bash
# Check USB connection
ls /dev/ttyUSB*

# Install drivers (Windows)
# Download CP210x drivers from Silicon Labs

# Verify device power
pio device list
```

#### Build Errors
```bash
# Clean build cache
pio run --target clean

# Update PlatformIO
pio upgrade

# Check libraries
pio lib list
```

#### Performance Issues
```bash
# Enable performance monitoring
#define ENABLE_PERFORMANCE_MONITORING 1

# Check memory usage
Serial.printf("Free heap: %d bytes\n", ESP.getFreeHeap());

# Monitor FPS in system menu
```

### Battery Optimization
- Reduce brightness to 50-60%
- Disable haptic feedback
- Use power save mode
- Close unused applications
- Lower target FPS to 30

### Memory Management
```cpp
// Monitor memory usage
uint32_t freeHeap = ESP.getFreeHeap();
uint32_t freePsram = ESP.getFreePsram();

// Optimize allocations
std::unique_ptr<ParticleSystem> particles = std::make_unique<ParticleSystem>();

// Check for memory leaks
monitorMemoryUsage();
```

### Performance Tips
```cpp
// Use double buffering
M5.Lcd.startWrite();
// Drawing operations
M5.Lcd.endWrite();

// Batch operations
particleSystem->update(deltaTime);
particleSystem->render();

// Optimize rendering
if (needsRedraw) {
    render();
    needsRedraw = false;
}
```

### Theme System
```cpp
// Apply theme
ThemePalette oceanTheme = {
    .primary = TFT_BLUE,
    .secondary = TFT_CYAN,
    .background = TFT_NAVY,
    .text = TFT_WHITE
};

themeManager->applyTheme(oceanTheme);
```

### Input Handling
```cpp
// Touch input
if (M5.Touch.changed()) {
    auto touch = M5.Touch.getDetail();
    handleTouch(touch.x, touch.y);
}

// Button input
if (M5.BtnA.wasPressed()) {
    handleButtonA();
}
```

### Error Handling
```cpp
// Check return values
if (!game->initialize()) {
    logError("Game initialization failed");
    return false;
}

// Use assertions
assert(x >= 0 && x < SCREEN_WIDTH);

// Handle exceptions
try {
    riskyOperation();
} catch (const std::exception& e) {
    logError(e.what());
}
```

### Development Environment
- **IDE**: VS Code + PlatformIO extension
- **Compiler**: GCC 8.4.0+ (ESP32 toolchain)
- **Framework**: Arduino for ESP32
- **Debugging**: Serial monitor at 115200 baud

### File Structure
```
m5stack_tictactoe-aaa/
├── src/
│   ├── main.cpp              # Main application entry point
│   ├── engine/               # Game engine components
│   ├── games/                # Individual game implementations
│   └── menu/                 # Menu system
├── include/                  # Header files
├── tests/                    # Unit and integration tests
├── docs/                     # Documentation
├── scripts/                  # Build and utility scripts
├── memory/                   # Collective memory storage
├── lib/                      # External libraries
└── platformio.ini            # PlatformIO configuration
```

### Essential Libraries
- **M5Core2**: M5Stack hardware support
- **ArduinoJson**: JSON parsing and serialization
- **Adafruit GFX**: Graphics primitives
- **ESP8266Audio**: Audio playback support

### Serial Output Examples
```cpp
// Startup
╔══════════════════════════════════════════════════════════════╗
║         HIVE MULTI-GAME PLATFORM v2.0 STARTING           ║
╚══════════════════════════════════════════════════════════════╝

✅ Hardware initialization complete
✅ Game engine initialized
✅ Games registered: 4
✅ Menu system initialized
🎮 Starting main game loop...

// Performance monitoring
FPS: 58.3 | Memory: 245KB | Battery: 87% | Temp: 32°C

// Error messages
❌ Memory allocation failed
⚠️ Performance degradation detected
🔄 System crash - restarting
```

### Version Information
- **Platform Version**: 2.0.0
- **Build Number**: 2024.12.20
- **API Version**: 1.0.0
- **ESP-IDF**: 4.4+

### Support Resources
- **Documentation**: `/docs/DEPLOYMENT_GUIDE.md`
- **API Reference**: `/docs/API_DOCUMENTATION.md`
- **GitHub Issues**: Project repository issues
- **Community Forum**: Developer discussions

### Quick Troubleshooting Checklist
- [ ] USB cable is data-capable
- [ ] CP210x drivers installed (Windows)
- [ ] Device recognized by system
- [ ] PlatformIO libraries installed
- [ ] Sufficient disk space available
- [ ] Device battery charged (>20%)
- [ ] Touch screen calibrated
- [ ] Serial monitor open for debugging

---

**For complete documentation, see DEPLOYMENT_GUIDE.md and API_DOCUMENTATION.md**