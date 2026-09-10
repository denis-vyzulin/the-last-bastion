#ifndef GLOBALS_H_
#define GLOBALS_H_

/* ---------------------------------------------------------- */
/* -------------------- GLOBALS VARIABLES ------------------- */

constexpr int COLS              = 16;                   // Map width in tiles
constexpr int ROWS              = 12;                   // Map height in tiles
constexpr int TILE_W            = 64;                   // Tile width
constexpr int TILE_H            = 64;                   // Tile height
constexpr int TOOLBAR_H         = 100;                  // Player info height
constexpr int SCREEN_W          = COLS * TILE_W;        // Full width of screen
constexpr int SCREEN_H          = ROWS * TILE_H;        // Full height of screen

constexpr int WP_COUNT          = 8;                    // Total points of path for enemies
constexpr int WAYPOINTS[][2]    = {                     // Coordinates of waypoints of path for enemies
    {0,2}, {3,2}, {3,6}, {7,6},
    {7,2}, {11,2}, {11,9}, {15,9}
};


#include "headers/tower.h"
enum                                                    // Types of Towers
{
    TOWER_ARROW = 0,
    TOWER_CANNON,
    TOWER_SNIPER,
    TOWER_COUNT
};

static TowerModel TOWER_MODELS[TOWER_COUNT] = {         // Tower types definition
    {50, 120, 10, 2.0f, 450, 0, {0, 121, 241, 255},
        "Arrow", 17, 32, 6
    },
    {100, 100, 35, 0.8f, 320, 55, {255, 160, 40, 255},
        "Cannon", 19, 26, 8
    },
    {150, 200, 60, 0.6f, 700, 0, {180, 100, 255, 255},
        "Sniper", 15, 40, 4
    }
};


#include "headers/enemy.h"
enum                                                    // Types of Enemies
{
    ENEMY_BASIC = 0,
    ENEMY_FAST,
    ENEMY_TANK,
    ENEMY_COUNT
};

static EnemyModel ENEMY_MODELS[ENEMY_COUNT] = {         // Enemy types definition
    {30, 85, 5, 1, {60, 200, 60, 255}, 12},
    {20, 150, 7, 1, {220, 220, 30, 255}, 10},
    {120, 50, 18, 3, {200, 50, 50, 255}, 16}
};

#endif // GLOBALS_H_