#include "bullet.h"
#include "game.h"

c_bullet :: c_bullet(c_game &game, int startX, int startY, int dirY, uint16_t c):
game(&game) 
{
    x = startX;
    y = startY;
    dy = dirY;
    active = true;
    color = c;
}

void c_bullet :: update() {
    y += dy;
    if (y < 0 || y > game->m_height) active = false;
}

void c_bullet :: draw() {
    if (active) {
        game->m_frame_buffer.fill_rect(x, y, 2, 4, color);
    }
}