#include "rogue.h"

Entity *createPlayer(Position start_pos);
void movePlayer(int input);
void freePlayer(void);


Entity *createPlayer(Position start_pos)
{
	Entity *newPlayer = calloc(1, sizeof(Entity));

	newPlayer->pos.y = start_pos.y;
	newPlayer->pos.x = start_pos.x;
	newPlayer->ch = '@';
	newPlayer->color = COLOR_PAIR(VISIBLE_COLOR);
	newPlayer->max_hp = 200;
	newPlayer->hp = newPlayer->max_hp;
	newPlayer->max_mp = 120;
	newPlayer->mp = newPlayer->max_mp;
	newPlayer->attack_power = 20;
	newPlayer->magic_power = 40;
	newPlayer->defensive_power = 0;
	newPlayer->hp_potion = 5;
	newPlayer->mp_potion = 5;
	newPlayer->coins = 100;
	return newPlayer;
}

void movePlayer(int input)
{

	Position newPos = {player->pos.y, player->pos.x};

	switch (input)
	{
	// move up
	case 'w':
		newPos.y--;
		break;
	// move down
	case 's':
		newPos.y++;
		break;
	// move left
	case 'a':
		newPos.x--;
		break;
	// move right
	case 'd':
		newPos.x++;
		break;
	
	case 'b':
		openBackpack();
		return;
		break;

	default:
		return;
		break;
	}

	if (map[newPos.y][newPos.x].walkable)
	{
		clearFOV(player);
		player->pos.y = newPos.y;
		player->pos.x = newPos.x;
		makeFOV(player);

		if (map[player->pos.y][player->pos.x].ch == 'M')
		{
			startBattle();
		}
		else if (map[player->pos.y][player->pos.x].ch == '$'){
			enterStore();
		}
		else if (map[player->pos.y][player->pos.x].ch == '<'){
			openStairPrompt();
		}
		else
		{
			drawEverything();
		}
	}
}

void freePlayer(void){
	free(player);
}
