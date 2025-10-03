
#ifndef ELEVATOR
#define ELEVATOR

#include "control.hpp"

#include "floor.cpp"

#include <vector>
#include <algorithm>
#include <optional>

#ifndef STARTING_FLOOR
#define STARTING_FLOOR 0
#endif

class Elevator
{
    template <typename T>
    friend float test(int max_seconds, std::vector<Elevator *> elevators, Floor floors[], const int no_floors);

public:
    const unsigned int carrying_capacity;
    const unsigned int number;

    void call(int to_floor)
    {
        if (!!std::count(_plan.begin(), _plan.end(), to_floor) && _floor != to_floor)
        {
            return;
        }

        if (_plan.empty())
        {
            clock = TIME_BETWEEN_FLOORS;
        }

        _plan.push_back(to_floor);
    }

    // Getters

    inline int floor()
    {
        return _floor;
    }

    inline enum Direction direction()
    {
        return _direction;
    }

    inline bool in_transit()
    {
        return _in_transit;
    }

    inline std::vector<int> plan()
    {
        return _plan;
    }

    Elevator(const unsigned int number, const unsigned int carrying_capacity)
        : number(number), carrying_capacity(carrying_capacity)
    {
        _floor = STARTING_FLOOR;
        _direction = UP;
        _in_transit = false;
        _plan;
    }

protected:
    void increment()
    {
        if (_in_transit)
        {
            clock--; // between floors
            if (clock == 0)
            {
                if (!!std::count(_plan.begin(), _plan.end(), _floor))
                {
                    _in_transit = false;
                    _plan.erase(std::remove(_plan.begin(), _plan.end(), _floor), _plan.end());

                    if (!_plan.empty())
                    {
                        clock = TIME_WAIT_AT_FLOOR;
                    }
                }
                else
                {
                    clock = TIME_BETWEEN_FLOORS;
                    update_floor();
                }
            }
        }
        else if (!_plan.empty())
        {
            clock--; // waiting at floor
            if (clock == 0)
            {
                _in_transit = true;
                clock = TIME_BETWEEN_FLOORS;
                update_floor();
            }
        }
    }

private:
    int _floor;
    enum Direction _direction;
    bool _in_transit;
    std::vector<int> _plan;

    int clock;

    static constexpr int TIME_BETWEEN_FLOORS = 5;
    static constexpr int TIME_WAIT_AT_FLOOR = 5;

    /// @brief And direction.
    void update_floor()
    {
        if (_plan.empty() || (_plan.size() == 1 && _plan.front() == _floor))
        {
            return;
        }

        std::optional<int> pros_floor;
        std::optional<int> distance;

        for (int floor_i : _plan)
        {
            if ((_direction == UP) ? floor_i > _floor : floor_i < _floor)
            {
                int distance_i = abs(floor_i - _floor);
                if (!pros_floor.has_value() || distance_i < distance.value())
                {
                    pros_floor = floor_i;
                    distance = distance_i;
                }
            }
        }

        if (!pros_floor.has_value())
        {
            _direction = !_direction;
            update_floor();
            // This assumes the elevator reverses direction without clearing plan.
            return;
        }

        _floor = pros_floor.value();
    }
};

#endif