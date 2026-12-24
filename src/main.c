#include "rogue.h"

Entity *player;
Entity *monster;
Tile **map;
StoreProducts *storeProducts;
bool on_battle;
bool check_backpack;
bool on_store;
bool on_stairs;
char message[3][MESSAGE_LEN];

int main(void)
{

	Position start_pos;
	bool compatibleTerminal;

	compatibleTerminal = cursesSetup();

	if (compatibleTerminal)
	{
		// srand(time(NULL));
		srand(101);

		newGame();

		gameLoop();

		closeGame();
	}
	else
	{
		endwin();
	}

	return 0;
}