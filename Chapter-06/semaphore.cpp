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

void increment()
{
    for (int i = 0; i < 100000; i++)
    {
        mutex_sem.wait();
        counter++;
        mutex_sem.signal();
    }
}

// 2. Semaphore for Execution Ordering (S1 before S2)
Semaphore synch_sem(0);

void processP1()
{
    cout << "P1: Statement S1 completed." << endl;
    synch_sem.signal();
}

void processP2()
{
    synch_sem.wait();
    cout << "P2: Statement S2 executed after S1." << endl;
}

// 3. Counting Semaphore for Resource Pool Management
const int MAX_RESOURCES = 3;
const int NUM_WORKERS = 6;
Semaphore resource_sem(MAX_RESOURCES);
mutex io_mtx;
int active_users = 0;
int max_observed_active = 0;

void useResource(int id)
{
    resource_sem.wait();

    {
        lock_guard<mutex> lock(io_mtx);
        active_users++;
        if (active_users > max_observed_active)
        {
            max_observed_active = active_users;
        }
        cout << "Worker " << id << " acquired resource (active: "
             << active_users << "/" << MAX_RESOURCES << ")" << endl;
    }

    this_thread::sleep_for(chrono::milliseconds(40));

    {
        lock_guard<mutex> lock(io_mtx);
        active_users--;
        cout << "Worker " << id << " released resource (active: "
             << active_users << "/" << MAX_RESOURCES << ")" << endl;
    }

    resource_sem.signal();
}

int main()
{
    // Part 1: Binary Semaphore (Mutual Exclusion)
    thread t1(increment);
    thread t2(increment);
    t1.join();
    t2.join();
    cout << "Binary Semaphore final counter: " << counter << endl;

    // Part 2: Thread Synchronization (S1 before S2)
    thread p2(processP2);
    thread p1(processP1);
    p1.join();
    p2.join();

    // Part 3: Counting Semaphore (Limited Resource Pool)
    vector<thread> workers;
    for (int i = 1; i <= NUM_WORKERS; i++)
    {
        workers.emplace_back(useResource, i);
    }
    for (auto &w : workers)
    {
        w.join();
    }
    cout << "Max concurrent resource users: " << max_observed_active
         << " (limit: " << MAX_RESOURCES << ")" << endl;

    return 0;
}
