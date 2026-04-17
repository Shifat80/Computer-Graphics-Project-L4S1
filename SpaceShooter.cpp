/*
 * 2D Space Shooter Game
 * University Computer Graphics Project
 * Built with C++ and OpenGL (FreeGLUT)
 *
 * Controls:
 *   A/D or Arrow Keys → Move ship
 *   Spacebar          → Shoot
 *   R                 → Restart (after game over)
 *   ESC               → Exit
 */

#include <GL/glut.h>       // OpenGL + window/input handling
#include <vector>          // Dynamic arrays for the game objects
#include <cmath>           // Math functions (sqrt, cos, sin)
#include <cstdlib>         // Random functions (rand, srand)
#include <ctime>           // Time for random seed seeding
#include <string>          // String handling for the UI text

const int WIN_W = 800;     // Window width in pixels
const int WIN_H = 600;     // Window height in pixels

// Game state: either playing or game over
enum GameState { PLAYING, GAME_OVER };
GameState gameState = PLAYING;

// Arrays track held-down keys to ensure perfectly smooth player movement
bool keys[256] = { false };
bool specialKeys[256] = { false };

// ================================================================
//                       BULLET CLASS
// ================================================================
class Bullet {
public:
    float x, y;
    bool active;

    Bullet(float startX, float startY) : x(startX), y(startY), active(true) {}

    void update() {
        y += 8.0f;                       // Move the bullet up
        
        // Deactivate it so it gets safely removed when it travels out of bounds
        if (y > WIN_H) {
            active = false;   
        }
    }

    void draw() {
        glColor3f(1.0f, 1.0f, 0.0f);    // Set color to Yellow
        
        glBegin(GL_QUADS);
            glVertex2f(x - 2, y);      
            glVertex2f(x + 2, y);
            glVertex2f(x + 2, y + 10); 
            glVertex2f(x - 2, y + 10);
        glEnd();
    }
};

// ================================================================
//                       ENEMY CLASS
// ================================================================
class Enemy {
public:
    float x, y, size, speed;
    bool active;

    Enemy(float startX, float startY) : x(startX), y(startY), active(true) {
        size = 18.0f;
        speed = 1.5f + (rand() % 100) / 100.0f;  
    }

    void update() {
        y -= speed;                          // Fall down slowly
        
        // Remove it if it goes below screen
        if (y < -size) {
            active = false;       
        }
    }

    void draw() {
        glColor3f(1.0f, 0.0f, 0.0f);        // Set color to Red
        
        glBegin(GL_TRIANGLES);
            glVertex2f(x, y - size);             // Bottom tip
            glVertex2f(x - size, y + size);      // Top-left corner
            glVertex2f(x + size, y + size);      // Top-right corner
        glEnd();
    }

    bool hitByBullet(float bx, float by) {
        return (bx > x - size && bx < x + size) && (by > y - size && by < y + size);
    }

    bool hitPlayer(float px, float py, float pSize) {
        return sqrt((x - px) * (x - px) + (y - py) * (y - py)) < (size + pSize);
    }
};

// ================================================================
//                       PLAYER CLASS
// ================================================================
class Player {
public:
    float x, y, size;
    int health, shootTimer;

    Player() : x(WIN_W / 2.0f), y(80.0f), size(20.0f), health(100), shootTimer(0) {}

    void update() {
        // Cool down shooting
        if (shootTimer > 0) {
            shootTimer--;    
        }
    }

    void moveLeft() {
        x -= 5.0f;
        if (x < size) x = size;              // Stop at edge
    }

    void moveRight() {
        x += 5.0f;
        if (x > WIN_W - size) x = WIN_W - size;  
    }

    void shoot(std::vector<Bullet>& bullets) {
        if (shootTimer == 0) {
            bullets.push_back(Bullet(x, y + size));  
            
            // Wait 15 frames for next shot mechanism
            shootTimer = 15;        
        }
    }

    void draw() {
        // Ship Body: green triangle
        glColor3f(0.0f, 1.0f, 0.0f);
        
        glBegin(GL_TRIANGLES);
            glVertex2f(x, y + size);
            glVertex2f(x - size, y - size);
            glVertex2f(x + size, y - size);
        glEnd();

        // Ship Cockpit: blue circle
        glColor3f(0.0f, 0.5f, 1.0f);
        
        glBegin(GL_TRIANGLE_FAN);
            glVertex2f(x, y);
            for (int i = 0; i <= 16; i++) {
                float a = 2.0f * 3.14159f * i / 16;
                glVertex2f(x + cos(a) * 6, y + sin(a) * 6);
            }
        glEnd();
    }

    bool isAlive() { return health > 0; }
};

// ================================================================
//                    GLOBAL GAME VARIABLES
// ================================================================
Player player;
std::vector<Bullet> bullets;
std::vector<Enemy> enemies;

int score = 0, level = 1, spawnTimer = 0, spawnRate = 60;

// Helper: Draw text over graphics safely
void drawText(float x, float y, void* font, const char* text) {
    glRasterPos2f(x, y);
    while (*text) { glutBitmapCharacter(font, *text); text++; }
}

void resetGame() {
    player = Player();
    bullets.clear(); enemies.clear();
    score = 0; level = 1; spawnTimer = 0; spawnRate = 60;
    gameState = PLAYING;
}

// ================================================================
//                      UI & GRAPHICS RENDER
// ================================================================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (player.isAlive()) {
        player.draw();
    }
    
    for (size_t i = 0; i < bullets.size(); i++) {
        bullets[i].draw();
    }
    
    for (size_t i = 0; i < enemies.size(); i++) {
        enemies[i].draw();
    }

    // HUD Text Element Blocks
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(10, WIN_H - 20, GLUT_BITMAP_HELVETICA_18, ("Score: " + std::to_string(score)).c_str());
    drawText(10, WIN_H - 40, GLUT_BITMAP_HELVETICA_18, ("Level: " + std::to_string(level)).c_str());
    drawText(WIN_W - 150, WIN_H - 20, GLUT_BITMAP_HELVETICA_18, ("Health: " + std::to_string(player.health)).c_str());

    // Health Bar Element Blocks
    float hp = (float)player.health / 100.0f;
    glColor3f(0.3f, 0.3f, 0.3f);
    
    glBegin(GL_QUADS);
        glVertex2f(WIN_W - 150, WIN_H - 55); 
        glVertex2f(WIN_W - 10, WIN_H - 55);
        glVertex2f(WIN_W - 10, WIN_H - 40);  
        glVertex2f(WIN_W - 150, WIN_H - 40);
    glEnd();

    if (hp > 0.6f) glColor3f(0, 1, 0); 
    else if (hp > 0.3f) glColor3f(1, 1, 0); 
    else glColor3f(1, 0, 0); 
    
    glBegin(GL_QUADS);
        glVertex2f(WIN_W - 150, WIN_H - 55); 
        glVertex2f(WIN_W - 150 + 140 * hp, WIN_H - 55);
        glVertex2f(WIN_W - 150 + 140 * hp, WIN_H - 40); 
        glVertex2f(WIN_W - 150, WIN_H - 40);
    glEnd();

    // End Game Overlay State Details Render
    if (gameState == GAME_OVER) {
        glColor3f(1.0f, 0.0f, 0.0f);
        drawText(WIN_W / 2 - 60, WIN_H / 2 + 30, GLUT_BITMAP_TIMES_ROMAN_24, "GAME OVER");
        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(WIN_W / 2 - 70, WIN_H / 2, GLUT_BITMAP_HELVETICA_18, ("Final Score: " + std::to_string(score)).c_str());
        glColor3f(0.7f, 0.7f, 0.7f);
        drawText(WIN_W / 2 - 80, WIN_H / 2 - 40, GLUT_BITMAP_HELVETICA_12, "Press R to Restart | ESC to Exit");
    }
    
    glutSwapBuffers();  
}

// ================================================================
//                       LOGIC UPDATE LOOP
// ================================================================
void update(int value) {
    if (gameState == PLAYING) {
        
        // Continuous Movement
        if (keys['a'] || keys['A'] || specialKeys[GLUT_KEY_LEFT])  player.moveLeft();
        if (keys['d'] || keys['D'] || specialKeys[GLUT_KEY_RIGHT]) player.moveRight();
        
        player.update();

        // Manage active objects arrays dynamically
        for (size_t i = 0; i < bullets.size(); i++) {
            bullets[i].update();
        }
        
        for (int i = (int)bullets.size() - 1; i >= 0; i--) {
            if (!bullets[i].active) bullets.erase(bullets.begin() + i);
        }

        spawnTimer++;
        if (spawnTimer >= spawnRate) {
            enemies.push_back(Enemy(50.0f + rand() % (WIN_W - 100), (float)WIN_H));
            spawnTimer = 0;
        }

        for (size_t i = 0; i < enemies.size(); i++) {
            enemies[i].update();
        }
        
        for (int i = (int)enemies.size() - 1; i >= 0; i--) {
            if (!enemies[i].active) enemies.erase(enemies.begin() + i);
        }

        // Verification Case 1: Bullets hitting Enemies successfully
        for (size_t i = 0; i < bullets.size(); i++) {
            for (size_t j = 0; j < enemies.size(); j++) {
                if (bullets[i].active && enemies[j].active && enemies[j].hitByBullet(bullets[i].x, bullets[i].y)) {
                    bullets[i].active = false; 
                    enemies[j].active = false; 
                    score += 10;
                }
            }
        }

        // Verification Case 2: Enemies hitting the active Player directly
        for (size_t i = 0; i < enemies.size(); i++) {
            if (enemies[i].active && enemies[i].hitPlayer(player.x, player.y, player.size)) {
                enemies[i].active = false;
                player.health -= 20;
                
                if (player.health <= 0) { 
                    player.health = 0; 
                    gameState = GAME_OVER; 
                }
            }
        }

        // Difficulty Increase Scaling Controller Module
        if (score > level * 200) {
            level++;
            if (spawnRate > 20) spawnRate -= 5;
        }
    }
    
    glutPostRedisplay();            
    glutTimerFunc(16, update, 0);   
}

// ================================================================
//                       KEYBOARD INPUT
// ================================================================
void keyDown(unsigned char key, int x, int y) {
    keys[key] = true;
    if (key == 27) exit(0);                                        
    if ((key == 'r' || key == 'R') && gameState == GAME_OVER) resetGame();
    if (key == ' ' && gameState == PLAYING) player.shoot(bullets); 
}
void keyUp(unsigned char key, int x, int y)   { keys[key] = false; }
void specialDown(int key, int x, int y)       { specialKeys[key] = true; }
void specialUp(int key, int x, int y)         { specialKeys[key] = false; }

// ================================================================
//                    WINDOW LOGIC & BOOT
// ================================================================
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIN_W, 0, WIN_H);  
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    srand((unsigned)time(0));

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("2D Space Shooter - CG Project");
    
    glClearColor(0, 0, 0, 1);  

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);
    glutSpecialFunc(specialDown);
    glutSpecialUpFunc(specialUp);
    glutTimerFunc(0, update, 0);

    // Provide baseline terminal UI guidelines for active session users
    printf("==================================\n  2D SPACE SHOOTER\n==================================\n");
    printf("  A/D or Arrows - Move\n  Spacebar      - Shoot\n  R             - Restart\n  ESC           - Exit\n==================================\n");

    glutMainLoop();  
    
    return 0;
}
