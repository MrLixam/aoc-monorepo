#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <set>
#include <queue>
#include <tuple>
#include <memory>
#include <climits>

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
	int index;
	int parent;
};

struct compare
{
	bool operator()(const s_state &lhs, const s_state &rhs) const
	{
		return lhs.cost > rhs.cost;
	}
};

std::set<std::pair<int, int>> find_all_paths(std::vector<std::string> &map, s_deer& deer, std::pair<int, int> end)
{
	std::priority_queue<s_state, std::vector<s_state>, compare> queue;
	std::vector<std::vector<std::vector<int>>> visited(map.size(), std::vector<std::vector<int>>(map[0].size(), std::vector<int>(4, INT_MAX)));
	std::vector<s_state> states;
	std::vector<int> end_index;

	s_state first_state;
	first_state.pos = deer.pos;
	first_state.direction = 0;
	first_state.cost = 0;
	first_state.index = 0;
	first_state.parent = -1;
	queue.push(first_state);

	int shortest = INT_MAX;
	visited[deer.pos.first][deer.pos.second][0] = 0;
	states.push_back(first_state);

	while (!queue.empty())
	{
		s_state current = queue.top();
		queue.pop();

		if (current.pos == end)
		{
			std::cout << "found end" << std::endl;
			if (current.cost > shortest)
				continue;
			shortest = current.cost;
			end_index.push_back(current.index);
			continue;
		}
		
		if (visited[current.pos.first][current.pos.second][current.direction] < current.cost)
			continue;
		int nx = current.pos.first + directions[current.direction].first;
		int ny = current.pos.second + directions[current.direction].second;
		if (map[nx][ny] != '#')
		{
			s_state new_state = {{nx, ny}, current.direction, current.cost + 1, (int)states.size(), current.index};
			if (new_state.cost <= shortest && new_state.cost <= visited[nx][ny][new_state.direction])
			{
				visited[nx][ny][new_state.direction] = new_state.cost;
				states.push_back(new_state);
				queue.push(new_state);
			}
		}
		for (int turn = -1; turn <= 1; turn += 2)
		{
			int newDir = (current.direction + turn + 4) % 4;
			if (newDir != current.direction)
			{
				int tx = current.pos.first + directions[newDir].first;
				int ty = current.pos.second + directions[newDir].second;
				if (map[tx][ty] != '#')
				{
					s_state new_state = {{tx, ty}, newDir, current.cost + 1001, (int)states.size(), current.index};
					if (new_state.cost <= shortest && new_state.cost <= visited[tx][ty][new_state.direction])
					{
						visited[tx][ty][new_state.direction] = new_state.cost;
						states.push_back(new_state);
						queue.push(new_state);
						
					}
				}
			}
		}
	}
	std::cout << "finished finding all paths" << std::endl;
	std::set<std::pair<int, int>> path_shortest;

	for (auto &index : end_index)
	{
		int parent = index;
		while (parent != -1)
		{
			std::cout << states[parent].pos.first << " " << states[parent].pos.second << std::endl;
			path_shortest.insert(states[parent].pos);
			parent = states[parent].parent;
		}
	}
	return path_shortest;
}

void printSet(std::set<std::pair<int, int>> &set)
{
	for (auto &elem : set)
	{
		std::cout << elem.first << " " << elem.second << '\n';
	}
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
	std::set<std::pair<int, int>> part_of_shortest = find_all_paths(map, deer, end);
	for (auto &elem : part_of_shortest)
	{
		map[elem.first][elem.second] = 'O';
	}
	for (auto &elem : map)
	{
		std::cout << elem << std::endl;
	}
	std::cout << "Shortest path: " << part_of_shortest.size() << std::endl;
}