#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <utility>
#include <cmath>

int main(int argc, char **argv)
{
	std::ifstream file;

	file.open("input", std::fstream::in);
	std::string line;
	std::vector<std::pair<int, int>> coordinates;
	
	while (getline(file, line))
	{
		std::stringstream is(line);

		int x, y;
		is >> x;
		is.ignore(1);
		is >> y;
		coordinates.push_back(std::make_pair(x, y));
	}

	size_t area_max = 0;

	for (size_t i = 0; i < coordinates.size(); i++)
	{
		for (size_t j = i + 1; j < coordinates.size(); j++)
		{
			long long dx = llabs(coordinates[i].first - coordinates[j].first) + 1;
			long long dy = llabs(coordinates[i].second - coordinates[j].second) + 1;

			if (area_max < dx * dy)
				area_max = dx * dy;
		}
	}
	std::cout << area_max << std::endl;
	return (0);
}

