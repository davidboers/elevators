
#include <vector>
#include <random>

#include <iostream>

#include "allocator.hpp"
#include "elevator.cpp"
#include "floor.cpp"
#include "passenger.cpp"

template <typename T>
float test(int max_seconds, std::vector<Elevator *> elevators, Floor floors[], const int no_floors)
{
    allocator *alloc2 = new T();

    // const int no_floors = sizeof(floors) / sizeof(Floor);
    std::vector<Passenger *> passengers;
    for (int clock = 0; clock < max_seconds; clock++)
    {

        // Generate new passengers
        for (int i = 0; i < no_floors; i++)
        {
            Floor fi = floors[i];
            float call = (float)rand() / RAND_MAX;
            float select = (float)rand() / RAND_MAX;
            if (call < fi.probability_from)
            {
                for (int j = 0; j < no_floors; j++)
                {
                    if (i == j)
                    {
                        continue;
                    }
                    Floor fj = floors[j];
                    if (select < fj.probability_to)
                    {
                        Passenger *passenger = new Passenger(i, j);
                        passengers.push_back(passenger);
                        enum Direction requested_direction = (j > i) ? UP : DOWN;
                        alloc2->allocate(elevators, i, requested_direction);
                    }
                }
            }
        }

        // Board passengers
        for (Passenger *passenger : passengers)
        {
            switch (passenger->status())
            {
            case Passenger::WAITING_FOR_ELEVATOR:
                for (Elevator *elevator : elevators)
                {
                    bool on_correct_floor = elevator->floor() == passenger->floor_from;
                    bool not_arriving = !elevator->in_transit();
                    bool correct_direction = (elevator->direction() == UP)
                                                 ? passenger->floor_to > passenger->floor_from
                                                 : passenger->floor_to < passenger->floor_from;

                    if (on_correct_floor && not_arriving && correct_direction)
                    {
                        passenger->board(elevator);
                        break;
                    }
                }
                break;

            case Passenger::WAITING_IN_ELEVATOR:
                if (passenger->elevator().has_value())
                {
                    Elevator *elevator = passenger->elevator().value();

                    bool on_correct_floor = elevator->floor() == passenger->floor_to;
                    bool not_arriving = !elevator->in_transit();

                    if (on_correct_floor && not_arriving)
                    {
                        passenger->leave();
                    }
                }
                else
                {
                    // Unreachable
                }
                break;

            case Passenger::AT_DESTINATION:
                continue;
            }

            passenger->increment();
        }

        // Tick
        for (Elevator *elevator : elevators)
        {
            elevator->increment();
        }
    }

    float time = 0;
    for (Passenger *passenger : passengers)
    {
        if (passenger->status() != Passenger::AT_DESTINATION)
        {
            // Exclude passengers who didn't complete their journey by the end time.
            continue;
        }

        time += passenger->total_time();
    }

    std::cout << "Total passengers: " << passengers.size() << std::endl;
    std::cout << "Average time: " << time / (float)passengers.size() << std::endl;

    return 0;
}