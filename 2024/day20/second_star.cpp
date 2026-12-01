#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <queue>
#include <unordered_map>
#include <set>

// void printMap(std::vector<std::string> &map)
// {
// 	for (int i = 0; i < map.size(); i++)
// 	{
// 		for (int j = 0; j < map[0].size(); j++)
// 		{
// 			if (map[i][j] == '#')
// 			{
// 				std::cout << "\u2588";
// 				continue;
// 			}
// 			else if (map[i][j] == '.')
// 			{
// 				std::cout << ' ';
// 			}
// 			else
// 			{
// 				std::cout << map[i][j];
// 			}
// 		}
// 		std::cout << std::endl;
// 	}
// }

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

struct CoordinateHash
{
	std::size_t operator()(const std::pair<int, int>& coords) const
	{
		return std::hash<int>()(coords.first) ^ (std::hash<int>()(coords.second) << 1);
	}
};

std::vector<Node> get_path(std::vector<std::string> &map, std::pair<int, int> start)
{
	std::priority_queue<Node, std::vector<Node>, CompareNode> pqueue;
	std::vector<std::pair<int, int>> visited;
	std::vector<Node> result;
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
		visited.push_back(std::make_pair(node.x, node.y));
		result.push_back(node);
		if (map[node.x][node.y] == 'E')
		{
			return result;
		}
		pqueue.push({ node.x + 1, node.y, node.cost + 1 });
		pqueue.push({ node.x - 1, node.y, node.cost + 1 });
		pqueue.push({ node.x, node.y + 1, node.cost + 1 });
		pqueue.push({ node.x, node.y - 1, node.cost + 1 });
	}
	return result;
}

std::vector<Node> get_reachable(std::vector<std::string> &map, std::pair<int, int> start, int max_steps)
{
	std::queue<Node> queue;
	std::set<std::pair<int, int>> visited;
	std::vector<Node> result;

	int height = map.size();
	int width = map[0].size();

	queue.push({ start.first, start.second, 0 });
	visited.insert(start);

	while (!queue.empty())
	{
		Node node = queue.front();
		queue.pop();

		if (node.cost <= max_steps && map[node.x][node.y] != '#')
			result.push_back(node);
		if (node.cost == max_steps)
		{
			continue;
		}
		std::vector<std::pair<int, int>> neighbors = {
			{ node.x + 1, node.y },
			{ node.x - 1, node.y },
			{ node.x, node.y + 1 },
			{ node.x, node.y - 1 }
		};
		for (const auto& neighbor : neighbors)
		{
			int nx = neighbor.first;
			int ny = neighbor.second;

			if (nx >= 0 && ny >= 0 && nx < height && ny < width && visited.find(neighbor) == visited.end())
			{
				visited.insert(neighbor);
				queue.push({ nx, ny, node.cost + 1 });
			}
		}
	}
	return result;
}

size_t get_cheap_paths(std::vector<Node> &paths, std::vector<std::string> &map)
{
	std::unordered_map<std::pair<int, int>, Node, CoordinateHash> lookup;
	size_t result = 0;

	for  (auto& node : paths)
	{
		lookup[{node.x, node.y}] = node;
	}
	for (auto& node : paths)
	{
		std::vector<Node> tmp = get_reachable(map, {node.x, node.y}, 20);
		for (auto& reachable: tmp)
		{
			Node current = lookup[{reachable.x, reachable.y}];
			if (current.cost - node.cost - reachable.cost >= 100)
			{
				result++;
				//std::cout << node.x << " " << node.y << " --> " << current.x << " " << current.y << std::endl;
				//std::cout << node.cost << " " << current.cost << '\n';
			}
		}
	}
	return result;	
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
	std::vector<Node> node = get_path(map, coordinates);
	//std::vector<Node> tmp = get_reachable(map, coordinates, 20);
	std::cout << get_cheap_paths(node, map) << std::endl;
}