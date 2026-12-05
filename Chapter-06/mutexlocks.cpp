// Mutex Locks: mutual exclusion using atomic acquire(int *L) and release(int *L)
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

using std::cout;
using std::endl;
using std::lock_guard;
using std::mutex;
using std::thread;

int counter = 5;
int lock = 0;  // 0 = unlocked, 1 = locked
mutex hw_lock; // Simulates atomic execution of acquire() and release()
mutex io_lock;

void acquire(int *L, int id)
{
    bool printed_wait = false;
    while (true)
    {
        {
            lock_guard<mutex> guard(hw_lock);
            if (*L == 0)
            {
                *L = 1;
                break;
            }
        }
        if (!printed_wait)
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P" << id << " WAIT" << endl;
            printed_wait = true;
        }
        std::this_thread::yield();
    }

    if (printed_wait)
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
}

void release(int *L, int id)
{
    {
        lock_guard<mutex> guard(io_lock);
        cout << "P" << id << " EXIT" << endl;
    }
    lock_guard<mutex> guard(hw_lock);
    *L = 0;
}

void process1()
{
    for (int i = 0; i < 2; i++)
    {
        acquire(&lock, 1);

        /* critical section */
        counter++;
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P1 ENTER (counter=" << counter << ")" << endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(550));

        release(&lock, 1);
        std::this_thread::sleep_for(std::chrono::milliseconds(350));
    }
}

void process2()
{
    for (int i = 0; i < 2; i++)
    {
        acquire(&lock, 2);

        /* critical section */
        counter++;
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P2 ENTER (counter=" << counter << ")" << endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(550));

        release(&lock, 2);
        std::this_thread::sleep_for(std::chrono::milliseconds(350));
    }
}

int main()
{
    thread t1(process1);
    std::this_thread::sleep_for(std::chrono::milliseconds(250));
    thread t2(process2);

    t1.join();
    t2.join();

    cout << "Final counter: " << counter << endl;
    return 0;
}
