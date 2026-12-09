#include "rogue.h"

const int MAP_HEIGHT = 25;
const int MAP_WIDTH = 100;

Entity* player;
Tile** map;
bool on_battle;

int main(void)
{

  Position start_pos;
  bool compatibleTerminal;

  compatibleTerminal = cursesSetup();

  if (compatibleTerminal)
  {
    // srand(time(NULL));
    srand(101);

    map = createMapTiles();
    start_pos = setupMap();
    player = createPlayer(start_pos);
    on_battle = false;

    gameLoop();

    closeGame();
  }
  else
  {
    endwin();
  }

  return 0;
}