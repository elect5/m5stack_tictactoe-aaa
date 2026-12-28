# Deployment and Troubleshooting Guide - Hive Multi-Game Platform

## ╔═══════════════════════════════════════════════════════════════════════════╗
## ║                    HIVE PLATFORM DEPLOYMENT GUIDE                          ║
## ╚═══════════════════════════════════════════════════════════════════════════╝

### Overview
This guide provides comprehensive instructions for deploying, configuring, and troubleshooting the Hive Multi-Game Platform v2.0 on M5Stack Core2 devices.

---

## 1. System Requirements

### 1.1 Hardware Requirements
```
┌─────────────────────────────────────────────────────────────────────────────┐
│                           REQUIRED HARDWARE                                  │
├─────────────────────────────────────────────────────────────────────────────┤
│ M5Stack Core2 Device             │ Required                                  │
│ ├─ ESP32 Dual-Core Processor     │ 240MHz, 520KB RAM, 16MB Flash           │
│ ├─ 2.8" TFT LCD Touchscreen     │ 320x240 resolution                        │
│ ├─ PSRAM Support                │ 4MB (optional, recommended)              │
│ ├─ Battery                      │ 390mAh LiPo                               │
│ └─ MicroSD Card                 │ 4GB minimum, Class 10                    │
├─────────────────────────────────────────────────────────────────────────────┤
│ Computer for Development        │ Required                                  │
│ ├─ USB Port                     │ For device programming                    │
│ ├─ 2GB+ Free Storage           │ For development tools                     │
│ ├─ 4GB+ RAM                    │ Minimum for compilation                   │
│ └─ Internet Connection          │ For dependencies and updates              │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 1.2 Software Requirements
```
┌─────────────────────────────────────────────────────────────────────────────┐
│                           DEVELOPMENT ENVIRONMENT                           │
├─────────────────────────────────────────────────────────────────────────────┤
│ Operating System                │ Windows 10+, macOS 10.14+, Linux (Ubuntu 18.04+) │
│ Python 3.7+                    │ Required for PlatformIO                     │
│ PlatformIO CLI                  │ Version 6.0+                               │
│ Git                            │ Version 2.25+                              │
│ Arduino IDE (Optional)         │ Version 1.8.19+                            │
├─────────────────────────────────────────────────────────────────────────────┤
│ ESP32 Toolchain                 │ Included with PlatformIO                  │
│ USB Drivers                     │ CP210x or CH340 drivers                     │
│ Serial Terminal                 │ Built-in to PlatformIO                     │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. Quick Start Guide

### 2.1 First-Time Setup
```bash
# 1. Install PlatformIO CLI
pip install platformio

# 2. Clone the repository
git clone https://github.com/your-org/hive-multi-game-platform.git
cd hive-multi-game-platform

# 3. Install dependencies
pio lib install

# 4. Build the firmware
./scripts/build.sh

# 5. Upload to device
./scripts/build.sh --upload --monitor
```

### 2.2 Verify Installation
1. **Power On**: Connect M5Stack Core2 via USB
2. **Check Display**: Hive Platform splash screen should appear
3. **Navigate Menu**: Use touch screen and buttons
4. **Test Games**: Launch a game to verify functionality
5. **Check Settings**: Access system menu for diagnostics

---

## 3. Build System Guide

### 3.1 Build Environments

#### Production Build
```bash
# Production release build
./scripts/build.sh -e m5stack-core2-hive

# Production with package creation
./scripts/build.sh -e m5stack-core2-hive --package
```

#### Development Build
```bash
# Development build with debugging
./scripts/build.sh -e m5stack-core2-dev --upload --monitor

# Verbose build output
./scripts/build.sh -e m5stack-core2-dev --verbose
```

#### Testing Build
```bash
# Run tests
./scripts/build.sh -e m5stack-core2-test --test

# Build with profiling
./scripts/build.sh -e m5stack-core2-profile
```

### 3.2 Build Options Reference
```bash
Usage: ./scripts/build.sh [OPTIONS]

OPTIONS:
  -e, --environment ENV    Build environment
  -c, --clean              Clean build artifacts
  -u, --upload             Upload firmware to device
  -m, --monitor            Start serial monitor
  -v, --verbose            Verbose build output
  -p, --profile            Build with profiling enabled
  -t, --test               Run unit tests
  -r, --package            Create release package
  -h, --help               Show help message

EXAMPLES:
  ./scripts/build.sh                    # Default production build
  ./scripts/build.sh -c -u -m           # Clean, upload, and monitor
  ./scripts/build.sh -e m5stack-core2-dev  # Development build
  ./scripts/build.sh -t -p              # Test and profile
```

---

## 4. Deployment Procedures

### 4.1 Single Device Deployment

#### Method 1: Using Build Script
```bash
# Deploy to connected device
./scripts/build.sh --upload --monitor

# Deploy with automatic device detection
./scripts/build.sh --clean --upload --monitor
```

#### Method 2: Manual PlatformIO Commands
```bash
# Build firmware
pio run --environment m5stack-core2-hive

# Upload to device
pio run --target upload --environment m5stack-core2-hive

# Monitor serial output
pio device monitor --environment m5stack-core2-hive
```

#### Method 3: Arduino IDE
1. Open `platformio.ini` project in Arduino IDE
2. Select M5Stack Core2 board
3. Build and upload via Arduino IDE interface
4. Open Serial Monitor for debugging

### 4.2 Batch Deployment

#### Automated Deployment Script
```bash
#!/bin/bash
# deploy_multiple.sh - Batch deployment script

DEVICES=(
    "/dev/ttyUSB0"
    "/dev/ttyUSB1"
    "/dev/ttyACM0"
    "/dev/ttyACM1"
)

for device in "${DEVICES[@]}"; do
    echo "Deploying to device: $device"
    ./scripts/build.sh --upload-port "$device" --upload
    sleep 2
done
```

#### Factory Flashing Procedure
```bash
# 1. Erase device
esptool.py --port /dev/ttyUSB0 erase_flash

# 2. Flash bootloader
esptool.py --port /dev/ttyUSB0 write_flash 0x1000 bootloader.bin

# 3. Flash partitions
esptool.py --port /dev/ttyUSB0 write_flash 0x8000 partitions.bin

# 4. Flash application
esptool.py --port /dev/ttyUSB0 write_flash 0x10000 firmware.bin

# 5. Flash filesystem (optional)
esptool.py --port /dev/ttyUSB0 write_flash 0x3d0000 spiffs.bin
```

### 4.3 OTA (Over-The-Air) Updates

#### Setup OTA Updates
```bash
# Build with OTA support
./scripts/build.sh -e m5stack-core2-ota

# Initial OTA setup (wired)
./scripts/build.sh --upload

# Subsequent OTA updates
pio run --target upload --upload-port hive-m5stack.local
```

#### WiFi Configuration for OTA
```cpp
// Configure WiFi in platformio.ini
[env:m5stack-core2-ota]
upload_protocol = espota
upload_port = hive-m5stack.local
upload_flags = --port=3232 --auth=hive_password

build_flags =
    -DWIFI_SSID=\"YourWiFiNetwork\"
    -DWIFI_PASSWORD=\"YourWiFiPassword\"
    -DENABLE_OTA_UPDATES=1
```

---

## 5. Configuration Management

### 5.1 System Configuration Files

#### PlatformIO Configuration (`platformio.ini`)
```ini
# Main production configuration
[env:m5stack-core2-hive]
build_flags =
    -DHIVE_PLATFORM_VERSION="2.0.0"
    -DMEMORY_POOL_SIZE=524288
    -DENABLE_PERFORMANCE_MONITORING=1
    -DENABLE_AUTO_SAVE=1
```

#### Game Configuration (`config/games.json`)
```json
{
  "games": {
    "tictactoe-aaa": {
      "enabled": true,
      "priority": 5,
      "difficulty": "medium",
      "theme": "neon"
    },
    "snake-game": {
      "enabled": true,
      "priority": 4,
      "difficulty": "easy"
    }
  },
  "system": {
    "auto_save": true,
    "sound_enabled": true,
    "brightness": 128
  }
}
```

#### User Preferences (`/preferences/user_settings.txt`)
```
# User Configuration
last_game=tictactoe-aaa
sound_volume=75
screen_brightness=120
haptic_feedback=true
auto_save_interval=60
```

### 5.2 Runtime Configuration

#### Access System Menu
1. **Long Press**: Hold Button A for 3 seconds
2. **System Info**: View FPS, memory, battery, temperature
3. **Settings**: Adjust sound, brightness, controls
4. **Game Settings**: Configure individual game preferences

#### Configuration via Serial
```bash
# Connect via serial monitor
pio device monitor

# Send configuration commands
> set brightness 150
> set sound true
> set game tictactoe-aaa difficulty hard
> save_config
> restart
```

---

## 6. Troubleshooting Guide

### 6.1 Common Build Issues

#### Error: "PlatformIO not found"
```bash
# Solution: Install PlatformIO
pip install --upgrade platformio

# Alternative: Use pip3
pip3 install platformio
```

#### Error: "M5Stack library not found"
```bash
# Solution: Install library dependencies
pio lib install m5stack/M5Core2
pio lib update

# Clean and rebuild
./scripts/build.sh --clean
```

#### Error: "Insufficient memory"
```ini
# Solution: Adjust memory configuration in platformio.ini
build_flags =
    -DMEMORY_POOL_SIZE=393216  # Reduce to 384KB
    -DMAX_GAMES=8              # Reduce max games
```

#### Error: "Compilation failed"
```bash
# Solution: Check for syntax errors
pio check --environment m5stack-core2-hive

# Enable verbose output
./scripts/build.sh --verbose

# Check dependencies
pio lib list
```

### 6.2 Device Connection Issues

#### Problem: Device not detected
```
Solutions:
1. Check USB cable (use data cable, not charge-only)
2. Install CP210x or CH340 drivers
3. Try different USB port
4. Check device manager for COM ports
5. Verify device powers on
```

#### Problem: Upload fails
```bash
# Solutions:
# 1. Check baud rate
./scripts/build.sh --upload-speed 115200

# 2. Enter bootloader mode manually
# Hold button while powering on

# 3. Erase and reflash
esptool.py --port /dev/ttyUSB0 erase_flash
./scripts/build.sh --upload

# 4. Try different upload protocol
pio run --upload --upload protocol esptool
```

### 6.3 Runtime Issues

#### Problem: Device crashes or restarts
```
Diagnostic Steps:
1. Check battery level (must be >3.2V)
2. Monitor serial output for error messages
3. Check memory usage in system menu
4. Disable unused games to reduce memory pressure
5. Test with minimal configuration
```

#### Problem: Touch screen not responding
```
Solutions:
1. Calibrate touch screen in system settings
2. Check for debris on screen
3. Restart device
4. Test with button controls instead
5. Update touch driver if available
```

#### Problem: Game performance issues
```
Solutions:
1. Check FPS in system menu (target: 60 FPS)
2. Close unused applications
3. Reduce particle effects in game settings
4. Free up memory by disabling unused games
5. Check battery voltage (low voltage affects performance)
```

### 6.4 Memory Issues

#### Symptoms of Memory Problems
- Random crashes
- Slow performance
- Games not loading
- Menu system lagging

#### Memory Troubleshooting
```cpp
// Check available memory in system code
size_t freeHeap = ESP.getFreeHeap();
size_t minFreeHeap = ESP.getMinFreeHeap();

Serial.printf("Free heap: %d bytes\n", freeHeap);
Serial.printf("Minimum free heap: %d bytes\n", minFreeHeap);

// Check PSRAM if available
size_t freePSRAM = ESP.getFreePsram();
Serial.printf("Free PSRAM: %d bytes\n", freePSRAM);
```

#### Memory Optimization
```ini
# Reduce memory usage in platformio.ini
build_flags =
    -DMEMORY_POOL_SIZE=262144  # 256KB total
    -DENABLE_PARTICLES=0      # Disable particle effects
    -DMAX_GAMES=4             # Reduce maximum games
    -DCACHE_SIZE=65536        # 64KB cache
```

### 6.5 Filesystem Issues

#### Problem: SPIFFS initialization failed
```bash
# Solution: Format filesystem
pio run --target uploadfs

# Or manually format
python -m esptool --port /dev/ttyUSB0 erase_region 0x3d0000 0x20000
```

#### Problem: Game assets not loading
```bash
# Solution: Reupload filesystem
pio run --target buildfs
pio run --target uploadfs

# Check filesystem contents
pio run --target monitor  # Watch startup logs
```

---

## 7. Performance Monitoring

### 7.1 Built-in Performance Metrics

#### Real-time Monitoring
Access via System Menu (Hold Button A for 3 seconds):
- **Current FPS**: Frames per second
- **Average FPS**: 10-second average
- **Memory Usage**: Current memory consumption
- **CPU Usage**: Processor utilization
- **Battery Level**: Current battery voltage
- **Temperature**: Device temperature

#### Serial Monitoring Commands
```bash
# Connect to device serial monitor
pio device monitor

# Send commands for real-time data
> performance
> memory
> fps
> battery
```

### 7.2 Performance Optimization

#### Monitoring FPS
```cpp
// In game loop
unsigned long frameStart = millis();
// ... game logic ...
unsigned long frameTime = millis() - frameStart;
float fps = 1000.0f / frameTime;
Serial.printf("FPS: %.1f\n", fps);
```

#### Memory Usage Tracking
```cpp
// Monitor memory allocation
size_t freeHeapBefore = ESP.getFreeHeap();
// ... allocate memory ...
size_t freeHeapAfter = ESP.getFreeHeap();
size_t allocated = freeHeapBefore - freeHeapAfter;
Serial.printf("Allocated: %d bytes\n", allocated);
```

---

## 8. Debugging Guide

### 8.1 Serial Debug Output

#### Enable Debug Logging
```cpp
// In main.cpp or configuration
#define DEBUG_MODE 1
#define VERBOSE_LOGGING 1

// In code
#ifdef DEBUG_MODE
Serial.println("Debug: Game initializing...");
#endif
```

#### Serial Monitor Setup
```bash
# Start serial monitor with proper settings
pio device monitor --baud 115200 --filter esp32_exception_decoder

# Alternative monitor settings
pio device monitor --filter colorize,esp32_exception_decoder,time
```

### 8.2 Common Debug Scenarios

#### Game Not Loading
```cpp
// Debug game registration
Serial.println("Registering games...");
bool success = RegisterHiveGames();
Serial.printf("Game registration: %s\n", success ? "SUCCESS" : "FAILED");

// Debug memory
size_t freeHeap = ESP.getFreeHeap();
Serial.printf("Free heap before game: %d bytes\n", freeHeap);
```

#### Input Issues
```cpp
// Debug input handling
void handleInput() {
    M5.update();

    if (M5.BtnA.wasPressed()) {
        Serial.println("Button A pressed");
    }

    TouchPoint_t pos = M5.Touch.getPressPoint();
    if (pos.x > 0) {
        Serial.printf("Touch: (%d, %d)\n", pos.x, pos.y);
    }
}
```

#### Rendering Issues
```cpp
// Debug rendering
void render() {
    static int frameCount = 0;
    frameCount++;

    M5.Lcd.fillScreen(TFT_BLACK);

    // Debug info overlay
    M5.Lcd.setCursor(0, 0);
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.printf("Frame: %d, FPS: %.1f", frameCount, getCurrentFPS());

    // Render game content...
}
```

### 8.3 Advanced Debugging

#### Core Dump Analysis
```bash
# Enable core dumps in platformio.ini
build_flags =
    -DCONFIG_ESP32_COREDUMP_ENABLE=1
    -DCONFIG_ESP32_COREDUMP_DATA_FORMAT_ELF=1

# Analyze core dump
python -m esp32_core_dump analyze core.elf
```

#### Memory Leak Detection
```cpp
// Simple memory tracking
size_t totalAllocated = 0;

void* trackedMalloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr) {
        totalAllocated += size;
        Serial.printf("Allocated %d bytes, total: %d\n", size, totalAllocated);
    }
    return ptr;
}

void trackedFree(void* ptr) {
    if (ptr) {
        free(ptr);
        // Note: Track actual freed size if needed
    }
}

// Use tracking macros
#define MALLOC(size) trackedMalloc(size)
#define FREE(ptr) trackedFree(ptr)
```

---

## 9. Maintenance and Updates

### 9.1 Regular Maintenance

#### Weekly Checklist
```bash
# 1. Update dependencies
pio lib update
pio platform update

# 2. Clean build artifacts
./scripts/build.sh --clean

# 3. Run tests
./scripts/build.sh --test

# 4. Check for security updates
pip list --outdated
```

#### Monthly Checklist
```bash
# 1. Full system test
./scripts/build.sh --package --test

# 2. Performance profiling
./scripts/build.sh --profile

# 3. Memory analysis
./scripts/build.sh --verbose 2>&1 | grep -i memory

# 4. Update documentation
# Review and update this guide
```

### 9.2 Update Procedures

#### Firmware Updates
```bash
# 1. Backup current configuration
cp config/games.json config/games.json.backup

# 2. Update source code
git pull origin main

# 3. Build and test
./scripts/build.sh --test

# 4. Deploy to device
./scripts/build.sh --upload --monitor

# 5. Verify functionality
# Test all games and features
```

#### Game Updates
```bash
# 1. Update game code
# Edit game source files

# 2. Increment version
# Update game version in source

# 3. Test game
./scripts/build.sh -e tictactoe-only --upload

# 4. Update full platform
./scripts/build.sh --upload
```

---

## 10. FAQ (Frequently Asked Questions)

### Q: How do I add a new game to the platform?
A: Follow these steps:
1. Create game class implementing IGame interface
2. Add game descriptor to AutoDiscoveryGameRegistry
3. Implement game factory function
4. Update platformio.ini if needed
5. Test with single-game build
6. Rebuild full platform

### Q: Why does my device crash when launching games?
A: Common causes:
- Insufficient memory (try disabling unused games)
- Battery voltage too low (charge device)
- Corrupted filesystem (format and reupload)
- Hardware issue (test with minimal firmware)

### Q: How can I improve game performance?
A: Performance tips:
- Reduce particle effects
- Lower screen brightness
- Disable unused features
- Update to latest firmware
- Check battery level
- Monitor FPS in system menu

### Q: Can I use the platform without touch screen?
A: Yes, all games support button controls:
- Button A: Select/Confirm
- Button B: Back/Cancel
- Button C: System Menu

### Q: How do I reset the device to factory settings?
A: Factory reset procedure:
1. Power off device
2. Hold Button A while powering on
3. Wait for "Factory Reset" message
4. Release Button A
5. Device will reset to defaults

---

## 11. Contact and Support

### 11.1 Technical Support
- **GitHub Issues**: [Project Issues Page](https://github.com/your-org/hive-multi-game-platform/issues)
- **Documentation**: [Project Wiki](https://github.com/your-org/hive-multi-game-platform/wiki)
- **Community Forum**: [Discussion Board](https://github.com/your-org/hive-multi-game-platform/discussions)

### 11.2 Bug Reports
When reporting bugs, please include:
- Device model and firmware version
- Steps to reproduce the issue
- Serial output logs (if available)
- Expected vs actual behavior
- System information (memory, battery level)

### 11.3 Feature Requests
Submit feature requests through:
- GitHub Issues with "enhancement" label
- Community forum discussions
- Direct email to development team

---

## 12. Appendix

### 12.1 Command Reference

#### PlatformIO Commands
```bash
pio run                    # Build firmware
pio run --target upload    # Build and upload
pio run --target clean     # Clean build
pio device monitor         # Serial monitor
pio lib install            # Install library
pio platform update        # Update platform
pio check                  # Code analysis
pio test                   # Run tests
```

#### Build Script Commands
```bash
./scripts/build.sh                    # Default build
./scripts/build.sh --clean            # Clean build
./scripts/build.sh --upload           # Upload to device
./scripts/build.sh --monitor          # Start monitor
./scripts/build.sh --test             # Run tests
./scripts/build.sh --package          # Create package
```

### 12.2 File Structure
```
hive-multi-game-platform/
├── src/
│   ├── main.cpp                    # Main application entry point
│   ├── engine/                     # Game engine modules
│   ├── games/                      # Game implementations
│   ├── menu/                       # Menu system
│   └── build_info.cpp              # Build information
├── include/
│   ├── engine/                     # Engine headers
│   ├── games/                      # Game headers
│   └── build_info.h                # Build information header
├── scripts/
│   ├── build.sh                    # Main build script
│   └── generate_build_info.py      # Build info generator
├── docs/                           # Documentation
├── config/                         # Configuration files
├── .build_cache/                   # Build cache
├── dist/                           # Distribution files
├── platformio.ini                  # PlatformIO configuration
└── README.md                       # Project README
```

### 12.3 Error Codes Reference

#### System Error Codes
```cpp
enum SystemError {
    ERROR_NONE = 0,
    ERROR_ENGINE_INIT_FAILED = 1,
    ERROR_GAME_LOAD_FAILED = 2,
    ERROR_MEMORY_ALLOCATION_FAILED = 3,
    ERROR_SD_CARD_FAILED = 4,
    ERROR_CONFIG_CORRUPT = 5,
    ERROR_HARDWARE_MALFUNCTION = 6,
    ERROR_SYSTEM_CRASH = 7
};
```

#### Game Error Codes
```cpp
enum GameError {
    GAME_ERROR_NONE = 0,
    GAME_ERROR_INIT_FAILED = 1000,
    GAME_ERROR_ASSET_LOAD_FAILED = 1001,
    GAME_ERROR_SAVE_FAILED = 1002,
    GAME_ERROR_INPUT_TIMEOUT = 1003,
    GAME_ERROR_OUT_OF_MEMORY = 1004
};
```

---

*Document Version: 2.0.0*
*Last Updated: December 20, 2024*
*Platform: Hive Multi-Game Platform v2.0*