# Run

```bash
g++ main.cpp -o main.exe
./main # "main.exe" on Windows.
```

# Setup

```C++
#include "test.cpp"

// See main.cpp for a full working script.

int main()
{
    int max_seconds = 1200; // Can be any length of time in seconds. Does not require this amount of time to perform the test.
    std::vector<Elevator *> elevators;
    Floor floors[NO_FLOORS] = {
        ...
        // 20% chance a new passenger will appear on this floor in any given second.
        // 5% change this floor will requested.
        Floor(0.2, 0.05),
        ...
    };

    for (int i = 1; i <= 10; i++)
    {
        // Elevators 1-10, with a carrying capacity of 7 passengers.
        Elevator elevator = Elevator(i, 7);
        elevators.push_back(&elevator);
    }

    // With the `basic_allocator` algorithm to allocate the requests to elevators.
    test<basic_allocator>(max_seconds, elevators, floors, NO_FLOORS);
}
```

# Customization

Create an implementing class of `allocator`:

```C++
#include "allocator.hpp"

class custom_allocator : public allocator
{
    // Override this method.
    void allocate(std::vector<Elevator *> elevators, unsigned int requested_source, enum Direction requested_direction)
    {
        // requested_source is the floor the requesting passenger is on.

        Elevator *elevator = // One of the elevators.
        elevator->call(requested_source);
    }
};
```
