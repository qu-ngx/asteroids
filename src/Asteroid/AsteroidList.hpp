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
    void increaseCapacity()
    {
        int new_capacity = 2 * capacity;
        Asteroid *new_array = new Asteroid[new_capacity]();
        for (int i = 0; i < size; ++i)
        {
            new_array[i] = asteroids[i];
        }
        delete[] asteroids;
        asteroids = new_array;
        capacity = new_capacity;
    }

public:
    int asteroid_count = 0;
    Asteroid *asteroids;

    AsteroidList()
    {
        capacity = 256; // Initial capacity
        asteroids = new Asteroid[capacity]();
        size = 0;
    }

    ~AsteroidList()
    {
        delete[] asteroids;
    }

    void insert(Asteroid value, int index)
    {
        size++;
        if (size == capacity)
        {
            increaseCapacity();
        }
        for (int i = size - 1; i >= index; i--)
        {
            asteroids[i + 1] = asteroids[i];
        }
        asteroids[index] = value;
    }

    void append(Asteroid value)
    {
        if (size == capacity)
        {
            increaseCapacity();
        }
        asteroids[size] = value;
        size++;
    }

    void asteroid_die(int index)
    {
        asteroids[index] = asteroids[asteroid_count - 1];
        asteroid_count--;
    }

    bool is_colliding_with_asteroids(Vector2 position , Asteroid *asteroid) {
     Vector2 local_to_asteroid = Vector2Subtract(position, asteroid->position);
     return CheckCollisionPointPoly(local_to_asteroid, asteroid->points, asteroid->point_count);
    }


};

#endif
