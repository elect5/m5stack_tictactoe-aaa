Product Requirement Document: High-Fidelity Tilt Maze Implementation for M5Stack Core2
1. Executive Summary and Strategic Alignment
The "Tilt Maze" project represents a comprehensive engineering effort to develop a reference-quality dexterity game for the M5Stack Core2 development platform. This Product Requirement Document (PRD) serves as the definitive blueprint for coding agents and embedded systems engineers, outlining the architectural, physical, and graphical specifications required to deliver a fluid, high-performance gaming experience. The objective extends beyond simple entertainment; the project is designed to validate the capabilities of the ESP32-D0WDQ6-V3 microcontroller when subjected to the rigors of real-time physics simulation and high-framerate rendering.1
Critically, this development effort marks a strategic pivot away from legacy hardware-specific libraries toward the modernized M5Unified framework. This transition addresses the fragmentation issues inherent in the M5Stack ecosystem, where distinct libraries for the Core2, StickC, and Atom previously created maintenance silos.2 By utilizing M5Unified, this application will ensure forward compatibility with hardware revisions, such as the Core2 v1.1, and standardized access to power management (AXP192/AXP2101) and Inertial Measurement Units (IMU).4
The implementation plan dictates a move away from interpreted languages like MicroPython, which, while accessible, incur a performance penalty of approximately 50x compared to compiled C++ in real-time tracking scenarios.5 For a physics-based application requiring consistent loop times and deterministic collision resolution, C++ provides the necessary low-level memory control and execution speed.1 This document details the construction of a custom physics engine using fixed-timestep accumulation, a double-buffered rendering pipeline via M5GFX, and a robust sensor fusion layer for the internal IMU.
2. Hardware Landscape and Technical Constraints
2.1 The M5Stack Core2 Compute Environment
The M5Stack Core2 acts as the host platform, offering a highly integrated environment centered around the ESP32 chipset. Understanding the specific limitations and capabilities of this hardware is the prerequisite for all architectural decisions made in this document.

Component
Specification
Implication for Game Engine
SoC
ESP32-D0WDQ6-V3
Dual-core 240MHz Xtensa LX6. Allows separation of Physics (Core 1) and System/WiFi (Core 0) tasks.
SRAM
520 KB
Limited internal memory. Stack and frequent heap allocations must be minimized to prevent fragmentation.
PSRAM
8 MB
Critical for framebuffers. A 320x240 16-bit sprite requires ~153KB. These must reside here.7
Display
ILI9342C (320x240)
Interfaced via SPI. Bandwidth constrained. Requires Direct Memory Access (DMA) to maintain >30 FPS.
IMU
MPU6886 / SH200Q
6-Axis motion tracking. Requires calibration offset handling due to manufacturing variances.8
PMIC
AXP192
Manages power rails. Software must actively "keep alive" the device to prevent auto-shutdown.9
Input
Capacitive Touch
Used for menu navigation. Less responsive than physical buttons for twitch gameplay.
Audio
I2S Speaker & Amp
Supports generated tones and raw PCM data. Requires buffer management to prevent audio glitches.10
Haptics
Linear Vibration Motor
Key feedback mechanism. Controlled via voltage regulation on the PMIC LDO rail.11

The Core2's architecture necessitates a strict memory management strategy. While 8MB of PSRAM appears plentiful, access speeds to PSRAM are significantly slower than internal SRAM. Therefore, the game engine's "hot paths"—specifically the collision detection and physics integration loops—must operate within the instruction cache and utilize data structures stored in SRAM, while the large graphical framebuffers are relegated to PSRAM.7
2.2 The Shift to M5Unified
Legacy development on the M5Stack platform often relied on device-specific headers (e.g., M5Core2.h). However, recent analysis confirms that M5Core2 is deprecated in favor of M5Unified, which provides a hardware abstraction layer capable of detecting the specific board variant at runtime.3
This migration impacts the development roadmap in several ways:
IMU abstraction: M5Unified wraps the underlying sensor drivers (MPU6886 vs. SH200Q), allowing the code to call M5.Imu.getAccelData() without needing to query the WhoAmI register manually.8
Power Management: The library unifies control over the AXP192, simplifying the code required to enable the vibration motor and manage battery charging levels.9
Display Driver: It automatically initializes M5GFX with the correct pin definitions for the ILI9342C, ensuring that DMA channels are correctly configured for high-speed transfers.13
3. Software Architecture and Design Patterns
3.1 Architectural Overview
The complexity of a physics-based game requires a structured approach to separate concerns. A monolithic loop() function typically results in unmaintainable code and timing issues. Instead, this project will employ a simplified Game Loop Pattern combined with a Manager/System architecture.
The core systems are:
GameKernel: The central orchestrator. It owns the main loop, manages the transition between application states (Menu, Gameplay, Paused, GameOver), and handles the high-level timing accumulation.14
PhysicsSystem: A pure mathematical engine. It knows nothing about the display or the hardware. It accepts a time step ($dt$) and a state vector (positions, velocities), applies forces, and returns the new state.
RenderSystem: Responsible for visualizing the state. It owns the M5GFX sprite objects and handles the coordinate transformation from "World Space" (meters) to "Screen Space" (pixels).
InputSystem: The interface to the hardware. It polls the M5.Imu, applies signal processing filters, and normalizes the input into a generic control vector.
3.2 The Game Loop: Fixed Timestep with Accumulator
One of the most critical requirements for a physics game is determinism. If the simulation runs at the speed of the rendering loop (variable timestep), the physics will behave differently depending on the complexity of the scene. A ball might pass through a wall at 15 FPS that it bounces off at 60 FPS (tunneling). To solve this, the application must implement a Fixed Timestep Accumulator.15
The concept involves decoupling the rendering time from the simulation time. The simulation advances in fixed discrete steps (e.g., $dt = 10ms$), while the renderer draws whatever state is available, potentially interpolating between two physics states for smoothness.
Algorithm Implementation:
Accumulation: At the start of a frame, the elapsed wall-clock time (millis() - lastTime) is added to an accumulator variable.
Integration: A while loop runs as long as accumulator >= physics_step. Inside this loop, the physics engine advances by exactly physics_step, and physics_step is subtracted from the accumulator.
Rendering: Once the accumulator is drained (contains less than one physics step), the renderer draws the scene.
Interpolation (Optional): For ultra-smooth motion, the renderer can use the remaining time in the accumulator to interpolate the ball's position between the current physics state and the previous state.
This pattern ensures that the physics engine is stable and consistent, even if the ESP32 performs background WiFi tasks that momentarily delay the main loop.16
3.3 Memory Management and C++ Standards
The project will utilize C++17 standards to leverage modern language features that improve safety and readability without sacrificing performance.
constexpr: Used for all physics constants (gravity, friction coefficients, world bounds) to ensure they are computed at compile time, saving runtime cycles.
std::array or std::vector: Used for storing level data (walls). std::vector is permissible here because level loading happens only once per state transition, minimizing heap fragmentation risks. During the gameplay loop, no dynamic allocation is permitted.
PSRAM Allocation: Large buffers, specifically the M5GFX Sprites, must be explicitly allocated in PSRAM. The M5GFX library handles this automatically when creating sprites larger than the available SRAM, but the developer must ensure psramInit() is called (handled by M5.begin() config).7
4. The Physics Engine: Mathematical Specification
The Physics System is the heart of the "Tilt Maze." It simulates a physical world where a ball (circle) interacts with walls (rectangles) under the influence of gravity (controlled by device tilt).
4.1 Coordinate Space and Units
To maintain precision, the physics engine will operate in a floating-point World Space distinct from the integer-based Screen Space.
World Space: A Cartesian coordinate system where 1 unit $\approx$ 1 pixel. The arena spans from $(0.0, 0.0)$ to $(320.0, 240.0)$.
Data Structure: A custom Vec2 struct is required. While libraries like Box2D exist, they are overly heavy for this specific use case. A lightweight, custom implementation ensures minimal overhead.
Vec2 Definition:
The Vec2 struct must support basic vector operations: addition, subtraction, scalar multiplication, dot product, and magnitude calculation. All components must use float (32-bit single precision), as the ESP32's FPU is optimized for single-precision arithmetic. Double precision (double) would introduce unnecessary software emulation overhead.
4.2 Integration Method
The engine will employ Semi-Implicit Euler Integration (also known as Symplectic Euler). This method is superior to explicit Euler for preserving energy in oscillatory systems (like a ball bouncing) and is computationally cheaper than Runge-Kutta (RK4).
The integration steps per physics update ($dt$):
Force Calculation: Calculate the acceleration vector $\vec{a}$ based on the gravity vector $\vec{g}$ (from IMU) and friction.

$$\vec{a} = \vec{g} - (\vec{v} \times \mu)$$

(Where $\mu$ is a friction coefficient, approximating rolling resistance).
Velocity Update: Update velocity using the new acceleration.

$$\vec{v}_{t+1} = \vec{v}_t + \vec{a} \times dt$$
Position Update: Update position using the new velocity.

$$\vec{p}_{t+1} = \vec{p}_t + \vec{v}_{t+1} \times dt$$
4.3 Collision Detection: Circle vs. AABB
The maze comprises static walls defined as Axis-Aligned Bounding Boxes (AABB) and a dynamic ball defined as a Circle. The collision detection must identify if a collision occurred and where to resolve it.
The Clamped-Point Algorithm:
To determine collision between a Circle (Center $C$, Radius $R$) and a Rectangle (Min $B_{min}$, Max $B_{max}$):
Find the point $P$ on the rectangle that is closest to the circle's center. This is done by clamping the circle's center coordinates to the rectangle's bounds.18
$$P_x = \max(B_{min}.x, \min(C_x, B_{max}.x))$$
$$P_y = \max(B_{min}.y, \min(C_y, B_{max}.y))$$
Calculate the distance vector $\vec{d}$ between the circle center $C$ and the closest point $P$.

$$\vec{d} = C - P$$
Compare the squared magnitude of $\vec{d}$ to the squared radius. Using squared values avoids a computationally expensive square root operation (sqrt).

$$\text{if } (d_x^2 + d_y^2) < R^2 \rightarrow \text{Collision Detected}$$
4.4 Collision Resolution (Impulse Response)
Upon detecting a collision, the system must resolve the penetration and bounce the ball.
Penetration Resolution: The ball is moved along the collision normal vector so it no longer overlaps the wall. This prevents the ball from getting "stuck" inside geometry.

$$\vec{p}_{corrected} = P + \text{normalize}(\vec{d}) \times R$$
Velocity Reflection: The velocity vector is reflected across the collision normal $\vec{n}$.

$$\vec{v}_{new} = \vec{v}_{old} - 2(\vec{v}_{old} \cdot \vec{n}) \vec{n}$$
Restitution: To simulate energy loss (inelastic collision), the reflected velocity is multiplied by a coefficient of restitution ($e$), typically between 0.5 (dull thud) and 0.8 (bouncy).

$$\vec{v}_{final} = \vec{v}_{new} \times e$$
4.5 Addressing Tunneling
High-speed objects can pass completely through thin walls in a single time step if the step is too large ("tunneling"). While the Fixed Timestep mitigates this by keeping $dt$ small, extreme velocities can still cause issues. The implementation will utilize sub-stepping: if the ball's velocity magnitude exceeds the radius per time step, the integrator divides the step into smaller substeps solely for that frame.20
5. Graphics and Rendering Pipeline
Visualizing the simulation requires a rendering pipeline that balances the ESP32's throughput against the aesthetic requirements of a smooth game. The ILI9342C display controller operates over SPI, which is a significant bottleneck compared to parallel interfaces.
5.1 The M5GFX Library and DMA
The project leverages M5GFX, a highly optimized graphics library included with M5Unified. M5GFX supports Direct Memory Access (DMA), allowing the ESP32 to push pixel data to the display without blocking the CPU, freeing up cycles for physics calculations.7
Sprite-Based Double Buffering:
To prevent screen tearing and flickering—common issues where the screen updates while being drawn—the engine will use a Sprite-based Double Buffering strategy.21
The Canvas Sprite: A full-screen M5Canvas (320x240) is allocated in PSRAM.
Drawing Process:
Clear: The canvas is not cleared to black every frame (which is slow). Instead, the background image (the maze floor) is pushed to the canvas.
Draw Entities: The ball and UI elements are drawn on top of the background within the canvas memory.
Push: The completed canvas is pushed to the display in a single transaction canvas.pushSprite(0,0).
Optimization - Dirty Rectangles:
If profiling indicates the full-screen push (320x240 pixels) drops the framerate below 30 FPS, a "Dirty Rectangle" optimization will be implemented. This involves tracking the bounding box of the ball in the previous frame and the current frame, and only redrawing those specific regions. However, given the ESP32's SPI speed (up to 40-80MHz), full-screen updates are generally viable for simple 2D games.22
5.2 Asset Management
The visual style will rely on procedural drawing rather than bitmaps to save flash space and allow dynamic scaling.
Maze Walls: Drawn as filled rectangles (fillRoundRect) with a border to give a pseudo-3D effect.
The Ball: Drawn as an anti-aliased circle. M5GFX handles anti-aliasing on geometric primitives better than standard Arduino GFX libraries.
Color Palette: Constants will be defined for WALL_COLOR, FLOOR_COLOR, BALL_COLOR, and TARGET_COLOR using 16-bit RGB565 format (e.g., 0xFD20 for Orange).
6. Input, Sensor Fusion, and Feedback Systems
The "Tilt Maze" relies entirely on the player's physical manipulation of the device. This requires a robust interface between the noisy analog world of the IMU and the digital logic of the game.
6.1 IMU Signal Processing
The M5Stack Core2 contains either an MPU6886 or SH200Q 6-axis IMU. The M5Unified library abstracts these differences.8 The game requires the gravity vector to determine tilt.
Data Acquisition:
The system will query M5.Imu.getAccelData(&ax, &ay, &az).23 The raw values typically range from -1.0 to +1.0 Gs.
Horizontal Tilt (X-axis): Corresponds to screen X-axis force.
Vertical Tilt (Y-axis): Corresponds to screen Y-axis force.
Noise Filtering:
Raw accelerometer data fluctuates due to sensor noise and hand tremors. A Low-Pass Filter (Exponential Moving Average) is mandatory to smooth the movement of the ball.


$$A_{smoothed} = \alpha \times A_{raw} + (1 - \alpha) \times A_{previous}$$

A smoothing factor ($\alpha$) of 0.1 to 0.2 provides a good balance between responsiveness and smoothness.
Calibration:
Users rarely hold the device perfectly flat. A calibration routine is essential.24
Mechanism: When the user presses a specific button (e.g., Button A) in the menu, the system samples the current accelerometer readings for 1 second, averages them, and stores the result as offset_x and offset_y.
Application: During gameplay, the physics engine uses $(A_{raw} - \text{offset})$ as the driving force.
6.2 Haptic Feedback Implementation
The Core2 features a linear vibration motor controlled by the power management IC. Haptic feedback enhances the perception of physical interaction.
Trigger: The physics engine triggers an event upon collision detection.
Actuation: The M5.Power.setVibration(intensity) function is used.11
Profile: A collision necessitates a sharp, distinct "thud." The motor should be driven at high intensity (e.g., 200/255) for a very short duration (40-50ms) and then immediately turned off. Leaving the motor on for too long creates a "buzzing" sensation rather than an impact sensation.
6.3 Audio Feedback
Audio will be generated using the internal speaker via M5.Speaker.
Tone Generation: The M5.Speaker.tone(frequency, duration) function allows for simple beep effects.10
Sound Design:
Wall Hit: A short, low-frequency tone (e.g., 200Hz for 50ms) combined with the vibration.
Win: A sequence of rising tones (Arpeggio).
UI: High-pitched blips (1000Hz for 20ms) for menu selection.
7. Power Management and System Stability
Embedded games run on battery power, requiring careful management of energy resources. The AXP192 PMIC on the Core2 is a complex component that controls all voltage rails.
7.1 Keep-Alive Logic
The M5Stack Core2 has an auto-shutdown feature to preserve battery. If the device is idle (no button presses), it may turn off. Since the game is controlled via tilt (which doesn't register as a button press), the software must explicitly reset the power-off timer or disable the feature during gameplay.2
Implementation: M5.Power.setPowerLed(true) can be used as a keep-alive signal, or more formally, the code should periodically call M5.update() which handles the housekeeping of button states and system timers.
7.2 Battery Monitoring
To prevent abrupt shutdowns during a game, the UI must display the battery status.
Data Source: M5.Power.getBatteryLevel() returns a percentage (0-100).25
Update Frequency: Polling the battery voltage via I2C is a slow operation compared to CPU arithmetic. It should not be done every frame. A timer should trigger a battery update every 5 to 10 seconds.
7.3 Data Persistence (NVS)
The game requires saving the calibration offsets and high scores. The ESP32's Non-Volatile Storage (NVS) partition is the standard location for this.
Library: The standard Arduino Preferences library is recommended over raw NVS API for ease of use.
Storage Strategy:
calibration: namespace. keys: accel_x (float), accel_y (float).
game_data: namespace. keys: high_score (int).
M5Unified Integration: While M5.Imu has saveOffsetToNVS, utilizing the generic Preferences library offers more granular control over what is saved and allows extending the save file to include game-specific data like scores.26
8. Detailed Implementation Plan and Task Breakdown
The following roadmap decomposes the project into five distinct phases, designed to be executed sequentially by a coding agent or engineering team.
Phase 1: Foundation and Hardware Verification
Objective: Establish a stable build environment and verify all hardware subsystems.
** Project Initialization:**
Create a PlatformIO project for board m5stack-core2.
Configure platformio.ini with lib_deps = m5stack/M5Unified, m5stack/M5GFX.
Set monitor speed to 115200.
** "Hello World" Graphic Test:**
Initialize M5.begin() with config.internal_imu = true; config.output_power = true;.
Initialize M5.Display.
Implement a loop that cycles the screen red, green, and blue to verify the display driver.
** IMU Data Stream:**
Write a test utility that prints M5.Imu.getAccelData values to the Serial Plotter.
Verify that tilting the device left/right/up/down changes the X/Y values as expected.
Phase 2: The Core Systems (Physics & Input)
Objective: Implement the mathematical simulation and control loops.
** Vector Mathematics Library:**
Implement struct Vec2 with operator overloads (+, -, *, +=, dot, mag).
** Input Manager:**
Create InputManager class.
Implement the Low-Pass Filter (EMA) on accelerometer data.
Implement Preferences loading/saving for calibration offsets.
** Physics Engine Prototype:**
Create PhysicsWorld class.
Implement the integration loop (Euler).
Create a "bounding box" of walls around the screen edges (0,0 to 320,240).
Implement the Circle-AABB collision detection and resolution logic.
Phase 3: The Rendering Pipeline
Objective: Visualize the physics simulation smoothly.
** Sprite Management:**
Create RenderSystem class.
Initialize an M5Canvas sprite (320x240) in PSRAM.
** Draw Routines:**
Implement drawMaze(std::vector<Wall>) (draws to the sprite).
Implement drawBall(Vec2 pos) (draws to the sprite).
Implement the pushSprite call to transfer the frame to the LCD.
** Game Loop Integration:**
Connect the Input, Physics, and Render systems using the Fixed Timestep Accumulator pattern described in Section 3.2.
Phase 4: Gameplay Logic and Feedback
Objective: Turn the simulation into a game.
** Level Design:**
Define a data structure for a Level (Start position, Goal region, Vector of Walls).
Hardcode "Level 1" with a simple maze layout.
** Win/Loss States:**
Implement logic to detect if the ball is inside the Goal region.
Implement a timer (using millis()).
** Haptic & Audio Integration:**
Hook into the collision event in PhysicsWorld.
Trigger M5.Power.setVibration and M5.Speaker.tone on impact.
Phase 5: Polish and Optimization
Objective: Finalize the user experience.
** Menu System:**
Create a simple Title Screen ("Tilt Maze - Press A to Start").
Implement the Calibration UI in the menu.
** HUD:**
Overlay a Timer and Battery Indicator on the gameplay screen.
** Performance Profiling:**
Measure the time taken for physics.update() and renderer.draw().
Optimize sprite drawing if frame drops are observed.
9. Appendix: Technical Reference Data
9.1 Essential API Mappings (M5Unified)

Function
Signature
Purpose
Reference
Initialize
M5.begin(config)
Starts all subsystems based on config struct.
27
Accelerometer
M5.Imu.getAccelData(&x, &y, &z)
Retreives G-force. Returns void.
23
Vibration
M5.Power.setVibration(level)
Sets motor intensity (0-255).
11
Speaker
M5.Speaker.tone(freq, ms)
Plays a square wave tone.
10
Battery
M5.Power.getBatteryLevel()
Returns int 0-100.
25
Button
M5.BtnA.wasPressed()
Checks button state.
2

9.2 Physics Constants
Constant
Value
Description
GRAVITY_SCALE
500.0f
Scaling factor to convert Gs to pixels/sec².
FRICTION
0.98f
Multiplier applied to velocity per second (Damping).
RESTITUTION
0.6f
Bounciness of the ball (0.0 = no bounce, 1.0 = full bounce).
TIMESTEP
0.01f
10ms fixed physics step (100 Hz).
SUBSTEPS
4
Max subdivisions to prevent tunneling at high speeds.

10. Conclusion
This Product Requirement Document provides an exhaustive specification for the "Tilt Maze" on M5Stack Core2. By leveraging the modern M5Unified library, utilizing PSRAM for high-performance graphics, and implementing a rigorous fixed-timestep physics engine, the resulting software will serve as a definitive example of high-quality embedded game development. The separation of concerns between input, physics, and rendering ensures the codebase remains maintainable, while the attention to hardware-specific details—such as DMA transfers and PMIC management—guarantees a professional user experience. The coding agent is now authorized to proceed with Phase 1 of the implementation plan.
Works cited
Performance Evaluation of C/C++, MicroPython, Rust and TinyGo Programming Languages on ESP32 Microcontroller - MDPI, accessed December 7, 2025, https://www.mdpi.com/2079-9292/12/1/143
m5stack/M5Unified: Unified library for M5Stack series - GitHub, accessed December 7, 2025, https://github.com/m5stack/M5Unified
Which is more current, M5Unified of M5Core2? - M5Stack Community, accessed December 7, 2025, https://community.m5stack.com/topic/6538/which-is-more-current-m5unified-of-m5core2
Everything You Need to Know About M5Stack Core2 - OpenELAB Technology Ltd., accessed December 7, 2025, https://openelab.io/blogs/learn/everything-you-need-to-know-about-m5stack-core2
C++ vs MicroPython: Measuring Real-Time Precision in a Low-Latency Tracking System | by Okan Namdar | Nov, 2025 | Medium, accessed December 7, 2025, https://medium.com/@okannamdar/c-vs-micropython-measuring-real-time-precision-in-a-low-latency-tracking-system-e23fbb2f905d
Micropython or C++? : r/raspberrypipico - Reddit, accessed December 7, 2025, https://www.reddit.com/r/raspberrypipico/comments/xyv5jb/micropython_or_c/
M5Stack/examples/Advanced/Display/Sprite/Sprite_drawPixel/Sprite_drawPixel.ino at master - GitHub, accessed December 7, 2025, https://github.com/m5stack/M5Stack/blob/master/examples/Advanced/Display/Sprite/Sprite_drawPixel/Sprite_drawPixel.ino
M5StickC/src/IMU.cpp at master - GitHub, accessed December 7, 2025, https://github.com/m5stack/M5StickC/blob/master/src/IMU.cpp
M5Unified/src/utility/Power_Class.cpp at master - GitHub, accessed December 7, 2025, https://github.com/m5stack/M5Unified/blob/master/src/utility/Power_Class.cpp
Atom EchoS3R Speaker - m5-docs, accessed December 7, 2025, https://docs.m5stack.com/en/arduino/atom_echos3r/speaker
Core2 Vibration - m5-docs, accessed December 7, 2025, https://docs.m5stack.com/en/arduino/m5core2/vibration
Migrating to M5Unified - m5-docs, accessed December 7, 2025, https://docs.m5stack.com/en/arduino/m5unified/migration
M5GFX Media Player (JPG/PNG/BMP/GIF) - Hackster.io, accessed December 7, 2025, https://www.hackster.io/tommyho/m5gfx-media-player-jpg-png-bmp-gif-ab76a9
Game Loop · Sequencing Patterns, accessed December 7, 2025, https://gameprogrammingpatterns.com/game-loop.html
Fixed timestep loop in C++ - Stack Overflow, accessed December 7, 2025, https://stackoverflow.com/questions/10476485/fixed-timestep-loop-in-c
Accurate game loop in C++ - Piotr Sperka Blog, accessed December 7, 2025, https://blog.sperka.pl/en/2022/07/exact-petla-games-in-c/
Simulated time in a game loop using c++ - opengl - Stack Overflow, accessed December 7, 2025, https://stackoverflow.com/questions/1823927/simulated-time-in-a-game-loop-using-c
Circle/Rectangle - Collision Detection - Jeff Thompson, accessed December 7, 2025, https://www.jeffreythompson.org/collision-detection/circle-rect.php
AABB vs Circle collision in custom physics engine - Stack Overflow, accessed December 7, 2025, https://stackoverflow.com/questions/49036609/aabb-vs-circle-collision-in-custom-physics-engine
2D Rectangle/Circle Continuous Collision Detection - Game Development Stack Exchange, accessed December 7, 2025, https://gamedev.stackexchange.com/questions/65814/2d-rectangle-circle-continuous-collision-detection
ESP32 with a 4.0" flickering menu - Programming - Arduino Forum, accessed December 7, 2025, https://forum.arduino.cc/t/esp32-with-a-4-0-flickering-menu/1416737
How to improve UI speed to remove flickering / tearing on my display. DMA and two buffers?, accessed December 7, 2025, https://forum.lvgl.io/t/how-to-improve-ui-speed-to-remove-flickering-tearing-on-my-display-dma-and-two-buffers/17439
StickC IMU - m5-docs, accessed December 7, 2025, https://docs.m5stack.com/en/arduino/m5stickc/imu
IMU Smoothing/Calibration - Programming - Arduino Forum, accessed December 7, 2025, https://forum.arduino.cc/t/imu-smoothing-calibration/692205
Paper Battery Status - m5-docs, accessed December 7, 2025, https://docs.m5stack.com/en/arduino/m5paper/battery
M5Unified IMU Class - m5-docs, accessed December 7, 2025, https://docs.m5stack.com/en/arduino/m5unified/imu_class
M5Unified IMU Class, accessed December 7, 2025, https://m5stack.oss-cn-shenzhen.aliyuncs.com/resource/docs/static/pdf/static/en/arduino/m5unified/imu_class.pdf
