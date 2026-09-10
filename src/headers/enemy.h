#ifndef ENEMY_H_
#define ENEMY_H_

#include "raylib.h"

struct EnemyModel
{
    float   max_hp;
    float   speed;
    int     reward;
    int     damage;
    Color   color;
    float   radius;
};

class Enemy
{
    private:
        int     model;
        int     waypoint;
        Vector2 pos;
        float   hp;
        float   max_hp;
        bool    alive;
        bool    reached;

    public:
        // Constructors
        Enemy(int wave_num);

        // Getters
        int     get_model()     { return    model; };
        int     get_waypoint()  { return waypoint; };
        Vector2 get_pos()       { return      pos; };
        float   get_hp()        { return       hp; };
        float   get_max_hp()    { return   max_hp; };
        bool    is_alive()      { return    alive; };
        bool    is_reached()    { return  reached; };

        // Setters
        void set_waypoint(int val);
        void set_pos(Vector2 val);
        void set_hp(float val);
        void set_max_hp(float val);
        void set_alive(bool val);
        void set_reached(bool val);
};

#endif // ENEMY_H_