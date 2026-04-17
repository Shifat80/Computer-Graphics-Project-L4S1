# 2D Space Shooter - Quick Reference Guide

## 🎮 Game Controls
```
┌─────────────────────────────────────────┐
│  A / ←           Move Left              │
│  D / →           Move Right             │
│  SPACEBAR        Shoot Bullet           │
│  R               Restart (Game Over)    │
│  ESC             Exit Game              │
└─────────────────────────────────────────┘
```

## 🎯 Scoring System
```
Enemy Type        Points      Color
──────────────────────────────────────
Type 0 (Basic)      10        Red
Type 1 (Medium)     20        Purple
Type 2 (Advanced)   30        Cyan
```

## ❤️ Health System
```
Starting Health: 100
Damage Per Hit:  20
Max Collisions:  5 before Game Over

Health Bar Colors:
  Green:  > 60 HP
  Yellow: 30-60 HP
  Red:    < 30 HP
```

## 📈 Level Progression
```
Level Up:        Every 200 points
Effect:          Enemies spawn faster
Initial Rate:    60 frames between spawns
Minimum Rate:    20 frames between spawns
Reduction:       -5 frames per level
```

## 🚀 Player Mechanics
```
Movement Speed:     5 pixels/frame
Ship Size:          20 pixels
Shooting Cooldown:  15 frames (~0.25 seconds)
Bullet Speed:       8 pixels/frame
Bullet Size:        3x12 pixels
```

## 👾 Enemy Mechanics
```
Type 0:
  Size:   15 pixels
  Speed:  1.5 pixels/frame
  Points: 10

Type 1:
  Size:   20 pixels
  Speed:  2.0 pixels/frame
  Points: 20

Type 2:
  Size:   25 pixels
  Speed:  2.5 pixels/frame
  Points: 30
```

## 💥 Visual Effects
```
Explosion Particles:
  - 20 particles per enemy destroyed
  - 15 particles per player hit
  - Orange/Red colors
  - Physics-based movement
  - Fade out over time

Background Stars:
  - 100 stars total
  - Varying brightness (0.3 - 1.0)
  - Scrolling speed (0.5 - 1.5)
  - Infinite loop
```

## 🎨 Color Scheme
```
Element             Color (RGB)
────────────────────────────────────────
Player Ship         Green (0, 1, 0)
Player Cockpit      Blue (0, 0.5, 1)
Enemy Type 0        Red (1, 0, 0)
Enemy Type 1        Purple (0.8, 0, 0.8)
Enemy Type 2        Cyan (0, 1, 1)
Bullets             Yellow (1, 1, 0)
Explosions          Orange (1, 0.5, 0)
Stars               White (varies)
Background          Black (0, 0, 0)
UI Text             White (1, 1, 1)
```

## 🏆 Scoring Strategy
```
Beginner Strategy:
  - Focus on survival
  - Shoot continuously
  - Stay in center of screen
  - Avoid risky shots

Advanced Strategy:
  - Target Type 2 enemies (30 pts)
  - Position for multiple hits
  - Use edges for dodging
  - Manage cooldown timing
```

## 📊 Performance Targets
```
Frame Rate:         ~60 FPS
Update Interval:    16ms per frame
Window Size:        800x600 pixels
Coordinate System:  (0,0) to (800,600)
```

## 🔧 Technical Details
```
Programming Language:  C++
Graphics API:          OpenGL 2.0+
Windowing Library:     FreeGLUT
Design Pattern:        Object-Oriented
Memory Management:     STL Vectors (automatic)
Collision Detection:   Distance-based (circles)
```

## 🎯 Game Objectives by Milestone
```
Milestone 1:  Survive 30 seconds
Milestone 2:  Score 100 points
Milestone 3:  Reach Level 2
Milestone 4:  Score 500 points
Milestone 5:  Reach Level 3
Expert Goal:  Score 1000+ points
```

## 🐛 Troubleshooting
```
Problem:          Solution:
────────────────────────────────────────────
Game too fast     Check FPS (should be 60)
Game too slow     Close background programs
Can't shoot       Wait for cooldown
Enemies spawn     This is normal, dodge them
too fast          at higher levels
Low FPS           Reduce particle count or
                  lower screen resolution
```

## 📝 Code Structure Overview
```
SpaceShooter.cpp
├── Star Class          (Background animation)
├── Bullet Class        (Projectile system)
├── Enemy Class         (Enemy AI and types)
├── Particle Class      (Explosion effects)
├── Player Class        (Player control)
├── GameManager Class   (Core game logic)
├── Utility Functions   (Drawing helpers)
└── Main Function       (Initialization)
```

## 🎓 Learning Points
```
Concept                 Location
────────────────────────────────────────────
Game Loop               update() function
Collision Detection     checkCollision() methods
Object Management       GameManager class
User Input              keyboard() callbacks
2D Rendering            draw() methods
Animation               Particle system
State Management        GameState enum
Memory Management       STL vectors
```

## 🚀 Quick Start Commands

### Windows (MinGW):
```batch
g++ SpaceShooter.cpp -o SpaceShooter.exe -lfreeglut -lopengl32 -lglu32
SpaceShooter.exe
```

### Linux:
```bash
g++ SpaceShooter.cpp -o SpaceShooter -lglut -lGLU -lGL
./SpaceShooter
```

### macOS:
```bash
g++ SpaceShooter.cpp -o SpaceShooter -framework OpenGL -framework GLUT
./SpaceShooter
```

### Using Build Scripts:
```bash
# Windows
build.bat

# Linux/macOS
chmod +x build.sh
./build.sh
```

---
**Pro Tip**: Focus on dodging rather than shooting everything. Survival = Higher scores!
