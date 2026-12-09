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

void drawInformation(int y, int x, Entity* entity){
  mvprintw(y, x, "HP: %d / %d", entity->hp, entity->max_hp);
  mvprintw(y + 1, x, "MP: %d / %d", entity->mp, entity->max_mp);
  mvprintw(y + 2, x, "Attack Power: %d", entity->attack_power);
}

void drawOptions(){
  mvhline(MAP_HEIGHT - 8, 1            , '-', MAP_WIDTH);
  mvhline(MAP_HEIGHT    , 1            , '-', MAP_WIDTH);
  mvvline(MAP_HEIGHT - 7, 0            , '|', 7);
  mvvline(MAP_HEIGHT - 7, MAP_WIDTH + 1, '|', 7);

  mvprintw(MAP_HEIGHT - 6, 2                        , "1.Physical Attack");
  mvprintw(MAP_HEIGHT - 6, (MAP_WIDTH / 3) + 2      , "2.Magic Attack");
  mvprintw(MAP_HEIGHT - 6, ((MAP_WIDTH / 3) * 2) + 2, "3.Defense");
  mvprintw(MAP_HEIGHT - 4, 2                        , "4.Use Item");
  mvprintw(MAP_HEIGHT - 4, (MAP_WIDTH / 3) + 2      , "5.Escape");
}

void drawBattle(){
  clear();
  drawInformation(2, 2, player);
  drawInformation(2, (MAP_WIDTH / 3) * 2, player);
  drawOptions();
}

void drawEverything(void)
{
  clear();
  drawMap();
  drawEntity(player);
  drawInformation(2, MAP_WIDTH + 1, player);
}