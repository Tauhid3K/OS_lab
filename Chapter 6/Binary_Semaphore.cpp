
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

// Binary Semaphore
int S = 1;

// Mutex locks
mutex m;
mutex printLock;

// Print function
void printMessage(string message)
{
    printLock.lock();
    cout << message << endl;
    printLock.unlock();
}

// wait() operation
void wait()
{
    while (true)
    {
        m.lock();

        if (S > 0)
        {
            S--;
            m.unlock();
            break;
        }

        m.unlock();
    }
}

// signal() operation
void signal()
{
    m.lock();

    S++;

    m.unlock();
}

// Student 0
void student0()
{
    printMessage("Student 0 wants to use Printer.");

    wait();

    printMessage("Student 0 is using Printer.");

    this_thread::sleep_for(chrono::seconds(2));

    printMessage("Student 0 finished printing.");

    signal();

    printMessage("Student 0 released Printer.");
}

// Student 1
void student1()
{
    printMessage("Student 1 wants to use Printer.");

    wait();

    printMessage("Student 1 is using Printer.");

    this_thread::sleep_for(chrono::seconds(2));

    printMessage("Student 1 finished printing.");

    signal();

    printMessage("Student 1 released Printer.");
}

int main()
{
    cout << "Initial S = " << S << endl;
    cout << "------------------------" << endl;

    thread t0(student0);

    this_thread::sleep_for(chrono::milliseconds(200));

    thread t1(student1);

    t0.join();
    t1.join();

    cout << "------------------------" << endl;
    cout << "Final S = " << S << endl;

    return 0;
}
