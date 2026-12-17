// td_vs_project_code.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>     // Pre-processor
#include <iomanip>      // modify output
#include <string>       // so string stuff works
#include <cstdlib>      // needed for random numbers    // don’t forget “srand(time(0));” at the start

#include <conio.h>      // for the _getch() function which takes character input without needing to wait for an [enter]

#include "tower.cpp"

using namespace std;

const int grid_height = 6;
const int grid_length = 10;
string grid[grid_height][grid_length];
char input;
int cursorX = 0;
int cursorY = 0;
bool enableCursor = true;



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
void PrintGrid()
{
    if(enableCursor) grid[cursorY][cursorX] = "0";     //put new cursor on grid
    else             grid[cursorY][cursorX] = "*";

    for (int i = 0; i < grid_height; i++)
    {
        for (int j = 0; j < grid_length; j++)
        {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }

    
}

void RunGame()
{
    MakeGrid();
    PrintGrid();

    do
    {
        input = _getch();               // get input
        system("cls");                  // clear terminal
        //cout << input << endl;        // DEBUG: print input

        grid[cursorY][cursorX] = "*";   // clear old cursor on grid

        // convert input to direction and adjust cursor X or Y
        switch (input)
        {
        case 'w':
            if (cursorY > 0) cursorY--;
            break;

        case 'a':
            if (cursorX > 0) cursorX--;
            break;

        case 's':
            if (cursorY < grid_height - 1) cursorY++;
            break;

        case 'd':
            if (cursorX < grid_length - 1) cursorX++;
            break;

        case 'e':
            enableCursor = !enableCursor;

        default:
            break;
        }

        PrintGrid();                     // print grid (also adds new cursor)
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
    //RunGame();
    test1();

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
