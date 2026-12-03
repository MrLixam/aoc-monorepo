#include <bitset>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <utility>

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	const size_t dim = 141;

	std::string line;
	std::vector<std::pair<size_t, size_t>> candidates;
	std::bitset<dim*dim> map;

	size_t height = 0;
	while(getline(file, line))
	{
		for (size_t i = 0; i < line.size(); i++)
		{
			if (line[i] == '#')
			{
				map[height * dim + i] = true;
				candidates.emplace_back(height, i);
			}
		}
		height++;
	}

	size_t count = 0;

	for (size_t i = 0; i < candidates.size(); i++)
	{
		for (size_t j = i + 1; j < candidates.size(); j++)
		{
			auto [y1, x1] = candidates[i];
			auto [y2, x2] = candidates[j];

			size_t dx = x2 - x1, dy = y2 - y1;

			int rotx = -dy, roty = dx;

			int x3 = x2 + rotx, y3 = y2 + roty;
			int x4 = x1 + rotx, y4 = y1 + roty;

			if (x3 < 0 || (size_t)x3 >= dim || y3 < 0 || (size_t)y3 >= dim) continue;
			if (x4 < 0 || (size_t)x4 >= dim || y4 < 0 || (size_t)y4 >= dim) continue;

			if (map[y3 * dim + x3] && map[y4 * dim + x4])
			{
				count++;
			}
		}
	}
	std::cout << count / 2 << std::endl;	//since the points are sorted by the way we collect them, every square is counted twice with a single 90 degree rotation
	return (1);
}