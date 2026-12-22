// Name: Areeba Rehman
// Student ID: 260201053
// Section: CS 07 A

#include "util.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <algorithm>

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

// 0 = menu, 1 = leaderboard, 2 = choose taxi, 3 = enter name, 4 = game, 5 = game over
int screen = 0;
string playerName = "";
bool isYellowTaxi = true;
int score = 0;
int drops = 0;
int ticks = 0;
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

// traffic cars live in dynamic arrays because the number grows during the game
int numCars = 4;
int *carRow = nullptr;
int *carCol = nullptr;
bool *carPassed = nullptr;
int carTick = 0;
int carSpeed = 6;

string topNames[5];
int topScores[5];
int topCount = 0;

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

bool isCar(int r, int c, int count)
{
    if (!carRow || !carCol)
        return false;
    for (int i = 0; i < count; i++)
    {
        if (carRow[i] == r && carCol[i] == c)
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

void pickFreeRoad(int &r, int &c, bool avoidObs, bool avoidCars, bool avoidPass, int carCount, int passCount, int exR = -1, int exC = -1)
{
    for (int attempt = 0; attempt < 500; attempt++)
    {
        r = rand() % ROWS;
        c = rand() % COLS;
        if (!isRoad(r, c) || (r == 0 && c == 0) || (r == exR && c == exC))
            continue;
        if (avoidObs && isObstacle(r, c))
            continue;
        if (avoidCars && isCar(r, c, carCount))
            continue;
        if (avoidPass && isPassenger(r, c, passCount))
            continue;
        return;
    }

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

void loadScores()
{
    topCount = 0;
    ifstream fin("highscores.txt");
    while (topCount < 5 && fin >> topNames[topCount] >> topScores[topCount])
        topCount++;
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
        fout << topNames[i] << " " << topScores[i] << "\n";
    fout.close();
}

void freeCars()
{
    delete[] carRow;
    delete[] carCol;
    delete[] carPassed;
    carRow = nullptr;
    carCol = nullptr;
    carPassed = nullptr;
}

void startNewGame()
{
    score = 0;
    drops = 0;
    ticks = 0;
    taxiRow = 0;
    taxiCol = 0;
    hasPassenger = false;
    pickupRow = -1;
    pickupCol = -1;
    destRow = -1;
    destCol = -1;
    carTick = 0;
    carSpeed = 6;

    for (int i = 0; i < NUM_OBS; i++)
        pickFreeRoad(obsRow[i], obsCol[i], true, false, false, 0, 0);

    // always restart with 4 cars, free the old ones first
    freeCars();
    numCars = 4;
    carRow = new int[numCars];
    carCol = new int[numCars];
    carPassed = new bool[numCars];
    for (int i = 0; i < numCars; i++)
    {
        pickFreeRoad(carRow[i], carCol[i], true, true, false, i, 0);
        carPassed[i] = false;
    }

    for (int i = 0; i < NUM_PASS; i++)
    {
        passAlive[i] = false;
        pickFreeRoad(passRow[i], passCol[i], true, true, true, numCars, NUM_PASS);
        passAlive[i] = true;
    }
}

// grows the car arrays by one (allocate bigger, copy, delete old)
void addCar()
{
    int *newR = new int[numCars + 1];
    int *newC = new int[numCars + 1];
    bool *newP = new bool[numCars + 1];
    for (int i = 0; i < numCars; i++)
    {
        newR[i] = carRow[i];
        newC[i] = carCol[i];
        newP[i] = carPassed[i];
    }
    pickFreeRoad(newR[numCars], newC[numCars], true, true, true, numCars, NUM_PASS);
    newP[numCars] = false;

    freeCars();
    carRow = newR;
    carCol = newC;
    carPassed = newP;
    numCars++;
}

// every car takes one random step onto a neighbouring road tile
void moveCars()
{
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    for (int i = 0; i < numCars; i++)
    {
        int order[4] = {0, 1, 2, 3};
        for (int k = 3; k > 0; k--)
            swap(order[k], order[rand() % (k + 1)]);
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

        for (int i = 0; i < NUM_OBS; i++)
            if (taxiRow == obsRow[i] && taxiCol == obsCol[i])
                score -= isYellowTaxi ? 4 : 2;

        // crash = penalty, close pass = +1 (only once per car until we get away again)
        for (int i = 0; i < numCars; i++)
        {
            int dist = abs(taxiRow - carRow[i]) + abs(taxiCol - carCol[i]);
            if (dist == 0)
            {
                score -= isYellowTaxi ? 2 : 3;
                carPassed[i] = true;
            }
            else if (!carPassed[i] && dist <= 1)
            {
                score += 1;
                carPassed[i] = true;
            }
            else if (dist > 3)
                carPassed[i] = false;
        }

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
    else if (screen == 1)
    {
        DrawString(380, 620, "TOP 5 SCORES", colors[YELLOW]);
        for (int i = 0; i < topCount; i++)
            DrawString(360, 550 - i * 40, to_string(i + 1) + ". " + topNames[i] + " - " + to_string(topScores[i]), colors[WHITE]);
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

        if (hasPassenger)
            DrawSquare(colToX(destCol), rowToY(destRow), CELL - 1, colors[GREEN]);

        for (int i = 0; i < NUM_OBS; i++)
        {
            drawObstacle(obsRow[i], obsCol[i]);
        }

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

        // traffic cars: blue body with two wheels
        for (int i = 0; i < numCars; i++)
        {
            int x = colToX(carCol[i]) + 6;
            int y = rowToY(carRow[i]) + 10;
            DrawRoundRect(x, y, 28, 16, colors[BLUE], 3);
            DrawCircle(x + 7, y, 4, colors[BLACK]);
            DrawCircle(x + 21, y, 4, colors[BLACK]);
        }

        int tColor = isYellowTaxi ? YELLOW : RED;
        DrawSquare(colToX(taxiCol) + 6, rowToY(taxiRow) + 6, 28, colors[tColor]);

        int secLeft = max(0, 180 - ticks / 10);
        DrawString(840, 760, "Score: " + to_string(score), colors[GREEN]);
        DrawString(840, 720, "Time: " + to_string(secLeft) + "s", colors[CYAN]);
        DrawString(840, 680, "Drops: " + to_string(drops), colors[WHITE]);
        DrawString(840, 640, "Cars: " + to_string(numCars), colors[WHITE]);
        DrawString(840, 580, "SPACE: Pick/Drop", colors[YELLOW]);
    }
    else if (screen == 5)
    {
        DrawString(380, 550, score >= 100 ? "YOU WIN!" : "GAME OVER", colors[YELLOW]);
        DrawString(380, 490, "Score: " + to_string(score), colors[WHITE]);
        DrawString(380, 430, "Press M for Menu", colors[CYAN]);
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

    if (screen == 0)
    {
        if (key == '1')
            screen = 2;
        if (key == '2')
        {
            loadScores();
            screen = 1;
        }
    }
    else if (screen == 1 && (key == 'b' || key == 'B'))
        screen = 0;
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
            playerName.pop_back();
        else if (key >= 32 && key <= 126 && playerName.size() < 10)
            playerName += key;
    }
    else if (screen == 4 && key == ' ')
    {
        if (!hasPassenger)
        {
            for (int i = 0; i < NUM_PASS; i++)
            {
                int dist = abs(taxiRow - passRow[i]) + abs(taxiCol - passCol[i]);
                if (passAlive[i] && dist <= 1)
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
        else if (taxiRow == destRow && taxiCol == destCol)
        {
            hasPassenger = false;
            score += 10;
            drops++;

            // every 2 drops: one more car and the cars move faster
            if (drops % 2 == 0)
            {
                addCar();
                if (carSpeed > 2)
                    carSpeed--;
            }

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
    else if (screen == 5 && (key == 'm' || key == 'M'))
        screen = 0;
    glutPostRedisplay();
}

void Timer(int unused)
{
    if (screen == 4)
    {
        ticks++;

        // cars step once every carSpeed ticks (lower carSpeed = faster traffic)
        if (++carTick >= carSpeed)
        {
            carTick = 0;
            moveCars();
        }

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
