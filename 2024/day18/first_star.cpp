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

Node get_path(std::priority_queue<Node, std::vector<Node>, CompareNode> &pqueue, std::vector<std::string> &map, std::vector<std::pair<int, int>> &visited)
{
	Node node = pqueue.top();
	pqueue.pop();

	while (map[node.x][node.y] == '#' || node.x < 0 || node.y < 0 || node.x >= 71 || node.y >= 71 || std::find(visited.begin(), visited.end(), std::make_pair(node.x, node.y)) != visited.end())
	{
		node = pqueue.top();
		pqueue.pop();
	}
	if (node.x == 70 && node.y == 70)
	{
		return node;
	}
	visited.push_back(std::make_pair(node.x, node.y));
	pqueue.push({ node.x + 1, node.y, node.cost + 1 });
	pqueue.push({ node.x - 1, node.y, node.cost + 1 });
	pqueue.push({ node.x, node.y + 1, node.cost + 1 });
	pqueue.push({ node.x, node.y - 1, node.cost + 1 });
	return node;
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

	std::priority_queue<Node, std::vector<Node>, CompareNode> pqueue;
	std::vector<std::pair<int, int>> visited;
	pqueue.push({ 0, 0, 0 });

	while (true)
	{
		Node node = get_path(pqueue, map, visited);
		std::cout << node.x << " " << node.y << std::endl;
		if (node.x == 70 && node.y == 70)
		{
			std::cout << node.cost << std::endl;
			break;
		}
	}
}