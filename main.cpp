#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
using namespace std;

const int width = 30;
const int height = 20;
const int MAX_ASTEROIDS = 5;

int shipX = width / 2;
int score = 0;
bool gameOver = false;

// Asteroid structure
struct Asteroid {
    int x, y;
    bool active;
};

// Bullet structure
struct Bullet {
    int x, y;
    bool active;
};

Asteroid asteroids[MAX_ASTEROIDS];
Bullet bullet;

// ---------------- CLEAR SCREEN (NO FLICKER) ----------------
void clearScreen() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {0, 0};
    SetConsoleCursorPosition(hOut, pos);
}

// ---------------- SETUP ----------------
void setup() {
    srand(time(0));

    for (int i = 0; i < MAX_ASTEROIDS; i++) {
        asteroids[i].x = rand() % width;
        asteroids[i].y = rand() % height;
        asteroids[i].active = true;
    }

    bullet.active = false;
}

// ---------------- INPUT ----------------
void input() {
    if (GetAsyncKeyState('A') & 0x8000 && shipX > 0)
        shipX--;

    if (GetAsyncKeyState('D') & 0x8000 && shipX < width - 1)
        shipX++;

    if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
        if (!bullet.active) {
            bullet.x = shipX;
            bullet.y = height - 2;
            bullet.active = true;
        }
    }

    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
        gameOver = true;
}

// ---------------- UPDATE ----------------
void update() {
    static int asteroidTimer = 0;
    static int bulletTimer = 0;

    asteroidTimer++;
    bulletTimer++;

    // Move asteroids slower
    if (asteroidTimer >= 5) {
        for (int i = 0; i < MAX_ASTEROIDS; i++) {
            if (asteroids[i].active) {
                asteroids[i].y++;

                // Game over if asteroid hits ship
                if (asteroids[i].y == height - 1 &&
                    asteroids[i].x == shipX) {
                    gameOver = true;
                }

                // Reset asteroid
                if (asteroids[i].y >= height) {
                    asteroids[i].y = 0;
                    asteroids[i].x = rand() % width;
                }
            }
        }
        asteroidTimer = 0;
    }

    // Move bullet faster
    if (bulletTimer >= 2 && bullet.active) {
        bullet.y--;
        if (bullet.y < 0)
            bullet.active = false;
        bulletTimer = 0;
    }

    // Collision detection
    for (int i = 0; i < MAX_ASTEROIDS; i++) {
        if (asteroids[i].active && bullet.active &&
            asteroids[i].x == bullet.x &&
            asteroids[i].y == bullet.y) {

            score++;
            bullet.active = false;
            asteroids[i].y = 0;
            asteroids[i].x = rand() % width;
        }
    }
}

// ---------------- DRAW ----------------
void draw() {
    clearScreen();

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {

            bool printed = false;

            // Ship
            if (x == shipX && y == height - 1) {
                cout << "^";
                printed = true;
            }

            // Bullet
            if (bullet.active && x == bullet.x && y == bullet.y) {
                cout << "|";
                printed = true;
            }

            // Asteroids
            for (int i = 0; i < MAX_ASTEROIDS; i++) {
                if (asteroids[i].active &&
                    x == asteroids[i].x &&
                    y == asteroids[i].y) {
                    cout << "O";
                    printed = true;
                }
            }

            if (!printed)
                cout << " ";
        }
        cout << endl;
    }

    cout << "Score: " << score << endl;
    cout << "A/D = Move | SPACE = Shoot | ESC = Exit" << endl;
}

// ---------------- MAIN ----------------
int main() {
    setup();

    while (!gameOver) {
        DWORD frameStart = GetTickCount();

        input();
        update();
        draw();
        // Fixed FPS (~60)
        DWORD frameTime = GetTickCount() - frameStart;
        if (frameTime < 16)
            Sleep(16 - frameTime);
    }

    system("cls");
    cout << "GAME OVER!" << endl;
    cout << "Final Score: " << score << endl;
    system("pause");

    return 0;
}
