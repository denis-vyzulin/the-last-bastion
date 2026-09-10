#include "headers/explosion.h"

#include "raylib.h"



/* ---------------------------------------------------------- */
/* -------------- CONSTRUCTORS (MAKE EXPLOSION) ------------- */

Explosion::Explosion(Vector2 p, float mrd)
{
    pos = p;
    radius = 0;
    max_radius = mrd;
    life = 0.35f;
    max_life = 0.35f;
}



/* ---------------------------------------------------------- */
/* ------------------------- SETTERS ------------------------ */

void Explosion::set_pos(Vector2 val)
{
    pos = val;
}

/* ---------------------------------------------------------- */

void Explosion::set_radius(float val)
{
    radius = val;
}

/* ---------------------------------------------------------- */

void Explosion::set_max_radius(float val)
{
    max_radius = val;
}

/* ---------------------------------------------------------- */

void Explosion::set_life(float val)
{
    life = val;
}

/* ---------------------------------------------------------- */

void Explosion::set_max_life(float val)
{
    max_life = val;
}
