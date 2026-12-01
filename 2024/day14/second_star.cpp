#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <stack>

#define WIDTH 101
#define HEIGHT 103
#define TIME 1000000
#define THRESHOLD 100

struct s_robot
{
	int x;
	int y;
	int x_dir;
	int y_dir;
};

int floodFill(std::vector<std::vector<bool>>& visited, const std::vector<std::vector<char>>& map, int x, int y)
{
	const int dx[] = {0, 0, -1, 1};
	const int dy[] = {-1, 1, 0, 0};

	std::stack<std::pair<int, int>> stack;
	stack.push({x, y});
	visited[y][x] = true;

	int clusterSize = 0;

	while (!stack.empty())
	{
		auto [cx, cy] = stack.top();
		stack.pop();
		++clusterSize;

		for (int i = 0; i < 4; ++i)
		{
			int nx = (cx + dx[i] + WIDTH) % WIDTH;
			int ny = (cy + dy[i] + HEIGHT) % HEIGHT;

			if (!visited[ny][nx] && map[ny][nx] == '#')
			{
				visited[ny][nx] = true;
				stack.push({nx, ny});
			}
		}
	}
	return clusterSize;
}

int printMap(const std::vector<s_robot>& robots)
{
	std::vector<std::vector<char>> map(HEIGHT, std::vector<char>(WIDTH, '.'));

	for (const auto& robot : robots)
		map[robot.y][robot.x] = '#';

	std::vector<std::vector<bool>> visited(HEIGHT, std::vector<bool>(WIDTH, false));
	int cluster = 0;

	for(int y = 0; y < HEIGHT; ++y)
	{
		for (int x = 0; x < WIDTH; ++x)
		{
			if (!visited[y][x] && map[y][x] == '#')
			{
				int current = floodFill(visited, map, x, y);
				cluster = cluster > current ? cluster : current;
			}
		}
	}

	if (cluster < THRESHOLD)
		return 0;
	for (int row = 0; row < HEIGHT; ++row)
	{
		for (int col = 0; col < WIDTH; ++col)
			std::cout << map[row][col];
		std::cout << std::endl;
	}
	return 1;
}

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::string line;
	std::vector<s_robot> robots;

	while (std::getline(file, line))
	{
		s_robot robot;
		std::istringstream iss(line);
		std::string token;

		iss >> token;
		{
			std::istringstream tmp(token.substr(2, token.size() - 2));
			int first, second;
			tmp >> first;
			tmp.ignore(1);
			tmp >> second;
			robot.x = first;
			robot.y = second;
		}
		iss >> token;
		{
			std::istringstream tmp(token.substr(2, token.size() - 2));
			int first, second;
			tmp >> first;
			tmp.ignore(1);
			tmp >> second;
			robot.x_dir = first;
			robot.y_dir = second;
		}
		robots.push_back(robot);
	}
	for (int i = 0; i < TIME; i++)
	{
		for (int j = 0; j < robots.size(); j++)
		{
			int nx = robots[j].x + robots[j].x_dir;
			int ny = robots[j].y + robots[j].y_dir;

			nx = (nx + WIDTH) % WIDTH;
			ny = (ny + HEIGHT) % HEIGHT;
			robots[j].x = nx;
			robots[j].y = ny;
		}
		if (printMap(robots))
		{
			std::cout << i << std::endl;
			return 0;
		}
	}
}