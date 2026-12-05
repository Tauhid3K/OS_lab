// Hardware Synchronization: mutual exclusion using test_and_set()
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

using namespace std;

int counter = 5;
bool lock_flag = false;
mutex hw_lock; // Simulates atomic hardware execution of test_and_set()
mutex io_lock;

// Atomically sets *target = true and returns its previous value
bool test_and_set(bool *target)
{
    lock_guard<mutex> guard(hw_lock);
    bool rv = *target;
    *target = true;
    return rv;
}

void enterCriticalSection(int id)
{
    bool printed_wait = false;
    while (test_and_set(&lock_flag))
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
    lock_flag = false;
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
