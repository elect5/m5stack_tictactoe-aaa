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
- **Tic-Tac-Toe**: Complete touch-based gameplay with win detection
- **Tetris**: Active gameplay with falling pieces, collision detection, scoring, and speed progression
- **Snake**: Full game with food collection, wrap-around movement, scoring, and speed increase
- **Info Screen**: Platform specifications and system information

### **⚡ Features:**
- Touch gesture controls for Tic-Tac-Toe
- Button-based navigation for all games
- Active gameplay mechanics (Tetris falling blocks, Snake movement)
- Progressive difficulty (speed increases)
- Real-time scoring systems
- Beautiful visual effects and smooth animations
- Professional UI design with clear game boards
- Battery-optimized performance
- Compact firmware (426KB with room for expansion)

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
- **Tic-Tac-Toe**: Touch screen to place X or O marks, Button C to return to menu
- **Tetris**: Button A (Start), Button A/B (Move Right/Left when active), Button C (Menu)
- **Snake**: Button A (Start), Button B (Turn clockwise when active), Button C (Menu)
- **Info**: Button C (Return to menu)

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