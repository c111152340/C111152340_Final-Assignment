#include "rogue.h"

static void buyHpPotion(void);
static void buyMpPotion(void);

Room createShop(int y, int x, int height, int width);
void addShopToMap(Room room);
void enterStore(void);
void shopping(int input);

Room createShop(int y, int x, int height, int width)
{
    Room newRoom;

    newRoom.pos.y = y;
    newRoom.pos.x = x;
    newRoom.height = height;
    newRoom.width = width;
    newRoom.center.y = y + (int)(height / 2);
    newRoom.center.x = x + (int)(width / 2);

    storeProducts = calloc(1, sizeof(StoreProducts));
    storeProducts->num_of_hp_potion = rand() % 3;
    storeProducts->num_of_mp_potion = rand() % 3;

    return newRoom;
}

void addShopToMap(Room room)
{
    for (int y = room.pos.y; y < room.pos.y + room.height; y++)
    {
        for (int x = room.pos.x; x < room.pos.x + room.width; x++)
        {
            if (y == room.center.y && x == room.center.x)
                map[y][x].ch = '$';
            else
                map[y][x].ch = '.';

            map[y][x].walkable = true;
            map[y][x].transparent = true;
        }
    }
}

static void buyHpPotion(void){
    if (storeProducts->num_of_hp_potion <= 0){
        pushMessage("HP potions are sold out.");
    }
    else if (player->coins < 10){
        pushMessage("@ don't have enough coins.");
    }
    else{
        storeProducts->num_of_hp_potion--;
        player->hp_potion++;
        player->coins -= 10;
        pushMessage("@ spent 10 coin to buy a HP Potion.");
    }
}

static void buyMpPotion(void){
    if (storeProducts->num_of_mp_potion <= 0){
        pushMessage("MP potions are sold out.");
    }
    else if (player->coins < 10){
        pushMessage("@ don't have enough coins.");
    }
    else{
        storeProducts->num_of_mp_potion--;
        player->mp_potion++;
        player->coins -= 10;
        pushMessage("@ spent 10 coin to buy a MP Potion.");
    }
}

void enterStore(void){
    on_store = true;
    drawStoreOptions();
}

void shopping(int input){
    switch (input)
    {
    case '1':
        buyHpPotion();
        break;

    case '2':
        buyMpPotion();
        break;

    case '3':
        on_store = false;
        drawEverything();
        return;
        break;

    default:
        return;
        break;
    }
    drawStoreOptions();
}