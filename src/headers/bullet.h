#ifndef BULLET_H_
#define BULLET_H_

#include "raylib.h"

class Bullet
{
    private:
        Vector2     pos;
        Vector2     vel;
        float       damage;
        int         splash;
        bool        active;

    public:
        // Constructors
        Bullet(Vector2 p, Vector2 v, float dmg, int spl);

        // Getters
        Vector2     get_pos()       { return    pos; };
        Vector2     get_vel()       { return    vel; };
        float       get_damage()    { return damage; };
        int         get_splash()    { return splash; };
        bool        is_active()     { return active; };

        // Setters
        void set_pos(Vector2 val);
        void set_vel(Vector2 val);
        void set_damage(float val);
        void set_splash(int val);
        void set_active(bool val);
};

#endif // BULLET_H_