#include "lib/raylib.h"
#include "lib/raymath.h"
#include "Player/Player.hpp"
#include "Bullet/Bullet.hpp"
#include "Asteroid/AsteroidList.hpp"
#include "Asteroid/Asteroid.hpp"
#include "Bullet/Bullet.hpp"
#include "Bullet/BulletStack.hpp"

class Game
{
public:
    Player player;
    int score;
    float asteroid_spawn_sec;
    BulletStack bulletstack;
    AsteroidList asteroidslist;

};
