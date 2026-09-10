#ifndef PLAYER_H_
#define PLAYER_H_

class Player
{
    private:
        int     gold;
        int     hp;
        int     wave_num;
        int     spawn_count;
        int     spawn_total;
        float   spawn_timer;
        float   spawn_interval;
        bool    wave_active;

    public:
        // Constructors
        Player();

        // Update functions
        void start_wave();

        // Getters
        int     get_gold()              { return           gold; };
        int     get_hp()                { return             hp; };
        int     get_wave_num()          { return       wave_num; };
        int     get_spawn_count()       { return    spawn_count; };
        int     get_spawn_total()       { return    spawn_total; };
        float   get_spawn_timer()       { return    spawn_timer; };
        float   get_spawn_interval()    { return spawn_interval; };
        bool    is_wave_active()        { return    wave_active; };

        // Setters
        void set_gold(int val);
        void set_hp(int val);
        void set_wave_num(int val);
        void set_spawn_count(int val);
        void set_spawn_total(int val);
        void set_spawn_timer(float val);
        void set_spawn_interval(float val);
        void set_wave_active(bool val);
};

#endif // PLAYER_H_