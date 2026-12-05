// Peterson's Solution: two-process software solution using flag[] and turn
#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

using namespace std;

int counter = 5;
atomic<bool> flag[2] = {false, false};
atomic<int> turn(0);
mutex io_lock;

// Enter critical section
void enterCriticalSection(int i)
{
    int j = 1 - i;
    flag[i] = true;
    turn = j;

    bool printed_wait = false;
    while (flag[j] && turn == j)
    {
        if (!printed_wait)
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P" << i << " WAIT" << endl;
            printed_wait = true;
        }
        this_thread::yield();
    }

    if (printed_wait)
        this_thread::sleep_for(chrono::milliseconds(150));
}

// Exit critical section
void exitCriticalSection(int i)
{
    {
        lock_guard<mutex> guard(io_lock);
        cout << "P" << i << " EXIT" << endl;
    }
    flag[i] = false;
}

void increment(int i)
{
    for (int k = 0; k < 2; k++)
    {
        enterCriticalSection(i);

        // Critical Section
        counter++;
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P" << i << " ENTER (counter=" << counter << ")" << endl;
        }
        this_thread::sleep_for(chrono::milliseconds(550));

        exitCriticalSection(i);
        this_thread::sleep_for(chrono::milliseconds(350));
    }
}

int main()
{
    thread t1(increment, 0);
    this_thread::sleep_for(chrono::milliseconds(250));
    thread t2(increment, 1);

    t1.join();
    t2.join();

    cout << "Final counter: " << counter << endl;
    return 0;
}