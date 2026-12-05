#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

int counter = 5;

void increment()
{
    int temp = counter;

    this_thread::sleep_for(chrono::milliseconds(100));

    temp = temp + 1;

    this_thread::sleep_for(chrono::milliseconds(100));

    counter = temp;
}

void decrement()
{
    int temp = counter;

    this_thread::sleep_for(chrono::milliseconds(100));

    temp = temp - 1;

    this_thread::sleep_for(chrono::milliseconds(100));

    counter = temp;
}

int main()
{
    thread t1(increment);
    thread t2(decrement);

    t1.join();
    t2.join();

    cout << "Final counter value: " << counter << endl;

    return 0;
}