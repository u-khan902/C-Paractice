#include <iostream>
#include <cstdlib>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <vector>
#include <ctime>

using namespace std;

/* ---------- CONSTANTS ---------- */
const int width = 40;
const int height = 20;

/* ---------- ENUM ---------- */
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };

/* ---------- GLOBAL VARIABLES ---------- */
int x, y;
int foodX, foodY;
int score;
eDirection dir;
bool gameOver;
vector<pair<int,int>> snakeBody;

/* ---------- LINUX GETCH ---------- */
int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

/* ---------- LINUX KBHIT ---------- */
bool kbhit() {
    termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return true;
    }
    return false;
}

/* ---------- SETUP ---------- */
void setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;

    srand(time(0));
    foodX = rand() % (width - 1);
    foodY = rand() % (height - 1);

    score = 0;
    snakeBody.clear();
}

/* ---------- DRAW BOARD ---------- */
void drawBoard() {
    system("clear");
    cout << "Score: " << score << endl;

    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0)
                cout << "#";

            if (i == y && j == x)
                cout << "O";          // Snake head
            else if (i == foodY && j == foodX)
                cout << "F";          // Food
            else {
                bool printTail = false;
                for (auto t : snakeBody) {
                    if (t.first == j && t.second == i) {
                        cout << "o";  // Snake body
                        printTail = true;
                        break;
                    }
                }
                if (!printTail)
                    cout << " ";
            }

            if (j == width - 1)
                cout << "#";
        }
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;
}

/* ---------- INPUT ---------- */
void input() {
    if (kbhit()) {
        switch (getch()) {
            case 'a': dir = LEFT;  break;
            case 'd': dir = RIGHT; break;
            case 'w': dir = UP;    break;
            case 's': dir = DOWN;  break;
            case 'x': gameOver = true; break;
        }
    }
}

/* ---------- LOGIC ---------- */
void logic() {
    int prevX = x;
    int prevY = y;
    int prev2X, prev2Y;

    for (size_t i = 0; i < snakeBody.size(); i++) {
        prev2X = snakeBody[i].first;
        prev2Y = snakeBody[i].second;
        snakeBody[i] = {prevX, prevY};
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default: break;
    }

    // Food eaten
    if (x == foodX && y == foodY) {
        score += 10;
        foodX = rand() % (width - 1);
        foodY = rand() % (height - 1);
        snakeBody.push_back({prevX, prevY});
    }

    // Wall collision
    if (x < 0 || x >= width || y < 0 || y >= height)
        gameOver = true;

    // Self collision
    for (auto segment : snakeBody) {
        if (segment.first == x && segment.second == y)
            gameOver = true;
    }
}

/* ---------- MAIN ---------- */
int main() {
    setup();

    while (!gameOver) {
        drawBoard();
        input();
        logic();
        usleep(300000);   // speed
    }

    system("clear");
    cout << "==========================" << endl;
    cout << "        GAME OVER         " << endl;
    cout << "      Final Score: " << score << endl;
    cout << "==========================" << endl;

    return 0;
}
