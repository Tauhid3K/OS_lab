#include <atomic>
#include <iostream>
#include <thread>
#include <vector>

using namespace std;

const int N = 4;
int counter = 5;

atomic<bool> waiting[N];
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

// Enter critical section with bounded waiting
void enterCriticalSection(int i)
{
    waiting[i].store(true);
    int key = 1;

    // Acquire lock using compare_and_swap, or wait until handed the turn
    while (waiting[i].load() && key == 1)
    {
        key = compare_and_swap(&lock_var, 0, 1);
    }

    // Permission granted
    waiting[i].store(false);
}

// Exit critical section and pass turn to the next waiting thread (if any)
void exitCriticalSection(int i)
{
    int j = (i + 1) % N;
    while ((j != i) && !waiting[j].load())
    {
        j = (j + 1) % N;
    }

    if (j == i)
    {
        // No other thread is waiting; release lock
        lock_var.store(0);
    }
    else
    {
        // Pass permission directly to waiting thread j
        waiting[j].store(false);
    }
}

void increment(int i)
{
    for (int k = 0; k < 50000; k++)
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
    for (int i = 0; i < N; i++)
    {
        waiting[i].store(false);
    }

    vector<thread> threads;
    for (int i = 0; i < N; i++)
    {
        threads.emplace_back(increment, i);
    }

    for (auto &t : threads)
    {
        t.join();
    }

    cout << "Final counter value: " << counter << endl;

    return 0;
}
