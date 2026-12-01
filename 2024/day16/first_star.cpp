#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <set>
#include <queue>
#include <tuple>

static const std::pair<int, int> directions[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

struct s_deer
{
	std::pair<int, int> pos;
	int orientation = 0;
};

struct s_state
{
	std::pair<int, int> pos;
	int direction;
	int cost;

	bool operator<(const s_state &other) const
	{
		return cost > other.cost;
	}
};

int find_best_path(std::vector<std::string> &map, s_deer& deer, std::pair<int, int> end)
{
	std::priority_queue<s_state> queue;

	std::set<std::tuple<int, int, int>> visited;
	queue.push({deer.pos, deer.orientation, 0});

	while (!queue.empty())
	{
		s_state current = queue.top();
		queue.pop();

		if (current.pos == end)
			return current.cost;
		
		auto tuple = std::make_tuple(current.pos.first, current.pos.second, current.direction);
		if (visited.find(tuple) != visited.end())
			continue;
		visited.insert(tuple);
		std::cout << current.pos.first << " " << current.pos.second << " " << current.cost << std::endl;
		int nx = current.pos.first + directions[current.direction].first;
		int ny = current.pos.second + directions[current.direction].second;
		if (map[nx][ny] != '#')
		{
			queue.push({{nx, ny}, current.direction, current.cost + 1});
		}
		for (int turn = -1; turn <= 1; ++turn)
		{
			int newDir = (current.direction + turn + 4) % 4;
			if (newDir != current.direction)
			{
				int tx = current.pos.first + directions[newDir].first;
				int ty = current.pos.second + directions[newDir].second;
				int turnCost = abs(turn) * 1000;
				if (map[tx][ty] != '#') {
					queue.push({{tx, ty}, newDir, current.cost + turnCost + 1});
				}
			}
		}
	}
	return -1;
}

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::string line;
	std::vector<std::string> map;
	std::pair<int, int> start, end;
	while (std::getline(file, line))
	{
		line.find('S') != std::string::npos ? start = {map.size(), line.find('S')} : start = start;
		line.find('E') != std::string::npos ? end = {map.size(), line.find('E')} : end = end;
		map.push_back(line);
	}
	s_deer deer;
	deer.pos = start;
	std::cout << find_best_path(map, deer, end) << std::endl;

}