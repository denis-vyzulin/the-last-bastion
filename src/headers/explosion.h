#ifndef EXPLOSION_H_
#define EXPLOSION_H_

#include "raylib.h"

class Explosion
{
    private:
        Vector2 pos;
        float   radius;
        float   max_radius;
        float   life;
        float   max_life;

    public:
        // Constructors
        Explosion(Vector2 p, float mrd);
        
        // Getters
        Vector2 get_pos()           { return        pos; };
        float   get_radius()        { return     radius; };
        float   get_max_radius()    { return max_radius; };
        float   get_life()          { return       life; };
        float   get_max_life()      { return   max_life; };

        // Setters
        void set_pos(Vector2 val);
        void set_radius(float val);
        void set_max_radius(float val);
        void set_life(float val);
        void set_max_life(float val);
};

#endif // EXPLOSION_H_