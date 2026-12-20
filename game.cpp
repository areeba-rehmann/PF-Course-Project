// Name: Areeba Rehman
// Student ID: 260201053
// Section: CS 07 A

#include "util.h"
#include <cstdlib>
using namespace std;

const int ROWS = 20;
const int COLS = 20;
const int CELL = 40;
const int BOARD_X = 20;
const int BOARD_Y = 20;

int board[ROWS][COLS] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

int screen = 0;
string playerName = "";
bool isYellowTaxi = true;
int score = 0;
int taxiRow = 0;
int taxiCol = 0;

// TODO add passengers and obstacles next
const int NUM_OBS = 5;
int obsRow[NUM_OBS];
int obsCol[NUM_OBS];

int colToX(int c) { return BOARD_X + c * CELL; }
int rowToY(int r) { return BOARD_Y + (ROWS - 1 - r) * CELL; }

bool isRoad(int r, int c)
{
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS)
        return false;
    return board[r][c] == 0;
}

bool isObstacle(int r, int c, int count = NUM_OBS)
{
    for (int i = 0; i < count; i++)
    {
        if (obsRow[i] == r && obsCol[i] == c)
            return true;
    }
    return false;
}

void pickFreeRoad(int &r, int &c, bool avoidObs)
{
    for (int attempt = 0; attempt < 500; attempt++)
    {
        r = rand() % ROWS;
        c = rand() % COLS;
        if (!isRoad(r, c))
            continue;
        if (r == 0 && c == 0)
            continue;
        if (avoidObs && isObstacle(r, c))
            continue;
        return;
    }
}

void moveTaxi(int dr, int dc)
{
    int steps = isYellowTaxi ? 2 : 1;
    for (int s = 0; s < steps; s++)
    {
        int nr = taxiRow + dr;
        int nc = taxiCol + dc;
        if (!isRoad(nr, nc))
            break;
        taxiRow = nr;
        taxiCol = nc;
    }
}

void GameDisplay()
{
    glClearColor(0.1, 0.1, 0.1, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    if (screen == 0)
    {
        DrawString(380, 550, "RUSH HOUR", colors[YELLOW]);
        DrawString(350, 480, "1. Start Game", colors[WHITE]);
        DrawString(350, 430, "2. Leaderboard", colors[WHITE]);
        DrawString(350, 380, "ESC. Exit", colors[WHITE]);
    }
    else if (screen == 4)
    {
        for (int r = 0; r < ROWS; r++)
        {
            for (int c = 0; c < COLS; c++)
            {
                int color = (board[r][c] == 1) ? BLACK : WHITE;
                DrawSquare(colToX(c), rowToY(r), CELL - 1, colors[color]);
            }
        }
        for (int i = 0; i < NUM_OBS; i++)
        {
            DrawSquare(colToX(obsCol[i]) + 8, rowToY(obsRow[i]) + 8, 24, colors[BROWN]);
        }
        int tColor = isYellowTaxi ? YELLOW : RED;
        DrawSquare(colToX(taxiCol) + 6, rowToY(taxiRow) + 6, 28, colors[tColor]);
    }

    glutSwapBuffers();
}

void NonPrintableKeys(int key, int x, int y)
{
    if (screen != 4)
        return;
    if (key == GLUT_KEY_UP)
        moveTaxi(-1, 0);
    if (key == GLUT_KEY_DOWN)
        moveTaxi(1, 0);
    if (key == GLUT_KEY_LEFT)
        moveTaxi(0, -1);
    if (key == GLUT_KEY_RIGHT)
        moveTaxi(0, 1);
    glutPostRedisplay();
}

void PrintableKeys(unsigned char key, int x, int y)
{
    if (key == 27)
        exit(0);
    if (screen == 0 && key == '1')
    {
        for (int i = 0; i < NUM_OBS; i++)
            pickFreeRoad(obsRow[i], obsCol[i], true);
        screen = 4;
    }
    glutPostRedisplay();
}

void SetCanvasSize(int w, int h)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, w, 0, h, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char *argv[])
{
    InitRandomizer();
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(1020, 840);
    glutCreateWindow("Rush Hour");
    SetCanvasSize(1020, 840);

    glutDisplayFunc(GameDisplay);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutMainLoop();
    return 0;
}