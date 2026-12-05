// Bounded-Waiting Mutual Exclusion using compare_and_swap() and waiting[]
#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

using namespace std;

const int n = 4;
int counter = 5;

atomic<bool> waiting[n];
int lock_var = 0;
mutex hw_lock; // Simulates atomic hardware execution of compare_and_swap()
mutex io_lock;

int compare_and_swap(int *value, int expected, int new_value)
{
    lock_guard<mutex> guard(hw_lock);
    int temp = *value;
    if (*value == expected)
        *value = new_value;
    return temp;
}

void enterCriticalSection(int i)
{
    waiting[i] = true;
    int key = 1;
    bool printed_wait = false;

    while (waiting[i] && key == 1)
    {
        key = compare_and_swap(&lock_var, 0, 1);
        if (waiting[i] && key == 1)
        {
            if (!printed_wait)
            {
                lock_guard<mutex> guard(io_lock);
                cout << "P" << i << " WAIT" << endl;
                printed_wait = true;
            }
            this_thread::yield();
        }
    }
    waiting[i] = false;

    if (printed_wait)
        this_thread::sleep_for(chrono::milliseconds(150));
}

void exitCriticalSection(int i)
{
    int j = (i + 1) % n;
    while ((j != i) && !waiting[j])
        j = (j + 1) % n;

    if (j == i)
    {
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P" << i << " EXIT (unlock)" << endl;
        }
        lock_guard<mutex> guard(hw_lock);
        lock_var = 0;
    }
    else
    {
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P" << i << " EXIT (-> P" << j << ")" << endl;
        }
        waiting[j] = false;
    }
}

void increment(int i)
{
    enterCriticalSection(i);

    // Critical Section
    counter++;
    {
        lock_guard<mutex> guard(io_lock);
        cout << "P" << i << " ENTER (counter=" << counter << ")" << endl;
    }
    this_thread::sleep_for(chrono::milliseconds(i == 0 ? 650 : 300));

    exitCriticalSection(i);
}

int main()
{
    for (int i = 0; i < n; i++)
        waiting[i] = false;

    vector<thread> threads;
    for (int i = 0; i < n; i++)
    {
        threads.emplace_back(increment, i);
        this_thread::sleep_for(chrono::milliseconds(150));
    }

    for (auto &t : threads)
        t.join();

    cout << "Final counter: " << counter << endl;
    return 0;
}
