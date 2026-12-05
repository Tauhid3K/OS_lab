// Semaphores: binary (mutex), synchronization (S1 before S2), and counting pool
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

using namespace std;

// General Counting Semaphore (also serves as Binary Semaphore when initialized to 1)
class Semaphore
{
private:
    int value;
    mutex mtx;
    condition_variable cv;

public:
    Semaphore(int initial = 1) : value(initial) {}

    void wait()
    {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [this]() { return value > 0; });
        value--;
    }

    void signal()
    {
        unique_lock<mutex> lock(mtx);
        value++;
        cv.notify_one();
    }
};

// 1. Binary Semaphore (value 0 or 1) for Mutual Exclusion
int counter = 5;
Semaphore mutex_sem(1);
mutex io_mtx;

void increment(int id)
{
    for (int i = 0; i < 2; i++)
    {
        if (id != 0 || i > 0)
        {
            lock_guard<mutex> lock(io_mtx);
            cout << "P" << id << " WAIT" << endl;
        }
        mutex_sem.wait();
        if (id != 0 || i > 0)
            this_thread::sleep_for(chrono::milliseconds(150));

        counter++;
        {
            lock_guard<mutex> lock(io_mtx);
            cout << "P" << id << " ENTER (counter=" << counter << ")" << endl;
        }
        this_thread::sleep_for(chrono::milliseconds(550));

        {
            lock_guard<mutex> lock(io_mtx);
            cout << "P" << id << " EXIT" << endl;
        }
        mutex_sem.signal();
        this_thread::sleep_for(chrono::milliseconds(350));
    }
}

// 2. Semaphore for Execution Ordering (S1 before S2)
Semaphore synch_sem(0);

void processP1()
{
    this_thread::sleep_for(chrono::milliseconds(300));
    {
        lock_guard<mutex> lock(io_mtx);
        cout << "P1 S1 done -> SIGNAL" << endl;
    }
    synch_sem.signal();
}

void processP2()
{
    {
        lock_guard<mutex> lock(io_mtx);
        cout << "P2 WAIT for S1" << endl;
    }
    synch_sem.wait();
    this_thread::sleep_for(chrono::milliseconds(150));
    {
        lock_guard<mutex> lock(io_mtx);
        cout << "P2 S2 done" << endl;
    }
}

// 3. Counting Semaphore for Resource Pool Management
const int MAX_RESOURCES = 3;
const int NUM_WORKERS = 5;
Semaphore resource_sem(MAX_RESOURCES);
int active_users = 0;
int max_observed_active = 0;

void useResource(int id)
{
    resource_sem.wait();
    {
        lock_guard<mutex> lock(io_mtx);
        active_users++;
        if (active_users > max_observed_active)
            max_observed_active = active_users;
        cout << "W" << id << " ENTER (" << active_users << "/" << MAX_RESOURCES << ")" << endl;
    }

    this_thread::sleep_for(chrono::milliseconds(450));

    {
        lock_guard<mutex> lock(io_mtx);
        active_users--;
        cout << "W" << id << " EXIT (" << active_users << "/" << MAX_RESOURCES << ")" << endl;
    }
    resource_sem.signal();
}

int main()
{
    cout << "--- Binary Semaphore ---" << endl;
    thread t1(increment, 0);
    this_thread::sleep_for(chrono::milliseconds(250));
    thread t2(increment, 1);
    t1.join();
    t2.join();
    cout << "Final counter: " << counter << "\n" << endl;

    cout << "--- Ordering (S1 -> S2) ---" << endl;
    thread p2(processP2);
    thread p1(processP1);
    p1.join();
    p2.join();
    cout << endl;

    cout << "--- Counting Semaphore (limit=" << MAX_RESOURCES << ") ---" << endl;
    vector<thread> workers;
    for (int i = 1; i <= NUM_WORKERS; i++)
    {
        workers.emplace_back(useResource, i);
        this_thread::sleep_for(chrono::milliseconds(120));
    }
    for (auto &w : workers)
        w.join();
    cout << "Max active: " << max_observed_active << "/" << MAX_RESOURCES << endl;

    return 0;
}
