#include "rogue.h"

void handleInput(int input)
{
	if (check_backpack)
		useItem(input);
	else if (on_battle)
		battle(input);
	else
		movePlayer(input);
}