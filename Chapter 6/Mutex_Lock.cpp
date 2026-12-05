
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <string>

using namespace std;

// Mutex Locks
mutex myLock;
mutex printLock;

// Acquire function
void acquire(mutex& L)
{
    L.lock();
}

// Release function
void release(mutex& L)
{
    L.unlock();
}

// Print function to avoid mixed output
void printLine(string message)
{
    printLock.lock();
    cout << message << endl;
    printLock.unlock();
}

// Shared counter
int counter = 5;

// Process 0
void process0()
{
    printLine("Process 0 wants to enter.");

    // Entry Section
    acquire(myLock);

    // Critical Section
    printLine("Process 0 entered Critical Section.");
    printLine("Process 0 is incrementing counter...");

    this_thread::sleep_for(chrono::seconds(2));

    counter++;

    printLine("Process 0 updated counter: " + to_string(counter));
    printLine("Process 0 is leaving Critical Section.");

    // Exit Section
    release(myLock);

    printLine("Process 0 released the lock.");
}

// Process 1
void process1()
{
    printLine("Process 1 wants to enter.");

    // Entry Section
    acquire(myLock);

    // Critical Section
    printLine("Process 1 entered Critical Section.");
    printLine("Process 1 is decrementing counter...");

    this_thread::sleep_for(chrono::seconds(2));

    counter--;

    printLine("Process 1 updated counter: " + to_string(counter));
    printLine("Process 1 is leaving Critical Section.");

    // Exit Section
    release(myLock);

    printLine("Process 1 released the lock.");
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
