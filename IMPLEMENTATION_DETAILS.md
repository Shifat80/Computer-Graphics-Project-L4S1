# Implementation Details
## 2D Space Shooter Game — Computer Graphics Project

---

## Table of Contents
1. [Project Overview](#project-overview)
2. [Architecture Overview](#architecture-overview)
3. [Class Descriptions](#class-descriptions)
4. [Game Loop Explanation](#game-loop-explanation)
5. [Collision Detection](#collision-detection)
6. [Rendering Pipeline](#rendering-pipeline)
7. [Keyboard Input](#keyboard-input)
8. [Testing Checklist](#testing-checklist)

---

## Project Overview

This is a 2D top-down space shooter built using **C++** and **OpenGL (FreeGLUT)**. It is designed as a beginner-friendly computer graphics project. The game runs at approximately 60 frames per second using a timer-based loop.

**What the player does:**
- Move their spaceship left and right
- Shoot bullets to destroy falling enemies
- Avoid getting hit to keep health above zero
- Survive as long as possible and score as high as possible

---

## Architecture Overview

The project is written in a single file (`SpaceShooter.cpp`) with the following structure:

```
SpaceShooter.cpp
├── Bullet Class         → Projectile fired by the player
├── Enemy Class          → Falling enemy spaceship
├── Player Class         → User-controlled ship
├── Global Variables     → Score, level, timers, vectors
├── drawText()           → Helper to render text on screen
├── resetGame()          → Resets all state for a new game
├── display()            → OpenGL draw callback (renders every frame)
├── update()             → Timer callback (game logic every ~16ms)
├── Keyboard Callbacks   → keyDown, keyUp, specialDown, specialUp
├── reshape()            → Sets up 2D coordinate system
└── main()               → Initializes GLUT and starts the loop
```

### Data Flow
```
User Input → Keyboard Callback → Global key arrays
                                       ↓
                             update() reads keys
                                       ↓
                          Move player / shoot bullet
                                       ↓
                        Update positions, check collisions
                                       ↓
                       glutPostRedisplay() → display()
```

---

## Class Descriptions

### 1. Bullet Class
**Purpose:** Represents a single bullet fired upward from the player's ship.

**Attributes:**
| Attribute | Type  | Description                          |
|-----------|-------|--------------------------------------|
| `x, y`    | float | Current position on screen           |
| `active`  | bool  | False when off-screen (to be removed)|

**Methods:**
- `update()` — moves bullet up by 8 pixels per frame; deactivates if off-screen
- `draw()` — draws a small yellow rectangle

**Code:**
```cpp
void update() {
    y += 8.0f;                       // Move the bullet up
    if (y > WIN_H) {
        active = false;              // Deactivate when it leaves the screen
    }
}
```

---

### 2. Enemy Class
**Purpose:** Represents an enemy spaceship that falls from the top of the screen.

**Attributes:**
| Attribute | Type  | Description                              |
|-----------|-------|------------------------------------------|
| `x, y`    | float | Current position                         |
| `size`    | float | Visual size and collision radius (18px)  |
| `speed`   | float | Fall speed (randomly 1.5–2.5 px/frame)   |
| `active`  | bool  | False when destroyed or off-screen       |

**Methods:**
- `update()` — moves enemy downward; deactivates if below screen
- `draw()` — draws a red triangle pointing downward
- `hitByBullet(bx, by)` — box (AABB) collision check against a bullet
- `hitPlayer(px, py, pSize)` — circle collision check against the player

**Code:**
```cpp
Enemy(float startX, float startY) : x(startX), y(startY), active(true) {
    size = 18.0f;
    speed = 1.5f + (rand() % 100) / 100.0f;  // Random speed 1.5 to 2.5
}
```

---

### 3. Player Class
**Purpose:** The user-controlled spaceship at the bottom of the screen.

**Attributes:**
| Attribute     | Type  | Description                              |
|---------------|-------|------------------------------------------|
| `x, y`        | float | Position (starts at center bottom)       |
| `size`        | float | Collision radius / visual size (20px)    |
| `health`      | int   | Current HP — starts at 100               |
| `shootTimer`  | int   | Cooldown counter between shots           |

**Methods:**
- `update()` — decrements `shootTimer` each frame
- `moveLeft()` / `moveRight()` — moves 5px per frame, clamped to screen edges
- `shoot(bullets)` — adds a bullet if `shootTimer == 0`, then sets cooldown to 15
- `draw()` — draws a green triangle (body) with a blue circle (cockpit)
- `isAlive()` — returns `true` if `health > 0`

**Movement with boundary check:**
```cpp
void moveLeft() {
    x -= 5.0f;
    if (x < size) x = size;   // Prevent going off the left edge
}
```

**Shooting with cooldown:**
```cpp
void shoot(std::vector<Bullet>& bullets) {
    if (shootTimer == 0) {
        bullets.push_back(Bullet(x, y + size));
        shootTimer = 15;        // Wait 15 frames before next shot
    }
}
```

---

## Game Loop Explanation

GLUT uses a **timer callback** to drive the game. It fires every 16 milliseconds (~60 FPS).

```
main()
  └─ glutTimerFunc(0, update, 0)
         │
         ▼
      update()   ← Called every 16ms
         ├── Read keyboard input → move player
         ├── Move bullets upward
         ├── Remove off-screen bullets
         ├── Spawn new enemy (on timer)
         ├── Move enemies downward
         ├── Remove off-screen enemies
         ├── Check bullet–enemy collisions
         ├── Check enemy–player collisions
         ├── Check level-up condition
         └── glutPostRedisplay() → display()

      display()  ← Called after each update
         ├── glClear() — clear screen to black
         ├── player.draw()
         ├── bullets[i].draw()
         ├── enemies[i].draw()
         ├── Draw HUD (score, level, health text)
         ├── Draw health bar
         └── glutSwapBuffers() — show the frame
```

### Why glutTimerFunc?
Instead of using an idle function (which would run as fast as the CPU allows), `glutTimerFunc(16, update, 0)` schedules the next update exactly 16ms later, giving a consistent ~60 FPS regardless of CPU speed.

---

## Collision Detection

Two different collision methods are used depending on the situation.

### 1. AABB (Box) Collision — Bullet vs Enemy
Used when checking if a bullet hits an enemy. Simple and fast — checks if the bullet point falls inside the enemy's rectangular bounding box.

```cpp
bool hitByBullet(float bx, float by) {
    bool withinX = (bx > x - size && bx < x + size);
    bool withinY = (by > y - size && by < y + size);
    return withinX && withinY;
}
```

| | Advantage |
|---|---|
| AABB | No `sqrt()` needed — very fast |

### 2. Circle Collision — Enemy vs Player
Used when checking if an enemy touches the player. Calculates the distance between the two centers using the **Pythagorean theorem**.

```cpp
bool hitPlayer(float px, float py, float pSize) {
    return sqrt((x - px) * (x - px) + (y - py) * (y - py)) < (size + pSize);
}
```

**Formula:**
```
distance = √( (x1-x2)² + (y1-y2)² )
collision = distance < (radius1 + radius2)
```

---

## Rendering Pipeline

### Coordinate System
OpenGL is set up using `gluOrtho2D(0, 800, 0, 600)`:
```
(0, 600) ─────────────── (800, 600)   ← Top of screen
    │                          │
    │    Game World             │
    │                          │
(0, 0) ──────────────── (800, 0)    ← Bottom of screen
```
- The player starts near the **bottom** (`y = 80`)
- Enemies spawn at the **top** (`y = WIN_H = 600`) and fall downward

### Drawing Order (Back to Front)
Every frame, objects are drawn in this order so they layer correctly:
```
1. glClear()        → Wipe screen black
2. player.draw()    → Green triangle + blue cockpit
3. bullets[i].draw()→ Yellow rectangles
4. enemies[i].draw()→ Red inverted triangles
5. HUD text         → Score, Level, Health number
6. Health bar       → Gray background + colored fill
7. Game Over text   → Shown only when gameState == GAME_OVER
8. glutSwapBuffers()→ Flip buffers to display the frame
```

### OpenGL Primitives Used
| Primitive         | Used For               |
|-------------------|------------------------|
| `GL_TRIANGLES`    | Player ship, enemies   |
| `GL_QUADS`        | Bullets, health bar    |
| `GL_TRIANGLE_FAN` | Cockpit circle         |

---

## Keyboard Input

To achieve **smooth, continuous movement** (holding A to keep moving), the game uses key-state arrays instead of single key events.

```cpp
// Arrays that store which keys are currently held down
bool keys[256] = { false };
bool specialKeys[256] = { false };
```

**On key press:** `keys[key] = true`  
**On key release:** `keys[key] = false`

Every frame in `update()`, the arrays are checked:
```cpp
if (keys['a'] || keys['A'] || specialKeys[GLUT_KEY_LEFT])  player.moveLeft();
if (keys['d'] || keys['D'] || specialKeys[GLUT_KEY_RIGHT]) player.moveRight();
```

**Instant actions** (shoot, restart, quit) are handled directly in the `keyDown` callback — no need to poll these every frame.

---

## Level & Difficulty Progression

The game gets harder as the player scores more points:

```cpp
if (score > level * 200) {
    level++;
    if (spawnRate > 20) {
        spawnRate -= 5;   // Enemies spawn more frequently
    }
}
```

| Level | Score Needed | Spawn Rate (frames) |
|-------|-------------|---------------------|
| 1     | 0           | 60  (~1 enemy/sec)  |
| 2     | 200         | 55                  |
| 3     | 400         | 50                  |
| …     | …            | …                   |
| Max   | Any         | 20 (minimum floor)  |

---

## Object Cleanup

When a bullet or enemy is deactivated (`active = false`), it is removed from its vector. We iterate **backwards** to avoid index shift errors during deletion:

```cpp
for (int i = (int)bullets.size() - 1; i >= 0; i--) {
    if (!bullets[i].active) {
        bullets.erase(bullets.begin() + i);
    }
}
```

---

## Testing Checklist

### Functional
- [ ] Player moves left/right and stays within screen
- [ ] Spacebar fires bullets correctly
- [ ] Bullets travel upward and disappear off-screen
- [ ] Enemies spawn at random x positions from the top
- [ ] Enemies fall down and disappear if not destroyed
- [ ] Bullet hits enemy → both removed, score +10
- [ ] Enemy hits player → enemy removed, health -20
- [ ] Health reaches 0 → Game Over screen appears
- [ ] R key restarts the game correctly
- [ ] ESC key exits the game

### Visual
- [ ] Player drawn as green triangle with blue cockpit
- [ ] Enemies drawn as red inverted triangles
- [ ] Bullets drawn as yellow rectangles
- [ ] Score and Level displayed top-left
- [ ] Health number and bar displayed top-right
- [ ] Health bar changes color (green → yellow → red)
- [ ] "GAME OVER" text appears after death

---

## Conclusion

This project demonstrates the following computer graphics and programming concepts:

| Concept                   | Where Used                        |
|---------------------------|-----------------------------------|
| 2D Rendering              | `glBegin/glEnd`, primitives       |
| Animation                 | Timer callback, position updates  |
| Collision Detection       | AABB (bullets), Circle (player)   |
| Object-Oriented Design    | Bullet, Enemy, Player classes     |
| Game State Management     | `enum GameState { PLAYING, GAME_OVER }` |
| User Input                | Key-state arrays + GLUT callbacks |
| Dynamic Object Management | `std::vector` + safe erase loop   |

---
**Project Status:** Complete ✅
