#include "rogue.h"

bool cursesSetup(void);
void newGame(void);
void gameLoop(void);
void endGame(void);
void closeGame(void);


bool cursesSetup(void)
{
	initscr();
	noecho();
	curs_set(0);

	if (has_colors())
	{
		start_color();

		init_pair(VISIBLE_COLOR, COLOR_WHITE, COLOR_BLACK);
		if (COLORS >= 256)
			init_pair(SEEN_COLOR, 244, COLOR_BLACK);
		else
			init_pair(SEEN_COLOR, COLOR_BLUE, COLOR_BLACK);

		return true;
	}
	else
	{
		mvprintw(20, 50, "Your system doesn't support color. Can't start game!");
		getch();
		return false;
	}
}

void newGame(void)
{
	map = createMapTiles();
	Position start_pos = setupMap();
	player = createPlayer(start_pos);
	on_battle = false;
	check_backpack = false;
	on_store = false;
}

void gameLoop(void)
{
	int ch;

	makeFOV(player);
	drawEverything();

	while (ch = getch())
	{
		if (ch == 'q')
		{
			break;
		}

		handleInput(ch);
	}
}

void endGame(void){
	free(player);
	free(monster);
	free(map);
	free(storeProducts);
}

void closeGame(void)
{
	endGame();
	endwin();
}