#ifndef BULLET_STACK_HPP
#define BULLET_STACK_HPP

#include <iostream>
#include "Bullet.hpp"
#include "lib/raymath.h"
#include "lib/raylib.h"
using namespace std;

#define MAX_BULLET_COUNT 100
#define BULLET_VELOCITY 40.0

class BulletStack
{
private:
    int topIndex;
    int stackSize;
    int capacity;
public:
    Bullet *bullets;
    int bullet_count = 0;

};

#endif
