#include "headers/game.h"

#include "raylib.h"
#include "globals.h"
#include "headers/resources.h"
#include "headers/utils.h"
#include <cmath>
#include <vector>
#include <algorithm>



/* ---------------------------------------------------------- */
/* ----------------- GENERAL RENDER FUNCTION ---------------- */

void Game::render_game()
{
    BeginDrawing();
    ClearBackground((Color){30, 30, 30, 225});

    if (state == GameState::MENU)
    {
        render_menu();
    }
    else
    {
        render_map();
        render_explosions();
        render_towers();
        render_enemies();
        render_bullets();
        if (state == GameState::GAME)
        {
            render_preview();
        }
        else if (state == GameState::PAUSE)
        {
            render_pause();
        }
        else if (state == GameState::GAME_OVER)
        {
            render_game_over();
        }
        render_ui();
    }
    
    EndDrawing();
}



/* ---------------------------------------------------------- */
/* -------------- GAME STATES RENDER FUNCTIONS -------------- */

void Game::render_menu()
{
    DrawTexture(BACKGROUND_MENU, 0, 0, WHITE);
    DrawText(
        "Tower Defense",
        20,
        SCREEN_H / 2 - 40,
        32,
        WHITE
    );
    DrawText(
        "The Last Bastion",
        20,
        SCREEN_H / 2,
        48,
        WHITE
    );
    DrawText(
        "Press any key to start game...",
        20,
        SCREEN_H + TOOLBAR_H - 30,
        20,
        WHITE
    );
}

/* ---------------------------------------------------------- */

void Game::render_pause()
{
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.4f));
    DrawText("PAUSED [P to resume]",
        SCREEN_W / 2 - 130,
        SCREEN_H / 2 - 15,
        24, WHITE
    );
}

/* ---------------------------------------------------------- */

void Game::render_game_over()
{
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.7f));

    const char* text = "GAME OVER";
    DrawText(
        text,
        (SCREEN_W - MeasureText(text, 48)) / 2,
        SCREEN_H / 2 - 40,
        48,
        RED
    );
    DrawText(
        TextFormat("Survived %d wave!", player.get_wave_num()),
        (SCREEN_W - 200) / 2,
        SCREEN_H / 2 + 10,
        22,
        WHITE
    );
    DrawText(
        "Press R to restart",
        (SCREEN_W - 160) / 2,
        SCREEN_H / 2 + 45,
        20,
        YELLOW
    );
}



/* ---------------------------------------------------------- */
/* ------------------ MAP RENDER FUNCTIONS ------------------ */

void Game::render_map()
{
    for (int col = 0; col < COLS; col++)
    {
        for (int row = 0; row < ROWS; row++)
        {
            Rectangle src = {0, 0, TILE_W, TILE_H};
            Vector2 origin = {TILE_W / 2, TILE_H / 2};
            Rectangle dest = {
                (float)(col * TILE_W + origin.x),
                (float)(row * TILE_H + origin.y),
                64, 64
            };
            float angle = 0.0f;
            
            if (is_path[col][row])
            {
                angle = path_angle[col][row];
                if (angle > 90.0f)
                {
                    angle -= 180.0f;
                    DrawTexturePro(TEXTURE_TILE_PATH_ANGLE, src, dest, origin, angle, WHITE);
                }
                else
                {
                    DrawTexturePro(TEXTURE_TILE_PATH_DEFAULT, src, dest, origin, angle, WHITE);
                }
            }
            else
            {
                Rectangle rec = {
                    (float)(col * TILE_W),
                    (float)(row * TILE_H),
                    (float)TILE_W,
                    (float)TILE_H
                };
                Color color_tile_lines = (Color){40, 175, 100, 255};
                DrawTexturePro(TEXTURE_TILE_EMPTY, src, dest, origin, 0.0f, WHITE);
                DrawRectangleLinesEx(rec, 1, color_tile_lines);
            }
        }
    }

    Color color_start_point = (Color){0, 121, 241, 255};
    Vector2 start_point = utils::get_pos(WAYPOINTS[0][0], WAYPOINTS[0][1]);
    DrawCircle(start_point.x, start_point.y, 16, Fade(color_start_point, 0.4f));
    DrawCircle(start_point.x, start_point.y, 11, color_start_point);
    
    Color color_end_point = (Color){231, 40, 55, 255};
    Vector2 end_point = utils::get_pos(WAYPOINTS[WP_COUNT-1][0], WAYPOINTS[WP_COUNT-1][1]);
    DrawCircle(end_point.x, end_point.y, 16, Fade(color_end_point, 0.4f));
    DrawCircle(end_point.x, end_point.y, 11, color_end_point);
}



/* ---------------------------------------------------------- */
/* ----------------- PLAYER RENDER FUNCTIONS ---------------- */

void Game::render_preview()
{
    Vector2 mouse = GetMousePosition();
    int col = (int)(mouse.x / TILE_W), row = (int)(mouse.y / TILE_H);

    if (col < 0 || col >= COLS || row < 0 || row >= ROWS)
    {
        return;
    }

    TowerModel& tm = TOWER_MODELS[selected_tower];
    for (auto& tower: towers)
    {
        if (tower.get_col() == col && tower.get_row() == row)
        {
            Vector2 tp = utils::get_pos(tower.get_col(), tower.get_row());
            DrawCircle(tp.x, tp.y, tm.range, Fade(tm.color, 0.05f));
            DrawCircleLines(tp.x, tp.y, tm.range, Fade(tm.color, 0.5f));

            int sell = tm.cost / 2;
            DrawText(
                TextFormat("Sell +$%d [RMB]", sell),
                tp.x - 55,
                tp.y - TILE_H / 2 - 22,
                14,
                YELLOW
            );
        }
    }

    bool is_empty = utils::tile_is_empty(col, row, is_path);
    if (get_player().get_gold() < tm.cost)
    {
        is_empty = false;
    }

    Rectangle rec = {
        (float)(col * TILE_W),
        (float)(row * TILE_H),
        (float)TILE_W,
        (float)TILE_H
    };

    Color color_tile_preview = (Color){230, 41, 55, 255};
    if (is_empty) color_tile_preview = tm.color, 0.35f;

    DrawRectangleRec(rec, Fade(color_tile_preview, 0.3f));
    DrawRectangleLinesEx(rec, 2, color_tile_preview);

    if (is_empty)
    {
        Vector2 tp = utils::get_pos(col, row);
        DrawCircleLines(tp.x, tp.y, tm.range, tm.color);
    }
}

/* ---------------------------------------------------------- */

void Game::render_ui()
{
    // Background of player info
    float gh = ROWS * TILE_H;
    Color color_player_info = (Color){25, 25, 25, 255};
    DrawRectangle(0, gh, SCREEN_W, 80, color_player_info);
    DrawLine(0, gh, SCREEN_W, gh, WHITE);

    // Info about player
    int gold = get_player().get_gold();
    int hp = get_player().get_hp();
    int wave_num = get_player().get_wave_num();
    DrawText(TextFormat("Gold: %d", gold), 10, gh + 8, 20, WHITE);
    DrawText(TextFormat("HP: %d", hp), 180, gh + 8, 20, hp > 5 ? GREEN : RED);
    DrawText(TextFormat("Wave: %d", wave_num), 320, gh + 8, 20, WHITE);

    // Info about tower types
    for (int i = 0; i < TOWER_COUNT; i++)
    {
        Rectangle button = {SCREEN_W - (float)(TOWER_COUNT - i) * 120, gh + 8, 110, 34};
        bool is_hover = CheckCollisionPointRec(GetMousePosition(), button);
        bool selected = (selected_tower == i);

        Color color_btn_bg = (Color){55, 55, 65, 255};
        Color color_btn_line = WHITE;


        if (selected) {
            color_btn_line = YELLOW;
            color_btn_bg = TOWER_MODELS[i].color;
        }
        else if (is_hover)
        {
            color_btn_bg = Fade(TOWER_MODELS[i].color, 0.6f);
        }

        DrawRectangleRec(button, color_btn_bg);
        DrawRectangleLinesEx(button, 2, color_btn_line);
        DrawText(TOWER_MODELS[i].name, button.x + 8, button.y + 2, 16, WHITE);
        DrawText(TextFormat("%d gold", TOWER_MODELS[i].cost),
            button.x + 8, button.y + 18, 14, WHITE
        );
    }

    // Info about selected tower stats
    DrawText(TextFormat("Damage: %.0f   Range: %.0f   Fire rate: %.1f/s %s",
        TOWER_MODELS[selected_tower].damage,
        TOWER_MODELS[selected_tower].range,
        TOWER_MODELS[selected_tower].fire_rate,
        TOWER_MODELS[selected_tower].splash > 0 ? "(explosive bullet)" : ""),
        10, gh + 36, 20, TOWER_MODELS[selected_tower].color
    );

    // Info about wave
    if (!get_player().is_wave_active())
    {
        Rectangle button = {SCREEN_W - 160, gh + 64, 150, 28};
        bool is_hover = CheckCollisionPointRec(GetMousePosition(), button);
        
        Color color_button = (Color){0,140,0,255};
        if (is_hover) color_button = (Color){40,200,40,255};

        DrawRectangleRec(button, color_button);
        DrawRectangleLinesEx(button, 2, WHITE);
        DrawText("Start wave [Space]", button.x + 8, button.y + 6, 15, WHITE);
    }
    else if (get_player().is_wave_active())
    {
        int spawn_count = get_player().get_spawn_count();
        int spawn_total = get_player().get_spawn_total();
        DrawText(TextFormat("Wave %d: %d / %d", wave_num, spawn_count, spawn_total),
            SCREEN_W - 220, gh + 48, 16, WHITE
        );
    }

    // Info about controls
    DrawText("1 / 2 / 3: Select  |  LMB: Build  |  RMB: Sell  |  Space: Start wave  |  P: Pause  |  R: Restart",
        10, gh + 76, 13, GRAY
    );
}



/* ---------------------------------------------------------- */
/* ---------------- OBJECTS RENDER FUNCTIONS ---------------- */

void Game::render_towers()
{
    for (auto& tower: towers)
    {
        Vector2 tp = utils::get_pos(tower.get_col(), tower.get_row());
        float sz = TOWER_MODELS[tower.get_model()].size;
        float bsz = TOWER_MODELS[tower.get_model()].barrel_size;
        float bw = TOWER_MODELS[tower.get_model()].barret_width;

        Rectangle rec = {
            tp.x - sz - 3,
            tp.y - sz - 3,
            (sz + 3) * 2,
            (sz + 3) * 2
        };
        DrawRectangleRec(rec, (Color){50, 50, 60, 255});
        DrawRectangleLinesEx(rec, 1, WHITE);
        DrawCircle(tp.x, tp.y, sz, TOWER_MODELS[tower.get_model()].color);

        if (tower.get_flash() > 0)
        {
            DrawCircle(tp.x, tp.y, sz, TOWER_MODELS[tower.get_model()].color);
        }

        Vector2 end = {
            tp.x + cosf(tower.get_angle()) * bsz,
            tp.y + sinf(tower.get_angle()) * bsz
        };
        DrawLineEx(tp, end, bw, TOWER_MODELS[tower.get_model()].color);
        DrawCircle(tp.x, tp.y, 4, WHITE);
    }
}

/* ---------------------------------------------------------- */

void Game::render_enemies()
{
    for (auto& enemy: enemies)
    {
        if (!enemy.is_alive())
        {
            continue;
        }

        Color color = ENEMY_MODELS[enemy.get_model()].color;
        float rd = ENEMY_MODELS[enemy.get_model()].radius;

        if (enemy.get_model() == ENEMY_TANK)
        {
            Rectangle rec = {
                enemy.get_pos().x - rd,
                enemy.get_pos().y - rd,
                rd * 2,
                rd * 2
            };
            DrawRectangleRec(rec, color);
            DrawRectangleLinesEx(rec, 1, WHITE);
        }
        else
        {
            DrawCircle(enemy.get_pos().x, enemy.get_pos().y, rd, color);
            DrawCircleLines(enemy.get_pos().x, enemy.get_pos().y, rd, WHITE);
        }

        float ratio = std::max(0.0f, enemy.get_hp() / enemy.get_max_hp());
        DrawRectangle(
            enemy.get_pos().x - 16,
            enemy.get_pos().y - 9,
            32, 4, (Color){60, 0, 0, 255}
        );
        DrawRectangle(
            enemy.get_pos().x - 16,
            enemy.get_pos().y - 9,
            32 * ratio, 4, RED
        );
    }
}

/* ---------------------------------------------------------- */

void Game::render_bullets()
{
    for (auto& bullet: bullets)
    {
        if (!bullet.is_active())
        {
            continue;
        }

        DrawCircle(
            bullet.get_pos().x,
            bullet.get_pos().y,
            bullet.get_splash() > 0 ? 7 : 4,
            bullet.get_splash() > 0 ? ORANGE : WHITE
        );
    }
}

/* ---------------------------------------------------------- */

void Game::render_explosions()
{
    for (auto& explosion: explosions)
    {
        float life = explosion.get_life() / explosion.get_max_life();
        DrawCircle(
            explosion.get_pos().x,
            explosion.get_pos().y,
            explosion.get_radius(),
            Fade(ORANGE, life * 0.25f)
        );
        DrawCircleLines(
            explosion.get_pos().x,
            explosion.get_pos().y,
            explosion.get_radius(),
            Fade(ORANGE, life)
        );
    }
}
