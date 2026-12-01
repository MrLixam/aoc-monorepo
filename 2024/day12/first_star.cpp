#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <set>

struct s_shape
{
	size_t area;
	size_t perimeter;
};

void get_perimeter(std::vector<std::string>& map, size_t x, size_t y, char region_type, std::set<std::pair<size_t, size_t>>& visited, s_shape& shape)
{
	if (x < 0 || y < 0 || x >= map.size() || y >= map[0].size())
	{
		shape.perimeter++;
		return;
	}
	if (map[x][y] != region_type)
	{
		shape.perimeter++;
		return;
	}
	if (visited.find(std::make_pair(x, y)) != visited.end())
		return;
	visited.insert(std::make_pair(x, y));
	shape.area++;
	get_perimeter(map, x + 1, y, region_type, visited, shape);
	get_perimeter(map, x - 1, y, region_type, visited, shape);
	get_perimeter(map, x, y + 1, region_type, visited, shape);
	get_perimeter(map, x, y - 1, region_type, visited, shape);
}

int main(void)
{
	std::ifstream file;
	file.open("input");
	std::string line;

	std::vector<std::string> map;
	while (std::getline(file, line))
	{
		map.push_back(line);
	}

	size_t total_price = 0;
	std::set<std::pair<size_t, size_t>> visited;
	for (size_t i = 0; i < map.size(); i++)
	{
		for (size_t j = 0; j < map[i].size(); j++)
		{
			if (visited.find(std::make_pair(i, j)) != visited.end())
				continue;
			s_shape shape;
			shape.area = 0;
			shape.perimeter = 0;
			get_perimeter(map, i, j, map[i][j], visited, shape);
			std::cout << "Area: " << shape.area << " Perimeter: " << shape.perimeter << std::endl;
			total_price += shape.area * shape.perimeter;
		}
	}
	std::cout << total_price << std::endl;
}