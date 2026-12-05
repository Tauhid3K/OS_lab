
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
using namespace std;

// Test-and-Set Instruction
bool test_and_set(atomic<bool>& target)
{
    return target.exchange(true);
}

// Shared lock
atomic<bool> myLock(false);

// Shared counter
int counter = 5;

// Process 0
void process0()
{
    cout << "Process 0 wants to enter." << endl;

    // Entry Section
    while (test_and_set(myLock))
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
    myLock.store(false);

    cout << "Process 0 released the lock." << endl;
}

// Process 1
void process1()
{
    cout << "Process 1 wants to enter." << endl;

    // Entry Section
    while (test_and_set(myLock))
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
    myLock.store(false);

    cout << "Process 1 released the lock." << endl;
}

int main()
{
    cout << "Initial counter: " << counter << endl;
    cout << "------------------------" << endl;

    thread t0(process0);

    this_thread::sleep_for(chrono::milliseconds(200));

    thread t1(process1);

    t0.join();
    t1.join();

    cout << "------------------------" << endl;
    cout << "Final counter: " << counter << endl;

    return 0;
}
