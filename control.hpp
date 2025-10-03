
#ifndef CONTROL
#define CONTROL

enum Direction
{
    UP,
    DOWN,
};

inline Direction operator!(Direction direction)
{
    return (direction == UP) ? DOWN : UP;
}

#endif