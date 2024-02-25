#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include <iostream>
#include "lib/raylib.h"
#include "lib/raymath.h"
#include "Asteroid.hpp"
#include "../Player/Player.hpp"
#include <cassert>

#define MAX_ASTEROIDS_COUNT 256
#define ASTEROIDS_BIG_WH 32
#define ASTEROIDS_SMALL_WH 16
#define ASTEROID_SPAWN_SEC 0.9f
#define MAX_ASTEROIDS_VERTS 12

class AsteroidList
{

private:
    int capacity;
    int size;
public:
    int asteroid_count = 0;
    Asteroid *asteroids;


};

#endif
