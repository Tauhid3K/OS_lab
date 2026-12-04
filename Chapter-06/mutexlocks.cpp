#include <atomic>
#include <iostream>
#include <mutex>
#include <thread>

using namespace std;

// 1. Blocking Mutex Lock: thread sleeps while waiting for the lock
class MutexLock
{
private:
    mutex mtx;

public:
    void acquire()
    {
        mtx.lock();
    }

    void release()
    {
        mtx.unlock();
    }
};

// 2. Spinlock Mutex: thread busy-waits (spins) until the lock is free
class SpinlockMutex
{
private:
    atomic_flag flag = ATOMIC_FLAG_INIT;

public:
    void acquire()
    {
        while (flag.test_and_set(memory_order_acquire))
        {
            // Busy wait until released
        }
    }

    void release()
    {
        flag.clear(memory_order_release);
    }
};

int blocking_counter = 5;
int spinlock_counter = 5;
MutexLock blocking_mutex;
SpinlockMutex spinlock_mutex;

void incrementWithBlockingMutex()
{
    for (int i = 0; i < 100000; i++)
    {
        blocking_mutex.acquire();
        blocking_counter++;
        blocking_mutex.release();
    }
}

void incrementWithSpinlock()
{
    for (int i = 0; i < 100000; i++)
    {
        spinlock_mutex.acquire();
        spinlock_counter++;
        spinlock_mutex.release();
    }
}

int main()
{
    // Part 1: Blocking Mutex Lock
    thread t1(incrementWithBlockingMutex);
    thread t2(incrementWithBlockingMutex);
    t1.join();
    t2.join();
    cout << "Blocking Mutex final counter: " << blocking_counter << endl;

    // Part 2: Spinlock Mutex
    thread t3(incrementWithSpinlock);
    thread t4(incrementWithSpinlock);
    t3.join();
    t4.join();
    cout << "Spinlock Mutex final counter: " << spinlock_counter << endl;

    return 0;
}
