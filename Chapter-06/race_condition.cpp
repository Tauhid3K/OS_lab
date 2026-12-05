// Race Condition: two threads increment a shared counter without synchronization
#include <chrono>
#include <iostream>
#include <mutex>
#include <random>
#include <thread>

using namespace std;

int counter = 5; // Shared variable
mutex io_lock;   // Only for clean console printing (NOT protecting counter!)

void increment(int id)
{
    mt19937 rng(random_device{}());
    uniform_int_distribution<int> delay(150, 450);

    for (int i = 0; i < 2; i++)
    {
        int local = counter;
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P" << id << " ENTER (read=" << local << ")" << endl;
        }

        // Random delay simulates unpredictable OS scheduling / context switch
        this_thread::sleep_for(chrono::milliseconds(delay(rng)));

        counter = local + 1;
        {
            lock_guard<mutex> guard(io_lock);
            cout << "P" << id << " EXIT (wrote=" << counter << ")" << endl;
        }
        this_thread::sleep_for(chrono::milliseconds(delay(rng)));
    }
}

int main()
{
    thread t1(increment, 0);
    this_thread::sleep_for(chrono::milliseconds(150));
    thread t2(increment, 1);

    t1.join();
    t2.join();

    cout << "Final counter: " << counter << " (expected 9)" << endl;
    return 0;
}