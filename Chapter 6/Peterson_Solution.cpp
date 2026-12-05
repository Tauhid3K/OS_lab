#include <iostream>
#include <thread>
#include <atomic>

using namespace std;
 
atomic<bool> interested[2] = {false, false};
atomic<int> turn;

int counter = 5;


void Entry_Section(int process)
{
    int other;

    other = 1 - process;

    interested[process] = true;

    turn = process;

    while (interested[other] == true && turn == process)
    {
        // Wait
    }
}


void Critical_Section(int process)
{
    if (process == 0)
    {
        int temp = counter;

        temp = temp + 1;

        counter = temp;
    }
    else
    {
        int temp = counter;

        temp = temp - 1;

        counter = temp;
    }
}


void Exit_Section(int process)
{
    interested[process] = false;
}

void process0()
{
    Entry_Section(0);

    Critical_Section(0);

    Exit_Section(0);
}

void process1()
{
    Entry_Section(1);

    Critical_Section(1);

    Exit_Section(1);
}


int main()
{
    thread t0(process0);
    thread t1(process1);

    t0.join();
    t1.join();

    cout << "Final counter value: " << counter << endl;

    return 0;
}