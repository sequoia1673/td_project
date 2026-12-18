// td_vs_project_code.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>     // Pre-processor
#include <iomanip>      // modify output
#include <string>       // so string stuff works
#include <cstdlib>      // needed for random numbers    // don’t forget “srand(time(0));” at the start

#include <conio.h>      // for the _getch() function which takes character input without needing to wait for an [enter]
#include "tower.cpp"

using namespace std;


const string tower_type_strings[] = { " ", "TOWER", "Attacker", "Blocker", "Battery" };

char input;
int activeMenu; // 0 = tower menu; 1 = grid

const int grid_height = 6;
const int grid_length = 10;
string grid[grid_height][grid_length];

int gridCursorX = 0;
int gridCursorY = 0;
bool gridCursorActive;
char gridCursorCharacter;

const int tower_menu_displacement = 1;
const int tower_menu_max_height = 10;
int towerMenuHeight;
int towerInventory[tower_menu_max_height];
int towerMenu[tower_menu_max_height];

int towerMenuCursorY;
bool towerMenuCursorActive;

const bool MAIN_DEBUG_MODE = false;


void MakeGrid()
{
    for (int i = 0; i < grid_height; i++)
    {
        for (int j = 0; j < grid_length; j++)
        {
            grid[i][j] = "*";
        }
    }
}
void InitialTowerInventory() //placeholder
{
    for (int i = 0; i < tower_menu_max_height; i++)
    {
        towerInventory[i] = 0;
    }
    towerInventory[0] = 2;
    towerInventory[1] = 3;
    towerInventory[2] = 4;
    towerMenuHeight = 3;
}
void MakeTowerMenu()
{
    for (int i = 0; i < tower_menu_max_height; i++)
    {
        towerMenu[i] = 0;
    }
    towerMenu[tower_menu_displacement] = 1;
    for (int i = 0; i < tower_menu_max_height; i++)
    {
        towerMenu[i + tower_menu_displacement + 1] = towerInventory[i];
    }
}
void PrintGame()
{
    const int print_spacing_before_tower_menu = 1;
    const int print_spacing_after_tower_menu = 10;
    const int print_spacing_before_grid = 5;

    if (gridCursorActive) grid[gridCursorY][gridCursorX] = gridCursorCharacter;     //put new cursor on grid
    else                 grid[gridCursorY][gridCursorX] = "*";

    for (int i = 0; i < grid_height; i++)
    {
        cout << right << setw(print_spacing_before_tower_menu);
        if (i - tower_menu_displacement == towerMenuCursorY && towerMenuCursorActive) cout << right << setw(print_spacing_before_tower_menu) << "[";
        else
        {
            cout << " ";
            cout << left << setw(print_spacing_before_grid);
        }

        cout << left << setw(print_spacing_after_tower_menu);

        cout << tower_type_strings[towerMenu[i]];
        //cout << towerNames[i];

        /*switch (i - tower_menu_displacement)
        {
        case 0:
            cout << "TOWERS";
            break;
        default:
            cout << towerMenu[i - tower_menu_displacement];
            break;*/
        /*case 1:
            cout << "Attacker";
            break;
        case 2:
            cout << "Blocker";
            break;
        case 3:
            cout << "Battery";
            break;
        default:
            cout << " ";
            break;*/
        //}

        if (i - tower_menu_displacement == towerMenuCursorY && towerMenuCursorActive) cout << left << setw(print_spacing_before_grid) << "]";
        else
        {
            cout << " ";
            cout << right << setw(print_spacing_before_grid);
        }

        //if (activeMenu == 1) cout << "[ ";
        for (int j = 0; j < grid_length; j++)
        {
            cout << grid[i][j] << " ";
        }
        //if (activeMenu == 1) cout << "]";
        cout << endl;
    }
}

void EnableTowerMenuCursor()
{
    gridCursorActive = true;
    towerMenuCursorActive = true;
    activeMenu = 0;
    towerMenuCursorY = 1;
    gridCursorCharacter = '0';
}
void EnableGridCursor()
{
    gridCursorActive = true;
    towerMenuCursorActive = false;
    activeMenu = 1;
    gridCursorCharacter = 'X';
}

void RunGame()
{
    EnableGridCursor();
    MakeGrid();
    InitialTowerInventory();
    MakeTowerMenu();
    PrintGame();

    do
    {
        input = _getch();                               // get input
        system("cls");                                  // clear terminal
        if(MAIN_DEBUG_MODE) cout << input << endl;      // DEBUG: print input

        grid[gridCursorY][gridCursorX] = "*";           // clear old cursor on grid

        // convert input to direction and adjust cursor X or Y
        switch (input)
        {
        case 'w':
            switch (activeMenu)
            {
            case 0:
                if (towerMenuCursorY > 1) towerMenuCursorY--;
                break;
            case 1:
                if (gridCursorY > 0) gridCursorY--;
                break;
            default:
                break;
            }
            break;

        case 'a':
            switch (activeMenu)
            {
            case 1:
                if (gridCursorX > 0) gridCursorX--;
                break;
            default:
                break;
            }
            break;

        case 's':
            switch (activeMenu)
            {
            case 0:
                if(towerMenuCursorY < towerMenuHeight) towerMenuCursorY++;
                break;
            case 1:
                if (gridCursorY < grid_height - 1) gridCursorY++;
                break;
            default:
                break;
            }
            break;

        case 'd':
            switch (activeMenu)
            {
            case 1:
                if (gridCursorX < grid_length - 1) gridCursorX++;
                break;
            default:
                break;
            }
            break;

        //case 'r':
        //    gridCursorActive = !gridCursorActive;
        //    break;

        case 'q':
            if (activeMenu == 1) EnableTowerMenuCursor();
            else if (activeMenu == 0) EnableGridCursor();
            break;

        default:
            break;
        }

        PrintGame();                     // print grid (also adds new cursor)
    } while (input != ' ');
}

void test1()
{
    Tower tower1 = Tower(3, 4);
    tower1.Display();
    Tower tower2 = Attacker(5, 5);
    tower2.Display();
    tower2.TakeDamage();
    tower2.Display();
    tower2.TakeDamage();
    tower2.Display();
    tower2.TakeDamage();
    tower2.Display();
}

int main()
{
    RunGame();
    //InitialTowerInventory();
    //MakeTowerMenu();

    cout << endl << endl << "end" << endl;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
