#ifndef BASIC_ALLOCATOR
#define BASIC_ALLOCATOR

#include "allocator.hpp"

class basic_allocator : public allocator
{
    void allocate(std::vector<Elevator *> elevators, unsigned int requested_source, enum Direction requested_direction)
    {
        std::optional<Elevator *> not_moving;

        for (Elevator *elevator : elevators)
        {
            bool moving_in_requested_direction = requested_direction == elevator->direction();
            bool coming_towards = (requested_direction == UP)
                                      ? requested_source >= elevator->floor()
                                      : requested_source <= elevator->floor();

            if (moving_in_requested_direction && coming_towards)
            {
                elevator->call(requested_source);
                return;
            }
            else if (elevator->plan().size() == 0)
            {
                not_moving = elevator;
            }
        }

        if (not_moving.has_value())
        {
            not_moving.value()->call(requested_source);
        }
        else
        {
            // hmm
        }
    }
};

#endif