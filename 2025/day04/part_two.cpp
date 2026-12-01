#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <utility>
#include <array>

static	std::array<std::pair<int, int>, 8> neighbors =
{{
	{-1, -1},
	{-1, 0},
	{-1, 1},
	{0, -1},
	{0, 1},
	{1, -1},
	{1, 0},
	{1, 1}
}};

bool in_bounds(std::vector<std::string>& map, int y, int x)
{
	return (y >= 0 && y < map.size() && x >= 0 && x < map[y].size());
}

int main(int argc, char **argv)
{
	std::ifstream file;

	file.open("input", std::fstream::in);

	std::vector<std::string> map;

	std::string line;
	unsigned long long total = 0;
	while (getline(file, line))
	{
		map.push_back(line);
	}

	while (true)
	{
		unsigned long long subtotal = 0;
		for ( int i = 0; i < map.size(); i++)
		{
			for (int j = 0; j < map[i].size(); j++)
			{
				if (map[i][j] != '@')
					continue;
				int nbr_neighbors = 0;
				for (int count = 0; count < 8; count++)
				{
					int dy = i + neighbors[count].first;
					int dx = j + neighbors[count].second;
					if (in_bounds(map, dy, dx) && map[dy][dx] == '@')
						nbr_neighbors++;
					if (nbr_neighbors >= 4)
						break;
				}
				if (nbr_neighbors < 4)
				{
					// std::cout << i << ";" << j << std::endl;
					subtotal++;
					map[i][j] = '.';
				}
			}
		}
		if (subtotal == 0)
			break;
		total += subtotal;
	}

	std::cout << total << std::endl;
	return (0);
}