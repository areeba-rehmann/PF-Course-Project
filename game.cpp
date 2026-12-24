// Name: Areeba Rehman
// Student ID: 260201053
// Section: CS 07 A

#include "util.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <cmath>
#include <algorithm>

using namespace std;

const int ROWS = 20;
const int COLS = 20;
const int CELL = 40;
const int BOARD_X = 20;
const int BOARD_Y = 20;

// 0 = road (white), 1 = building (black), 2 = tree (blocks the taxi like a building)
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
int ticks = 0;

// Pixel-based taxi position (top-left of cell)
float taxiX = BOARD_X;
float taxiY = BOARD_Y + (ROWS - 1) * CELL;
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

int numCars = 4;
int *carRow = nullptr;
int *carCol = nullptr;
float *carX = nullptr;
float *carY = nullptr;
bool *carPassed = nullptr;
bool *carHit = nullptr; // true while the taxi is still touching that car (a crash counts once)
bool obsHit[NUM_OBS];   // same idea for each obstacle
bool passHit[NUM_PASS]; // same idea for each passenger
bool touchingTree = false; // true while the taxi is still pressed against a tree
int carTick = 0;
int carSpeed = 6;

string topNames[5];
int topScores[5];
int topCount = 0;

// ---------------------------------------------------------------------------
// Coordinate helpers
// ---------------------------------------------------------------------------

int colToX(int c)
{
    return BOARD_X + c * CELL;
}

int rowToY(int r)
{
    return BOARD_Y + (ROWS - 1 - r) * CELL;
}

int xToCol(float x)
{
    int col = (int)floor((x + CELL * 0.5f - BOARD_X) / CELL);
    return max(0, min(COLS - 1, col));
}

int yToRow(float y)
{
    int row = ROWS - 1 - (int)floor((y + CELL * 0.5f - BOARD_Y) / CELL);
    return max(0, min(ROWS - 1, row));
}

// ---------------------------------------------------------------------------
// Tile / entity queries
// ---------------------------------------------------------------------------

bool isRoad(int r, int c)
{
    return r >= 0 && r < ROWS && c >= 0 && c < COLS && board[r][c] == 0;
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
        {
            return true;
        }
    }
    return false;
}

bool isCar(int r, int c, int count)
{
    if (!carRow || !carCol)
    {
        return false;
    }

    for (int i = 0; i < count; i++)
    {
        if (carRow[i] == r && carCol[i] == c)
        {
            return true;
        }
    }
    return false;
}

bool isPassenger(int r, int c, int count = NUM_PASS)
{
    for (int i = 0; i < count; i++)
    {
        if (passAlive[i] && passRow[i] == r && passCol[i] == c)
        {
            return true;
        }
    }
    return false;
}

void pickFreeRoad(int &r, int &c, bool avoidObs, bool avoidCars, bool avoidPass,
                  int carCount, int passCount, int exR = -1, int exC = -1)
{
    for (int attempt = 0; attempt < 500; attempt++)
    {
        r = rand() % ROWS;
        c = rand() % COLS;

        if (!isRoad(r, c) || (r == 0 && c == 0) || (r == exR && c == exC))
        {
            continue;
        }
        if (avoidObs && isObstacle(r, c))
        {
            continue;
        }
        if (avoidCars && isCar(r, c, carCount))
        {
            continue;
        }
        if (avoidPass && isPassenger(r, c, passCount))
        {
            continue;
        }
        return;
    }

    // Fallback: take the first free road tile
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

// ---------------------------------------------------------------------------
// High scores
// ---------------------------------------------------------------------------

void loadScores()
{
    topCount = 0;
    ifstream fin("highscores.txt");
    while (topCount < 5 && fin >> topNames[topCount] >> topScores[topCount])
    {
        topCount++;
    }
    fin.close();
}

void saveScore()
{
    string name = playerName == "" ? "Player" : playerName;

    if (topCount < 5)
    {
        topNames[topCount] = name;
        topScores[topCount] = score;
        topCount++;
    }
    else if (score > topScores[4])
    {
        topNames[4] = name;
        topScores[4] = score;
    }

    // Sort descending by score
    for (int i = 0; i < topCount; i++)
    {
        for (int j = i + 1; j < topCount; j++)
        {
            if (topScores[j] > topScores[i])
            {
                swap(topScores[i], topScores[j]);
                swap(topNames[i], topNames[j]);
            }
        }
    }

    ofstream fout("highscores.txt");
    for (int i = 0; i < topCount; i++)
    {
        fout << topNames[i] << " " << topScores[i] << "\n";
    }
    fout.close();
}

// ---------------------------------------------------------------------------
// Car memory management
// ---------------------------------------------------------------------------

void freeCars()
{
    delete[] carRow;
    delete[] carCol;
    delete[] carX;
    delete[] carY;
    delete[] carPassed;
    delete[] carHit;

    carRow = nullptr;
    carCol = nullptr;
    carX = nullptr;
    carY = nullptr;
    carPassed = nullptr;
    carHit = nullptr;
}

void startNewGame()
{
    score = 0;
    drops = 0;
    touchingTree = false;
    for (int i = 0; i < NUM_OBS; i++)
        obsHit[i] = false;
    for (int i = 0; i < NUM_PASS; i++)
        passHit[i] = false;
    ticks = 0;
    taxiRow = 0;
    taxiCol = 0;
    taxiX = (float)colToX(taxiCol);
    taxiY = (float)rowToY(taxiRow);
    hasPassenger = false;
    pickupRow = -1;
    pickupCol = -1;
    destRow = -1;
    destCol = -1;
    carTick = 0;
    carSpeed = 6;

    for (int i = 0; i < NUM_OBS; i++)
    {
        pickFreeRoad(obsRow[i], obsCol[i], true, false, false, 0, 0);
    }

    freeCars();
    numCars = 4;
    carRow = new int[numCars];
    carCol = new int[numCars];
    carX = new float[numCars];
    carY = new float[numCars];
    carPassed = new bool[numCars];
    carHit = new bool[numCars];

    for (int i = 0; i < numCars; i++)
    {
        pickFreeRoad(carRow[i], carCol[i], true, true, false, i, 0);
        carX[i] = (float)colToX(carCol[i]);
        carY[i] = (float)rowToY(carRow[i]);
        carPassed[i] = false;
        carHit[i] = false;
    }

    for (int i = 0; i < NUM_PASS; i++)
    {
        passAlive[i] = false;
        pickFreeRoad(passRow[i], passCol[i], true, true, true, numCars, NUM_PASS);
        passAlive[i] = true;
    }
}

void addCar()
{
    int *newR = new int[numCars + 1];
    int *newC = new int[numCars + 1];
    float *newX = new float[numCars + 1];
    float *newY = new float[numCars + 1];
    bool *newP = new bool[numCars + 1];
    bool *newH = new bool[numCars + 1];

    for (int i = 0; i < numCars; i++)
    {
        newR[i] = carRow[i];
        newC[i] = carCol[i];
        newX[i] = carX[i];
        newY[i] = carY[i];
        newP[i] = carPassed[i];
        newH[i] = carHit[i];
    }

    pickFreeRoad(newR[numCars], newC[numCars], true, true, true, numCars, NUM_PASS);
    newX[numCars] = (float)colToX(newC[numCars]);
    newY[numCars] = (float)rowToY(newR[numCars]);
    newP[numCars] = false;
    newH[numCars] = false;

    freeCars();
    carRow = newR;
    carCol = newC;
    carX = newX;
    carY = newY;
    carPassed = newP;
    carHit = newH;
    numCars++;
}

// ---------------------------------------------------------------------------
// Movement
// ---------------------------------------------------------------------------

// Pixel-based taxi movement with road-tile collision clamping
void moveTaxiPixels(float dx, float dy)
{
    float nx = taxiX + dx;
    float ny = taxiY + dy;

    // Check corners of the taxi's bounding box against road tiles
    float margin = 6.0f;
    float left = nx + margin;
    float right = nx + CELL - margin;
    float bottom = ny + margin;
    float top = ny + CELL - margin;

    int cMin = max(0, min(COLS - 1, (int)floor((left - BOARD_X) / CELL)));
    int cMax = max(0, min(COLS - 1, (int)floor((right - BOARD_X) / CELL)));
    int rTop = max(0, min(ROWS - 1, ROWS - 1 - (int)floor((top - BOARD_Y) / CELL)));
    int rBot = max(0, min(ROWS - 1, ROWS - 1 - (int)floor((bottom - BOARD_Y) / CELL)));

    // the taxi must also stay inside the board (the tile lookups above are clamped,
    // so without this check it could drive off the edge)
    bool blocked = left < BOARD_X || right > BOARD_X + COLS * CELL ||
                   bottom < BOARD_Y || top > BOARD_Y + ROWS * CELL;
    for (int r = rTop; r <= rBot && !blocked; r++)
    {
        for (int c = cMin; c <= cMax && !blocked; c++)
        {
            if (!isRoad(r, c))
            {
                blocked = true;
            }
        }
    }

    if (blocked)
    {
        // bumping into a tree costs points, but only once until the taxi drives away from it
        bool hitsTree = false;
        for (int r = rTop; r <= rBot; r++)
            for (int c = cMin; c <= cMax; c++)
                if (isTree(r, c))
                    hitsTree = true;

        if (hitsTree && !touchingTree)
        {
            score -= isYellowTaxi ? 4 : 2;
            touchingTree = true;
        }
        return;
    }

    touchingTree = false;

    taxiX = nx;
    taxiY = ny;
    taxiRow = yToRow(taxiY);
    taxiCol = xToCol(taxiX);

    // Obstacles: the penalty is applied once per crash, not on every step while overlapping
    for (int i = 0; i < NUM_OBS; i++)
    {
        bool touching = (taxiRow == obsRow[i] && taxiCol == obsCol[i]);

        if (touching && !obsHit[i])
        {
            score -= isYellowTaxi ? 4 : 2;
        }
        obsHit[i] = touching;
    }

    // Cars: crash penalty once per crash, +1 once per overtake
    for (int i = 0; i < numCars; i++)
    {
        int distance = abs(taxiRow - carRow[i]) + abs(taxiCol - carCol[i]);
        bool touching = (distance == 0);

        if (touching && !carHit[i])
        {
            score -= isYellowTaxi ? 2 : 3;
        }
        carHit[i] = touching;

        if (touching)
        {
            carPassed[i] = true;
        }
        else if (!carPassed[i] && distance <= 1)
        {
            score += 1;
            carPassed[i] = true;
        }
        else if (distance > 3)
        {
            carPassed[i] = false;
        }
    }

    // Passengers (hitting one is a penalty, counted once per hit)
    for (int i = 0; i < NUM_PASS; i++)
    {
        bool touching = passAlive[i] && taxiRow == passRow[i] && taxiCol == passCol[i];

        if (touching && !passHit[i])
        {
            score -= 5;
        }
        passHit[i] = touching;
    }
}

void pickNextCarTargets()
{
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    for (int i = 0; i < numCars; i++)
    {
        int order[4] = {0, 1, 2, 3};

        // Shuffle the direction order
        for (int k = 3; k > 0; k--)
        {
            swap(order[k], order[rand() % (k + 1)]);
        }

        // Take the first direction that lands on a road
        for (int k = 0; k < 4; k++)
        {
            int nr = carRow[i] + dr[order[k]];
            int nc = carCol[i] + dc[order[k]];

            if (isRoad(nr, nc))
            {
                carRow[i] = nr;
                carCol[i] = nc;
                break;
            }
        }
    }
}

void updateCarPixels()
{
    if (!carX || !carY || !carRow || !carCol)
    {
        return;
    }

    float speed = isYellowTaxi ? 5.0f : 4.0f;

    for (int i = 0; i < numCars; i++)
    {
        float tx = (float)colToX(carCol[i]);
        float ty = (float)rowToY(carRow[i]);
        float dx = tx - carX[i];
        float dy = ty - carY[i];
        float dist = sqrt(dx * dx + dy * dy);

        if (dist <= speed)
        {
            carX[i] = tx;
            carY[i] = ty;
        }
        else
        {
            carX[i] += (dx / dist) * speed;
            carY[i] += (dy / dist) * speed;
        }
    }
}

// ---------------------------------------------------------------------------
// Drawing helpers
// ---------------------------------------------------------------------------

// A single wheel: black tyre with a small white hubcap
void drawWheel(int cx, int cy)
{
    DrawCircle(cx, cy, 5, colors[BLACK]);
    DrawCircle(cx, cy, 2, colors[WHITE]);
}

void drawCar(int i)
{
    int x = (int)carX[i] + 6;
    int y = (int)carY[i] + 10;

    DrawRoundRect(x, y, 28, 16, colors[BLUE], 3);
    drawWheel(x + 7, y);
    drawWheel(x + 21, y);
}

void drawTaxi()
{
    int x = (int)taxiX + 6;
    int y = (int)taxiY + 6;

    DrawSquare(x, y, 28, colors[isYellowTaxi ? YELLOW : RED]);
    drawWheel(x + 7, y);
    drawWheel(x + 21, y);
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

void drawGame()
{
    // Board
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            DrawSquare(colToX(c), rowToY(r), CELL - 1, colors[(board[r][c] == 1) ? BLACK : WHITE]);
            if (board[r][c] == 2)
            {
                drawTree(colToX(c), rowToY(r));
            }
        }
    }

    // Drop-off point
    if (hasPassenger)
    {
        DrawSquare(colToX(destCol), rowToY(destRow), CELL - 1, colors[GREEN]);
    }

    // Obstacles
    for (int i = 0; i < NUM_OBS; i++)
    {
        drawObstacle(obsRow[i], obsCol[i]);
    }

    // Waiting passengers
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

    // Other cars
    for (int i = 0; i < numCars; i++)
    {
        drawCar(i);
    }

    // Player taxi
    drawTaxi();

    // HUD
    int secLeft = max(0, 180 - ticks / 10);
    DrawString(840, 760, "Score: " + to_string(score), colors[GREEN]);
    DrawString(840, 720, "Time: " + to_string(secLeft) + "s", colors[CYAN]);
    DrawString(840, 680, "Drops: " + to_string(drops), colors[WHITE]);
    DrawString(840, 640, "Cars: " + to_string(numCars), colors[WHITE]);
    DrawString(840, 580, "SPACE: Pick/Drop", colors[YELLOW]);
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
    else if (screen == 1)
    {
        DrawString(380, 620, "TOP 5 SCORES", colors[YELLOW]);
        for (int i = 0; i < topCount; i++)
        {
            DrawString(360, 550 - i * 40,
                       to_string(i + 1) + ". " + topNames[i] + " - " + to_string(topScores[i]),
                       colors[WHITE]);
        }
        DrawString(350, 300, "Press B for Menu", colors[CYAN]);
    }
    else if (screen == 2)
    {
        DrawString(360, 550, "CHOOSE TAXI", colors[YELLOW]);
        DrawString(360, 490, "1. Yellow (Faster)", colors[YELLOW]);
        DrawString(360, 440, "2. Red", colors[RED]);
        DrawString(360, 390, "3. Random", colors[CYAN]);
    }
    else if (screen == 3)
    {
        DrawString(360, 550, "ENTER NAME: " + playerName + "_", colors[WHITE]);
        DrawString(360, 480, "Press ENTER to start", colors[CYAN]);
    }
    else if (screen == 4)
    {
        drawGame();
    }
    else if (screen == 5)
    {
        DrawString(380, 550, score >= 100 ? "YOU WIN!" : "GAME OVER", colors[YELLOW]);
        DrawString(380, 490, "Score: " + to_string(score), colors[WHITE]);
        DrawString(380, 430, "Press M for Menu", colors[CYAN]);
    }

    glutSwapBuffers();
}

// ---------------------------------------------------------------------------
// Input
// ---------------------------------------------------------------------------

void NonPrintableKeys(int key, int x, int y)
{
    if (screen != 4)
    {
        return;
    }

    float step = isYellowTaxi ? 12.0f : 8.0f;

    if (key == GLUT_KEY_UP)
    {
        moveTaxiPixels(0.0f, step);
    }
    if (key == GLUT_KEY_DOWN)
    {
        moveTaxiPixels(0.0f, -step);
    }
    if (key == GLUT_KEY_LEFT)
    {
        moveTaxiPixels(-step, 0.0f);
    }
    if (key == GLUT_KEY_RIGHT)
    {
        moveTaxiPixels(step, 0.0f);
    }

    glutPostRedisplay();
}

void PrintableKeys(unsigned char key, int x, int y)
{
    if (key == 27)
    {
        exit(0);
    }

    if (screen == 0)
    {
        if (key == '1')
        {
            screen = 2;
        }
        if (key == '2')
        {
            loadScores();
            screen = 1;
        }
    }
    else if (screen == 1 && (key == 'b' || key == 'B'))
    {
        screen = 0;
    }
    else if (screen == 2)
    {
        if (key == '1')
        {
            isYellowTaxi = true;
            screen = 3;
        }
        if (key == '2')
        {
            isYellowTaxi = false;
            screen = 3;
        }
        if (key == '3')
        {
            isYellowTaxi = (rand() % 2 == 0);
            screen = 3;
        }
    }
    else if (screen == 3)
    {
        if (key == 13)
        {
            startNewGame();
            screen = 4;
        }
        else if (key == 8 && !playerName.empty())
        {
            playerName.pop_back();
        }
        else if (key >= 32 && key <= 126 && playerName.size() < 10)
        {
            playerName += key;
        }
    }
    else if (screen == 4 && key == ' ')
    {
        float taxiCenterX = taxiX + CELL * 0.5f;
        float taxiCenterY = taxiY + CELL * 0.5f;

        if (!hasPassenger)
        {
            // Try to pick up a nearby passenger
            for (int i = 0; i < NUM_PASS; i++)
            {
                float px = colToX(passCol[i]) + CELL * 0.5f;
                float py = rowToY(passRow[i]) + CELL * 0.5f;
                float dist = hypot(taxiCenterX - px, taxiCenterY - py);

                if (passAlive[i] && dist <= CELL * 1.4f)
                {
                    pickupRow = passRow[i];
                    pickupCol = passCol[i];
                    passAlive[i] = false;
                    hasPassenger = true;
                    pickFreeRoad(destRow, destCol, true, false, false, numCars, NUM_PASS, pickupRow, pickupCol);
                    break;
                }
            }
        }
        else
        {
            // Try to drop the passenger at the destination
            float dx = colToX(destCol) + CELL * 0.5f;
            float dy = rowToY(destRow) + CELL * 0.5f;
            float dist = hypot(taxiCenterX - dx, taxiCenterY - dy);

            if (dist <= CELL * 0.85f)
            {
                hasPassenger = false;
                score += 10;
                drops++;

                if (drops % 2 == 0)
                {
                    addCar();
                    if (carSpeed > 2)
                    {
                        carSpeed--;
                    }
                }

                // Respawn a passenger in the first free slot
                for (int i = 0; i < NUM_PASS; i++)
                {
                    if (!passAlive[i])
                    {
                        pickFreeRoad(passRow[i], passCol[i], true, true, true, numCars, NUM_PASS);
                        passAlive[i] = true;
                        break;
                    }
                }
            }
        }
    }
    else if (screen == 5 && (key == 'm' || key == 'M'))
    {
        screen = 0;
    }

    glutPostRedisplay();
}

// ---------------------------------------------------------------------------
// Game loop
// ---------------------------------------------------------------------------

void Timer(int unused)
{
    if (screen == 4)
    {
        ticks++;

        if (++carTick >= carSpeed)
        {
            carTick = 0;
            pickNextCarTargets();
        }

        updateCarPixels();

        if (ticks >= 1800)
        {
            saveScore();
            screen = 5;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(100, Timer, 0);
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
    loadScores();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(1020, 840);
    glutCreateWindow("Rush Hour");
    SetCanvasSize(1020, 840);

    glutDisplayFunc(GameDisplay);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutTimerFunc(100, Timer, 0);

    glutMainLoop();
    freeCars();
    return 0;
}