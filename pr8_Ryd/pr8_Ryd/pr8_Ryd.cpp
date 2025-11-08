#include <iostream>
#include <Windows.h>
#include<ctime>

using namespace std;

const int track_length = 50;
const int num_turtle = 3;

volatile bool winner_found = false;
HANDLE consoleMutex;

struct TurtleState
{
    int position = 0;
    bool finished = false;
};
TurtleState turtles[num_turtle];

DWORD WINAPI Turtle(LPVOID id_ptr)
{
    int id = (int)(intptr_t)id_ptr;
    srand(GetTickCount() + id * 1000 + GetCurrentThreadId());
    while (!winner_found && turtles[id].position < track_length)
    {
        int step = rand() % 3;
        turtles[id].position += step;
        if (turtles[id].position > track_length)
        {
            turtles[id].position = track_length;
        }
        WaitForSingleObject(consoleMutex, INFINITE);
        system("cls");
        for (int i = 0; i < num_turtle; ++i) {
            cout << "Черепашка " << (i + 1) << ": ";
            for (int pos = 0; pos < turtles[i].position; ++pos) {
                cout << '_';
            }
            cout << '*';
            for (int pos = turtles[i].position + 1; pos <= track_length; ++pos) {
                cout << '_';
            }
            cout << " (" << turtles[i].position << ")" << endl;
            
        }
        
        if (turtles[id].position == track_length && !winner_found) {
            cout << "Черепашка " << (id + 1) << " победила!" << endl;
            winner_found = true;
        }
        
        ReleaseMutex(consoleMutex);
        Sleep((rand() % 3) * 1000);
    }
    return 0;
}
int main()
{
    setlocale(0, "rus");
    consoleMutex = CreateMutex(NULL, FALSE, NULL);

    HANDLE hThreads[num_turtle];

    for (int i = 0; i < num_turtle; i++)
    {
        hThreads[i] = CreateThread(NULL, 0, Turtle, (void*)(intptr_t)(i), 0, NULL);
    }
    WaitForMultipleObjects(num_turtle, hThreads, TRUE, INFINITE);

    for (int i = 0; i < num_turtle; i++)
    {
        CloseHandle(hThreads[i]);
    }
    CloseHandle(consoleMutex);
    cout << "Все черепашки финишировали"<<endl;

    return 0;
}
