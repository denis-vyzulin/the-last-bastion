#include "headers/game.h"

#include "raylib.h"
#include "globals.h"
#include "headers/utils.h"
#include <cmath>
#include <vector>
#include <algorithm>



/* ---------------------------------------------------------- */
/* ------------------------ HANDLERS ------------------------ */

void Game::handle_input_game()
{
    if (state == GameState::GAME_OVER)
    {
        if (IsKeyPressed(KEY_R))
        {
            reset_game();
            return;
        }
    }

    if (IsKeyPressed(KEY_P))
    {
        if (state == GameState::PAUSE)
        {
            state = GameState::GAME;
        }
        else
        {
            state = GameState::PAUSE;
        }
        return;
    }

    if (state == GameState::GAME)
    {
        Vector2 mouse = GetMousePosition();
        int col = mouse.x / TILE_W, row = mouse.y / TILE_H;
        float gh = ROWS * TILE_H;

        // Tower selection buttons by numkeys
        if (IsKeyPressed(KEY_ONE)) selected_tower = TOWER_ARROW;
        if (IsKeyPressed(KEY_TWO)) selected_tower = TOWER_CANNON;
        if (IsKeyPressed(KEY_THREE)) selected_tower = TOWER_SNIPER;

        // Tower selection by buttons
        for (int i = 0; i < TOWER_COUNT; i++)
        {
            Rectangle button = {SCREEN_W - (float)(TOWER_COUNT - i) * 120, gh + 8, 110, 34};
            if (CheckCollisionPointRec(mouse, button))
            {
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    selected_tower = i;
                }
            }
        }

        // Start wave by space key
        if (IsKeyPressed(KEY_SPACE) && !get_player().is_wave_active())
        {
            get_player().start_wave();
        }

        // Start wave by button
        if (!get_player().is_wave_active())
        {
            Rectangle button = {SCREEN_W - 160, gh + 64, 150, 28};
            if (CheckCollisionPointRec(mouse, button))
            {
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    get_player().start_wave();
                }
            }
        }

        
        // Place tower by LMB
        if (col >= 0 && col < COLS && row >= 0 && row < ROWS
            && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)
            && utils::tile_is_empty(col, row, is_path)
            && get_player().get_gold() >= TOWER_MODELS[selected_tower].cost)
        {
            Tower new_tower(selected_tower, col, row);
            towers.emplace_back(new_tower);
            get_player().set_gold(
                get_player().get_gold() - TOWER_MODELS[selected_tower].cost
            );
        }

        // Sell tower by RMB
        if (col >= 0 && col < COLS && row >= 0 && row < ROWS
            && IsMouseButtonPressed(MOUSE_RIGHT_BUTTON))
        {
            for (int i = 0; i < towers.size(); i++)
            {
                if (towers[i].get_col() == col && towers[i].get_row() == row)
                {
                    get_player().set_gold(
                        get_player().get_gold() + TOWER_MODELS[selected_tower].cost / 2
                    );
                    towers.erase(towers.begin() + i);
                    break;
                }
            }
        }
    }
}

/* ---------------------------------------------------------- */

void Game::handle_input_menu()
{
    int key = GetKeyPressed();
    if (key != 0)
    {
        state = GameState::GAME;
    }
}
