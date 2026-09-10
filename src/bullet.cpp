#include "headers/bullet.h"

#include "raylib.h"



/* ---------------------------------------------------------- */
/* ---------------- CONSTRUCTOR (MAKE BULLET) --------------- */

Bullet::Bullet(Vector2 p, Vector2 v, float dmg, int spl)
{
    pos = p;
    vel = v;
    damage = dmg;
    splash = spl;
    active = true;
}



/* ---------------------------------------------------------- */
/* ------------------------- SETTERS ------------------------ */

void Bullet::set_pos(Vector2 val)
{
    pos = val;
}

/* ---------------------------------------------------------- */

void Bullet::set_vel(Vector2 val)
{
    vel = val;
}

/* ---------------------------------------------------------- */

void Bullet::set_damage(float val)
{
    damage = val;
}

/* ---------------------------------------------------------- */

void Bullet::set_splash(int val)
{
    splash = val;
}

/* ---------------------------------------------------------- */

void Bullet::set_active(bool val)
{
    active = val;
}
