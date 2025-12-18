#include <iostream>
#include <windows.h>
#include <conio.h>
#include <climits>
#include <random>
#include <chrono>
using namespace std;

void move(int &px, int &py, int &ex, int &ey, int consolewidth, int consoleheight, int &score, int &level, int &health, int &ex1, int &ey1, bool &enemy1moveright, int &ex2, int &ey2, bool &enemy2moveright, bool &moveUpperRight, bool &enemy2movedown, int &ex3, int &ey3, bool &enemy3moveright, bool &moveUpperLeft, bool &enemy3movedown, int &enemy1Health, int &enemy2Health, int &enemy3Health, bool &level2reached, bool &level3reached, string headingcolor);
void printMaze(int consolewidth, int consoleheight, int score, int level, int health);
void Menu(int consolewidth, int consoleheight);
void Gameover(int consolewidth, int consoleheight);
void printObstacles(int consolewidth, int consoleheight);
bool checkObstacles(int x, int y);
bool pauseMenu(int consolewidth, int consoleheight);
void saveRegion(int x, int y, int w, int h, CHAR_INFO *buffer);
void restoreRegion(int x, int y, int w, int h, CHAR_INFO *buffer);
void move_enemy(int &ex1, int &ey1, bool &enemy1moveright, int &ex2, int &ey2, int consolewidth, bool &enemy2moveright, bool &moveUpperRight, bool &enemy2movedown, int &ex3, int &ey3, bool &enemy3moveright, bool &moveUpperLeft, bool &enemy3movedown, int &enemy1Health, int &enemy2Health, int &enemy3Health, int &level, int consoleheight, bool &level2reached, bool &level3reached, string headingcolor);

// ---------- player functions -------------
void printplayer(int px, int py);
void printenemy(int ex, int ey);
void erase_player_enemy(int px, int py);
// ------------ default functions -----------------
void setcolor(string hexcolor);
void gotoxy(int x, int y);
int random(int lower, int upper);
void getconsolemeasures(int &width, int &height);
void hideCursor();
void showCursor();
void maze();

int main()
{
    int consolewidth, consoleheight, Playerbullets[2][100], enemybullets[2][100], score = 0, level = 1, health = 100;
    getconsolemeasures(consolewidth, consoleheight);
    bool level2reached = false, level3reached = false;
    bool enemy1moveright = true, moveUpperRight = true, moveUpperLeft = true, enemy2moveright = false, enemy3moveright = true, enemy2movedown = false, enemy3movedown = true, playerInvincible = false;
    string headingcolor = "06";
    // ---- initial settings ----
    int ex1 = consolewidth / 2, ey1 = 6, ex2 = consolewidth - 6, ey2 = 6, ex3 = consolewidth - 1, ey3 = 5, enemy1Health = 5, enemy2Health = 5, enemy3Health = 5;
    int px = 1, py = consoleheight - 3, ex = consolewidth - 6, ey = 6; // console measures were not measured above
    hideCursor();
    for (int i = 0; i < 100; i++)
    {
        enemybullets[0][i] = INT_MIN;
        enemybullets[1][i] = INT_MIN;
        Playerbullets[0][i] = INT_MIN;
        Playerbullets[1][i] = INT_MIN;
    }
    setcolor(headingcolor);
    printMaze(consolewidth, consoleheight, score, level, health);
    printObstacles(consolewidth, consoleheight);
    move(px, py, ex, ey, consolewidth, consoleheight, score, level, health, ex1, ey1, enemy1moveright, ex2, ey2, enemy2moveright, moveUpperRight, enemy2movedown, ex3, ey3, enemy3moveright, moveUpperLeft, enemy3movedown, enemy1Health, enemy2Health, enemy3Health, level2reached, level3reached, headingcolor);
    return 0;
}
// =============================== main movement ======================================

// ======================================(+++++++++++++++++++++ over all movement ++++++++++++++++++++++)============================================================
void move(int &px, int &py, int &ex, int &ey, int consolewidth, int consoleheight, int &score, int &level, int &health, int &ex1, int &ey1, bool &enemy1moveright, int &ex2, int &ey2, bool &enemy2moveright, bool &moveUpperRight, bool &enemy2movedown, int &ex3, int &ey3, bool &enemy3moveright, bool &moveUpperLeft, bool &enemy3movedown, int &enemy1Health, int &enemy2Health, int &enemy3Health, bool &level2reached, bool &level3reached, string headingcolor)
{
    printplayer(px, py);
    DWORD lastEnemyMove = GetTickCount();
    DWORD enemyDelay = 150;

    while (true)
    {
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
        {
            while (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            {
            }
            bool wantExit = pauseMenu(consolewidth, consoleheight);
            if (wantExit)
            {
                setcolor("04");
                Gameover(consolewidth, consoleheight);
                setcolor("07");
                showCursor();
                exit(0);
            }
        }
        if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) && px < consolewidth - 6 && !checkObstacles(px + 5, py - 2) && !checkObstacles(px + 5, py - 1) && !checkObstacles(px + 5, py))
        {
            erase_player_enemy(px, py);
            px++;
            printplayer(px, py);
        }
        else if ((GetAsyncKeyState(VK_LEFT) & 0x8000) && px > 1 && !checkObstacles(px - 1, py - 2) && !checkObstacles(px - 1, py - 1) && !checkObstacles(px - 1, py))
        {
            erase_player_enemy(px, py);
            px--;
            printplayer(px, py);
        }
        else if ((GetAsyncKeyState(VK_UP) & 0x8000) && py > 6 && !checkObstacles(px, py - 3) && !checkObstacles(px + 1, py - 3) && !checkObstacles(px + 2, py - 3) && !checkObstacles(px + 3, py - 3) && !checkObstacles(px + 4, py - 3))
        {
            erase_player_enemy(px, py);
            py--;
            printplayer(px, py);
        }
        else if ((GetAsyncKeyState(VK_DOWN) & 0x8000) && py < consoleheight - 2 && !checkObstacles(px, py + 1) && !checkObstacles(px + 1, py + 1) && !checkObstacles(px + 2, py + 1) && !checkObstacles(px + 3, py + 1) && !checkObstacles(px + 4, py + 1))
        {
            erase_player_enemy(px, py);
            py++;
            printplayer(px, py);
        }
        if (GetTickCount() - lastEnemyMove >= enemyDelay)
        {
            move_enemy(ex1, ey1, enemy1moveright, ex2, ey2, consolewidth, enemy2moveright, moveUpperRight, enemy2movedown, ex3, ey3, enemy3moveright, moveUpperLeft, enemy3movedown, enemy1Health, enemy2Health, enemy3Health, level, consoleheight, level2reached, level3reached, headingcolor);
            lastEnemyMove = GetTickCount();
        }
        Sleep(20);
    }
}

bool checkObstacles(int x, int y)
{
    CHAR ch = ' ';
    DWORD read;
    COORD pos = {(SHORT)x, (SHORT)y};
    ReadConsoleOutputCharacterA(
        GetStdHandle(STD_OUTPUT_HANDLE),
        &ch,
        1,
        pos,
        &read);
    return (ch == '#');
}

// =============================== printing headers ======================================================
// -------------- maze print ----------------
void printMaze(int consolewidth, int consoleheight, int score, int level, int health)
{
    system("cls");
    int primarywidth = 0;
    int primaryheight = 0;

    while (primaryheight < consoleheight)
    {
        if (primaryheight == consoleheight)
        {
            break;
        }
        if (primaryheight == 0 || primaryheight == 3)
        {
            while (primarywidth < consolewidth)
            {
                gotoxy(primarywidth, primaryheight);
                cout << "_";
                primarywidth++;
            }
            primarywidth = 0;
            primaryheight++;
        }
        else if (primaryheight > 0 && primaryheight <= consoleheight - 1 && primaryheight != 3)
        {
            while (primaryheight > 0 && primaryheight <= consoleheight - 1)
            {

                gotoxy(primarywidth, primaryheight);
                if (primarywidth == 0)
                {
                    cout << "|";
                    primarywidth++;
                }
                else if (primarywidth == consolewidth - 1)
                {
                    cout << "|";
                    primaryheight++;
                    primarywidth = 0;
                }
                else
                {
                    if (primaryheight == 3 || primaryheight == consoleheight - 1)
                    {
                        cout << "_";
                    }
                    else
                    {
                        cout << " ";
                    }
                    primarywidth++;
                }
            }
        }
        else if (primaryheight == consoleheight)
        {
            break;
        }
    }
    gotoxy(consolewidth / 2 - 7, 2);
    cout << "Biriyani Hunter";
    gotoxy(consolewidth - 15, 1);
    cout << "Score : " << score;
    gotoxy(consolewidth - 15, 2);
    cout << "Level : " << level;
    gotoxy(3, 1);
    cout << "Health : " << health;
}
// ------------- print obstacles ----------
void printObstacles(int consolewidth, int consoleheight)
{
    setcolor("04");
    gotoxy(consolewidth / 6 - 10, consoleheight / 2 - 8);
    cout << "#############";
    gotoxy(consolewidth / 6 - 10, consoleheight / 2 - 7);
    cout << "#############";
    gotoxy(consolewidth / 6 - 10, consoleheight / 2 - 6);
    cout << "#############";
    gotoxy(consolewidth / 6 - 10, consoleheight / 2 - 5);
    cout << "#############";
    gotoxy(consolewidth / 6 - 10, consoleheight / 2 - 4);
    cout << "#############";
    gotoxy(consolewidth / 6 - 10, consoleheight / 2 - 3);
    cout << "#############";
    for (int i = 0; i < 30; i++)
    {
        gotoxy(consolewidth / 2 - 4, consoleheight / 2 - 8);
        cout << "####";
        consoleheight++;
    }
    consoleheight -= 30;
    for (int i = 0; i < 15; i++)
    {
        gotoxy(5 * consolewidth / 6 - 10, consoleheight / 2 - 8);
        cout << "#############";
        consoleheight++;
    }
    consoleheight -= 15;
    for (int i = 0; i < 10; i++)
    {
        gotoxy(consolewidth / 2 - 25, consoleheight / 2 + 3);
        cout << "#######";
        consoleheight++;
    }
    consoleheight -= 10;
    for (int i = 0; i < 10; i++)
    {
        gotoxy(consolewidth / 2 + 10, consoleheight / 2 + 5);
        cout << "#########";
        consoleheight++;
    }
    consoleheight -= 10;
}
// ---------------- menu pringting when game starts --------------------
void Menu(int consolewidth, int consoleheight)
{
    gotoxy(consolewidth / 2 - 16, consoleheight / 2);
    cout << "Welcome to space Xtriver game.";
    Sleep(2000);
    gotoxy(consolewidth / 2 - 16, consoleheight / 2);
    cout << "                              ";
}

// ------------- game over printing -------------------------
void Gameover(int consolewidth, int consoleheight)
{
    gotoxy(consolewidth / 2 - 6, consoleheight / 2 - 1);
    cout << "Game Over.";
    Sleep(1000);
    system("07");
    system("cls");
}
// ============================================ player handling ========================================================
// ------ print player ------------
void printplayer(int px, int py)
{
    setcolor("02");
    gotoxy(px, py - 2);
    cout << " O";
    gotoxy(px, py - 1);
    cout << "/|\\==";
    gotoxy(px, py);
    cout << "/ \\";
}

// ---------- erase player/enemy -----------
void erase_player_enemy(int px, int py)
{

    gotoxy(px, py);
    cout << "   ";
    gotoxy(px, py - 1);
    cout << "     ";
    gotoxy(px, py - 2);
    cout << "   ";
}

// ======================================(++++++++++++++++++++++++++++ Enemy handling ++++++++++++++++++++++++++++++++++++)=======================================================
// ===================== Enemy 1 handlilng =======================================
// -------------- printing enemy 1 -------------------
// ------ enemy player ------------
void printenemy(int ex, int ey)
{
    setcolor("01");
    gotoxy(ex, ey - 2);
    cout << " +";
    gotoxy(ex, ey - 1);
    cout << "/|\\==";
    gotoxy(ex, ey);
    cout << "/ \\";
}

void moveEnemy1(int &ex1,int &ey1,int consolewidth, bool &enemy1moveright)
{
    if (enemy1moveright)
    {
        erase_player_enemy(ex1, ey1);
        ex1++;
        printenemy(ex1, ey1);
        if (ex1 == consolewidth - 8)
        {
            enemy1moveright = false;
        }
    }
    else
    {
        erase_player_enemy(ex1, ey1);
        ex1--;
        printenemy(ex1, ey1);
        if (ex1 == 1)
        {
            enemy1moveright = true;
        }
    }
}

// // ------------ initial settings for first time printing enemy 2 ------------------
// void spawnEnemy2(int &ex2,int &ey2,int consolewidth, bool enemy2moveright)
// {
//     ex2 = 1;
//     ey2 = 8;
//     enemy2movedown = true;
//     enemy2moveright = true;
//     e2first = false;
// }

// -------------------- moving enemy 2 ----------------------
void moveEnemy2(int &ex2,int &ey2,int consolewidth,bool &enemy2moveright, bool &moveUpperRight, bool &enemy2movedown)
{
    if (moveUpperRight)
    {
        erase_player_enemy(ex2, ey2);
        ex2++;
        printenemy(ex2, ey2);
        if (ex2 == consolewidth / 6 + 5)
        {
            moveUpperRight = false;
            enemy2movedown = true;
        }
        return;
    }
    else if (enemy2movedown)
    {
        erase_player_enemy(ex2, ey2);
        ey2++;
        printenemy(ex2, ey2);
        if (ey2 == 10)
        {
            enemy2movedown = false;
            enemy2moveright = true;
        }
        return;
    }
    else if (enemy2moveright)
    {
        erase_player_enemy(ex2, ey2);
        ex2++;
        printenemy(ex2, ey2);
        if (checkObstacles(ex2 + 5, ey2))
        {
            enemy2moveright = false;
        }
    }
    else
    {
        erase_player_enemy(ex2, ey2);
        ex2++;
        printenemy(ex2, ey2);
        if (checkObstacles(ex2 - 1, ey2))
        {
            enemy2moveright = false;
        }
    }
}

// ----------------- moving enemy 3 -------------------
void moveEnemy3(int &ex3, int &ey3, int consolewidth,bool &enemy3moveright, bool &moveUpperLeft, bool &enemy3movedown)
{
    if (moveUpperLeft)
    {
        erase_player_enemy(ex3, ey3);
        ex3--;
        printenemy(ex3, ey3);
        if (ex3 == 5 * consolewidth / 6 - 15)
        {
            moveUpperLeft = false;
            enemy3movedown = true;
        }
        return;
    }
    else if (enemy3movedown)
    {
        erase_player_enemy(ex3, ey3);
        ey3++;
        printenemy(ex3, ey3);
        if (ey3 == 10)
        {
            enemy3movedown = false;
            enemy3moveright = false;
        }
        return;
    }
    else if (enemy3moveright)
    {
        erase_player_enemy(ex3, ey3);
        ex3++;
        printenemy(ex3, ey3);
        if (checkObstacles(ex3 + 5, ey3))
        {
            enemy3moveright = false;
        }
    }
    else
    {
        erase_player_enemy(ex3, ey3);
        ex3++;
        printenemy(ex3, ey3);
        if (checkObstacles(ex3 - 1, ey3))
        {
            enemy3moveright = false;
        }
    }
}
// --------------- moving all enemies in one function -----------------------
void move_enemy(int &ex1, int &ey1, bool &enemy1moveright, int &ex2, int &ey2, int consolewidth, bool &enemy2moveright, bool &moveUpperRight, bool &enemy2movedown, int &ex3, int &ey3, bool &enemy3moveright, bool &moveUpperLeft, bool &enemy3movedown, int &enemy1Health, int &enemy2Health, int &enemy3Health, int &level, int consoleheight, bool &level2reached, bool &level3reached, string headingcolor)
{
    if (enemy1Health <= 0 && enemy2Health <= 0 && enemy3Health <= 0)
    {
        system("cls");
        setcolor("04");
        gotoxy(consolewidth / 2 - 6, consoleheight / 2 - 1);
        cout << "You win.";
        Sleep(1000);
        system("cls");
        setcolor("07");
        showCursor();
        exit(0);
    }
    else if (enemy1Health <= 0 && enemy2Health <= 0 && enemy3Health == 5 && level == 2)
    {
        level = 3;
    }
    else if (enemy1Health <= 0 && enemy2Health == 5 && enemy3Health == 5 && level == 1)
    {
        level = 2;
    }
    if (level == 1)
    {
        moveEnemy1(ex1, ey1, consolewidth, enemy1moveright);
        level2reached = true;
    }
    else if (level == 2)
    {
        if (level2reached)
        {
            enemy1Health = 5;
            ex1 = consolewidth / 2;
            ey1 = 5;
            level2reached = false;
        }
        if (enemy1Health > 0)
            moveEnemy1(ex1, ey1, consolewidth, enemy1moveright);
        if (enemy2Health > 0)
            moveEnemy2(ex2, ey2, consolewidth, enemy2moveright, moveUpperRight, enemy2movedown);
        level3reached = true;
    }
    if (level == 3)
    {
        if (level3reached)
        {
            enemy1Health = 5;
            enemy2Health = 5;
            ex1 = consolewidth / 2;
            ey1 = 5;
            ex2 = consolewidth - 2;
            ey2 = 5;
            level3reached = false;
        }
        if (enemy1Health > 0)
            moveEnemy1(ex1, ey1, consolewidth, enemy1moveright);
        if (enemy2Health > 0)
            moveEnemy2(ex2, ey2, consolewidth, enemy2moveright, moveUpperRight, enemy2movedown);
        if (enemy3Health > 0)
            moveEnemy3(ex3, ey3, consolewidth, enemy3moveright, moveUpperLeft, enemy3movedown);
    }
    gotoxy(consolewidth - 7, 2);
    setcolor(headingcolor);
    cout << level;
}
// ============================================= pause game =====================================================================================
bool pauseMenu(int consolewidth, int consoleheight)
{
    CHAR_INFO savedBuffer[22 * 5];
    int bx = consolewidth / 2 - 10;
    int by = consoleheight / 2 - 2;
    int bw = 22;
    int bh = 5;
    saveRegion(bx, by, bw, bh, savedBuffer);

    setcolor("0E");
    gotoxy(bx, by);
    cout << "====================";
    gotoxy(bx, by + 1);
    cout << "      GAME PAUSED    ";
    gotoxy(bx, by + 2);
    cout << "  ENTER = Continue   ";
    gotoxy(bx, by + 3);
    cout << "  ESC   = Exit Game  ";
    gotoxy(bx, by + 4);
    cout << "====================";
    while (true)
    {
        if (GetAsyncKeyState(VK_RETURN) & 0x8000)
        {
            while (GetAsyncKeyState(VK_RETURN) & 0x8000)
            {
            }
            restoreRegion(bx, by, bw, bh, savedBuffer);
            return false;
        }
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
        {
            while (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            {
            }
            for (int i = 0; i < 5; i++)
            {
                gotoxy(bx, by + i);
                cout << "                    ";
            }
            return true;
        }
        Sleep(50);
    }
}
// ------------- saving region of pause menu to print after continue ----------------
void saveRegion(int x, int y, int w, int h, CHAR_INFO *buffer)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD bufferSize = {(SHORT)w, (SHORT)h};
    COORD bufferCoord = {0, 0};
    SMALL_RECT readRegion = {
        (SHORT)x,
        (SHORT)y,
        (SHORT)(x + w - 1),
        (SHORT)(y + h - 1)};

    ReadConsoleOutput(
        hConsole,
        buffer,
        bufferSize,
        bufferCoord,
        &readRegion);
}

// ---------------- again printing saved region after continuing game ----------------
void restoreRegion(int x, int y, int w, int h, CHAR_INFO *buffer)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD bufferSize = {(SHORT)w, (SHORT)h};
    COORD bufferCoord = {0, 0};
    SMALL_RECT writeRegion = {
        (SHORT)x,
        (SHORT)y,
        (SHORT)(x + w - 1),
        (SHORT)(y + h - 1)};

    WriteConsoleOutput(
        hConsole,
        buffer,
        bufferSize,
        bufferCoord,
        &writeRegion);
}

// ============================================== Default functions =============================================================================
// ------------ setting color -----------------
void setcolor(string hexcolor)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int color = stoi(hexcolor, nullptr, 16);
    SetConsoleTextAttribute(hConsole, color);
}
// ------------------- gotoxy function -------------
void gotoxy(int x, int y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
// --------------------- getting random number -------------
int random(int lower, int upper)
{
    unsigned seed = chrono::steady_clock::now().time_since_epoch().count();
    mt19937 gen(seed);
    uniform_int_distribution<> dist(lower, upper);
    int randomNum = dist(gen);
    return randomNum;
}
// ----------------- getting console measures ------------------------
void getconsolemeasures(int &width, int &height)
{
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}

// ------------------------------- cursor handling -------------------------------------------
void hideCursor()
{
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(out, &cursorInfo);
}
void showCursor()
{
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(out, &cursorInfo);
}
void setCursorSize(int size)
{
    if (size < 1)
        size = 1;
    if (size > 100)
        size = 100;
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.dwSize = size;
    SetConsoleCursorInfo(out, &cursorInfo);
}
