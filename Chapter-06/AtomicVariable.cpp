#include <atomic>
#include <iostream>
#include <thread>

using namespace std;

atomic<int> counter(5);

// Atomic Compare-and-Swap:
// Returns the original value of *value.
// If *value == expected, atomically sets *value = new_value.
int compare_and_swap(atomic<int> *value, int expected, int new_value)
{
    int temp = expected;
    value->compare_exchange_strong(temp, new_value);
    return temp;
}

// Atomic increment implemented using a compare-and-swap loop
void atomic_increment(atomic<int> *v)
{
    int temp;
    do
    {
        temp = v->load();
    } while (temp != compare_and_swap(v, temp, temp + 1));
}

void increment()
{
    for (int i = 0; i < 100000; i++)
    {
        atomic_increment(&counter);
    }
}

int main()
{
    thread t1(increment);
    thread t2(increment);

    t1.join();
    t2.join();

    cout << "Final counter value: " << counter.load() << endl;

    return 0;
}


