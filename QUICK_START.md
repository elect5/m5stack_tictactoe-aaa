# 🚀 QUICK START GUIDE

## **⚡ GET YOUR M5STACK GAMING PLATFORM RUNNING IN 5 MINUTES**

### **📋 PREREQUISITES**
- M5Stack Core2 device
- USB-C cable
- Computer with internet access

---

## **🔧 STEP 1: INSTALL PLATFORMIO**

### **Option A: VS Code Extension (Recommended)**
1. Install [Visual Studio Code](https://code.visualstudio.com/)
2. Open VS Code Extensions (Ctrl+Shift+X)
3. Search for "**PlatformIO IDE**"
4. Click **Install** on the official PlatformIO extension

### **Option B: Command Line**
```bash
# Install PlatformIO CLI
curl -fsSL https://raw.githubusercontent.com/platformio/platformio-core-installer/master/get-platformio.py -o get-platformio.py
python3 get-platformio.py
export PATH="$PATH:~/.platformio/penv/bin"
```

---

## **📦 STEP 2: GET THE CODE**

```bash
# Clone the repository
git clone https://github.com/elect5/m5stack_tictactoe-aaa.git
cd m5stack_tictactoe-aaa

# Open in VS Code
code .
```

---

## **🔌 STEP 3: BUILD & UPLOAD**

### **VS Code Method:**
1. PlatformIO will automatically detect the project
2. Click the **PlatformIO icon** (antenna) in the status bar
3. Select **m5stack_core2_release** environment
4. Click **Build** (✓ checkmark) → **Upload** (→ arrow)

### **Command Line Method:**
```bash
# Build the project
pio run --environment m5stack_core2_release

# Upload to M5Stack
pio run --target upload --environment m5stack_core2_release
```

---

## **🎮 STEP 4: PLAY!**

1. **Connect M5Stack** via USB-C
2. **Wait for boot** - you'll see "AAA Gaming Platform"
3. **Touch the screen** to enter the menu
4. **Select your game** and enjoy!

---

## **🎯 WHAT YOU GET**

### **✅ Working Games:**
- **Tic-Tac-Toe**: Complete touch-based gameplay with win detection, AI opponent, haptic feedback
- **Tetris**: Active gameplay with falling pieces, collision detection, scoring, speed progression, and visual effects
- **Snake**: Full game with food collection, wrap-around movement, scoring, speed increase, and smooth controls
- **Tilt-Maze**: Physics-based accelerometer maze with procedural generation, tilt controls, and particle effects
- **Info Screen**: Platform specifications and system information

### **⚡ Features:**
- **Advanced Controls**: Touch gestures for Tic-Tac-Toe, accelerometer tilt for Tilt-Maze, buttons for all games
- **Haptic Feedback**: Vibration patterns for all interactions, collisions, wins, and game events
- **RGB LED System**: Dynamic lighting effects, game-specific colors, battery indicators, and ambiance
- **Active Gameplay**: Real-time physics simulation, falling blocks, smooth movement, collision detection
- **Progressive Difficulty**: Speed increases, score tracking, best scores, and adaptive challenges
- **Professional Graphics**: Gradient effects, smooth animations, particle systems, and polished UI
- **Enhanced UI**: Perfect 320x240 alignment for M5Stack Core2, intuitive navigation
- **Battery-Aware Performance**: Power management with low-power modes and efficient rendering
- **Advanced Features**: AI opponents, procedural maze generation, accelerometer calibration

---

## **🔧 TROUBLESHOOTING**

### **❌ Build Fails?**
```bash
# Clean and rebuild
pio run --target clean
pio run --environment m5stack_core2_release
```

### **❌ Upload Fails?**
1. Check USB cable connection
2. Install M5Stack drivers (Windows only)
3. Try different USB port
4. Press and hold M5Stack reset button during upload

### **❌ Screen Not Working?**
1. Wait 10 seconds after power-on
2. Touch screen to wake from sleep
3. Check M5Stack power (press Power button)
4. Re-upload firmware if needed

---

## **🎮 CONTROLS**

### **Menu Navigation:**
- **Touch**: Select games and options
- **Button C**: Return to menu (in-game)
- **Button A/B**: Game-specific actions

### **Game Controls:**
- **Menu Navigation**: Button A (Select), Button B (Navigate Up), Button C (Back)
- **Tic-Tac-Toe**: Touch screen to place marks, haptic feedback on touches, Button C (Menu)
- **Tetris**: Button A (Start/Move Right), Button B (Rotate), Button C (Menu)
- **Snake**: Button A (Start), Button B (Turn clockwise), smooth directional controls, Button C (Menu)
- **Tilt-Maze**: Tilt device to move ball (physics-based), Button C (Menu/Reset), haptic feedback on walls
- **Info**: Button C (Return to menu)

### **Special Features:**
- **Haptic Patterns**: Different vibrations for wins, losses, collisions, and menu navigation
- **LED Feedback**: Game-specific colors, battery indicators, celebration effects
- **Tilt Controls**: Calibrated accelerometer response for precise maze navigation
- **Touch Integration**: Responsive touch grid with visual and haptic confirmation

---

## **📱 NEXT STEPS**

### **🎮 Explore Features:**
- Try different games and modes
- Experiment with touch controls
- Check performance monitoring (FPS display)
- Enjoy smooth 60 FPS gameplay!

### **🛠️ Development:**
- Read the `RELEASE_NOTES.md` for detailed information
- Explore the `src/` directory to see the architecture
- Check `docs/` for technical documentation
- Modify games and add your own features!

---

## **🆘 NEED HELP?**

1. **Check GitHub Issues**: https://github.com/elect5/m5stack_tictactoe-aaa/issues
2. **Review Documentation**: See `RELEASE_NOTES.md` and `docs/` folder
3. **PlatformIO Support**: https://community.platformio.org/
4. **M5Stack Community**: https://forum.m5stack.com/

---

## **🎉 ENJOY YOUR AAA GAMING PLATFORM!**

You now have a professional-quality multi-game system running on your M5Stack Core2! The platform demonstrates advanced embedded game development with smooth performance, beautiful graphics, and engaging gameplay.

**Happy Gaming! 🎮✨**