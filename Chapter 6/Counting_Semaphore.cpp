
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <string>

using namespace std;

// Counting Semaphore
int S = 3;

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

// Student function
void student(int id)
{
    printMessage("Student " + to_string(id) +
                 " wants a Computer.");

    // wait()
    wait();

    printMessage("Student " + to_string(id) +
                 " is using a Computer.");

    // Use Computer for 2 seconds
    this_thread::sleep_for(chrono::seconds(2));

    printMessage("Student " + to_string(id) +
                 " finished using Computer.");

    // signal()
    signal();

    printMessage("Student " + to_string(id) +
                 " released the Computer.");
}

int main()
{
    cout << "Total Computers: 3" << endl;
    cout << "Total Students: 5" << endl;
    cout << "Initial S = " << S << endl;
    cout << "------------------------" << endl;

    // Start 5 students
    thread t0(student, 0);
    thread t1(student, 1);
    thread t2(student, 2);
    thread t3(student, 3);
    thread t4(student, 4);

    // Wait for all students
    t0.join();
    t1.join();
    t2.join();
    t3.join();
    t4.join();

    cout << "------------------------" << endl;
    cout << "Final S = " << S << endl;

    return 0;
}
