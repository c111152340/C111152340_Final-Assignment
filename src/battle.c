#include "rogue.h"

#define BATTLE_DELAY_MS 2000

static void pauseForReading(void);
static void endBattle(void);
static void win(void);
static void lose(void);
static bool playerRound(int input);
static void monsterRound(void);
static void physical_Attack(Entity *order_giver, Entity *target);
static void magic_Attack(Entity *order_giver, Entity *target);
static void defense(Entity *order_giver);
static void escape(void);
static bool battle_option(int input, Entity *order_giver, Entity *target);

void startBattle(void);
void battle(int input);




void startBattle(void)
{
    on_battle = true;
    clearMessages();
    monster = createMonster();
    drawBattle();
}

static void pauseForReading(void)
{
    drawBattle();
    napms(BATTLE_DELAY_MS);
}

static void endBattle(void)
{
    free(monster);
    monster = NULL;
    on_battle = false;
}

static void win(void)
{
    pushMessage("You Win! obtained 50 coins(press any key to quit)");
    player->coins += monster->coins;
    drawBattle();
    getch();

    map[player->pos.y][player->pos.x].ch = '.';
    endBattle();
    drawEverything();
}

static void lose(void)
{
    pushMessage("You Lose!(press any key to new game)");
    drawBattle();
    getch();
    endGame();
    newGame();
    makeFOV(player);
    drawEverything();
}

static bool playerRound(int input)
{
    return battle_option(input - '0', player, monster);
}

static void monsterRound(void)
{
    battle_option((rand() % 3) + 1, monster, player);
}

static void physical_Attack(Entity *order_giver, Entity *target)
{
    target->hp -= (order_giver->attack_power > target->defensive_power) ? order_giver->attack_power - target->defensive_power : 0;
    pushMessage("%c hits %c with a physical attack for %d damage.",
                      order_giver->ch, target->ch, order_giver->attack_power - target->defensive_power);
}

static void magic_Attack(Entity *order_giver, Entity *target)
{
    if (order_giver->mp >= 20)
    {
        target->hp -= (order_giver->magic_power > target->defensive_power) ? order_giver->magic_power - target->defensive_power : 0;
        order_giver->mp -= 20;
        pushMessage("%c hits %c with a magic attack for %d damage.",
                          order_giver->ch, target->ch, order_giver->magic_power - target->defensive_power);
    }
    else
    {
        pushMessage("%c don't have enough mp to use magic.", order_giver->ch);
    }
}

static void defense(Entity *order_giver)
{
    order_giver->defensive_power += 10;
    pushMessage("%c uses defense to increase defensive power by 10 points.", order_giver->ch);
}

static void escape(void)
{
    pushMessage("You Escape.(press any key to quit)");
    drawBattle();
    getch();
    endBattle();
    drawEverything();
}

static bool battle_option(int input, Entity *order_giver, Entity *target)
{
    switch (input)
    {
    case 1:
        physical_Attack(order_giver, target);
        break;

    case 2:
        magic_Attack(order_giver, target);
        break;

    case 3:
        defense(order_giver);
        break;

    case 4:
        openBackpack();
        break;

    case 5:
        escape();
        return false;
        break;

    default:
        return false;
        break;
    }
    target->defensive_power = 0;
    target->hp = (target->hp > 0) ? target->hp : 0;
    return true;
}

void battle(int input)
{

    // player
    if (!playerRound(input) || check_backpack){
        return;
    }

    pauseForReading();

    if (monster->hp == 0)
    {
        win();
        return;
    }
    else
    {
        monsterRound();

        pauseForReading();
    }

    if (player->hp == 0)
    {
        lose();
        return;
    }
}
