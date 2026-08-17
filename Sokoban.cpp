#include <iostream>
#include <vector>
#include <string>
#include <Windows.h>
#include <conio.h>

using namespace std;

struct vec2
{
    int x;
    int y;

    bool operator==(const vec2& pos) const {
        return (x == pos.x) && (y == pos.y);
    }
    bool operator!=(const vec2& pos) const {
        return (x != pos.x) || (y != pos.y);
    }
};

vec2 PlayerStartPos{ 3, 2 };
vec2 CasePos{ 3, 3 };
vec2 PlayerDir{ 0, 0 };
vec2 ObstaclePos{ 4, 5 };
vec2 CaseSpot{8, 8};

bool bShouldRun = true;
bool bVictory = false;

void SetCursorPosition(vec2 pos)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD position;
    position.X = pos.x;
    position.Y = pos.y;


    SetConsoleCursorPosition(console, position);
}

//10x10
vector<vector<bool>> map =
{
    {1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1}
};

bool IsPositionFree(vec2 position)
{
    if (position.y < 0 || position.y >= map.size())
        return false;
    if (position.x < 0 || position.x >= map[position.y].size())
        return false;
    if (map[position.y][position.x])
        return false;
    if (position == CasePos)
        return false;
    if (position == ObstaclePos)
        return false;
    return true;
}

void Input()
{
    if (!_kbhit()) return;
    
    int key = _getch();

    PlayerDir = { 0,0 };

    switch (key)
    {
    case 'z':
        PlayerDir.y = -1;
        break;
    case 's':
        PlayerDir.y = 1;
        break;
    case 'q':
        PlayerDir.x = -1;
        break;
    case 'd':
        PlayerDir.x = 1;
        break;
    case 'a':
        bShouldRun = false;
        return;
    }

    vec2 NextPlayerPos{
        PlayerStartPos.x + PlayerDir.x,
        PlayerStartPos.y + PlayerDir.y,
    };
    
    if (NextPlayerPos == CasePos)
    {
        vec2 NextCasePos{
            CasePos.x + PlayerDir.x,
            CasePos.y + PlayerDir.y,
        };

        if (IsPositionFree(NextCasePos))
        {
            CasePos = NextCasePos;
            PlayerStartPos = NextPlayerPos;
        }
        if (NextCasePos == CaseSpot)
        {
            bVictory = true;
            bShouldRun = false;
        }
    }
    else if (IsPositionFree(NextPlayerPos))
    {
        PlayerStartPos = NextPlayerPos;
    }

}

void DrawLevel()
{
    for (const auto& row : map)
    {
        for (bool cell : row)
        {
            if (cell)
                cout << "*";
            else
                cout << " ";
        }
        cout << endl;
    }
}

void DrawObstacle(vec2 position)
{
    SetCursorPosition(position);
    cout << "#";
}

void DrawPlayer(vec2 position)
{
    SetCursorPosition(position);
    cout << "P";
}

void DrawCase(vec2 position)
{
    SetCursorPosition(position);
    cout << "C";
}

void DrawCaseSpot(vec2 position)
{
    SetCursorPosition(position);
    cout << "X";
}

int main()
{
    
    while (bShouldRun)
    {
        Input();

        system("cls");

        DrawLevel();
        DrawObstacle(ObstaclePos);
        DrawPlayer(PlayerStartPos);
        DrawCase(CasePos);
        DrawCaseSpot(CaseSpot);

        Sleep(100);
    }

    if (!bShouldRun && !bVictory)
    {
        system("cls");
        cout << "Game Over !";
    }
    else if (!bShouldRun && bVictory)
    {
        system("cls");
        cout << "Victory !";
    }
    _getch();
    return 0;
}