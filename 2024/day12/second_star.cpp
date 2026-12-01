#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <set>
#include <queue>

struct s_shape
{
	size_t area = 0;
	size_t sides = 0;
};

void printVector(std::vector<std::pair<int, int>> &v)
{
	for (auto& i: v)
	{
		std::cout << i.first << " " << i.second << std::endl;
	}
}

void printSet(std::set<std::pair<int, int>> &v)
{
	for (auto& i: v)
	{
		std::cout << i.first << " " << i.second << std::endl;
	}
}

static std::vector<std::pair<int , int>> dir = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
static std::vector<std::pair<int , int>> dir_concave = {{-1, -1}, {-1, 1}, {1, 1}, {1, -1}};
static std::vector<std::pair<int , int>> full_dir = {{-1, -1}, {-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}};

bool in_bounds(const std::vector<std::string> &map, int x, int y)
{
	return x >= 0 && y >= 0 && (size_t)x < map.size() && (size_t)y < map[0].size();
}

void get_current_region(std::vector<std::string> &map, int x_start, int y_start, char region_type, std::set<std::pair<int,int>> &region, std::set<std::pair<int,int>> &visited)
{
	if (!in_bounds(map, x_start, y_start) || map[x_start][y_start] != region_type)
		return;
	std::queue<std::pair<int, int>> queue;
	queue.push({x_start, y_start});
	region.insert({x_start, y_start});
	visited.insert({x_start, y_start});

	while (!queue.empty())
	{
		auto [x, y] = queue.front();
		queue.pop();
		for (auto& d : dir)
		{
			int nx = x + d.first;
			int ny = y + d.second;
			if (in_bounds(map, nx, ny) && map[nx][ny] == region_type && region.find({nx, ny}) == region.end())
			{
				visited.insert({nx, ny});
				region.insert({nx, ny});
				queue.push({nx, ny});
			}
		}
	}
}

std::vector<std::pair<int,int>> get_boundary_cells(std::vector<std::string> &map, std::set<std::pair<int,int>> &region, char region_type)
{
	std::vector<std::pair<int,int>> boundary_cells;
	for (auto& cell : region)
	{
		int x = cell.first;
		int y = cell.second;
		for (auto& d : full_dir)
		{
			int nx = x + d.first;
			int ny = y + d.second;
			if (!in_bounds(map, nx, ny) || map[nx][ny] != region_type)
			{
				boundary_cells.push_back({x, y});
				break;
			}
		}
	}
	return boundary_cells;
}

void printPair(std::pair<int, int> &p)
{
	std::cout << p.first << " " << p.second << std::endl;
}

size_t get_edges(std::vector<std::string> &map, std::vector<std::pair<int, int>> &boundary_tmp, std::set<std::pair<int, int>> &region)
{
	if (boundary_tmp.empty())
		return 0;
	std::set<std::pair<int,int>> boundary(boundary_tmp.begin(), boundary_tmp.end());

	size_t convex = 0;
	size_t concave = 0;
	for (auto& node : boundary)
	{
		if (region.find({node.first -1, node.second}) != region.end() && region.find({node.first + 1, node.second}) != region.end())
			continue;
		if (region.find({node.first, node.second -1}) != region.end() && region.find({node.first, node.second + 1}) != region.end())
			continue;
		size_t corners = 0;
		for (auto d : dir)
		{
			if (boundary.find({node.first + d.first, node.second + d.second}) == boundary.end())
			{
				corners++;
			}
		}
		// std::cout << node.first << " " << node.second << " " << corners - 1 << std::endl;
		if (corners > 0)
			convex += corners - 1;
	}
	std::set<std::pair<int,int>> visited;
	for (auto& node : boundary)
	{
		size_t corners = 0;
		for (auto d : dir_concave)
		{
			int addx = d.first;
			int addy = d.second;
			if (boundary.find({node.first + addx, node.second + addy}) != boundary.end() && visited.find({node.first + addx, node.second + addy}) == visited.end())
			{
				bool diagonal1 = (region.find({node.first + addx, node.second}) != region.end());
				bool diagonal2 = region.find({node.first, node.second + addy}) != region.end();
				if (diagonal1 != diagonal2)
				{
					corners++;
				}
			}
		}
		concave += corners;
		visited.insert(node);
	}
	std::cout << "convex: " << convex << " concave: " << concave << std::endl;
	return convex + concave;
}		

void get_sides(std::vector<std::string> &map, int x, int y, char region_type, s_shape& shape, std::set<std::pair<int, int>> &visited)
{
	std::set<std::pair<int,int>> region;
	get_current_region(map, x, y, region_type, region, visited);

	if (region.empty())
		return;
	shape.area = region.size();
	if (shape.area == 1)
	{
		shape.sides = 4;
		return;
	}
	std::vector<std::pair<int,int>> boundary_cells = get_boundary_cells(map, region, region_type);
	// printVector(boundary_cells);
	shape.sides = get_edges(map, boundary_cells, region);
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
	std::set<std::pair<int, int>> visited;
	for (int i = 0; i < map.size(); i++)
	{
		for (int j = 0; j < map[i].size(); j++)
		{
			if (visited.find(std::make_pair(i, j)) != visited.end())
				continue;
			s_shape shape;
			get_sides(map, i, j, map[i][j], shape, visited);
			std::cout << "Area: " << shape.area << " sides: " << shape.sides << std::endl;
			total_price += shape.area * shape.sides;
		}
	}
	std::cout << total_price << std::endl;
}