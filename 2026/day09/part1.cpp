#include <bitset>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <sys/types.h>
#include <utility>
#include <vector>
#include <map>

enum direction {NORTH, SOUTH, EAST, WEST};
std::vector<direction> dir_vec = {NORTH, SOUTH, EAST, WEST};

std::vector<std::pair<ssize_t, ssize_t>> delta = {
	{0, -1},
	{0, 1},
	{1, 0},
	{-1, 0}
};

bool can_connect(std::vector<std::string> &map, ssize_t x, ssize_t y, direction neighbor, bool allow_damaged)
{
	auto [dx, dy] = delta[neighbor];
	ssize_t nx = x + dx, ny = y +dy;
	if (ny < 0 || ny >= map.size() || nx < 0 || nx >= map[ny].size())
		return false;

	if (allow_damaged && map[ny][nx] == '.')
		return true;
	switch (neighbor) {
		case direction::NORTH:
			return (map[ny][nx] == '|' || map[ny][nx] == 'F' || map[ny][nx] == '7');
		case direction::SOUTH:
			return (map[ny][nx] == '|' || map[ny][nx] == 'L' || map[ny][nx] == 'J');
		case direction::EAST:
			return (map[ny][nx] == '-' || map[ny][nx] == '7' || map[ny][nx] == 'J');	
		case direction::WEST:
			return (map[ny][nx] == '-' || map[ny][nx] == 'L' || map[ny][nx] == 'F');
	}
}

constexpr size_t NUM_DIRS = 4;

char find_piece(std::bitset<sizeof(NUM_DIRS)> connectable)
{
	if (connectable[0] && connectable[1])
		return '|';
	if (connectable[2] && connectable[3])
		return '-';
	if (connectable[0] && connectable[2])
		return 'L';
	if (connectable[1] && connectable[3])
		return '7';
	if (connectable[0] && connectable[3])
		return 'J';
	if (connectable[1] && connectable[2])
		return 'F';
	return '.';
}

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line;
	std::vector<std::string> map;
	while(getline(file, line))
	{
		map.push_back(line);
	}

	bool change = true;
	std::bitset<sizeof(NUM_DIRS)> directions;
	while (change)
	{
		change = false;
		for (size_t i = 0; i < map.size(); i++)
		{
			for (size_t j = 0; j < map[i].size(); j++)
			{
				if (map[i][j] != '.')
					continue;
				for (size_t dir = 0; dir < dir_vec.size(); dir++)
					directions[dir] = can_connect(map, j, i, dir_vec[dir], true);
				if (directions.count() == 2)
				{
					char tmp = find_piece(directions);
					if (tmp != '.')
					{
						change = true;
						map[i][j] = tmp;
					}
				}
				else
				{
					for (size_t dir = 0; dir < dir_vec.size(); dir++)
						directions[dir] = can_connect(map, j, i, dir_vec[dir], false);
					if (directions.count() == 2)
					{
						char tmp = find_piece(directions);
						if (tmp != '.')
						{
							change = true;
							map[i][j] = tmp;
						}
					}
				}
			}
		}
	}
	size_t total = 0;

	std::map<char, size_t> base_cost = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};
	for (size_t i = 0; i < map.size(); i++)
	{
		for (size_t j = 0; j < map[i].size(); j++)
		{
			if (base_cost.find(map[i][j]) == base_cost.end())
				continue;
			total += (1 + i + (j * 1000)) * base_cost[map[i][j]];
		}
	}
	std::cout << total << std::endl;
	return (1);
}