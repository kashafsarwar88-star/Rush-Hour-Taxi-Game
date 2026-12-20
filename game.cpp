// ============================================================
//  game.cpp  –  Rush Hour - PF Project (4 Passengers + Destinations)
//  Name 1: [Your Name]        Roll Number: [Your Roll Number]
//  Name 2: [Partner Name]     Roll Number: [Partner Roll Number]
//  Section: [Your Section]
// ============================================================

#include "util.h"
#include <iostream>
#include <string>
#include <cmath>
#include <fstream>
#include <cstdlib>

using namespace std;

// ============================================================
//  GLOBAL VARIABLES
// ============================================================
int screen = 0;       // 0 = Menu, 1 = Leaderboard, 2 = Playing, 3 = Game Over
int taxiColor = 1;    // 1 = YELLOW, 2 = RED
bool isPaused = false;

int carRow = 19;      // Starting row (top-left corner)
int carCol = 0;       // Starting column (top-left corner)

int score = 0;
int fuel = 100;       // Fuel system (0 to 100)
int level = 1;        // Level system
int timeLeft = 180;
int timerCount = 0;
int trafficSpeed = 3;
string gameOverReason = "";

// 20 x 20 Grid
const int ROWS = 20;
const int COLS = 20;
const int SIZE = 38;

// 0 = White Road, 1 = Black Building, 2 = Tree, 3 = Fuel Station (F)
int grid[ROWS][COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,2,0,0,1,0,0,0,0,1,0,0,0,0,1,2,0,0,0},
    {0,0,0,1,0,1,1,0,0,0,1,0,1,0,0,1,0,0,0,0},
    {0,1,0,1,0,0,0,0,1,0,0,0,1,1,0,0,0,1,0,0},
    {0,1,0,0,0,1,0,0,1,0,2,0,0,0,0,1,0,1,0,0},
    {0,0,0,1,1,1,0,0,0,0,1,0,0,1,0,1,0,0,3,0},
    {0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,2,0,0},
    {0,1,1,0,2,0,0,1,0,0,0,0,1,1,0,0,0,0,0,0},
    {0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0},
    {0,0,1,0,1,0,0,1,0,1,0,0,2,0,0,1,0,0,1,0},
    {0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0},
    {0,0,0,0,0,1,0,0,0,1,0,0,1,0,0,1,2,0,0,0},
    {0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,1,0,0},
    {0,1,0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,0},
    {0,0,0,1,0,2,0,1,0,0,0,1,0,1,0,0,0,0,0,0},
    {0,0,0,0,3,0,0,0,0,1,0,0,0,1,0,0,2,0,0,0},
    {0,1,1,0,0,1,0,0,0,1,0,0,0,0,0,1,1,0,0,0},
    {0,1,0,0,0,1,0,2,0,0,0,1,0,0,0,1,0,0,0,0},
    {0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0},
    {0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0}
};

// ---------------- 4 PASSENGERS & 4 DESTINATIONS ----------------
const int NUM_PASSENGERS = 4;
int passRow[NUM_PASSENGERS];
int passCol[NUM_PASSENGERS];
int destRow[NUM_PASSENGERS];
int destCol[NUM_PASSENGERS];
bool pickedUp[NUM_PASSENGERS]; // true = passenger is inside taxi

// Dynamic Traffic Cars (Pointers + new/delete requirement)
// trafficDir: 0 = Up, 1 = Down, 2 = Left, 3 = Right
int numCars = 3;
int* trafficRow = nullptr;
int* trafficCol = nullptr;
int* trafficDir = nullptr;

// Helper: count how many passengers are currently inside the taxi
int getPassengersInTaxi() {
    int count = 0;
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        if (pickedUp[i]) count++;
    }
    return count;
}

// Helper: spawn on empty white road (0)
void spawnRandomSpot(int &r, int &c) {
    do {
        r = rand() % ROWS;
        c = rand() % COLS;
    } while (grid[r][c] != 0 || (r == carRow && c == carCol));
}

// Helper: save final score to file
void saveScore() {
    ofstream file("highscores.txt", ios::app);
    if (file.is_open()) {
        file << "Player - " << score << " (Lv." << level << ")" << endl;
        file.close();
    }
}

// Helper: trigger Game Over (Out)
void triggerGameOver(string reason) {
    gameOverReason = reason;
    saveScore();
    screen = 3;
}

// Helper: reset game for new match
void resetGame() {
    carRow = 19;
    carCol = 0;
    score = 0;
    fuel = 100;
    level = 1;
    timeLeft = 180;
    timerCount = 0;
    trafficSpeed = 3;
    isPaused = false;
    gameOverReason = "";

    trafficRow[0] = 19; trafficCol[0] = 6;  trafficDir[0] = 3; // Right
    trafficRow[1] = 10; trafficCol[1] = 2;  trafficDir[1] = 0; // Up
    trafficRow[2] = 0;  trafficCol[2] = 12; trafficDir[2] = 2; // Left

    for (int i = 0; i < NUM_PASSENGERS; i++) {
        pickedUp[i] = false;
        spawnRandomSpot(passRow[i], passCol[i]);
        spawnRandomSpot(destRow[i], destCol[i]);
    }
}

// ============================================================
//  SetCanvasSize (Instructor's setup)
// ============================================================
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ============================================================
//  Menu Screen
// ============================================================
void drawMenu() {
    DrawString(330, 620, "=== RUSH HOUR ===", colors[YELLOW]);

    if (taxiColor == 1)
        DrawString(280, 540, "Taxi: YELLOW  (Press T to change)", colors[YELLOW]);
    else
        DrawString(280, 540, "Taxi: RED  (Press T to change)", colors[RED]);

    DrawString(300, 440, "1. Start New Game", colors[WHITE]);
    DrawString(300, 380, "2. View Leaderboard", colors[WHITE]);
    DrawString(300, 320, "ESC. Exit", colors[WHITE]);
    DrawString(190, 220, "Arrows = Drive | SPACE = Pick/Drop | P = Pause", colors[CYAN]);
    DrawString(200, 180, "Pick P1-P4 & drop at matching D1-D4!", colors[MAGENTA]);
}

// ============================================================
//  Leaderboard Screen
// ============================================================
void drawLeaderboard() {
    DrawString(320, 620, "LEADERBOARD", colors[YELLOW]);

    ifstream file("highscores.txt");
    if (file.is_open()) {
        string line;
        int y = 520;
        while (getline(file, line) && y > 300) {
            DrawString(300, y, line, colors[WHITE]);
            y -= 40;
        }
        file.close();
    } else {
        DrawString(300, 520, "No scores yet!", colors[WHITE]);
    }

    DrawString(300, 240, "Press B to go Back", colors[YELLOW]);
}

// ============================================================
//  Game Over Screen (Shows why you got Out)
// ============================================================
void drawGameOver() {
    DrawString(330, 580, "=== GAME OVER ===", colors[RED]);
    DrawString(270, 510, gameOverReason, colors[ORANGE]);
    DrawString(300, 440, "Score: " + Num2Str(score) + "  |  Level: " + Num2Str(level), colors[YELLOW]);
    DrawString(280, 380, "Score saved to highscores.txt", colors[GREEN]);
    DrawString(280, 300, "Press 1 to Play Again | M for Menu", colors[WHITE]);
}

// ============================================================
//  Top Header Bar (With Fuel, Level & Passengers Count)
// ============================================================
void drawTopBar() {
    DrawString(20, 800, "Lv:" + Num2Str(level), colors[CYAN]);
    DrawString(95, 800, "Fuel:" + Num2Str(fuel) + "%", (fuel > 25) ? colors[GREEN] : colors[RED]);
    DrawString(235, 800, "Pass:" + Num2Str(getPassengersInTaxi()) + "/4", colors[MAGENTA]);

    if (taxiColor == 1)
        DrawString(370, 800, "Taxi:YEL", colors[YELLOW]);
    else
        DrawString(370, 800, "Taxi:RED", colors[RED]);

    DrawString(510, 800, "Score:" + Num2Str(score) + " Time:" + Num2Str(timeLeft) + "s", colors[YELLOW]);

    if (isPaused) {
        DrawString(340, 420, "=== PAUSED ===", colors[RED]);
    }
}

// ============================================================
//  20x20 Grid Board
// ============================================================
void drawBoard() {
    int startX = 20;
    int startY = 20;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int x = startX + c * SIZE;
            int y = startY + r * SIZE;

            if (grid[r][c] == 0) {
                DrawSquare(x, y, SIZE, colors[WHITE]);
                DrawLine(x, y, x + SIZE, y, 1, colors[LIGHT_GRAY]);
                DrawLine(x, y, x, y + SIZE, 1, colors[LIGHT_GRAY]);
            }
            else if (grid[r][c] == 1) {
                DrawSquare(x, y, SIZE, colors[BLACK]);
            }
            else if (grid[r][c] == 2) {
                DrawSquare(x, y, SIZE, colors[WHITE]);
                DrawLine(x, y, x + SIZE, y, 1, colors[LIGHT_GRAY]);
                DrawLine(x, y, x, y + SIZE, 1, colors[LIGHT_GRAY]);
                DrawSquare(x + 7, y + 7, SIZE - 14, colors[ORANGE]);
                DrawCircle(x + SIZE / 2, y + SIZE / 2 + 2, 9, colors[GREEN]);
            }
            else if (grid[r][c] == 3) {
                // Fuel Station (Green square with 'F')
                DrawSquare(x, y, SIZE, colors[GREEN]);
                DrawString(x + 13, y + 11, "F", colors[WHITE]);
            }
        }
    }
}

// ============================================================
//  Draw 4 Passengers (P1-P4) and Their Destinations (D1-D4)
// ============================================================
void drawPassengersAndDests() {
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        if (!pickedUp[i]) {
            int x = 20 + passCol[i] * SIZE;
            int y = 20 + passRow[i] * SIZE;
            DrawSquare(x + 3, y + 3, SIZE - 6, colors[MAGENTA]);
            DrawString(x + 8, y + 10, "P" + Num2Str(i + 1), colors[WHITE]);
        } else {
            int x = 20 + destCol[i] * SIZE;
            int y = 20 + destRow[i] * SIZE;
            DrawSquare(x + 3, y + 3, SIZE - 6, colors[DARK_GREEN]);
            DrawString(x + 8, y + 10, "D" + Num2Str(i + 1), colors[WHITE]);
        }
    }
}

// ============================================================
//  Draw AI Traffic Cars
// ============================================================
void drawTraffic() {
    for (int i = 0; i < numCars; i++) {
        int x = 20 + trafficCol[i] * SIZE;
        int y = 20 + trafficRow[i] * SIZE;
        DrawSquare(x + 6, y + 10, SIZE - 12, colors[BLUE]);
        DrawCircle(x + 11, y + 8, 4, colors[BLACK]);
        DrawCircle(x + SIZE - 11, y + 8, 4, colors[BLACK]);
    }
}

// ============================================================
//  Player Taxi (Yellow/Red car with two black wheels)
// ============================================================
void drawCar() {
    int x = 20 + carCol * SIZE;
    int y = 20 + carRow * SIZE;

    if (taxiColor == 1)
        DrawSquare(x + 5, y + 10, SIZE - 10, colors[YELLOW]);
    else
        DrawSquare(x + 5, y + 10, SIZE - 10, colors[RED]);

    DrawCircle(x + 11, y + 8, 4, colors[BLACK]);
    DrawCircle(x + SIZE - 11, y + 8, 4, colors[BLACK]);
}

// ============================================================
//  GameDisplay
// ============================================================
void GameDisplay() {
    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (screen == 0) {
        drawMenu();
    }
    else if (screen == 1) {
        drawLeaderboard();
    }
    else if (screen == 2) {
        drawBoard();
        drawPassengersAndDests();
        drawTraffic();
        drawCar();
        drawTopBar();
    }
    else if (screen == 3) {
        drawGameOver();
    }

    glutSwapBuffers();
}

// ============================================================
//  Arrow Keys (Move Taxi + Fuel Drain + Instant Out)
// ============================================================
void NonPrintableKeys(int key, int x, int y) {
    if (screen == 2 && !isPaused) {
        int nextRow = carRow;
        int nextCol = carCol;

        if (key == GLUT_KEY_LEFT)  nextCol--;
        if (key == GLUT_KEY_RIGHT) nextCol++;
        if (key == GLUT_KEY_UP)    nextRow++;
        if (key == GLUT_KEY_DOWN)  nextRow--;

        if (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS) {
            if (grid[nextRow][nextCol] != 1) {
                carRow = nextRow;
                carCol = nextCol;

                // Consume 1 fuel per move
                fuel--;
                if (fuel <= 0) {
                    fuel = 0;
                    triggerGameOver("OUT OF FUEL!");
                }

                // Refuel at Fuel Station (3)
                if (grid[carRow][carCol] == 3) {
                    fuel = 100;
                }

                // INSTANT OUT if hitting a tree (2)
                if (grid[carRow][carCol] == 2) {
                    triggerGameOver("You crashed into a TREE!");
                }

                // INSTANT OUT if hitting a traffic car
                for (int i = 0; i < numCars; i++) {
                    if (carRow == trafficRow[i] && carCol == trafficCol[i]) {
                        triggerGameOver("You crashed into a TRAFFIC CAR!");
                    }
                }
            }
        }
    }

    glutPostRedisplay();
}

// ============================================================
//  Keyboard Keys (Menu + Spacebar Pick/Drop Multiple Passengers)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {
    if (key == 27) { // ESC
        delete[] trafficRow;
        delete[] trafficCol;
        delete[] trafficDir;
        exit(0);
    }

    if (screen == 0) {
        if (key == '1') {
            resetGame();
            screen = 2;
        }
        if (key == '2') screen = 1;
        if (key == 't' || key == 'T') {
            taxiColor = (taxiColor == 1) ? 2 : 1;
        }
    }
    else if (screen == 1) {
        if (key == 'b' || key == 'B') screen = 0;
    }
    else if (screen == 2) {
        if (key == 'm' || key == 'M') screen = 0;
        if (key == 'p' || key == 'P') isPaused = !isPaused;

        // SPACEBAR: Pick up any nearby P1-P4 or Drop off at matching D1-D4
        if (key == ' ' && !isPaused) {
            for (int i = 0; i < NUM_PASSENGERS; i++) {
                if (!pickedUp[i]) {
                    if (abs(carRow - passRow[i]) <= 1 && abs(carCol - passCol[i]) <= 1) {
                        pickedUp[i] = true;
                        spawnRandomSpot(destRow[i], destCol[i]);
                    }
                } else {
                    if (abs(carRow - destRow[i]) <= 1 && abs(carCol - destCol[i]) <= 1) {
                        pickedUp[i] = false;
                        score += 10;
                        if (score >= 20 && level < 2) { level = 2; trafficSpeed = 2; }
                        if (score >= 40 && level < 3) { level = 3; trafficSpeed = 1; }
                        spawnRandomSpot(passRow[i], passCol[i]);
                    }
                }
            }
        }
    }
    else if (screen == 3) {
        if (key == '1') {
            resetGame();
            screen = 2;
        }
        if (key == 'm' || key == 'M') screen = 0;
    }

    glutPostRedisplay();
}

// ============================================================
//  Timer (Roaming AI Traffic + Instant Out + Countdown)
// ============================================================
void Timer(int unused) {
    if (screen == 2 && !isPaused) {
        timerCount++;

        // Move traffic cars randomly (Up, Down, Left, Right)
        if (timerCount % trafficSpeed == 0) {
            for (int i = 0; i < numCars; i++) {
                if (rand() % 5 == 0) {
                    trafficDir[i] = rand() % 4;
                }

                int nextRow = trafficRow[i];
                int nextCol = trafficCol[i];

                if (trafficDir[i] == 0) nextRow++;      // Up
                else if (trafficDir[i] == 1) nextRow--; // Down
                else if (trafficDir[i] == 2) nextCol--; // Left
                else if (trafficDir[i] == 3) nextCol++; // Right

                if (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS
                    && grid[nextRow][nextCol] != 1) {
                    trafficRow[i] = nextRow;
                    trafficCol[i] = nextCol;
                } else {
                    trafficDir[i] = rand() % 4;
                }

                if (trafficRow[i] == carRow && trafficCol[i] == carCol) {
                    triggerGameOver("Hit by a TRAFFIC CAR!");
                }
            }
        }

        // Countdown every 1 second
        if (timerCount % 10 == 0) {
            timeLeft--;
            if (timeLeft <= 0) {
                timeLeft = 0;
                triggerGameOver("TIME'S UP!");
            }
        }
    }

    glutTimerFunc(100, Timer, 0);
    glutPostRedisplay();
}

void MouseMoved(int x, int y) { glutPostRedisplay(); }
void MousePressedAndMoved(int x, int y) { glutPostRedisplay(); }
void MouseClicked(int button, int state, int x, int y) { glutPostRedisplay(); }

// ============================================================
//  main
// ============================================================
int main(int argc, char* argv[]) {
    int windowWidth = 800;
    int windowHeight = 840;

    InitRandomizer();

    // Dynamic memory allocation (Pointers requirement)
    trafficRow = new int[numCars]{19, 10, 0};
    trafficCol = new int[numCars]{6, 2, 12};
    trafficDir = new int[numCars]{3, 0, 2};

    for (int i = 0; i < NUM_PASSENGERS; i++) {
        pickedUp[i] = false;
        spawnRandomSpot(passRow[i], passCol[i]);
        spawnRandomSpot(destRow[i], destCol[i]);
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Rush Hour - PF Project");
    SetCanvasSize(windowWidth, windowHeight);

    glutDisplayFunc(GameDisplay);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);
    glutMotionFunc(MousePressedAndMoved);
    glutTimerFunc(100, Timer, 0);

    glutMainLoop();

    delete[] trafficRow;
    delete[] trafficCol;
    delete[] trafficDir;
    return 0;
}



