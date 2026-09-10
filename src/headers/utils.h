#ifndef UTILS_H_
#define UTILS_H_

#include "raylib.h"
#include <vector>

namespace utils
{
    Vector2 get_pos(int col, int row);
    bool tile_is_empty(int col, int row,
        std::vector<std::vector<bool>>& is_path
    );
}

#endif // UTILS_H_