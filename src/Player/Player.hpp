#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "lib/raylib.h"
#include "lib/raymath.h"
#define MAX_PLAYER_VELOCITY 150

class Player
{
public:
    Vector2 position;
    float rotation;
    float acceleration;
    Vector2 velocity;

};

#endif
