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

Node get_path(std::vector<std::string> &map, std::pair<int, int> start)
{
	std::priority_queue<Node, std::vector<Node>, CompareNode> pqueue;
	std::vector<std::pair<int, int>> visited;
	int height = map.size();
	int width = map[0].size();
	pqueue.push({start.first, start.second, 0});

	while (!pqueue.empty())
	{
		Node node = pqueue.top();
		pqueue.pop();
		while (map[node.x][node.y] == '#' || node.x < 0 || node.y < 0 || node.x >= height || node.y >= width || std::find(visited.begin(), visited.end(), std::make_pair(node.x, node.y)) != visited.end())
		{
			node = pqueue.top();
			pqueue.pop();
		}
		if (map[node.x][node.y] == 'E')
		{
			return node;
		}
		visited.push_back(std::make_pair(node.x, node.y));
		pqueue.push({ node.x + 1, node.y, node.cost + 1 });
		pqueue.push({ node.x - 1, node.y, node.cost + 1 });
		pqueue.push({ node.x, node.y + 1, node.cost + 1 });
		pqueue.push({ node.x, node.y - 1, node.cost + 1 });
	}
	return {-1, -1, -1};
}

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::vector<std::string> map;
	std::string line;
	std::pair<int, int> coordinates;

	while (getline(file, line))
	{
		map.push_back(line);
		int tmp = line.find('S');
		if (tmp != std::string::npos)
		{
			coordinates.first = map.size() - 1;
			coordinates.second = tmp;
		}
	}
	Node node = get_path(map, coordinates);
	int base_cost = node.cost;

	size_t result = 0;

	for (int i = 1; i < map.size() - 1; i++)
	{
		for (int j = 1; j < map[0].size() - 1; j++)
		{
			if (map[i][j] == '#')
			{
				map[i][j] = '.';
				node = get_path(map, coordinates);
				if (node.cost <= base_cost - 100)
					result++;
				map[i][j] = '#';
			}
		}
		std::cout << result << std::endl;
	}
	std::cout << result << std::endl;
}