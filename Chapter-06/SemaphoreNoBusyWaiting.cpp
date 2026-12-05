// Semaphore without Busy Waiting: typedef struct { int value; struct process *list; } semaphore
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

using namespace std;

// Process Control Block node in the semaphore's waiting list
struct process
{
    int id;
    condition_variable cv;
    bool blocked = false;
    struct process *next = nullptr;
};

typedef struct
{
    int value;
    struct process *list;
} semaphore;

mutex hw_lock; // Ensures atomic execution of wait() and signal()
mutex io_lock;

// Add process to the end of S->list (FIFO waiting queue)
void addToList(semaphore *S, struct process *P)
{
    P->next = nullptr;
    if (S->list == nullptr)
    {
        S->list = P;
    }
    else
    {
        struct process *curr = S->list;
        while (curr->next != nullptr)
        {
            curr = curr->next;
        }
        curr->next = P;
    }
}

// Remove a process P from the front of S->list
struct process *removeFromList(semaphore *S)
{
    if (S->list == nullptr)
    {
        return nullptr;
    }
    struct process *P = S->list;
    S->list = P->next;
    P->next = nullptr;
    return P;
}

// Suspend the invoking process (no busy waiting)
void block(struct process *P, unique_lock<mutex> &ul)
{
    P->blocked = true;
    P->cv.wait(ul, [P]() { return !P->blocked; });
}

// Resume the execution of a blocked process P
void wakeup(struct process *P)
{
    P->blocked = false;
    P->cv.notify_one();
}

void wait(semaphore *S, int id)
{
    bool was_blocked = false;
    {
        unique_lock<mutex> ul(hw_lock);
        S->value--;
        if (S->value < 0)
        {
            was_blocked = true;
            struct process self;
            self.id = id;
            addToList(S, &self);
            {
                lock_guard<mutex> guard(io_lock);
                cout << "P" << id << " BLOCKED (S=" << S->value << ")" << endl;
            }
            block(&self, ul);
        }
    }
    if (was_blocked)
        this_thread::sleep_for(chrono::milliseconds(150));
}

void signal(semaphore *S, int id)
{
    unique_lock<mutex> ul(hw_lock);
    S->value++;
    if (S->value <= 0)
    {
        struct process *P = removeFromList(S);
        if (P != nullptr)
        {
            {
                lock_guard<mutex> guard(io_lock);
                cout << "P" << id << " EXIT -> WAKE P" << P->id
                     << " (S=" << S->value << ")" << endl;
            }
            wakeup(P);
            return;
        }
    }

    lock_guard<mutex> guard(io_lock);
    cout << "P" << id << " EXIT (S=" << S->value << ")" << endl;
}

int counter = 5;
semaphore S = {1, nullptr};

void increment(int id)
{
    wait(&S, id);

    // Critical Section
    counter++;
    {
        lock_guard<mutex> guard(io_lock);
        cout << "P" << id << " ENTER (counter=" << counter << ")" << endl;
    }
    this_thread::sleep_for(chrono::milliseconds(id == 0 ? 650 : 300));

    signal(&S, id);
}

int main()
{
    const int num_threads = 4;
    vector<thread> threads;

    for (int i = 0; i < num_threads; i++)
    {
        threads.emplace_back(increment, i);
        this_thread::sleep_for(chrono::milliseconds(150));
    }

    for (auto &t : threads)
        t.join();

    cout << "Final counter: " << counter << endl;
    return 0;
}
