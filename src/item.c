#include "rogue.h"

static void useHpPotion();
static void usempPotion();

static void useHpPotion(){
    if (player->hp_potion > 0){
        player->hp += (player->max_hp - player->hp >= 20) ? 20 : player->max_hp - player->hp;
        player->hp_potion--;
        pushMessage("@ uses a HP Potion and restores 20 HP.");
    }
    else{
        pushMessage("@ don't have any HP Potion");
    }
}

static void usempPotion(){
    if (player->mp_potion > 0){
        player->mp += (player->max_mp - player->mp >= 20) ? 20 : player->max_mp - player->mp;
        player->mp_potion--;
        pushMessage("@ uses a MP Potion and restores 20 MP.");
    }
    else{
        pushMessage("@ don't have any MP Potion");
    }
}

void openBackpack(){
    check_backpack = true;
    drawBackpackOptions();
}

void useItem(int input){
	switch (input)
    {
    case '1':
        useHpPotion();
        break;

    case '2':
        usempPotion();
        break;

    case '3':
        check_backpack = false;
        if (on_battle)
            drawBattle();
        else
            drawEverything();
        return;
        break;

    default:
        return;
        break;
    }
    drawBackpackOptions();
}