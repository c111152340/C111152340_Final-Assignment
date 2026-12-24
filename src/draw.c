#include "rogue.h"

static void drawMap(void);
static void drawEntity(Entity *entity);
static void drawPlayerInformation(int y, int x, Entity *entity);
static void drawMonsterInformation(int y, int x, Entity *entity);
static void drawOptionFramework(void);
static void drawMessage(void);
static void drawBattleOptions(void);

void drawUpstairOptions(void);
void drawStoreOptions(void);
void drawBackpackOptions(void);
void drawBattle(void);
void drawEverything(void);


static void drawMap(void)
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

static void drawEntity(Entity *entity)
{
	mvaddch(entity->pos.y, entity->pos.x, entity->ch | entity->color);
}

static void drawPlayerInformation(int y, int x, Entity *entity)
{
	mvprintw(y		, x, "%c", entity->ch);
	mvprintw(y + 1	, x, "HP: %d / %d", entity->hp, entity->max_hp);
	mvprintw(y + 2	, x, "MP: %d / %d", entity->mp, entity->max_mp);
	mvprintw(y + 3	, x, "Attack Power: %d", entity->attack_power);
	mvprintw(y + 4	, x, "Magic Power: %d", entity->magic_power);
	mvprintw(y + 5	, x, "Defensive Power: %d", entity->defensive_power);
	mvprintw(y + 6	, x, "Coins: %d", entity->coins);
	mvprintw(y + 7	, x, "HP Potion: %d", entity->hp_potion);
	mvprintw(y + 8	, x, "MP Potion: %d", entity->mp_potion);
}

static void drawMonsterInformation(int y, int x, Entity *entity)
{
	mvprintw(y		, x, "%c", entity->ch);
	mvprintw(y + 1	, x, "HP: %d / %d", entity->hp, entity->max_hp);
	mvprintw(y + 2	, x, "MP: %d / %d", entity->mp, entity->max_mp);
	mvprintw(y + 3	, x, "Attack Power: %d", entity->attack_power);
	mvprintw(y + 4	, x, "Magic Power: %d", entity->magic_power);
	mvprintw(y + 5	, x, "Defensive Power: %d", entity->defensive_power);
}

static void drawOptionFramework(void){
	mvhline(MAP_HEIGHT - 8	, 1				, '-', MAP_WIDTH);
	mvhline(MAP_HEIGHT		, 1				, '-', MAP_WIDTH);
	mvvline(MAP_HEIGHT - 7	, 0				, '|', 7);
	mvvline(MAP_HEIGHT - 7	, MAP_WIDTH + 1	, '|', 7);
}

static void drawMessage(void){
	mvprintw(MAP_HEIGHT - 11, 1, "%s", message[2]);
	mvprintw(MAP_HEIGHT - 10, 1, "%s", message[1]);
	mvprintw(MAP_HEIGHT - 9, 1, "%s", message[0]);
}

static void drawBattleOptions(void)
{
	drawMessage();

	drawOptionFramework();

	mvprintw(MAP_HEIGHT - 6, 2							, "1.Physical Attack");
	mvprintw(MAP_HEIGHT - 6, (MAP_WIDTH / 3) + 2		, "2.Magic Attack");
	mvprintw(MAP_HEIGHT - 6, ((MAP_WIDTH / 3) * 2) + 2	, "3.Defense");
	mvprintw(MAP_HEIGHT - 4, 2							, "4.Use Item");
	mvprintw(MAP_HEIGHT - 4, (MAP_WIDTH / 3) + 2		, "5.Escape");
}

void drawUpstairOptions(void){
	erase();

	drawOptionFramework();

	mvprintw(MAP_HEIGHT - 6, 2					, "Do you want to go upstairs?");

	mvprintw(MAP_HEIGHT - 4, 2					, "1.yes");
	mvprintw(MAP_HEIGHT - 4, (MAP_WIDTH / 3) + 2, "2.no");

	refresh();
}

void drawStoreOptions(void)
{
	erase();

	drawPlayerInformation(2, 2, player);

	drawMessage();

	drawOptionFramework();

	mvprintw(MAP_HEIGHT - 6, 2	 				 , "1.HP Potion");
	mvprintw(MAP_HEIGHT - 5, 2			 		 , "Quantity: %d", storeProducts->num_of_hp_potion);
	mvprintw(MAP_HEIGHT - 4, 2					 , "Price:10");
	
	
	mvprintw(MAP_HEIGHT - 6, (MAP_WIDTH / 3) + 2 , "2.MP Potion");
	mvprintw(MAP_HEIGHT - 5, (MAP_WIDTH / 3) + 2 , "Quantity: %d", storeProducts->num_of_mp_potion);
	mvprintw(MAP_HEIGHT - 4, (MAP_WIDTH / 3) + 2 , "Price:10");

	mvprintw(MAP_HEIGHT - 6, ((MAP_WIDTH / 3) * 2) + 2	, "3.leave store");

	refresh();
}

void drawBackpackOptions(void)
{
	erase();

	drawPlayerInformation(2, 2, player);

	drawMessage();

	drawOptionFramework();

	mvprintw(MAP_HEIGHT - 6, 2							, "1.HP Potion");
	mvprintw(MAP_HEIGHT - 6, (MAP_WIDTH / 3) + 2		, "2.MP Potion");
	mvprintw(MAP_HEIGHT - 6, ((MAP_WIDTH / 3) * 2) + 2	, "3.Quit");

	refresh();
}

void drawBattle(void)
{
	erase();

	drawPlayerInformation(2, 2, player);
	drawMonsterInformation(2, (MAP_WIDTH / 3) * 2, monster);

	drawBattleOptions();

	refresh();
}

void drawEverything(void)
{
	erase();
	clearMessages();
	drawMap();
	drawEntity(player);
	drawPlayerInformation(2, MAP_WIDTH + 1, player);
	refresh();
}