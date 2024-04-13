#include "lib/raylib.h"
#include "lib/raymath.h"
#include "Player/Player.hpp"
#include "Bullet/Bullet.hpp"
#include "Asteroid/AsteroidList.hpp"
#include "Asteroid/Asteroid.hpp"
#include "Bullet/Bullet.hpp"
#include "Bullet/BulletStack.hpp"
#include "game.hpp"

bool gameover = false;

bool simulate(Game *game)
{
    Player *player = &game->player;
    Vector2 mouse_position = GetMousePosition();
    Vector2 to_cursor = Vector2Subtract(mouse_position, player->position);
    Vector2 player_dir = Vector2Normalize(to_cursor);

    if (!gameover) {
      if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
      {
          // TODO: make sure to cursor is not zero vector
          float a = player->acceleration * GetFrameTime();
          player->velocity = Vector2Add(Vector2Scale(player_dir, a), player->velocity);
      }

      if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
      {
          Bullet *bullet = game->bulletstack.spawn_bullet();
          if (bullet)
          {
              bullet->position = player->position;
              bullet->direction = player_dir;
          }
      }
    }
      
    game->asteroid_spawn_sec -= GetFrameTime();
    if (!gameover && game->asteroid_spawn_sec < 0)
    {
        game->asteroid_spawn_sec = ASTEROID_SPAWN_SEC + game->asteroid_spawn_sec;
        game->asteroidslist.spawnAll();
    }


    return gameover;
}

int main(int argc, char **argv)
{
    // Declare the player in the main game
    Game game;
    game.score = 0;

    // Init the window
    InitWindow(800, 600, "Asteroids by Quang D. Nguyen");

    bool paused = false;

    while (!WindowShouldClose())
    {
        if (!paused)
        {
            bool gameover = simulate(&game);
            if (gameover)
            {
               game.asteroidslist.destroy_asteroids(); 
            }
        }

        BeginDrawing();

        ClearBackground(Color{0, 34, 68, 100});
        // Drawing out the player, bullets, asteroids
          game.player.draw_player();
          DrawText(TextFormat("Score: %d", game.score), 0, 0, 64, BLUE);

        game.bulletstack.draw_bullets();
        game.asteroidslist.draw_asteroids();

        EndDrawing();
    }

    return 0;
}
