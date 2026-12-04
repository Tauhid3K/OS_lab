#include <atomic>
#include <iostream>
#include <thread>

using namespace std;

int counter = 5;
atomic<bool> lock_flag(false);

// Atomic Test-and-Set:
// Reads the old value of *target, sets *target to true, and returns the old value.
bool test_and_set(atomic<bool> *target)
{
    return target->exchange(true);
}

// Enter critical section
void enterCriticalSection()
{
    while (test_and_set(&lock_flag))
    {
        // Busy wait
    }
}

// Exit critical section
void exitCriticalSection()
{
    lock_flag.store(false);
}

// Increment function
void increment()
{
    for (int i = 0; i < 100000; i++)
    {
        enterCriticalSection();

        // Critical Section
        counter++;

        exitCriticalSection();
    }
}

int main()
{
    thread t1(increment);
    thread t2(increment);

    t1.join();
    t2.join();

    cout << "Final counter value: " << counter << endl;

    return 0;
}
