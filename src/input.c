#include "rogue.h"

void handleInput(int input);

void handleInput(int input)
{
	if (check_backpack)
		useItem(input);
	else if (on_battle)
		battle(input);
	else if (on_store)
		shopping(input);
	else if (on_stairs)
		stairInput(input);
	else
		movePlayer(input);
}