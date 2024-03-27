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

        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
        {
            // TODO: make sure to cursor is not zero vector
            float a = player.acceleration * GetFrameTime();
            player.velocity = Vector2Add(Vector2Scale(player_dir, a), player.velocity);
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Bullet *bullet = bulletstack.spawn_bullet();
            if (bullet)
            {
                bullet->position = player.position;
                bullet->direction = player_dir;
            }
        }

        asteroid_spawn_sec -= GetFrameTime();
        if (asteroid_spawn_sec < 0)
        {
            asteroid_spawn_sec = ASTEROID_SPAWN_SEC + asteroid_spawn_sec;
            asteroidslist.spawnAll();
        }

        // Player update
        float angle = Vector2Angle((Vector2){0, -1}, to_cursor);
        player.rotation = angle;

        if (Vector2Length(player.velocity) > MAX_PLAYER_VELOCITY)
        {
            player.velocity = Vector2Scale(Vector2Normalize(player.velocity), MAX_PLAYER_VELOCITY);
        }

        player.position = Vector2Add(Vector2Scale(player.velocity, GetFrameTime()), player.position);

        if (player.position.x < 0)
        {
            player.position.x += GetScreenWidth();
        }
        else if (player.position.x >= GetScreenWidth())
        {
            player.position.x -= GetScreenWidth();
        }

        if (player.position.y < 0)
        {
            player.position.y += GetScreenHeight();
        }
        else if (player.position.y >= GetScreenHeight())
        {
            player.position.y -= GetScreenHeight();
        }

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