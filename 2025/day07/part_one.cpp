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

	map[1][map[0].find('S')] = '|';

	int total = 0;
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
				}
				else
				{
					total++;
					if (inBounds(map, y + 1, last - 1) && map[y + 1][last - 1] != '^')
					{
						if (map[y + 1][last - 1] != '|')
						{
							map[y + 1][last - 1] = '|';
						}
					}
					if (inBounds(map, y + 1, last + 1) && map[y + 1][last + 1] != '^')
					{
						if (map[y + 1][last + 1] != '|')
						{
							map[y + 1][last + 1] = '|';
						}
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
	std::cout << total << std::endl;
	return (0);
}

