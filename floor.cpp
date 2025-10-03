#ifndef FLOOR
#define FLOOR

class Floor
{
public:
    /// @brief Probability of a passenger requesting a ride from this floor.
    const float probability_from;
    /// @brief Probability of a passenger requesting a ride to this floor.
    const float probability_to;

    Floor(const float probability_from, const float probability_to)
        : probability_from(probability_from), probability_to(probability_to)
    {
    }
};

#endif