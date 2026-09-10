#ifndef TOWER_H_
#define TOWER_H_

#include "raylib.h"

struct TowerModel
{
    int             cost;
    float           range;
    float           damage;
    float           fire_rate;
    float           bullet_speed;
    int             splash;
    Color           color;
    const char*     name;
    float           size;
    float           barrel_size;
    float           barret_width;
};

class Tower
{
    private:
        int     model;
        int     col;
        int     row;
        float   cooldown;
        float   angle;
        float   flash;

    public:
        // Constructors
        Tower(int m, int c, int r);

        // Getters
        int     get_model()     { return    model; };
        int     get_col()       { return      col; };
        int     get_row()       { return      row; };
        float   get_cooldown()  { return cooldown; };
        float   get_flash()     { return    flash; };
        float   get_angle()     { return    angle; };

        // Setters
        void set_col(int val);
        void set_row(int val);
        void set_cooldown(float val);
        void set_flash(float val);
        void set_angle(float val);
};

#endif // TOWER_H_