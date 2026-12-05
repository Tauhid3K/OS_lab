// Atomic Variable: lock-free increment() using a compare_and_swap() loop
#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

using namespace std;

atomic_int counter(5);
mutex hw_lock; // Simulates atomic hardware execution of compare_and_swap()
mutex io_lock;

int compare_and_swap(atomic_int *value, int expected, int new_value)
{
    lock_guard<mutex> guard(hw_lock);
    int temp = *value;
    if (*value == expected)
        *value = new_value;
    return temp;
}

void increment(atomic_int *v, int id)
{
    int temp, actual;
    do
    {
        temp = *v;
        this_thread::sleep_for(chrono::milliseconds(250));
        actual = compare_and_swap(v, temp, temp + 1);
        if (temp != actual)
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P" << id << " CAS RETRY (" << temp << " != " << actual << ")" << endl;
        }
    } while (temp != actual);

    lock_guard<mutex> guard(io_lock);
    cout << "P" << id << " CAS OK (counter=" << temp + 1 << ")" << endl;
}

void worker(int id)
{
    for (int i = 0; i < 2; i++)
    {
        increment(&counter, id);
        this_thread::sleep_for(chrono::milliseconds(200));
    }
}

int main()
{
    thread t1(worker, 0);
    this_thread::sleep_for(chrono::milliseconds(120));
    thread t2(worker, 1);

    t1.join();
    t2.join();

    cout << "Final counter: " << counter << endl;
    return 0;
}


