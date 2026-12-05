// Hardware Synchronization: mutual exclusion using compare_and_swap()
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

using namespace std;

int counter = 5;
int lock_var = 0;
mutex hw_lock; // Simulates atomic hardware execution of compare_and_swap()
mutex io_lock;

// Atomically sets *value = new_value if *value == expected, returning old value
int compare_and_swap(int *value, int expected, int new_value)
{
    lock_guard<mutex> guard(hw_lock);
    int temp = *value;
    if (*value == expected)
        *value = new_value;
    return temp;
}

void enterCriticalSection(int id)
{
    bool printed_wait = false;
    while (compare_and_swap(&lock_var, 0, 1) != 0)
    {
        if (!printed_wait)
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P" << id << " WAIT" << endl;
            printed_wait = true;
        }
        this_thread::yield();
    }

    if (printed_wait)
        this_thread::sleep_for(chrono::milliseconds(150));
}

void exitCriticalSection(int id)
{
    {
        lock_guard<mutex> guard(io_lock);
        cout << "P" << id << " EXIT" << endl;
    }
    lock_guard<mutex> guard(hw_lock);
    lock_var = 0;
}

void increment(int id)
{
    for (int i = 0; i < 2; i++)
    {
        enterCriticalSection(id);

        // Critical Section
        counter++;
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P" << id << " ENTER (counter=" << counter << ")" << endl;
        }
        this_thread::sleep_for(chrono::milliseconds(550));

        exitCriticalSection(id);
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
