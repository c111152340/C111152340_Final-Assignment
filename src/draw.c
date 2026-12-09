#include "rogue.h"

void drawMap(void)
{ 
  for (int y = 0; y < MAP_HEIGHT; y++)
  { 
    for (int x = 0; x < MAP_WIDTH; x++)
    { 
      if (map[y][x].visible)
      {
        mvaddch(y, x, map[y][x].ch | map[y][x].color);
      }
      else if (map[y][x].seen)
      {
        mvaddch(y, x, map[y][x].ch | COLOR_PAIR(SEEN_COLOR));
      }
      else
      {
        mvaddch(y, x, ' ');
        // mvaddch(y, x, map[y][x].ch | COLOR_PAIR(SEEN_COLOR));
      }
    } 
  } 
} 

void drawEntity(Entity* entity)
{ 
  mvaddch(entity->pos.y, entity->pos.x, entity->ch | entity->color);
} 

void drawInterface(Entity* entity){
  mvprintw(2, MAP_WIDTH + 1, "HP: %d / %d", entity->hp, entity->max_hp);
  mvprintw(3, MAP_WIDTH + 1, "MP: %d / %d", entity->mp, entity->max_mp);
  mvprintw(4, MAP_WIDTH + 1, "Attack Power: %d", entity->attack_power);
}

void drawEverything(void)
{
  clear();
  drawMap();
  drawEntity(player);
  drawInterface(player);
}