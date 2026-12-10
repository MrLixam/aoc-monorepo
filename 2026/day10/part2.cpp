#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <queue>
#include <sys/types.h>
#include <unordered_set>
#include <utility>
#include <vector>
#include <algorithm>

struct vecHash
{
	size_t operator()(const std::vector<int>& v) const
	{
		size_t hash = 14695981039346656037ull;
		for (int x: v)
		{
			hash ^= x;
			hash *= 1099511628211;
		}
		return hash;
	}
};

int index(int r, int c, int width)
{
	return r * width + c;
}

long long get_path(std::vector<std::string> &map, std::vector<std::pair<int, int>> &start_pairs)
{
	int height = map.size();
	int width = map[0].size();

	std::vector<int> shelters;
	for (int r = 0; r < height; ++r)
		for (int c = 0; c < width; ++c)
			if (map[r][c] == 'S')
				shelters.push_back(index(r, c, width));
	std::sort(shelters.begin(), shelters.end());

	std::vector<int> start;
	for (auto &pair: start_pairs)
		start.push_back(index(pair.first, pair.second, width));
	std::sort(start.begin(), start.end());

	std::queue<std::pair<std::vector<int>, int>> queue;
	std::unordered_set<std::vector<int>, vecHash> visited;
	visited.insert(start);

	static const int dx[4] = {1, -1, 0, 0};
	static const int dy[4] = {0, 0, 1, -1};
	queue.push({start, 0});

	while (!queue.empty())
	{
		auto [current, cost] = queue.front();
		queue.pop();
		
		for (int dir = 0; dir < 4; dir++)
		{
			std::vector<int> next;
			next.reserve(current.size());

			for (int pos: current)
			{
				int row = pos / width;
				int col = pos % width;
				int new_row = row + dx[dir];
				int new_col = col + dy[dir];

				if (new_row < 0 || new_col < 0 || new_row >= height || new_col >= width || map[new_row][new_col] == '#')
					next.push_back(pos);
				else
					next.push_back(index(new_row, new_col, width));
			}
			std::sort(next.begin(), next.end());
			if (next == shelters)
				return cost + 1;

			if (visited.find(next) == visited.end())
			{
				visited.insert(next);
				queue.push({next, cost + 1});
			}
		}
	}
	return -1;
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
	while(true)
	{
		getline(file, line);
		if (line.empty() || !file)
		{
			std::vector<std::pair<int, int>> robots;
			for (size_t i = 0; i < map.size(); i++)
			{
				size_t start = 0;
				while (true)
				{
					start = map[i].find_first_of('@', start);
					if (start == std::string::npos)
						break;
					robots.push_back({i, start});
					start++;
				}
			}
			for (auto &position: robots)
				std::cout << position.first << " " << position.second << std::endl;
			total *= get_path(map, robots);
			map.clear();
			if (!file)
				break;
		}
		else
			map.push_back(line);
	}
	std::cout << total << std::endl;
	return (1);
}

// std::vector<std::pair<int, int>> robots;
// 			for (int i = 0; i < map.size(); i++)
// 			{
// 				// std::cout << x << std::endl;
// 				size_t start = 0;
// 				while (true)
// 				{
// 					start = map[i].find_first_of('@', start);
// 					if (start == std::string::npos)
// 						break;
// 					robots.push_back({i, start});
// 					start++;
// 				}
// 				i++;
// 			}
// 			total *= get_path(map, robots);
// 			map.clear();