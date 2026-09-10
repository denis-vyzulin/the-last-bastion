#include "headers/enemy.h"

#include "raylib.h"
#include "globals.h"
#include "headers/utils.h"



/* ---------------------------------------------------------- */
/* ---------------- CONSTRUCTOR (MAKE ENEMY) ---------------- */

Enemy::Enemy(int wave_num)
{
    waypoint = 0;
    pos = utils::get_pos(WAYPOINTS[0][0], WAYPOINTS[0][1]);

    int rnd = GetRandomValue(0, 99);
    if (wave_num < 3)
    {
        model = ENEMY_BASIC;
    }
    else if (wave_num < 6)
    {
        if (rnd < 65)
        {
            model = ENEMY_BASIC;
        }
        else
        {
            model = ENEMY_FAST;
        }
    }
    else
    {
        if (rnd < 40)
        {
            model = ENEMY_BASIC;
        }
        else if (rnd < 75)
        {
            model = ENEMY_FAST;
        }
        else
        {
            model = ENEMY_TANK;
        }
    }

    float k = 1.0f + (wave_num - 1) * 0.15f;
    max_hp = ENEMY_MODELS[model].max_hp * k;
    hp = max_hp;
    alive = true;
    reached = false;
}



/* ---------------------------------------------------------- */
/* ------------------------- SETTERS ------------------------ */

void Enemy::set_waypoint(int val)
{
    waypoint = val;
}

/* ---------------------------------------------------------- */

void Enemy::set_pos(Vector2 val)
{
    pos = val;
}

/* ---------------------------------------------------------- */

void Enemy::set_hp(float val)
{
    hp = val;
}

/* ---------------------------------------------------------- */

void Enemy::set_max_hp(float val)
{
    max_hp = val;
}

/* ---------------------------------------------------------- */

void Enemy::set_alive(bool val)
{
    alive = val;
}

/* ---------------------------------------------------------- */

void Enemy::set_reached(bool val)
{
    reached = val;
}
