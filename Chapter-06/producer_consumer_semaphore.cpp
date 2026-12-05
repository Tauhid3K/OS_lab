// Producer-Consumer Problem using Semaphores (empty, full) and Mutex (M)
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

using std::condition_variable;
using std::cout;
using std::endl;
using std::lock_guard;
using std::mutex;
using std::string;
using std::thread;
using std::unique_lock;

mutex io_lock; // Only for clean console output

// Counting Semaphore used for Bounded-Buffer Producer-Consumer
class Semaphore
{
private:
    int value;
    mutex mtx;
    condition_variable cv;

public:
    Semaphore(int initial) : value(initial) {}

    void wait(const string &wait_msg = "")
    {
        unique_lock<mutex> ul(mtx);
        if (value == 0 && !wait_msg.empty())
        {
            lock_guard<mutex> guard(io_lock);
            cout << wait_msg << endl;
        }
        cv.wait(ul, [this]() { return value > 0; });
        value--;
    }

    void signal()
    {
        unique_lock<mutex> ul(mtx);
        value++;
        cv.notify_one();
    }
};

// Helper functions matching slide notation
void wait(Semaphore &s, const string &wait_msg = "") { s.wait(wait_msg); }
void signal(Semaphore &s) { s.signal(); }
void lock(mutex &m) { m.lock(); }
void unlock(mutex &m) { m.unlock(); }

const int BUFFER_SIZE = 2;
const int ITEMS_PER_THREAD = 4;

int buffer[BUFFER_SIZE];
int in_idx = 0;
int out_idx = 0;
int next_item = 1;

// Semaphores and mutex: empty = BUFFER_SIZE (free slots), full = 0 (items), M = mutex
Semaphore empty(BUFFER_SIZE);
Semaphore full(0);
mutex M;

int prod_item()
{
    return next_item++;
}

void insert(int item)
{
    buffer[in_idx] = item;
    {
        lock_guard<mutex> guard(io_lock);
        cout << "Producer INSERT item " << item << " (slot " << in_idx << ")" << endl;
    }
    in_idx = (in_idx + 1) % BUFFER_SIZE;
}

int remove()
{
    int item = buffer[out_idx];
    {
        lock_guard<mutex> guard(io_lock);
        cout << "Consumer REMOVE item " << item << " (slot " << out_idx << ")" << endl;
    }
    out_idx = (out_idx + 1) % BUFFER_SIZE;
    return item;
}

void cons_item(int item)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    lock_guard<mutex> guard(io_lock);
    cout << "Consumer CONSUMED item " << item << endl;
}

void producer()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(250));
    for (int i = 0; i < ITEMS_PER_THREAD; i++)
    {
        int item = prod_item();
        wait(empty, "Producer WAIT (buffer full)");
        lock(M);
        insert(item);
        unlock(M);
        signal(full);

        std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }
}

void consumer()
{
    for (int i = 0; i < ITEMS_PER_THREAD; i++)
    {
        wait(full, "Consumer WAIT (buffer empty)");
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
        lock(M);
        int item = remove();
        unlock(M);
        signal(empty);
        cons_item(item);
    }
}

int main()
{
    thread c(consumer);
    thread p(producer);

    p.join();
    c.join();

    cout << "Producer-Consumer completed cleanly." << endl;
    return 0;
}
