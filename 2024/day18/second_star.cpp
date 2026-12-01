#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <queue>

struct Node
{
	int x;
	int y;
	int cost;
};

struct CompareNode
{
	bool operator()(const Node& lhs, const Node& rhs)
	{
		return lhs.cost > rhs.cost;
	}
};

std::vector<std::pair<int, int>> directions = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };

void print_map(std::vector<std::string> &map, std::vector<std::vector<bool>> &visited)
{
	for (int i = 0; i < 71; i++)
	{
		for (int j = 0; j < 71; j++)
		{
			if (map[i][j] == '#')
			{
				std::cout << "\u2588";
				continue;
			}
			if (visited[i][j])
			{
				std::cout << "\u00B7";
			}
			else
			{
				std::cout << ' ';
			}
		}
		std::cout << std::endl;
	}
}

std::pair<Node, std::vector<std::vector<bool>>> get_path(std::vector<std::string> &map)
{
	std::vector<std::vector<bool>> visited(71, std::vector<bool>(71, false));
	std::priority_queue<Node, std::vector<Node>, CompareNode> pqueue;
	pqueue.push({ 0, 0, 0 });

	while (!pqueue.empty())
	{
		Node node = pqueue.top();
		pqueue.pop();

		if (map[node.x][node.y] == '#' || node.x < 0 || node.y < 0 || node.x >= 71 || node.y >= 71 || visited[node.x][node.y])
		{
			visited[node.x][node.y] = true;
			continue;
		}
		visited[node.x][node.y] = true;
		if (node.x == 70 && node.y == 70)
		{
			//print_map(map, visited);
			return {node, visited};
		}
		for (int i = 0; i < 4; i++)
		{
			int x = node.x + directions[i].first;
			int y = node.y + directions[i].second;
			if (x >= 0 && y >= 0 && x < 71 && y < 71 && map[x][y] != '#' && !visited[x][y])
			{
				pqueue.push({ x, y, node.cost + 1 });
			}
		}
	}
	return {{-1, -1, -1}, visited};
}

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::vector<std::pair<int, int>> bytes;
	std::vector<std::string> map(71, std::string(71, '.'));
	std::string line;

	while (std::getline(file, line))
	{
		std::istringstream iss(line);
		int x, y;
		iss >> x;
		iss.ignore(1);
		iss >> y;
		bytes.push_back(std::make_pair(x, y));
	}

	for (int i = 0; i < 1024; i++)
	{
		map[bytes[i].first][bytes[i].second] = '#';
	}
	int i = 1023;

	while (true)
	{
		auto obj = get_path(map);

		Node node = obj.first;
		if (node.x == -1)
		{
			std::cout << bytes[i].first << " " << bytes[i].second << std::endl;
			print_map(map, obj.second);
			break;
		}
		map[bytes[i].first][bytes[i].second] = '#';
		if (bytes[i].first == 45 && bytes[i].second == 18)
		{
			print_map(map, obj.second);
		}
		i++;
	}
}