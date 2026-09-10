#include "headers/game.h"

#include "raylib.h"
#include "globals.h"
#include "headers/resources.h"
#include "headers/utils.h"
#include "headers/player.h"
#include "headers/tower.h"
#include "headers/enemy.h"
#include "headers/bullet.h"
#include <cmath>
#include <vector>
#include <algorithm>



/* ---------------------------------------------------------- */
/* -------------- CONSTRUCTOR (INITIALIZE GAME) ------------- */

Game::Game()
    : player(), state(GameState::MENU), selected_tower(TOWER_ARROW)
{
    is_path = std::vector<std::vector<bool>>(COLS, std::vector<bool>(ROWS, false));
    path_angle = std::vector<std::vector<float>>(COLS, std::vector<float>(ROWS, 0.0f));
    for (int i = 0; i < WP_COUNT - 1; i++)
    {
        int x1 = WAYPOINTS[i][0], x2 = WAYPOINTS[i+1][0];
        int y1 = WAYPOINTS[i][1], y2 = WAYPOINTS[i+1][1];

        float angle;
        if (x1 == x2)
        {   
            angle = 90.0f;
            for (int y = std::min(y1, y2); y <= std::max(y1, y2); y++)
            {
                is_path[x1][y] = true;
                path_angle[x1][y] = angle;
            }
        }
        else
        {
            angle = 0.0f;
            for (int x = std::min(x1, x2); x <= std::max(x1, x2); x++)
            {
                is_path[x][y1] = true;
                path_angle[x][y1] = angle;
            }
        }

        if (i > 0)
        {
            int x0 = WAYPOINTS[i-1][0];
            int y0 = WAYPOINTS[i-1][1];

            if (y0 == y1 && x1 == x2)
            {
                if (y1 < y2) angle = 180.0f;
                else angle = 270.0f;
            }
            else
            {
                if (y0 < y1) angle = 360.0f;
                else angle = 450.0f;
            }
            path_angle[x1][y1] = angle;
        }
    }
}



/* ---------------------------------------------------------- */
/* -------------------- ENGINE FUNCTIONS -------------------- */

void Game::start_game()
{
    int target_fps = GetMonitorRefreshRate(GetCurrentMonitor());
    InitWindow(SCREEN_W, SCREEN_H + TOOLBAR_H, "The Last Bastion");
    SetTargetFPS(target_fps);

    load_resources();

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        if (state == GameState::MENU)
        {
            handle_input_menu();
        }
        else
        {
            handle_input_game();
            if (state == GameState::GAME)
            {
                update_game(dt);
            }
        }
        render_game();
    }

    unload_resources();

    CloseWindow();
}

/* ---------------------------------------------------------- */

void Game::reset_game()
{
    Player new_player;
    player = new_player;
    state = GameState::GAME;
    selected_tower = TOWER_ARROW;
    towers.clear();
    enemies.clear();
    bullets.clear();
    explosions.clear();
}
