# 2D Space Shooter Game - Computer Graphics Project

A complete real-time 2D shooting game built with C++ and OpenGL (FreeGLUT), demonstrating core computer graphics concepts including rendering, transformation, animation, and user interaction.

## 🎮 Game Features

### Core Gameplay
- **Player Control**: Move spaceship left/right using keyboard, shoot bullets
- **Enemy System**: Multiple enemy types with increasing difficulty
- **Collision Detection**: Accurate collision between bullets, enemies, and player
- **Health System**: Player health bar with visual feedback
- **Score System**: Points awarded for destroying enemies
- **Level Progression**: Difficulty increases as player progresses
- **Particle Effects**: Explosion animations on enemy destruction
- **Animated Background**: Scrolling star field for immersion

### Technical Features
- Real-time game loop (~60 FPS)
- Object-oriented design with modular classes
- Dynamic object management (vectors with automatic cleanup)
- Smooth keyboard input handling
- OpenGL 2D rendering with primitive shapes
- Blending and transparency effects
- Responsive UI elements

## 🎯 Game Objective

Control your spaceship, destroy incoming enemies, avoid collisions, and survive as long as possible while earning the highest score!

## 🕹️ Controls

| Key | Action |
|-----|--------|
| **A** or **Left Arrow** | Move spaceship left |
| **D** or **Right Arrow** | Move spaceship right |
| **Spacebar** | Shoot bullet |
| **R** | Restart game (after game over) |
| **ESC** | Exit game |

## 📋 Requirements

### Software Requirements
- C++ Compiler (g++, MinGW, MSVC, etc.)
- OpenGL
- FreeGLUT library
- GLU library

### Operating Systems
- Windows (with MinGW or Visual Studio)
- Linux (with build-essential)
- macOS (with Xcode Command Line Tools)

## 🔧 Installation & Compilation

### Windows (MinGW/Code::Blocks)

#### Install FreeGLUT
1. Download FreeGLUT from: https://www.transmissionzero.co.uk/software/freeglut-devel/
2. Extract and place in C:\freeglut
3. Add C:\freeglut\bin to your PATH

#### Compile
```bash
g++ SpaceShooter.cpp -o SpaceShooter.exe -lfreeglut -lopengl32 -lglu32 -L"C:\freeglut\lib" -I"C:\freeglut\include"
```

#### Using Code::Blocks
1. Create new project: File → New → Project → GLUT Project
2. Replace main.cpp with SpaceShooter.cpp
3. Build and Run (F9)

### Linux

#### Install Dependencies
```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install freeglut3 freeglut3-dev

# Fedora
sudo dnf install freeglut freeglut-devel

# Arch Linux
sudo pacman -S freeglut
```

#### Compile
```bash
g++ SpaceShooter.cpp -o SpaceShooter -lglut -lGLU -lGL
```

#### Run
```bash
./SpaceShooter
```

### macOS

#### Install Dependencies
```bash
# Using Homebrew
brew install freeglut
```

#### Compile
```bash
g++ SpaceShooter.cpp -o SpaceShooter -framework OpenGL -framework GLUT
```

#### Run
```bash
./SpaceShooter
```

## 🏗️ Project Structure

### Classes and Components

#### 1. **Player Class**
- Position and movement control
- Health management
- Shooting mechanism with cooldown
- Collision boundaries

#### 2. **Enemy Class**
- Multiple enemy types (3 types with different attributes)
- Automatic downward movement
- Type-based rendering and scoring
- Collision detection with player

#### 3. **Bullet Class**
- Upward projectile movement
- Collision detection with enemies
- Automatic cleanup when off-screen

#### 4. **Particle Class**
- Explosion effect particles
- Physics-based movement
- Fade-out animation
- Automatic lifetime management

#### 5. **Star Class**
- Scrolling background stars
- Randomized speed and brightness
- Infinite scrolling effect

#### 6. **GameManager Class**
- Central game state management
- Object lifecycle management
- Collision detection system
- Level and difficulty progression
- Score tracking
- UI rendering

### Game Loop Architecture

```
Initialize Game
    ↓
┌─────────────────┐
│   Game Loop     │
│   (~60 FPS)     │
├─────────────────┤
│ Handle Input    │ ← Keyboard events
│ Update State    │ ← Physics, collision, spawning
│ Render Graphics │ ← OpenGL drawing
└─────────────────┘
    ↓
Game Over? → Yes → Show Game Over Screen
    ↓ No
    └→ Continue Loop
```

## 🎨 Computer Graphics Concepts Demonstrated

### 1. **Rendering Primitives**
- GL_POINTS: Star particles
- GL_TRIANGLES: Player spaceship and enemies
- GL_QUADS: UI elements and bullets
- GL_TRIANGLE_FAN: Circular shapes

### 2. **Transformations**
- 2D translation for object movement
- Coordinate system management (gluOrtho2D)

### 3. **Animation**
- Frame-based animation system
- Particle system with physics
- Scrolling background effect

### 4. **Color and Blending**
- RGB color specification
- Alpha blending for transparency effects
- Color-coded game elements

### 5. **User Interaction**
- Real-time keyboard input handling
- Continuous and discrete key events
- Game state management

### 6. **Collision Detection**
- Distance-based collision (circle collision)
- Bounding box collision (AABB)

## 🎮 Gameplay Mechanics

### Enemy Types
1. **Type 0 (Red)**: Basic enemy - 10 points
2. **Type 1 (Purple)**: Medium enemy - 20 points
3. **Type 2 (Cyan)**: Advanced enemy - 30 points

### Difficulty Progression
- Enemy spawn rate increases with level
- Level up every 200 points
- Spawn rate minimum: 20 frames

### Health System
- Starting health: 100
- Damage per collision: 20
- Visual health bar with color feedback:
  - Green: > 60% health
  - Yellow: 30-60% health
  - Red: < 30% health

### Shooting Mechanism
- 15-frame cooldown between shots
- Bullets automatically target upward
- Unlimited ammunition

## 📊 Game Statistics Tracking

- **Score**: Points earned from destroyed enemies
- **Level**: Current difficulty level
- **Health**: Player's remaining health points
- **Frame Count**: Internal timing mechanism

## 🐛 Known Limitations

- Single-threaded design (suitable for educational purposes)
- No sound effects (focus on graphics)
- No texture mapping (uses primitive shapes)
- No save/load functionality

## 🚀 Potential Enhancements

### Gameplay
- Power-ups (shields, rapid fire, health packs)
- Boss battles at certain levels
- Multiple weapon types
- Lives system instead of health bar

### Graphics
- Texture mapping for sprites
- More complex particle effects
- Background parallax scrolling
- Screen shake on impacts

### Technical
- Sound effects and music
- High score persistence
- Menu system
- Pause functionality
- Configuration file for difficulty

## 📝 Code Highlights

### Memory Management
Uses C++ STL vectors with automatic memory management:
```cpp
std::vector<Bullet> bullets;
std::vector<Enemy> enemies;
std::vector<Particle> particles;
```

### Efficient Object Cleanup
```cpp
bullets.erase(
    std::remove_if(bullets.begin(), bullets.end(),
        [](const Bullet& b) { return !b.active; }),
    bullets.end()
);
```

### Smooth Game Loop
```cpp
void update(int value) {
    game.update();
    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // ~60 FPS
}
```

## 🎓 Learning Outcomes

This project demonstrates:
- Game development fundamentals
- Real-time graphics rendering
- Object-oriented programming in C++
- Event-driven programming
- Collision detection algorithms
- State management
- Performance optimization techniques

## 📄 License

This project is created for educational purposes as a Computer Graphics course project.

## 👨‍💻 Development

**Project Type**: Computer Graphics Course Project  
**Language**: C++  
**Graphics Library**: OpenGL with FreeGLUT  
**Architecture**: Object-Oriented Design  
**Code Style**: Modular, well-commented, educational

## 🎯 Project Deliverables

✅ Complete working game with all core requirements  
✅ Real-time game loop implementation  
✅ Player control and shooting mechanics  
✅ Enemy spawning and AI system  
✅ Collision detection system  
✅ Health and score tracking  
✅ Level progression system  
✅ Visual effects (explosions, particles)  
✅ UI elements (HUD, game over screen)  
✅ Well-structured, modular code  
✅ Comprehensive documentation  

## 📸 Game Elements

### Visual Components
- **Player Spaceship**: Green triangle with blue cockpit
- **Enemies**: Red/Purple/Cyan triangles (inverted)
- **Bullets**: Yellow rectangles
- **Stars**: White points with varying brightness
- **Explosions**: Orange/Red particle bursts
- **UI**: Health bar, score counter, level indicator

---

**Enjoy the game and happy coding! 🚀**
