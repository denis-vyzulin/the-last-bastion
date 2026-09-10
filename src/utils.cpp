#include "headers/utils.h"

#include "raylib.h"
#include "globals.h"
#include <vector>


/* ---------------------------------------------------------- */
/* ----------------- GLOBAL USEFUL FUNCTIONS ---------------- */

Vector2 utils::get_pos(int col, int row)
{
    float x = col * TILE_W + TILE_W / 2;
    float y = row * TILE_H + TILE_H / 2;
    return {x, y};
}

/* ---------------------------------------------------------- */

bool utils::tile_is_empty(int col, int row, std::vector<std::vector<bool>>& is_path)
{
    if (col < 0 || col >= COLS || row < 0 || row >= ROWS)
    {
        return false;
    }

    if (is_path[col][row])
    {
        return false;
    }

    return true;
}
