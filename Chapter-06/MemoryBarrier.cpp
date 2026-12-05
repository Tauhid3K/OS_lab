// Memory Barrier: enforces memory ordering and visibility across threads
#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

using namespace std;

int shared_data = 0;
atomic<bool> ready(false);
mutex io_lock;

inline void memoryBarrier()
{
    atomic_thread_fence(memory_order_seq_cst);
}

void writer(int value)
{
    this_thread::sleep_for(chrono::milliseconds(300));

    shared_data = value;
    memoryBarrier();
    ready.store(true, memory_order_relaxed);

    lock_guard<mutex> guard(io_lock);
    cout << "Writer: data=" << value << " -> barrier -> ready=true" << endl;
}

void reader(int &observed)
{
    bool printed_wait = false;
    while (!ready.load(memory_order_relaxed))
    {
        if (!printed_wait)
        {
            lock_guard<mutex> guard(io_lock);
            cout << "Reader: WAIT (ready=false)" << endl;
            printed_wait = true;
        }
        this_thread::yield();
    }

    this_thread::sleep_for(chrono::milliseconds(150));
    memoryBarrier();
    observed = shared_data;

    lock_guard<mutex> guard(io_lock);
    cout << "Reader: barrier -> read data=" << observed << endl;
}

int main()
{
    int mismatches = 0;

    for (int i = 1; i <= 2; i++)
    {
        shared_data = 0;
        ready.store(false, memory_order_relaxed);
        int observed = -1;

        thread t1(writer, i * 10);
        thread t2(reader, ref(observed));

        t1.join();
        t2.join();

        if (observed != i * 10)
            mismatches++;
    }

    cout << "Stale reads: " << mismatches << endl;
    return 0;
}
