#include "rogue.h"

#define BATTLE_DELAY_MS 2000

static void clearBattleMessages(void);
static void pushBattleMessage(const char *fmt, ...);
static void pauseForReading(void);
static void endBattle(void);
static void win(void);
static void lose(void);
static bool playerRound(int input);
static void monsterRound(void);
static void physical_Attack(Entity *order_giver, Entity *target);
static void magic_Attack(Entity *order_giver, Entity *target);
static void defense(Entity *order_giver);
static void escape();
static bool battle_option(int input, Entity *order_giver, Entity *target);

void startBattle();
void battle(int input);


static void clearBattleMessages()
{
    strcpy(battle_message[2], "");
    strcpy(battle_message[1], "");
    strcpy(battle_message[0], "");
}

static void pushBattleMessage(const char *fmt, ...)
{
    strcpy(battle_message[2], battle_message[1]);
    strcpy(battle_message[1], battle_message[0]);
    va_list args;
    va_start(args, fmt);
    vsnprintf(battle_message[0], sizeof(battle_message[0]), fmt, args);
    va_end(args);
}

void startBattle()
{
    on_battle = true;
    clearBattleMessages();
    monster = createMonster();
    drawBattle();
}

static void pauseForReading()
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

static void win()
{
    pushBattleMessage("You Win!(press any key to quit)");
    drawBattle();
    getch();

    map[player->pos.y][player->pos.x].ch = '.';
    endBattle();
    drawEverything();
}

static void lose()
{
    pushBattleMessage("You Lose!(press any key to new game)");
    drawBattle();
    getch();
    newGame();
    makeFOV(player);
    drawEverything();
}

static bool playerRound(int input)
{
    return battle_option(input - '0', player, monster);
}

static void monsterRound()
{
    battle_option((rand() % 3) + 1, monster, player);
}

static void physical_Attack(Entity *order_giver, Entity *target)
{
    target->hp -= (order_giver->attack_power > target->defensive_power) ? order_giver->attack_power - target->defensive_power : 0;
    pushBattleMessage("%c hits %c with a physical attack for %d damage.",
                      order_giver->ch, target->ch, order_giver->attack_power - target->defensive_power);
}

static void magic_Attack(Entity *order_giver, Entity *target)
{
    if (order_giver->mp >= 20)
    {
        target->hp -= (order_giver->magic_power > target->defensive_power) ? order_giver->magic_power - target->defensive_power : 0;
        order_giver->mp -= 20;
        pushBattleMessage("%c hits %c with a magic attack for %d damage.",
                          order_giver->ch, target->ch, order_giver->magic_power - target->defensive_power);
    }
    else
    {
        pushBattleMessage("%c don't have enough mp to use magic.", order_giver->ch);
    }
}

static void defense(Entity *order_giver)
{
    order_giver->defensive_power += 10;
    pushBattleMessage("%c uses defense to increase defensive power by 10 points.", order_giver->ch);
}

static void escape()
{
    pushBattleMessage("You Escape.(press any key to quit)");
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
    if (!playerRound(input)){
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
