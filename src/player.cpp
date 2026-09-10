#include "headers/player.h"

#include <algorithm>



/* ---------------------------------------------------------- */
/* -------------- CONSTRUCTORS (CREATE PLAYER) -------------- */

Player::Player()
{
    gold = 100;
    hp = 20;
    wave_num = 0;
    spawn_count = 0;
    spawn_total = 0;
    spawn_timer = 0;
    spawn_interval = 2.0f;
    wave_active = false;
}



/* ---------------------------------------------------------- */
/* -------------------- UPDATE FUNCTIONS -------------------- */

void Player::start_wave()
{
    wave_num++;
    spawn_count = 0;
    spawn_total = 5 + wave_num * 3;
    spawn_timer = 0;
    spawn_interval = std::max(0.35f, 1.0f - wave_num * 0.05f);
    wave_active = true;
}



/* ---------------------------------------------------------- */
/* ------------------------- SETTERS ------------------------ */

void Player::set_gold(int val)
{
    gold = val;
}

/* ---------------------------------------------------------- */

void Player::set_hp(int val)
{
    hp = val;
}

/* ---------------------------------------------------------- */

void Player::set_wave_num(int val)
{
    wave_num = val;
}

/* ---------------------------------------------------------- */

void Player::set_spawn_count(int val)
{
    spawn_count = val;
}

/* ---------------------------------------------------------- */

void Player::set_spawn_total(int val)
{
    spawn_total = val;
}

/* ---------------------------------------------------------- */

void Player::set_spawn_timer(float val)
{
    spawn_timer = val;
}

/* ---------------------------------------------------------- */

void Player::set_spawn_interval(float val)
{
    spawn_interval = val;
}

/* ---------------------------------------------------------- */

void Player::set_wave_active(bool val)
{
    wave_active = val;
}
