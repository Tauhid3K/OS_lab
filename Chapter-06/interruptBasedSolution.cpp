#include <atomic>
#include <iostream>
#include <thread>

using namespace std;

int counter = 5;

// Strict alternation (turn-based) variable
atomic<int> turn(0);

// Enter critical section
void enterCriticalSection(int i)
{
    int j = 1 - i;

    while (turn == j)
    {
        // Busy wait until it is this thread's turn
    }
}

// Exit critical section
void exitCriticalSection(int i)
{
    int j = 1 - i;
    turn = j;
}

// Increment function
void increment(int i)
{
    for (int k = 0; k < 100000; k++)
    {
        enterCriticalSection(i);

        // Critical Section
        counter++;

        exitCriticalSection(i);

        // Remainder Section
    }
}

int main()
{
    thread t1(increment, 0);
    thread t2(increment, 1);

    t1.join();
    t2.join();

    cout << "Final counter value: " << counter << endl;

    return 0;
}
