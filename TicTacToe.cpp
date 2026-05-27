/*
 ╔══════════════════════════════════════════════════════╗
 ║          C++ MINI GAME SUITE  v1.0                   ║
 ║   Game 1 : Tic Tac Toe  (2-player / vs AI)           ║
 ║   Game 2 : Snake        (single-player)              ║
 ╚══════════════════════════════════════════════════════╝
*/

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <iomanip>
#include <thread>
#include <chrono>

#ifdef _WIN32
  #include <conio.h>
  #include <windows.h>
  #define CLEAR "cls"
  char getKey() { return (char)_getch(); }
#else
  #include <termios.h>
  #include <unistd.h>
  #define CLEAR "clear"
  // Raw-mode keyboard read for Unix
  char getKey() {
      struct termios oldt, newt;
      tcgetattr(STDIN_FILENO, &oldt);
      newt = oldt;
      newt.c_lflag &= ~(ICANON | ECHO);
      tcsetattr(STDIN_FILENO, TCSANOW, &newt);
      char ch = (char)getchar();
      tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
      return ch;
  }
#endif

using namespace std;

// ──────────────────────────────────────────────────────
//  SHARED UTILITIES
// ──────────────────────────────────────────────────────
void clrScreen()  { system(CLEAR); }
void pause(int ms){ this_thread::sleep_for(chrono::milliseconds(ms)); }

void banner(const string& title) {
    int w = 52;
    string bar(w, '=');
    int pad = (w - (int)title.size() - 2) / 2;
    cout << "\n" << bar << "\n";
    cout << "|" << string(pad, ' ') << title
         << string(w - pad - (int)title.size() - 2, ' ') << "|\n";
    cout << bar << "\n\n";
}

int safeInt(int lo, int hi) {
    int v;
    while (!(cin >> v) || v < lo || v > hi) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Enter a number between " << lo << " and " << hi << ": ";
    }
    return v;
}

// ══════════════════════════════════════════════════════
//  GAME 1 — TIC TAC TOE
// ══════════════════════════════════════════════════════
namespace TicTacToe {

    char board[3][3];
    int  scores[2] = {0, 0};   // scores[0]=X, scores[1]=O

    void resetBoard() {
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                board[r][c] = '1' + r * 3 + c;   // '1'..'9'
    }

    void draw() {
        cout << "\n";
        cout << "   Tic Tac Toe\n";
        cout << "  -----------\n";
        for (int r = 0; r < 3; r++) {
            cout << "  | ";
            for (int c = 0; c < 3; c++) {
                char ch = board[r][c];
                if      (ch == 'X') cout << "\033[1;31mX\033[0m";
                else if (ch == 'O') cout << "\033[1;34mO\033[0m";
                else                cout << ch;
                cout << " | ";
            }
            cout << "\n  -----------\n";
        }
        cout << "\n  Score  X: " << scores[0] << "   O: " << scores[1] << "\n\n";
    }

    bool checkWin(char p) {
        // rows & cols
        for (int i = 0; i < 3; i++) {
            if (board[i][0]==p && board[i][1]==p && board[i][2]==p) return true;
            if (board[0][i]==p && board[1][i]==p && board[2][i]==p) return true;
        }
        // diagonals
        if (board[0][0]==p && board[1][1]==p && board[2][2]==p) return true;
        if (board[0][2]==p && board[1][1]==p && board[2][0]==p) return true;
        return false;
    }

    bool isFull() {
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                if (board[r][c] != 'X' && board[r][c] != 'O') return false;
        return true;
    }

    bool makeMove(int cell, char p) {
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                if (board[r][c] == ('0' + cell)) { board[r][c] = p; return true; }
        return false;
    }

    // ── Simple AI (minimax lite) ──────────────────────
    int minimax(bool isMax) {
        if (checkWin('O')) return  10;
        if (checkWin('X')) return -10;
        if (isFull())      return   0;

        int best = isMax ? -100 : 100;
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                char& cell = board[r][c];
                if (cell != 'X' && cell != 'O') {
                    char saved = cell;
                    cell = isMax ? 'O' : 'X';
                    int score = minimax(!isMax);
                    cell = saved;
                    best = isMax ? max(best, score) : min(best, score);
                }
            }
        }
        return best;
    }

    void aiMove() {
        int bestVal = -100, br = -1, bc = -1;
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                char& cell = board[r][c];
                if (cell != 'X' && cell != 'O') {
                    char saved = cell;
                    cell = 'O';
                    int val = minimax(false);
                    cell = saved;
                    if (val > bestVal) { bestVal = val; br = r; bc = c; }
                }
            }
        }
        if (br >= 0) board[br][bc] = 'O';
    }

    void play() {
        clrScreen();
        banner("TIC TAC TOE");
        cout << "  Mode:  1) 2 Players   2) vs AI\n  > ";
        int mode = safeInt(1, 2);
        scores[0] = scores[1] = 0;

        while (true) {
            resetBoard();
            int  turn   = 0;   // 0=X, 1=O
            bool gameOn = true;
            char players[2] = {'X', 'O'};

            while (gameOn) {
                clrScreen();
                banner("TIC TAC TOE");
                draw();

                char cur = players[turn];

                if (mode == 2 && turn == 1) {
                    // AI turn
                    cout << "  AI (O) is thinking...\n";
                    pause(600);
                    aiMove();
                } else {
                    cout << "  Player " << cur << "'s turn. Pick cell (1-9): ";
                    int cell = safeInt(1, 9);
                    while (!makeMove(cell, cur)) {
                        cout << "  Cell taken! Pick another (1-9): ";
                        cell = safeInt(1, 9);
                    }
                }

                if (checkWin(cur)) {
                    clrScreen();
                    banner("TIC TAC TOE");
                    draw();
                    if (mode == 2 && turn == 1)
                        cout << "  AI wins! Better luck next time.\n\n";
                    else
                        cout << "  Player " << cur << " wins!\n\n";
                    scores[turn]++;
                    gameOn = false;
                } else if (isFull()) {
                    clrScreen();
                    banner("TIC TAC TOE");
                    draw();
                    cout << "  It's a DRAW!\n\n";
                    gameOn = false;
                } else {
                    turn ^= 1;
                }
            }

            cout << "  Play again?  1) Yes   2) No\n  > ";
            if (safeInt(1, 2) == 2) break;
        }
    }

} // namespace TicTacToe


// ══════════════════════════════════════════════════════
//  GAME 2 — SNAKE
// ══════════════════════════════════════════════════════
namespace Snake {

    const int W = 20, H = 16;

    struct Point { int x, y; };

    vector<Point> snake;
    Point         food;
    int           dx, dy;
    int           score, highScore = 0;
    bool          alive;

    // ANSI helpers
    void gotoxy(int x, int y) {
        cout << "\033[" << (y + 1) << ";" << (x * 2 + 1) << "H";
    }
    void hideCursor()  { cout << "\033[?25l"; }
    void showCursor()  { cout << "\033[?25h"; }

    void placeFood() {
        // pick a cell not occupied by snake
        do {
            food.x = rand() % W;
            food.y = rand() % H;
        } while ([&]{
            for (auto& s : snake)
                if (s.x == food.x && s.y == food.y) return true;
            return false;
        }());
    }

    void init() {
        snake.clear();
        int sx = W / 2, sy = H / 2;
        snake.push_back({sx,   sy});
        snake.push_back({sx-1, sy});
        snake.push_back({sx-2, sy});
        dx = 1; dy = 0;
        score = 0;
        alive = true;
        placeFood();
    }

    void drawBorder() {
        // top
        cout << "\033[1;1H";
        cout << "+" << string(W * 2, '-') << "+\n";
        // sides
        for (int r = 0; r < H; r++) {
            cout << "|" << string(W * 2, ' ') << "|\n";
        }
        // bottom
        cout << "+" << string(W * 2, '-') << "+\n";
        cout << "  Score: " << score << "   High Score: " << highScore << "   [WASD/arrows to move | Q to quit]\n";
    }

    void drawCell(int x, int y, const string& ch) {
        cout << "\033[" << (y + 2) << ";" << (x * 2 + 2) << "H" << ch;
    }

    void render() {
        // draw food
        drawCell(food.x, food.y, "\033[1;33m**\033[0m");
        // draw snake head
        drawCell(snake[0].x, snake[0].y, "\033[1;32m[]\033[0m");
        // draw snake body
        for (size_t i = 1; i < snake.size(); i++)
            drawCell(snake[i].x, snake[i].y, "\033[0;32m[]\033[0m");
        // update score line
        cout << "\033[" << (H + 3) << ";1H";
        cout << "  Score: " << score << "   High Score: " << highScore << "   [WASD/arrows | Q quit]  \n";
        cout.flush();
    }

    void clearCell(int x, int y) {
        drawCell(x, y, "  ");
    }

    // Non-blocking key check
#ifdef _WIN32
    bool kbhit_nb() { return _kbhit() != 0; }
    char readKey()  { return (char)_getch(); }
#else
    bool kbhit_nb() {
        struct termios oldt, newt;
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        newt.c_cc[VMIN]  = 0;
        newt.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        char ch = (char)getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return ch != (char)EOF && ch != 0 && ch != (char)255;
    }
    char readKey() {
        struct termios oldt, newt;
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        char ch = (char)getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return ch;
    }
#endif

    void update() {
        // save tail before move
        Point tail = snake.back();

        // move body
        for (int i = (int)snake.size() - 1; i > 0; i--)
            snake[i] = snake[i - 1];

        // move head
        snake[0].x += dx;
        snake[0].y += dy;

        // wall collision
        if (snake[0].x < 0 || snake[0].x >= W ||
            snake[0].y < 0 || snake[0].y >= H) {
            alive = false; return;
        }

        // self collision
        for (size_t i = 1; i < snake.size(); i++) {
            if (snake[i].x == snake[0].x && snake[i].y == snake[0].y) {
                alive = false; return;
            }
        }

        // eat food
        if (snake[0].x == food.x && snake[0].y == food.y) {
            score += 10;
            snake.push_back(tail);   // grow
            placeFood();
            drawCell(food.x, food.y, "\033[1;33m**\033[0m");
        } else {
            clearCell(tail.x, tail.y);
        }
    }

    void play() {
        clrScreen();
        banner("SNAKE GAME");
        cout << "  Controls: W/A/S/D or arrow keys\n";
        cout << "  Eat food (**) to grow and score!\n";
        cout << "  Don't hit walls or yourself!\n\n";
        cout << "  Press any key to start...";
        getKey();

        while (true) {
            init();
            clrScreen();
            hideCursor();
            drawBorder();
            render();

            // speed increases with score
            int delayMs = 180;

            while (alive) {
                // handle input
                if (kbhit_nb()) {
                    char k = readKey();
                    // arrow keys send ESC [ A/B/C/D on unix
                    if (k == '\033') {
                        getchar(); // '['
                        char dir = (char)getchar();
                        if (dir == 'A' && dy != 1)  { dx = 0; dy = -1; }
                        if (dir == 'B' && dy != -1) { dx = 0; dy =  1; }
                        if (dir == 'C' && dx != -1) { dx = 1; dy =  0; }
                        if (dir == 'D' && dx != 1)  { dx =-1; dy =  0; }
                    } else {
                        if ((k=='w'||k=='W') && dy != 1)  { dx = 0; dy =-1; }
                        if ((k=='s'||k=='S') && dy !=-1)  { dx = 0; dy = 1; }
                        if ((k=='d'||k=='D') && dx !=-1)  { dx = 1; dy = 0; }
                        if ((k=='a'||k=='A') && dx != 1)  { dx =-1; dy = 0; }
                        if (k=='q'||k=='Q') { alive = false; break; }
                    }
                }

                update();
                if (alive) render();

                // speed up as score grows
                delayMs = max(60, 180 - (score / 10) * 8);
                pause(delayMs);
            }

            if (score > highScore) highScore = score;

            showCursor();
            // position cursor below board
            cout << "\033[" << (H + 5) << ";1H";
            cout << "\n  Game Over!  Final Score: " << score
                 << "   High Score: " << highScore << "\n\n";
            cout << "  Play again?  1) Yes   2) No\n  > ";
            if (safeInt(1, 2) == 2) break;
        }
    }

} // namespace Snake


// ══════════════════════════════════════════════════════
//  MAIN MENU
// ══════════════════════════════════════════════════════
int main() {
    srand((unsigned)time(nullptr));

    while (true) {
        clrScreen();
        banner("C++ MINI GAME SUITE");
        cout << "  Select a game:\n\n";
        cout << "    1)  Tic Tac Toe\n";
        cout << "    2)  Snake\n";
        cout << "    0)  Exit\n\n";
        cout << "  > ";
        int choice = safeInt(0, 2);

        if (choice == 1) TicTacToe::play();
        else if (choice == 2) Snake::play();
        else {
            clrScreen();
            cout << "\n  Thanks for playing! Goodbye.\n\n";
            break;
        }
    }
    return 0;
}
