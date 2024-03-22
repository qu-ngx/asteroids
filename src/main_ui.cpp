#include "lib/raylib.h"
#include "lib/raymath.h"
#include "Player/Player.hpp"
#include "Bullet/Bullet.hpp"
#include "Asteroid/AsteroidList.hpp"
#include "Asteroid/Asteroid.hpp"
#include "Bullet/Bullet.hpp"
#include "Bullet/BulletStack.hpp"

int main(int argc, char **argv)
{
    // Declare the player in the main game
    Player player;
    int score = 0;
    float asteroid_spawn_sec = ASTEROID_SPAWN_SEC;

    // Initialize asteroids
    AsteroidList asteroidslist;
    for (int i = 0; i < MAX_ASTEROIDS_COUNT; i++)
    {
        Asteroid asteroid;
        asteroidslist.append(asteroid);
    }

    // Initialize bullets
    BulletStack bulletstack;
    for (int i = 0; i < MAX_BULLET_COUNT; i++)
    {
        Bullet bullet;
        bulletstack.push(bullet);
    }

    // Init the window
    InitWindow(800, 600, "Welcome to Asteroids");

    while (!WindowShouldClose())
    {
        Vector2 mouse_position = GetMousePosition();
        Vector2 to_cursor = Vector2Subtract(mouse_position, player.position);
        Vector2 player_dir = Vector2Normalize(to_cursor);
        bool gameover = false;
        BeginDrawing();

        ClearBackground(BLACK);
        // Drawing out the player, bullets, asteroids
        player.draw_player();
        bulletstack.draw_bullets();
        asteroidslist.draw_asteroids();

        DrawText(TextFormat("Score: %d", score), 0, 0, 64, RED);

        EndDrawing();
    }
    CloseWindow(); // Close window and OpenGL context

    return 0;
}