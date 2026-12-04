#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

using namespace std;

// Counting Semaphore used for Bounded-Buffer Producer-Consumer
class Semaphore
{
private:
    int value;
    mutex mtx;
    condition_variable cv;

public:
    Semaphore(int initial) : value(initial) {}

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

const int BUFFER_SIZE = 4;
const int ITEMS_PER_THREAD = 5;

int buffer[BUFFER_SIZE];
int in_idx = 0;
int out_idx = 0;

// Classic Producer-Consumer Semaphores:
// mutex_sem = 1           (mutual exclusion for buffer access)
// empty_sem = BUFFER_SIZE (number of empty buffer slots)
// full_sem  = 0           (number of filled buffer slots)
Semaphore mutex_sem(1);
Semaphore empty_sem(BUFFER_SIZE);
Semaphore full_sem(0);

void producer(int id)
{
    for (int i = 1; i <= ITEMS_PER_THREAD; i++)
    {
        int item = id * 100 + i;

        empty_sem.wait(); // Wait for an empty slot
        mutex_sem.wait(); // Enter critical section

        buffer[in_idx] = item;
        cout << "[Producer " << id << "] Produced " << item
             << " at slot " << in_idx << endl;
        in_idx = (in_idx + 1) % BUFFER_SIZE;

        mutex_sem.signal(); // Leave critical section
        full_sem.signal();  // Signal a filled slot

        this_thread::sleep_for(chrono::milliseconds(30));
    }
}

void consumer(int id)
{
    for (int i = 1; i <= ITEMS_PER_THREAD; i++)
    {
        full_sem.wait();  // Wait for a filled slot
        mutex_sem.wait(); // Enter critical section

        int item = buffer[out_idx];
        cout << "[Consumer " << id << "] Consumed " << item
             << " from slot " << out_idx << endl;
        out_idx = (out_idx + 1) % BUFFER_SIZE;

        mutex_sem.signal(); // Leave critical section
        empty_sem.signal(); // Signal an empty slot

        this_thread::sleep_for(chrono::milliseconds(50));
    }
}

int main()
{
    thread p1(producer, 1);
    thread p2(producer, 2);
    thread c1(consumer, 1);
    thread c2(consumer, 2);

    p1.join();
    p2.join();
    c1.join();
    c2.join();

    cout << "Producer-Consumer with Semaphores completed cleanly." << endl;

    return 0;
}
