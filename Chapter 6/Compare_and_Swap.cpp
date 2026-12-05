
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>

using namespace std;

// Compare-and-Swap Instruction
int compare_and_swap(atomic<int>& value,
                     int expected,
                     int new_value)
{
    int old_value = expected;

    value.compare_exchange_strong(old_value, new_value);

    return old_value;
}

// Shared lock
atomic<int> myLock(0);

// Shared counter
int counter = 5;

// Process 0
void process0()
{
    cout << "Process 0 wants to enter." << endl;

    // Entry Section
    while (compare_and_swap(myLock, 0, 1) != 0)
    {
        // Wait
    }

    // Critical Section
    cout << "Process 0 entered Critical Section." << endl;
    cout << "Process 0 is incrementing counter..." << endl;

    this_thread::sleep_for(chrono::seconds(2));

    counter++;

    cout << "Process 0 updated counter: " << counter << endl;
    cout << "Process 0 is leaving Critical Section." << endl;

    // Exit Section
    myLock.store(0);

    cout << "Process 0 released the lock." << endl;
}

// Process 1
void process1()
{
    cout << "Process 1 wants to enter." << endl;

    // Entry Section
    while (compare_and_swap(myLock, 0, 1) != 0)
    {
        cout << "Process 1 is waiting..." << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
    }

    // Critical Section
    cout << "Process 1 entered Critical Section." << endl;
    cout << "Process 1 is decrementing counter..." << endl;

    this_thread::sleep_for(chrono::seconds(2));

    counter--;

    cout << "Process 1 updated counter: " << counter << endl;
    cout << "Process 1 is leaving Critical Section." << endl;

    // Exit Section
    myLock.store(0);

    cout << "Process 1 released the lock." << endl;
}

int main()
{
    cout << "Initial counter: " << counter << endl;
    cout << "------------------------" << endl;

    // Start Process 0 first
    thread t0(process0);

    this_thread::sleep_for(chrono::milliseconds(200));

    // Start Process 1
    thread t1(process1);

    t0.join();
    t1.join();

    cout << "------------------------" << endl;
    cout << "Final counter: " << counter << endl;

    return 0;
}
