#ifndef ROGUE_H
#define ROGUE_H

#define PDC_WIDE
#define PDC_FORCE_UTF8
#include <curses.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include <stdbool.h>

#define MAP_HEIGHT 25
#define MAP_WIDTH 100

// color pairs
#define VISIBLE_COLOR 1
#define SEEN_COLOR 2

#define MESSAGE_LEN 100

typedef struct
{
  int y;
  int x;
} Position;

typedef struct
{
  char ch;
  chtype color;
  bool walkable;
  bool transparent;
  bool visible;
  bool seen;
} Tile;

typedef struct
{
  int height; 
  int width;
  Position pos;
  Position center;
  Position* pos_of_monsters;
  int num_of_monsters;
} Room;

typedef struct
{
  Position pos;
  char ch;
  chtype color;
  int hp;
  int max_hp;
  int mp;
  int max_mp;
  int attack_power;
  int magic_power;
  int defensive_power;
  int hp_potion;
  int mp_potion;
  int coins;
} Entity;

typedef struct
{
  int num_of_hp_potion;
  int num_of_mp_potion;
}StoreProducts;


//battle.c
void startBattle(void);
void battle(int input);

//draw.c functions
void drawUpstairOptions(void);
void drawStoreOptions(void);
void drawBackpackOptions(void);
void drawBattle(void);
void drawEverything(void);

//engine.c functions
bool cursesSetup(void);
void newGame(void);
void gameLoop(void);
void endGame(void);
void closeGame(void);

// fov.c functions
void makeFOV(Entity* player);
void clearFOV(Entity* player);


//input.c
void handleInput(int input);

//item.c function
void openBackpack(void);
void useItem(int input);

//map.c functions
Tile** createMapTiles(void);
Position setupMap(void);
void freeMap(void);

//message.c
void clearMessages(void);
void pushMessage(const char *fmt, ...);

//monster.c
Entity* createMonster(void);

// player.c functions
Entity* createPlayer(Position start_pos);
void movePlayer(int input);
void freePlayer(void);

// room.c functions
Room createRoom(int y, int x, int height, int width, int num_of_monsters);
void addRoomToMap(Room room);
void connectRoomCenters(Position centerOne, Position centerTwo);

//shop.c
Room createShop(int y, int x, int height, int width);
void addShopToMap(Room room);
void enterStore(void);
void shopping(int input);

//upstair.c
void addStairToMap(Room room);
void openStairPrompt(void);
void stairInput(int input);

// externs
extern Entity* player;
extern Entity* monster;
extern Tile** map;
extern StoreProducts *storeProducts;
extern bool on_battle;
extern bool check_backpack;
extern bool on_store;
extern bool on_stairs;
extern char message[3][MESSAGE_LEN];

#endif