#include "rogue.h"

void handleInput(int input)
{
	if (on_battle)
		battle(input);
	else
		movePlayer(input);
}