#include <atomic>
#include <iostream>
#include <thread>

using namespace std;

// Shared data and flag
int shared_data = 0;
atomic<bool> ready(false);

// Memory barrier:
// 1. All previous memory operations must complete.
// 2. Changes must be visible to other threads/processors.
// 3. Subsequent memory operations can then proceed.
inline void memoryBarrier()
{
    atomic_thread_fence(memory_order_seq_cst);
}

void writer(int value)
{
    // 1. Previous memory operation
    shared_data = value;

    // 2. Enforce ordering & visibility before setting ready = true
    memoryBarrier();

    // 3. Subsequent memory operation
    ready.store(true, memory_order_relaxed);
}

void reader(int &observed)
{
    // Wait until writer signals ready
    while (!ready.load(memory_order_relaxed))
    {
        // Busy wait
    }

    // Enforce ordering so shared_data is read after ready == true is visible
    memoryBarrier();

    observed = shared_data;
}

int main()
{
    const int iterations = 10000;
    int mismatches = 0;

    for (int i = 1; i <= iterations; i++)
    {
        shared_data = 0;
        ready.store(false, memory_order_relaxed);
        int observed = -1;

        thread t1(writer, i);
        thread t2(reader, ref(observed));

        t1.join();
        t2.join();

        if (observed != i)
        {
            mismatches++;
        }
    }

    cout << "Completed " << iterations << " iterations with memory barrier." << endl;
    cout << "Stale/reordered reads observed: " << mismatches << endl;

    return 0;
}
