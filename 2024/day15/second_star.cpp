#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <stack>
#include <set>

template <typename T>
void printVector(std::vector<T> vec)
{
	for (auto i : vec)
	{
		std::cout << i << std::endl;
	}
}

int moveBox(int bx, int by, std::vector<std::string> &map, std::pair<int, int> direction)
{
	if (map[bx][by] == ']' && direction.second == -1)
	{
		by -= 1;
	}
	else if (map[bx][by] == '[' && direction.second == 1)
	{
		by += 1;
	}
	if (direction.first == 0)
	{
		while (map[bx][by] == ']' || map[bx][by] == '[')
		{
			by += direction.second;
		}
		if (map[bx][by] == '.')
		{
			int tmp = by - direction.second;
			while (map[bx][tmp] == ']' || map[bx][tmp] == '[')
			{
				map[bx][by] = map[bx][tmp];
				by = tmp;
				tmp -= direction.second;
			}
			return 1;
		}
		else if (map[bx][by] == '#')
		{
			return 0;
		}
	}
	else
	{
		std::stack<std::pair<int, int>> to_check;
		std::set<std::pair<int, int>> checked;
		to_check.push({bx, by});
		if (map[bx][by] == ']')
		{
			to_check.push({bx, by - 1});
		}
		else if (map[bx][by] == '[')
		{
			to_check.push({bx, by + 1});
		}
		bool wall = false;
		while (!to_check.empty())
		{
			std::pair<int, int> tmp = to_check.top();
			to_check.pop();
			int nx = tmp.first + direction.first;
			int ny = tmp.second + direction.second;
			
			if (map[tmp.first][tmp.second] == '[')
			{
				checked.insert({tmp.first, tmp.second});
			}
			if (map[nx][ny] == '#')
			{
				wall = true;
				break;
			}
			if (map[nx][ny] == '.')
			{
				continue;
			}
			else if (map[nx][ny] == ']')
			{
				to_check.push({nx, ny});
				to_check.push({nx, ny - 1});
			}
			else if (map[nx][ny] == '[')
			{
				to_check.push({nx, ny});
				to_check.push({nx, ny + 1});
			}
		}
		if (wall)
			return 0;
		for (auto i : checked)
		{
			map[i.first][i.second] = '.';
			map[i.first][i.second + 1] = '.';
		}
		for (auto i : checked)
		{
			map[i.first + direction.first][i.second + direction.second] = '[';
			map[i.first + direction.first][i.second + direction.second + 1] = ']';
		}
		return 1;
	}
	return 0;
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
	int tmp = moveBox(nx, ny, map, direction);
	if (tmp == 1)
	{
		map[robot.first][robot.second] = '.';
		robot.first = nx;
		robot.second = ny;
		map[nx][ny] = '@';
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
			break;
		std::string tmp;
		for (int i = 0; i < line.size(); i++)
		{
			if (line[i] == '@')
			{
				robot.first = map.size();
				robot.second = tmp.size();
				tmp += "@.";
			}
			else if (line[i] == 'O')
			{
				tmp += "[]";
			}
			else if (line[i] == '#')
			{
				tmp += "##";
			}
			else
			{
				tmp += "..";
			}
		}
		map.push_back(tmp);
	}

	std::string instructions;
	while (std::getline(file, line))
		instructions += line;
	printVector(map);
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
		printVector(map);
		std::cout << robot.first << " " << robot.second << std::endl;
	}
	size_t count = 0;
	for (int i = 0; i < map.size(); i++)
	{
		for (int j = 0; j < map[i].size(); j++)
		{
			if (map[i][j] == '[')
			{
				count += 100 * i + j;
			}
		}
	}
	std::cout << count << std::endl;
}