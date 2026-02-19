#include <iostream>
#include <windows.h>
#include <conio.h>
#include <ctime>
#include <fstream>
#include <string>

using namespace std;

const int width = 30;
const int height = 15;

const char WALL = 219;
const char EMPTY = ' ';
const char COIN = '$';
const char EXIT = 'X';

const char PLAYER = '@';
const char ENEMY = '&';

bool gameOver = false;
bool isPaused = false;
int score = 0;
int highScore = 0;
int level = 1;
int health = 3;

int playerX, playerY;

int enemyX[3], enemyY[3];
int enemyCount = 1;
int enemySpeed = 6;

char map[height][width];
bool animFrame = false;

void setColor(int colorCode)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), colorCode);
}

void HideCursor()
{
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void ResetCursor()
{
    COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void LoadHighScore()
{
    ifstream fileReader("highscore.txt");
    if (fileReader.is_open())
    {
        fileReader >> highScore;
        fileReader.close();
    }
}

void SaveHighScore()
{
    if (score > highScore)
    {
        ofstream fileWriter("highscore.txt");
        fileWriter << score;
        fileWriter.close();
    }
}

void ClearMap()
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1)
                map[i][j] = WALL;
            else
                map[i][j] = EMPTY;
        }
    }
}

void BuildLevel()
{
    ClearMap();

    int exitX = width - 2;
    int exitY = height - 2;

    if (level == 2)
    {
        for (int i = 3; i < 12; i++)
            map[i][14] = WALL;
    }
    else if (level == 3)
    {
        for (int j = 5; j < 25; j++)
            map[7][j] = WALL;
    }
    else if (level >= 4)
    {
        for (int i = 2; i < height - 2; i++)
        {
            for (int j = 2; j < width - 2; j++)
            {
                if (rand() % 6 == 0)
                    map[i][j] = WALL;
            }
        }
    }
    map[exitY][exitX] = EXIT;

    int coinsToPlace = 5 + (level * 2);
    while (coinsToPlace > 0)
    {
        int rX = rand() % (width - 2) + 1;
        int rY = rand() % (height - 2) + 1;

        if (map[rY][rX] == EMPTY)
        {
            map[rY][rX] = COIN;
            coinsToPlace--;
        }
    }
}

void Setup()
{
    system("cls");
    playerX = 1;
    playerY = 1;

    enemyCount = (level < 5) ? level : 3;

    for (int i = 0; i < 3; i++)
    {
        enemyX[i] = width - 3 - (i * 2);
        enemyY[i] = height - 3;
    }

    BuildLevel();
}

void Draw()
{
    ResetCursor();

    setColor(11);
    cout << "MAZE RUNNER | Level: " << level
         << " | Health: " << health
         << " | Score: " << score
         << " | High: " << highScore << endl;
    cout << "------------------------------" << endl;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {

            if (i == playerY && j == playerX)
            {
                setColor(10);
                cout << PLAYER;
            }
            else
            {
                bool isEnemy = false;
                for (int k = 0; k < enemyCount; k++)
                {
                    if (i == enemyY[k] && j == enemyX[k])
                    {
                        setColor(12);
                        cout << ENEMY;
                        isEnemy = true;
                        break;
                    }
                }

                if (!isEnemy)
                {
                    if (map[i][j] == WALL)
                    {
                        setColor(8);
                        cout << WALL;
                    }
                    else if (map[i][j] == COIN)
                    {
                        setColor(14);
                        cout << COIN;
                    }
                    else if (map[i][j] == EXIT)
                    {
                        setColor(13);
                        cout << EXIT;
                    }
                    else
                    {
                        cout << EMPTY;
                    }
                }
            }
        }
        cout << endl;
    }

    setColor(7);
    if (isPaused)
        cout << "PAUSED";

    animFrame = !animFrame;
}

void Input()
{
    if (GetAsyncKeyState(VK_ESCAPE))
        gameOver = true;
    if (GetAsyncKeyState('P') & 1)
        isPaused = !isPaused;

    if (isPaused)
        return;

    int nextX = playerX;
    int nextY = playerY;

    if (GetAsyncKeyState(VK_UP))
        nextY--;
    if (GetAsyncKeyState(VK_DOWN))
        nextY++;
    if (GetAsyncKeyState(VK_LEFT))
        nextX--;
    if (GetAsyncKeyState(VK_RIGHT))
        nextX++;

    if (map[nextY][nextX] != WALL)
    {
        playerX = nextX;
        playerY = nextY;
    }
}

void EnemyLogic()
{
    for (int i = 0; i < enemyCount; i++)
    {

        if (rand() % enemySpeed != 0)
            continue;

        int dx = 0, dy = 0;

        if (playerX > enemyX[i])
            dx = 1;
        else if (playerX < enemyX[i])
            dx = -1;

        if (playerY > enemyY[i])
            dy = 1;
        else if (playerY < enemyY[i])
            dy = -1;

        if (dx != 0 && dy != 0 && map[enemyY[i] + dy][enemyX[i] + dx] != WALL)
        {
            enemyX[i] += dx;
            enemyY[i] += dy;
        }
        else if (dx != 0 && map[enemyY[i]][enemyX[i] + dx] != WALL)
        {
            enemyX[i] += dx;
        }
        else if (dy != 0 && map[enemyY[i] + dy][enemyX[i]] != WALL)
        {
            enemyY[i] += dy;
        }

        if (playerX == enemyX[i] && playerY == enemyY[i])
        {
            health--;
            playerX = 1;
            playerY = 1;
            Beep(500, 200);
            if (health <= 0)
                gameOver = true;
        }
    }
}

void Logic()
{
    if (isPaused)
        return;

    if (map[playerY][playerX] == COIN)
    {
        score += 10;
        map[playerY][playerX] = EMPTY;
        Beep(1000, 50);
    }

    if (map[playerY][playerX] == EXIT)
    {
        level++;
        Beep(1200, 100);
        if (level > 5)
        {
            system("cls");
            cout << "\n\nYOU WIN!\nFinal Score: " << score << endl;
            SaveHighScore();
            system("pause");
            gameOver = true;
        }
        else
        {
            Setup();
        }
    }

    EnemyLogic();
}

void ShowIntro()
{
    system("cls");
    setColor(7);
    cout << "\n\n        ___________________________________________________\n";
    cout << "        |                                                 |\n";

    setColor(11);
    string maze[] = {
        "           __  __           ______  ______ ",
        "          |  \\/  |   /\\    |___  / |  ____|",
        "          | \\  / |  /  \\      / /  | |__   ",
        "          | |\\/| | / /\\ \\    / /   |  __|  ",
        "          | |  | |/ ____ \\  / /__  | |____ ",
        "          |_|  |_/_/    \\_\\/_____| |______|"
    };
    for(const string& line : maze) { cout << "        " << line << endl; Sleep(100); }

    Sleep(300);

    setColor(12);
    string runner[] = {
        "          _____  _    _  _   _  _   _  ______  _____ ",
        "         |  __ \\| |  | || \\ | || \\ | ||  ____||  __ \\",
        "         | |__) | |  | ||  \\| ||  \\| || |__   | |__) |",
        "         |  _  /| |  | || . ` || . ` ||  __|  |  _  / ",
        "         | | \\ \\| |__| || |\\  || |\\  || |____ | | \\ \\",
        "         |_|  \\_\\_____/ |_| \\_||_| \\_||______||_|  \\_\\"
    };
    for(const string& line : runner) { cout << "        " << line << endl; Sleep(100); }

    setColor(7);
    cout << "        |_________________________________________________|\n";
    
    setColor(14);
    cout << "\n                  PRESS ANY KEY TO START\n";
    
    _getch();
}

int main()
{
    srand(time(0));
    LoadHighScore();
    HideCursor();
    
    ShowIntro();
    Setup();

    while (!gameOver)
    {
        Draw();
        Input();
        Logic();
        Sleep(80);
    }

    system("cls");
    cout << "GAME OVER\nScore: " << score << endl;
    SaveHighScore();
    system("pause");

    return 0;
}