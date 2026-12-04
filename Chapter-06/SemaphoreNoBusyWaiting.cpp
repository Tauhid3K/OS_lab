#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

using namespace std;

// Process/Thread Control Block for the semaphore's waiting queue
struct ProcessNode
{
    condition_variable cv;
    bool is_blocked = false;
    ProcessNode *next = nullptr;
};

// Semaphore without busy waiting:
// Contains an integer value and a waiting queue (linked list of waiting processes).
// Uses block() to sleep and wakeup() to resume a waiting process.
class SemaphoreNoBusyWait
{
private:
    int value;
    ProcessNode *head = nullptr;
    ProcessNode *tail = nullptr;
    mutex internal_mtx;

    void enqueue(ProcessNode *proc)
    {
        proc->next = nullptr;
        if (tail == nullptr)
        {
            head = tail = proc;
        }
        else
        {
            tail->next = proc;
            tail = proc;
        }
    }

    ProcessNode *dequeue()
    {
        if (head == nullptr)
        {
            return nullptr;
        }
        ProcessNode *proc = head;
        head = head->next;
        if (head == nullptr)
        {
            tail = nullptr;
        }
        proc->next = nullptr;
        return proc;
    }

    // Put the current thread to sleep (no busy waiting)
    void block(ProcessNode *proc, unique_lock<mutex> &lock)
    {
        proc->is_blocked = true;
        proc->cv.wait(lock, [proc]() { return !proc->is_blocked; });
    }

    // Wake up a sleeping thread from the waiting queue
    void wakeup(ProcessNode *proc)
    {
        proc->is_blocked = false;
        proc->cv.notify_one();
    }

public:
    SemaphoreNoBusyWait(int initial = 1) : value(initial) {}

    void wait()
    {
        unique_lock<mutex> lock(internal_mtx);
        value--;
        if (value < 0)
        {
            ProcessNode self;
            enqueue(&self);
            block(&self, lock);
        }
    }

    void signal()
    {
        unique_lock<mutex> lock(internal_mtx);
        value++;
        if (value <= 0)
        {
            ProcessNode *proc = dequeue();
            if (proc != nullptr)
            {
                wakeup(proc);
            }
        }
    }
};

int counter = 5;
SemaphoreNoBusyWait sem(1);

void increment()
{
    for (int i = 0; i < 25000; i++)
    {
        sem.wait();

        // Critical Section
        counter++;

        sem.signal();
    }
}

int main()
{
    const int num_threads = 4;
    vector<thread> threads;

    for (int i = 0; i < num_threads; i++)
    {
        threads.emplace_back(increment);
    }

    for (auto &t : threads)
    {
        t.join();
    }

    cout << "Final counter value: " << counter << endl;

    return 0;
}
