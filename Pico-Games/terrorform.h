#pragma once

#include <cstdint>

struct s_terror_score {
  char player[16];
  int score;
};

struct s_terror_settings {
  s_terror_score scores[10];
};

class c_terror_form
{
public:

    static constexpr int SCREEN_W = 320;
    static constexpr int SCREEN_H = 240;

    enum e_game_state
    {
        PLAYER_AIM,
        PROJECTILE_FLIGHT,
        ANIMATE_EXPLODE,
        PLAYER_SWITCH,
        GAME_OVER
    };

    struct s_tank
    {
        float x;
        float y;

        float angle;
        float power;

        int health;
    };

    struct s_projectile
    {
        float x;
        float y;

        float vx;
        float vy;

        bool active;
    };

    c_terror_form();

    void init();
    bool update(uint32_t elapsed_ms);
    void draw();

    void adjust_angle(float amount);
    void adjust_power(float amount);
    void fire();
    void play(const char player[], s_terror_settings &settings);

    e_game_state get_state() const;
    int get_current_player() const;

private:

    s_tank tanks[2];
    s_projectile shell;

    e_game_state state;
    int current_player;
    int selection = 0;

    // Physics
    static constexpr float GRAVITY = 50.0f;

    // Landscape
    uint8_t m_terrain[SCREEN_W];

    void generate_terrain();
    void update_projectile(float dt);

    void explode(float x, float y);
    bool check_terrain_collision(float x, float y);
    bool check_tank_collision(float x, float y);

    void switch_player();
    void check_game_over();

    void draw_terrain();
    void draw_tank(const s_tank& tank, int player);
    void draw_projectile();
    void draw_explosion();
    void draw_HUD();
};
