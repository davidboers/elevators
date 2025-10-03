#ifndef ALLOCATOR
#define ALLOCATOR

#include "control.hpp"

#include "elevator.cpp"

#include <vector>

class allocator
{
public:
    virtual void allocate(std::vector<Elevator *> elevators, unsigned int requested_source, enum Direction requested_direction) = 0;
};

#endif