#include "rogue.h"

Entity *createMonster(void);

Entity *createMonster(void)
{
	Entity *newMonster = calloc(1, sizeof(Entity));

	newMonster->ch = 'M';
	newMonster->max_hp = 100;
	newMonster->hp = newMonster->max_hp;
	newMonster->max_mp = 120;
	newMonster->mp = newMonster->max_mp;
	newMonster->attack_power = 20;
	newMonster->magic_power = 40;
	newMonster->defensive_power = 0;
	newMonster->coins = 50;
	return newMonster;
}
