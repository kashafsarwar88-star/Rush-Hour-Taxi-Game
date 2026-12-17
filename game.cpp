// Name: Kashaf Iman , Eman Fatima
// Roll no : 260201071 , 260201100
// Section: CS 07(A)


#include "util.h"
#include <iostream>
#include <string>
#include <cmath>
#include <fstream>

using namespace std;

// ============================================================
//  GLOBAL VARIABLES
// ============================================================
int screen = 0;       // 0 = Menu, 1 = Leaderboard, 2 = Playing
int taxiColor = 1;    // 1 = YELLOW, 2 = RED

int carRow = 19;      // Starting row (top-left corner)
int carCol = 0;       // Starting column (top-left corner)

int score = 0;
int timeLeft = 180;

// 20 x 20 Grid (matches your screenshot)
const int ROWS = 20;
const int COLS = 20;
const int SIZE = 38;  // size of each box in pixels

// 0 = White Road, 1 = Black Building, 2 = Yellow/Green Tree
int grid[ROWS][COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,2,0,0,1,0,0,0,0,1,0,0,0,0,1,2,0,0,0},
    {0,0,0,1,0,1,1,0,0,0,1,0,1,0,0,1,0,0,0,0},
    {0,1,0,1,0,0,0,0,1,0,0,0,1,1,0,0,0,1,0,0},
    {0,1,0,0,0,1,0,0,1,0,2,0,0,0,0,1,0,1,0,0},
    {0,0,0,1,1,1,0,0,0,0,1,0,0,1,0,1,0,0,0,0},
    {0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,2,0,0},
    {0,1,1,0,2,0,0,1,0,0,0,0,1,1,0,0,0,0,0,0},
    {0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0},
    {0,0,1,0,1,0,0,1,0,1,0,0,2,0,0,1,0,0,1,0},
    {0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0},
    {0,0,0,0,0,1,0,0,0,1,0,0,1,0,0,1,2,0,0,0},
    {0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,1,0,0},
    {0,1,0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,0},
    {0,0,0,1,0,2,0,1,0,0,0,1,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,2,0,0,0},
    {0,1,1,0,0,1,0,0,0,1,0,0,0,0,0,1,1,0,0,0},
    {0,1,0,0,0,1,0,2,0,0,0,1,0,0,0,1,0,0,0,0},
    {0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0},
    {0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0}
};

// ============================================================
//  SetCanvasSize (Same as starter code)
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
        while (getline(file, line)) {
            DrawString(300, y, line, colors[WHITE]);
            y -= 40;
        }
        file.close();
    } else {
        DrawString(300, 520, "1. Player 1 - 100", colors[WHITE]);
        DrawString(300, 470, "2. Player 2 - 50", colors[WHITE]);
    }

    DrawString(300, 280, "Press B to go Back", colors[YELLOW]);
}

// ============================================================
//  Top Header Bar (Exact match to screenshot)
// ============================================================
void drawTopBar() {
    DrawString(20, 800, "Driver: Player", colors[WHITE]);

    if (taxiColor == 1)
        DrawString(330, 800, "Taxi: YELLOW", colors[YELLOW]);
    else
        DrawString(330, 800, "Taxi: RED", colors[RED]);

    DrawString(580, 800, "Score: " + Num2Str(score) + "  Time: " + Num2Str(timeLeft) + "s", colors[YELLOW]);
}

// ============================================================
//  20x20 Grid Board (White roads, Black walls, Green/Yellow trees)
// ============================================================
void drawBoard() {
    int startX = 20;
    int startY = 20;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int x = startX + c * SIZE;
            int y = startY + r * SIZE;

            if (grid[r][c] == 0) {
                // White Road with thin gray border
                DrawSquare(x, y, SIZE, colors[WHITE]);
                DrawLine(x, y, x + SIZE, y, 1, colors[LIGHT_GRAY]);
                DrawLine(x, y, x, y + SIZE, 1, colors[LIGHT_GRAY]);
            }
            else if (grid[r][c] == 1) {
                // Black Building
                DrawSquare(x, y, SIZE, colors[BLACK]);
            }
            else if (grid[r][c] == 2) {
                // Road background + Yellow box + Green tree circle
                DrawSquare(x, y, SIZE, colors[WHITE]);
                DrawLine(x, y, x + SIZE, y, 1, colors[LIGHT_GRAY]);
                DrawLine(x, y, x, y + SIZE, 1, colors[LIGHT_GRAY]);
                DrawSquare(x + 7, y + 7, SIZE - 14, colors[ORANGE]);
                DrawCircle(x + SIZE / 2, y + SIZE / 2 + 2, 9, colors[GREEN]);
            }
        }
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

    // Small black wheels at the bottom
    DrawCircle(x + 11, y + 8, 4, colors[BLACK]);
    DrawCircle(x + SIZE - 11, y + 8, 4, colors[BLACK]);
}

// ============================================================
//  GameDisplay
// ============================================================
void GameDisplay() {
    // Dark background (matches top bar color in screenshot)
    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (screen == 0) {
        drawMenu();
    }
    else if (screen == 1) {
        drawLeaderboard();
    }
    else if (screen == 2) {
        drawTopBar();
        drawBoard();
        drawCar();
    }

    glutSwapBuffers();
}

// ============================================================
//  Arrow Keys (Move Taxi + Stop at Black Buildings)
// ============================================================
void NonPrintableKeys(int key, int x, int y) {
    if (screen == 2) {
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
            }
        }
    }

    glutPostRedisplay();
}

// ============================================================
//  Keyboard Keys (Menu Navigation)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {
    if (key == 27) { // ESC
        exit(0);
    }

    if (screen == 0) {
        if (key == '1') screen = 2;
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
    }

    glutPostRedisplay();
}

// ============================================================
//  Timer (Ready for Part 2)
// ============================================================
void Timer(int unused) {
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
    return 0;
}
