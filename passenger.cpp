
class Passenger
{
    template <typename T>
    friend float test(int max_seconds, std::vector<Elevator *> elevators, Floor floors[], const int no_floors);

public:
    enum passenger_status
    {
        WAITING_FOR_ELEVATOR,
        WAITING_IN_ELEVATOR,
        AT_DESTINATION,
    };

    const int floor_from;
    const int floor_to;

    Passenger(const int floor_from, const int floor_to)
        : floor_from(floor_from), floor_to(floor_to)
    {
        _status = WAITING_FOR_ELEVATOR;
    }

    inline int for_elevator()
    {
        return _for_elevator;
    }

    inline int in_elevator()
    {
        return _in_elevator;
    }

    inline int total_time()
    {
        return for_elevator() + in_elevator();
    }

    inline int status()
    {
        return _status;
    }

    inline std::optional<Elevator *> elevator()
    {
        return _elevator;
    }

protected:
    void increment()
    {
        if (_status == WAITING_FOR_ELEVATOR)
        {
            _for_elevator++;
        }
        else if (_status == WAITING_IN_ELEVATOR)
        {
            _in_elevator++;
        }
    }

    void board(Elevator *elevator)
    {
        _status = WAITING_IN_ELEVATOR;
        _elevator = elevator;
        elevator->call(floor_to);
    }

    void leave()
    {
        _status = AT_DESTINATION;
    }

private:
    int _for_elevator = 0;
    int _in_elevator = 0;
    enum passenger_status _status;
    std::optional<Elevator *> _elevator;
};