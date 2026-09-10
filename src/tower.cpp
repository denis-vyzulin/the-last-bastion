#include "headers/tower.h"



/* ---------------------------------------------------------- */
/* ---------------- CONSTRUCTOR (MAKE TOWER) ---------------- */

Tower::Tower(int m, int c, int r)
{
    model = m;
    col = c;
    row = r;
    cooldown = 0;
    angle = 0;
    flash = 0;
}



/* ---------------------------------------------------------- */
/* ------------------------- SETTERS ------------------------ */

void Tower::set_col(int val)
{
    col = val;
}

/* ---------------------------------------------------------- */

void Tower::set_row(int val)
{
    row = val;
}

/* ---------------------------------------------------------- */

void Tower::set_cooldown(float val)
{
    cooldown = val;
}

/* ---------------------------------------------------------- */

void Tower::set_angle(float val)
{
    angle = val;
}

/* ---------------------------------------------------------- */

void Tower::set_flash(float val)
{
    flash = val;
}
