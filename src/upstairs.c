#include "rogue.h"

static bool stairConfirmed(int input);
static void nextFloor(void);

void addStairToMap(Room room);
void openStairPrompt(void);
void stairInput(int input);

void addStairToMap(Room room){
    int y = room.pos.y;
    int x = room.pos.x;
    int height = room.height;

    map[y + height - 1][x].ch = '<';
}

void openStairPrompt(void){
    on_stairs = true;
    drawUpstairOptions();
}

static bool stairConfirmed(int input){
    switch (input)
    {
    case '1':
        return true;
        break;
    
    case '2':
        return false;
        break;

    default:
        break;
    }
}

static void nextFloor(void){
    freeMap();
    map = createMapTiles();
    Position start_pos = setupMap();
    player->pos = start_pos;
    on_battle = false;
	check_backpack = false;
	on_store = false;
}

void stairInput(int input){
    if (input != '1' && input != '2'){
        return;
    }

    if (stairConfirmed(input)){
        nextFloor();
    }
    
    drawEverything();

    on_stairs = false;
    
}