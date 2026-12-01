#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>

template <typename T>
void printVector(std::vector<T> vec)
{
	for (auto i : vec)
	{
		std::cout << i << std::endl;
	}
}

void moveRobot(std::pair<int, int> &robot, std::vector<std::string> &map, std::pair<int, int> direction)
{
	int nx = robot.first + direction.first;
	int ny = robot.second + direction.second;

	if (nx < 0 || nx >= map.size() || ny < 0 || ny >= map[0].size())
	{
		return;
	}
	if (map[nx][ny] == '#')
		return;
	if (map[nx][ny] == '.')
	{
		map[robot.first][robot.second] = '.';
		robot.first = nx;
		robot.second = ny;
		map[nx][ny] = '@';
		return;
	}
	int bx = nx;
	int by = ny;
	while (map[bx][by] == 'O')
	{
		bx += direction.first;
		by += direction.second;
	}
	if (map[bx][by] == '.')
	{
		map[robot.first][robot.second] = '.';
		robot.first = nx;
		robot.second = ny;
		map[nx][ny] = '@';
		map[bx][by] = 'O';
		return;
	}
}

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::string line;
	std::vector<std::string> map;
	std::pair<int, int> robot = {-1 , -1};

	while (std::getline(file, line))
	{
		if (line.empty())
		{
			break;
		}
		if (line.find('@') != line.npos)
		{
			robot.first = map.size();
			robot.second = line.find('@');
		}
		map.push_back(line);
	}

	std::string instructions;
	while (std::getline(file, line))
	{
		instructions += line;
	}
	printVector(map);
	size_t moves = 0;
	for (auto i : instructions)
	{
		switch (i)
		{
			case '^':
				moveRobot(robot, map, {-1, 0});
				break;
			case 'v':
				moveRobot(robot, map, {1, 0});
				break;
			case '<':
				moveRobot(robot, map, {0, -1});
				break;
			case '>':
				moveRobot(robot, map, {0, 1});
				break;
		}
		moves++;
		printVector(map);
	}
	std::cout << moves << std::endl;
	size_t count = 0;
	for (int i = 0; i < map.size(); i++)
	{
		for (int j = 0; j < map[i].size(); j++)
		{
			if (map[i][j] == 'O')
			{
				count += 100 * i + j;
			}
		}
	}
	std::cout << count << std::endl;
}