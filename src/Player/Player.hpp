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

    Player()
    {
        position.x = 400;
        position.y = 300;
        rotation = PI / 2.0;

        acceleration = 100.0;
        velocity = Vector2Zero();
    }

};

#endif
