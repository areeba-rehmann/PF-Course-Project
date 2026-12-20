// Name: Areeba Rehman
// Student ID: 260201053
// Section: CS 07 A

#include "util.h"
#include <cstdlib>
#include <string>

using namespace std;

const int ROWS = 20;
const int COLS = 20;
const int CELL = 40;
const int BOARD_X = 20;
const int BOARD_Y = 20;

int board[ROWS][COLS] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 2, 0},
    {0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 2, 0},
    {0, 1, 0, 1, 1, 1, 0, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0},
    {0, 1, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 1, 1, 1, 1, 0, 0, 2, 0},
    {0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 2, 2, 2, 2, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 2, 0},
    {0, 0, 0, 0, 2, 2, 2, 2, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 2, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0},
    {0, 2, 2, 2, 2, 0, 2, 0, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 2, 2, 2, 2, 0, 2, 0, 2, 2, 2, 2, 0, 0, 0, 0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0},
    {0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0},
    {0, 0, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

int screen = 0;
string playerName = "";
bool isYellowTaxi = true;
int score = 0;
int drops = 0;
int taxiRow = 0;
int taxiCol = 0;
bool hasPassenger = false;
int pickupRow = -1;
int pickupCol = -1;
int destRow = -1;
int destCol = -1;

const int NUM_OBS = 5;
int obsRow[NUM_OBS];
int obsCol[NUM_OBS];

const int NUM_PASS = 4;
int passRow[NUM_PASS];
int passCol[NUM_PASS];
bool passAlive[NUM_PASS];

int colToX(int c) { return BOARD_X + c * CELL; }
int rowToY(int r) { return BOARD_Y + (ROWS - 1 - r) * CELL; }

bool isRoad(int r, int c)
{
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS)
        return false;
    return board[r][c] == 0;
}

bool isTree(int r, int c)
{
    return r >= 0 && r < ROWS && c >= 0 && c < COLS && board[r][c] == 2;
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

bool isPassenger(int r, int c, int count = NUM_PASS)
{
    for (int i = 0; i < count; i++)
    {
        if (passAlive[i] && passRow[i] == r && passCol[i] == c)
            return true;
    }
    return false;
}

void pickFreeRoad(int &r, int &c, bool avoidObs, bool avoidPass, int passCount, int exR = -1, int exC = -1)
{
    for (int attempt = 0; attempt < 500; attempt++)
    {
        r = rand() % ROWS;
        c = rand() % COLS;
        if (!isRoad(r, c) || (r == 0 && c == 0) || (r == exR && c == exC))
            continue;
        if (avoidObs && isObstacle(r, c))
            continue;
        if (avoidPass && isPassenger(r, c, passCount))
            continue;
        return;
    }

    // random tries failed, just take the first free road tile
    for (int rr = 0; rr < ROWS; rr++)
    {
        for (int cc = 0; cc < COLS; cc++)
        {
            if (isRoad(rr, cc) && !(rr == exR && cc == exC))
            {
                r = rr;
                c = cc;
                return;
            }
        }
    }
}

void startNewGame()
{
    score = 0;
    drops = 0;
    taxiRow = 0;
    taxiCol = 0;
    hasPassenger = false;
    pickupRow = -1;
    pickupCol = -1;
    destRow = -1;
    destCol = -1;

    for (int i = 0; i < NUM_OBS; i++)
        pickFreeRoad(obsRow[i], obsCol[i], true, false, 0);

    for (int i = 0; i < NUM_PASS; i++)
    {
        passAlive[i] = false;
        pickFreeRoad(passRow[i], passCol[i], true, true, NUM_PASS);
        passAlive[i] = true;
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
        {
            // bumping into a tree costs points, same as hitting any other obstacle
            if (isTree(nr, nc))
                score -= isYellowTaxi ? 4 : 2;
            break;
        }
        taxiRow = nr;
        taxiCol = nc;

        // hitting an obstacle costs points (yellow is heavier, so it hurts more)
        for (int i = 0; i < NUM_OBS; i++)
            if (taxiRow == obsRow[i] && taxiCol == obsCol[i])
                score -= isYellowTaxi ? 4 : 2;

        // running over a waiting passenger is a bigger penalty
        for (int i = 0; i < NUM_PASS; i++)
            if (passAlive[i] && taxiRow == passRow[i] && taxiCol == passCol[i])
                score -= 5;
    }
}

void drawTree(int x, int y)
{
    // tree: brown rectangle trunk with three green circles for the leaves
    DrawRoundRect(x + 17, y + 4, 6, 14, colors[BROWN], 1);
    DrawCircle(x + 20, y + 26, 9, colors[GREEN]);
    DrawCircle(x + 13, y + 21, 7, colors[GREEN]);
    DrawCircle(x + 27, y + 21, 7, colors[GREEN]);
}

void drawObstacle(int row, int col)
{
    // box
    DrawSquare(colToX(col) + 8, rowToY(row) + 8, 24, colors[BROWN]);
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
                if (board[r][c] == 2)
                    drawTree(colToX(c), rowToY(r));
            }
        }

        // drop-off tile only shows while carrying someone
        if (hasPassenger)
            DrawSquare(colToX(destCol), rowToY(destRow), CELL - 1, colors[GREEN]);

        for (int i = 0; i < NUM_OBS; i++)
        {
            drawObstacle(obsRow[i], obsCol[i]);
        }

        // passengers are drawn as stick figures
        for (int i = 0; i < NUM_PASS; i++)
        {
            if (passAlive[i])
            {
                int cx = colToX(passCol[i]) + 20;
                int cy = rowToY(passRow[i]) + 10;
                DrawLine(cx, cy, cx, cy + 12, 2, colors[BLACK]);
                DrawCircle(cx, cy + 16, 4, colors[BLACK]);
            }
        }

        int tColor = isYellowTaxi ? YELLOW : RED;
        DrawSquare(colToX(taxiCol) + 6, rowToY(taxiRow) + 6, 28, colors[tColor]);

        DrawString(840, 760, "Score: " + to_string(score), colors[GREEN]);
        DrawString(840, 680, "Drops: " + to_string(drops), colors[WHITE]);
        DrawString(840, 580, "SPACE: Pick/Drop", colors[YELLOW]);
    }

    glutSwapBuffers();
}

void NonPrintableKeys(int key, int x, int y)
{
    if (screen != 4)
        return;

    // row 0 is the TOP of the screen, so UP means row - 1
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
        startNewGame();
        screen = 4;
    }
    else if (screen == 4 && key == ' ')
    {
        if (!hasPassenger)
        {
            // pick up any passenger on or next to the taxi
            for (int i = 0; i < NUM_PASS; i++)
            {
                int dist = abs(taxiRow - passRow[i]) + abs(taxiCol - passCol[i]);
                if (passAlive[i] && dist <= 1)
                {
                    pickupRow = passRow[i];
                    pickupCol = passCol[i];
                    passAlive[i] = false;
                    hasPassenger = true;
                    pickFreeRoad(destRow, destCol, true, false, 0, pickupRow, pickupCol);
                    break;
                }
            }
        }
        else if (taxiRow == destRow && taxiCol == destCol)
        {
            hasPassenger = false;
            score += 10;
            drops++;

            // bring a new passenger into the first empty slot
            for (int i = 0; i < NUM_PASS; i++)
            {
                if (!passAlive[i])
                {
                    pickFreeRoad(passRow[i], passCol[i], true, true, NUM_PASS);
                    passAlive[i] = true;
                    break;
                }
            }
        }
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