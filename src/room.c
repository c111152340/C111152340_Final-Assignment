#include "rogue.h"

Room createRoom(int y, int x, int height, int width, int num_of_monsters);
void addRoomToMap(Room room);
void connectRoomCenters(Position centerOne, Position centerTwo);

Room createRoom(int y, int x, int height, int width, int num_of_monsters)
{
	Room newRoom;

	newRoom.pos.y = y;
	newRoom.pos.x = x;
	newRoom.height = height;
	newRoom.width = width;
	newRoom.center.y = y + (int)(height / 2);
	newRoom.center.x = x + (int)(width / 2);

	newRoom.num_of_monsters = num_of_monsters;
	newRoom.pos_of_monsters = calloc(newRoom.num_of_monsters, sizeof(Position));

	for (int i = 0; i < newRoom.num_of_monsters; i++)
	{
		newRoom.pos_of_monsters[i].y = (rand() % height) + y;
		newRoom.pos_of_monsters[i].x = (rand() % width) + x;
	}

	return newRoom;
}

void addRoomToMap(Room room)
{
	for (int y = room.pos.y; y < room.pos.y + room.height; y++)
	{
		for (int x = room.pos.x; x < room.pos.x + room.width; x++)
		{
			map[y][x].ch = '.';
			for (int i = 0; i < room.num_of_monsters; i++)
			{
				if (y == room.pos_of_monsters[i].y && x == room.pos_of_monsters[i].x)
				{
					map[y][x].ch = 'M';
				}
			}
			map[y][x].walkable = true;
			map[y][x].transparent = true;
		}
	}
}

void connectRoomCenters(Position centerOne, Position centerTwo)
{
	Position temp;
	temp.x = centerOne.x;
	temp.y = centerOne.y;

	while (true)
	{
		if (abs((temp.x - 1) - centerTwo.x) < abs(temp.x - centerTwo.x))
			temp.x--;
		else if (abs((temp.x + 1) - centerTwo.x) < abs(temp.x - centerTwo.x))
			temp.x++;
		else if (abs((temp.y + 1) - centerTwo.y) < abs(temp.y - centerTwo.y))
			temp.y++;
		else if (abs((temp.y - 1) - centerTwo.y) < abs(temp.y - centerTwo.y))
			temp.y--;
		else
			break;

		if (map[temp.y][temp.x].ch != '$')
			map[temp.y][temp.x].ch = '.';
			
		map[temp.y][temp.x].walkable = true;
		map[temp.y][temp.x].transparent = true;
	}
}