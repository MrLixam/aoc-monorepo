#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <queue>
#include <vector>
#include <algorithm>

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
		// std::cout << node.x << " " << node.y << std::endl;
		while (map[node.x][node.y] == '#' || node.x < 0 || node.y < 0 || node.x >= height || node.y >= width || std::find(visited.begin(), visited.end(), std::make_pair(node.x, node.y)) != visited.end())
		{
			node = pqueue.top();
			pqueue.pop();
		}
		if (map[node.x][node.y] == 'S')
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


int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line;
	std::vector<std::string> map;
	size_t total = 1;
	while(getline(file, line))
	{
		if (!line.empty())
		{
			map.push_back(line);
			std::cout << line << std::endl;
		}
		else
		{
			size_t i = 0;
			size_t local_total = 0;
			for (auto &x: map)
			{
				std::cout << x << std::endl;
				size_t start = 0;
				while (true)
				{
					start = x.find_first_of('@', start);
					if (start == std::string::npos)
						break;
					Node tmp = get_path(map, {i, start});
					local_total += tmp.cost;
					start++;
				}
				i++;
			}
			if (local_total)
				total *= local_total;
			map.clear();
		}
	}
	size_t i = 0;
	size_t local_total = 0;
	for (auto &x: map)
	{
		std::cout << x << std::endl;
		size_t start = 0;
		while (true)
		{
			start = x.find_first_of('@', start);
			if (start == std::string::npos)
				break;
			Node tmp = get_path(map, {i, start});
			local_total += tmp.cost;
			start++;
		}
		i++;
	}
	if (local_total)
		total *= local_total;
	map.clear();
	std::cout << total << std::endl;
	return (1);
}