#ifndef ROGUE_H
#define ROGUE_H

#define PDC_WIDE
#define PDC_FORCE_UTF8
#include <curses.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// color pairs
#define VISIBLE_COLOR 1
#define SEEN_COLOR 2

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
} Entity;

//draw.c functions
void drawMap(void);
void drawEntity(Entity* entity);
void drawInformation(int y, int x, Entity* entity);
void drawOptions(void);
void drawBattle(void);
void drawEverything(void);

//engine.c functions
bool cursesSetup(void);
void gameLoop(void);
void closeGame(void);

//map.c functions
Tile** createMapTiles(void);
Position setupMap(void);
void freeMap(void);

// player.c functions
Entity* createPlayer(Position start_pos);
void handleInput(int input);
void movePlayer(Position newPos);

// room.c functions
Room createRoom(int y, int x, int height, int width, int num_of_monsters);
void addRoomToMap(Room room);
void connectRoomCenters(Position centerOne, Position centerTwo);

// fov.c functions
void makeFOV(Entity* player);
void clearFOV(Entity* player);
int getDistance(Position origin, Position target);
bool isInMap(int y, int x);
bool lineOfSight(Position origin, Position target);
int getSign(int a);

// externs
extern const int MAP_HEIGHT;
extern const int MAP_WIDTH;
extern Entity* player;
extern Tile** map;
extern bool on_battle;

#endif