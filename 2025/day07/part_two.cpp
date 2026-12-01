#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <utility>

bool inBounds(std::vector<std::string> &map, int y, int x)
{
	return (y >= 0 && y < map.size() && x >= 0 && x < map[0].length());
}

int main(int argc, char **argv)
{
	std::ifstream file;

	file.open("input", std::fstream::in);

	std::vector<std::string> map;
	std::string line;

	while (getline(file, line))
		map.push_back(line);

	std::vector<std::vector<size_t>> timelines(map.size(), std::vector<size_t>(map[0].length()));

	map[1][map[0].find('S')] = '|';
	timelines[1][map[0].find('S')]++;

	for (size_t y = 1; y < map.size() - 1; y++)
	{
		size_t last = 0;
		while (true)
		{
			last = map[y].find('|', last);
			if (last == std::string::npos)
				break;
			if (inBounds(map, y + 1, last))
			{
				if (map[y + 1][last] != '^')
				{
					map[y + 1][last] = '|';
					timelines[y + 1][last] += timelines[y][last];
				}
				else
				{
					if (inBounds(map, y + 1, last - 1) && map[y + 1][last - 1] != '^')
					{
						map[y + 1][last - 1] = '|';
						timelines[y + 1][last - 1] += timelines[y][last];
					}
					if (inBounds(map, y + 1, last + 1) && map[y + 1][last + 1] != '^')
					{
						map[y + 1][last + 1] = '|';
						timelines[y + 1][last + 1] += timelines[y][last];
					}
				}
			}
			last++;
		}
	}
	for (size_t y = 0; y < map.size(); y++)
	{
		std::cout << map[y] << std::endl;
	}
	size_t total = 0;
	size_t tmp = timelines.size() - 1;
	for (size_t x = 0; x < timelines[tmp].size(); x++)
	{
		total += timelines[tmp][x];
	}
	std::cout << total << std::endl;
	return (0);
}

