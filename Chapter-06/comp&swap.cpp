#include <atomic>
#include <iostream>
#include <thread>

using namespace std;

int counter = 5;
atomic<int> lock_var(0);

// Atomic Compare-and-Swap:
// Returns the original value of *value.
// If *value == expected, atomically sets *value = new_value.
int compare_and_swap(atomic<int> *value, int expected, int new_value)
{
    int temp = expected;
    value->compare_exchange_strong(temp, new_value);
    return temp;
}

// Enter critical section
void enterCriticalSection()
{
    while (compare_and_swap(&lock_var, 0, 1) != 0)
    {
        // Busy wait
    }
}

// Exit critical section
void exitCriticalSection()
{
    lock_var.store(0);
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
