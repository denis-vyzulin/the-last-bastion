#ifndef GAME_H_
#define GAME_H_

#include <vector>
#include "player.h"
#include "tower.h"
#include "enemy.h"
#include "bullet.h"
#include "explosion.h"

enum class GameState
{
    MENU,
    GAME,
    PAUSE,
    GAME_OVER,
};

class Game
{
    private:
        Player                          player;
        GameState                       state;
        int                             selected_tower;
        std::vector<Tower>              towers;
        std::vector<Enemy>              enemies;
        std::vector<Bullet>             bullets;
        std::vector<Explosion>          explosions;
        std::vector<std::vector<bool>>  is_path;
        std::vector<std::vector<float>> path_angle;

    public:
        // Constructors (game.cpp)
        Game();

        // Getters (game.cpp)
        Player& get_player() { return player; };

        // Engine functions (game.cpp)
        void start_game();
        void reset_game();

        // Handlers (handlers.cpp)
        void handle_input_game();
        void handle_input_menu();

        // Updates (updates.cpp)
        void update_game(float& dt);
        void update_wave(float& dt);
        void update_towers(float& dt);
        void update_enemies(float& dt);
        void update_bullets(float& dt);
        void update_explosions(float& dt);

        // Renders (renders.cpp)
        void render_game();
        void render_menu();
        void render_pause();
        void render_game_over();
        void render_map();
        void render_preview();
        void render_ui();
        void render_towers();
        void render_enemies();
        void render_bullets();
        void render_explosions();
};

#endif // GAME_H_