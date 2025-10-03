#include "test.cpp"
#include "basic_allocator.cpp"

#include <iostream>

int main()
{
    srand(100);

    int max_seconds = 1200; // An hour
    std::vector<Elevator *> elevators;
    Floor floors[] = {
        Floor(0.6, 0.05), Floor(0.05, 0.105), Floor(0.05, 0.105), Floor(0.05, 0.105), Floor(0.05, 0.105),
        Floor(0.05, 0.105), Floor(0.05, 0.105), Floor(0.05, 0.105), Floor(0.05, 0.105), Floor(0.05, 0.105)};

    for (int i = 1; i <= 10; i++)
    {
        Elevator elevator = Elevator(i, 7);
        elevators.push_back(&elevator);
    }

    float avg_time = test<basic_allocator>(max_seconds, elevators, floors, 10);

    std::cout << avg_time;

    return 0;
}