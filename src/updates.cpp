#include "headers/game.h"

#include "raylib.h"
#include "globals.h"
#include "headers/utils.h"
#include "headers/tower.h"
#include "headers/enemy.h"
#include "headers/bullet.h"
#include "headers/explosion.h"
#include <cmath>
#include <vector>
#include <algorithm>



/* ---------------------------------------------------------- */
/* ----------------- GENERAL UPDATE FUNCTION ---------------- */

void Game::update_game(float& dt)
{
    update_wave(dt);
    update_towers(dt);
    update_enemies(dt);
    update_bullets(dt);
    update_explosions(dt);
}



/* ---------------------------------------------------------- */
/* ----------------- PLAYER UPDATE FUNCTIONS ---------------- */

void Game::update_wave(float& dt)
{
    Player& pl = get_player();
    if (!pl.is_wave_active())
    {
        return;
    }

    if (pl.get_spawn_count() < pl.get_spawn_total())
    {
        pl.set_spawn_timer(pl.get_spawn_timer() - dt);
        if (pl.get_spawn_timer() <= 0)
        {
            Enemy new_enemy(pl.get_wave_num());
            enemies.emplace_back(new_enemy);
            pl.set_spawn_count(pl.get_spawn_count() + 1);
            pl.set_spawn_timer(pl.get_spawn_interval());
        }
    }

    if (pl.get_spawn_count() >= pl.get_spawn_total())
    {
        bool flag = false;
        for (auto& enemy: enemies)
        {
            if (enemy.is_alive())
            {
                flag = true;
                break;
            }
        }

        if (!flag)
        {
            pl.set_wave_active(false);
            pl.set_gold(pl.get_gold() + 20 + pl.get_wave_num() * 5);
        }
    }
}



/* ---------------------------------------------------------- */
/* ---------------- OBJECTS UPDATE FUNCTIONS ---------------- */

void Game::update_towers(float& dt)
{
    for (auto& tower: towers)
    {
        TowerModel& tm = TOWER_MODELS[tower.get_model()];
        tower.set_cooldown(tower.get_cooldown() - dt);
        tower.set_flash(std::max(0.0f, tower.get_flash() - dt));

        Vector2 tp = utils::get_pos(tower.get_col(), tower.get_row());

        // Find best enemy for fire
        Enemy* best = nullptr;
        for (auto& enemy: enemies)
        {
            if (!enemy.is_alive())
            {
                continue;
            }

            Vector2 ep = enemy.get_pos();
            float dx = ep.x - tp.x;
            float dy = ep.y - tp.y;

            if (sqrtf(dx * dx + dy * dy) > tm.range)
            {
                continue;
            }

            if (!best || enemy.get_waypoint() > best->get_waypoint())
            {
                best = &enemy;
            }
        }

        if (!best)
        {
            continue;
        }

        Vector2 dir = best->get_pos();
        dir = {dir.x - tp.x, dir.y - tp.y};

        float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
        if (len > 0)
        {
            dir.x /= len;
            dir.y /= len;
        }
        tower.set_angle(atan2f(dir.y, dir.x));

        if (tower.get_cooldown() <= 0)
        {
            Vector2 v = {
                dir.x * tm.bullet_speed,
                dir.y * tm.bullet_speed
            };
            Bullet new_bullet(tp, v, tm.damage, tm.splash);
            bullets.emplace_back(new_bullet);
            tower.set_cooldown(1.0f / tm.fire_rate);
            tower.set_flash(0.12f);
        }
    }
}

/* ---------------------------------------------------------- */

void Game::update_enemies(float& dt)
{
    for (auto& enemy: enemies)
    {
        EnemyModel& em = ENEMY_MODELS[enemy.get_model()];

        if (!enemy.is_alive())
        {
            continue;
        }
        
        if (enemy.get_hp() <= 0)
        {
            enemy.set_alive(false);
            player.set_gold(player.get_gold() + em.reward);
            continue;
        }

        if (enemy.get_waypoint() >= WP_COUNT - 1)
        {
            enemy.set_alive(false);
            enemy.set_reached(true);
            player.set_hp(player.get_hp() - em.damage);
            if (player.get_hp() <= 0)
            {
                state = GameState::GAME_OVER;
            }
            continue;
        }

        Vector2 target = utils::get_pos(
            WAYPOINTS[enemy.get_waypoint() + 1][0],
            WAYPOINTS[enemy.get_waypoint() + 1][1]
        );
        Vector2 d = {
            target.x - enemy.get_pos().x,
            target.y - enemy.get_pos().y
        };

        float dist = sqrtf(d.x * d.x + d.y * d.y);
        if (dist < 3.0f)
        {
            enemy.set_waypoint(enemy.get_waypoint() + 1);
        }
        else
        {
            float sp = em.speed;
            Vector2 ep = enemy.get_pos();
            ep = {
                ep.x + (d.x / dist) * sp * dt,
                ep.y + (d.y / dist) * sp * dt
            };
            enemy.set_pos(ep);
        }
    }

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [](Enemy& enemy) { return !enemy.is_alive(); }),
        enemies.end()
    );
}

/* ---------------------------------------------------------- */

void Game::update_bullets(float& dt)
{
    for (auto& bullet: bullets)
    {
        if (!bullet.is_active())
        {
            continue;
        }

        Vector2 bp = bullet.get_pos();
        bp = {bp.x + bullet.get_vel().x * dt, bp.y + bullet.get_vel().y * dt};
        bullet.set_pos(bp);

        bool hit = false;
        for (auto& enemy: enemies)
        {
            if (!enemy.is_alive())
            {
                continue;
            }

            Vector2 ep = enemy.get_pos();
            float dx = ep.x - bp.x;
            float dy = ep.y - bp.y;
            if (sqrtf(dx * dx + dy * dy) <= ENEMY_MODELS[enemy.get_model()].radius + 5)
            {
                hit = true;
                break;
            }
        }

        if (hit)
        {
            if (bullet.get_splash() > 0)
            {
                for (auto& enemy: enemies)
                {
                    if (!enemy.is_alive())
                    {
                        continue;
                    }

                    Vector2 ep = enemy.get_pos();
                    float dx = ep.x - bp.x;
                    float dy = ep.y - bp.y;
                    if (sqrtf(dx * dx + dy * dy) <= bullet.get_splash())
                    {
                        enemy.set_hp(enemy.get_hp() - bullet.get_damage());
                    }
                }
            }
            else
            {
                for (auto& enemy: enemies)
                {
                    if (!enemy.is_alive())
                    {
                        continue;
                    }

                    Vector2 ep = enemy.get_pos();
                    float dx = ep.x - bp.x;
                    float dy = ep.y - bp.y;
                    if (sqrtf(dx * dx + dy * dy) <= ENEMY_MODELS[enemy.get_model()].radius + 5)
                    {
                        enemy.set_hp(enemy.get_hp() - bullet.get_damage());
                        break;
                    }
                }
            }
            bullet.set_active(false);
        }

        if (bp.x < -50 || bp.x > SCREEN_W + 50
            || bp.y < -50 || bp.y > SCREEN_H + 50)
        {
            bullet.set_active(false);
        }
    }

    bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
        [](Bullet& bullet) { return !bullet.is_active(); }),
        bullets.end()
    );
}

/* ---------------------------------------------------------- */

void Game::update_explosions(float& dt)
{
    for (auto& explosion: explosions)
    {
        explosion.set_life(explosion.get_life() - dt);
        float rd = explosion.get_max_radius();
        rd *= (1.0f - explosion.get_life() / explosion.get_max_life());
        explosion.set_radius(rd);
    }

    explosions.erase(std::remove_if(explosions.begin(), explosions.end(),
        [](Explosion& explosion) { return explosion.get_life() <= 0; }),
        explosions.end()
    );
}
