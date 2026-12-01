#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <array>
#include <vector>
#include <utility>
#include <algorithm>
#include <set>

bool comp(std::array<size_t, 3> a, std::array<size_t, 3> b)
{
	return (a[2] < b[2]);
}

bool intersect(const std::set<size_t>& a, const std::set<size_t> &b)
{
	for (auto &x: a)
	{
		if (b.find(x) != b.end())
			return (true);
	}
	return (false);
}

bool comp_set(std::set<size_t>& a, std::set<size_t>& b)
{
	return (a.size() > b.size());
}

int main(int argc, char **argv)
{
	std::ifstream file;
	file.open("input", std::fstream::in);

	std::vector<std::array<size_t, 3>> coords;
	std::string line;
	while(getline(file, line))
	{
		std::istringstream is(line);
		size_t n = 0, m = 0, p = 0;

		is >> n;
		is.ignore(1);
		is >> m;
		is.ignore(1);
		is >> p;
		coords.push_back({n, m, p});
	}

	std::vector<std::array<size_t, 3>> smallest;
	smallest.reserve(500000);

	for (size_t i = 0; i < coords.size(); i++)
	{
		for (size_t j = i; j < coords.size(); j++)
		{
			if (i == j)
				continue;

			long long dx = (long long)coords[i][0] - (long long)coords[j][0];
			long long dy = (long long)coords[i][1] - (long long)coords[j][1];
			long long dz = (long long)coords[i][2] - (long long)coords[j][2];

			unsigned long long dist = dx*dx + dy*dy + dz*dz;
			smallest.push_back({i, j, dist});
		}
	}

	std::sort(smallest.begin(), smallest.end(), comp);

	std::cout << smallest.size() << std::endl;
	std::vector<std::set<size_t>> graph;

	for (size_t i = 0; i < 1000; i++)
	{
		graph.push_back({smallest[i][0], smallest[i][1]});
	}

	bool changed = true;
	while (changed)
	{
		changed = false;
		for (size_t i = 0; i < graph.size(); i++)
		{
			size_t j = i + 1;
			while (j < graph.size())
			{
				if (intersect(graph[i], graph[j]))
				{
					graph[i].merge(graph[j]);
					graph.erase(graph.begin() + j);
					changed = true;
				}
				else
					j++;
			}
		}
	}
	std::sort(graph.begin(), graph.end(), comp_set);
	size_t total = 0;
	for (size_t i = 0; i < graph.size(); i++)
	{
		for (auto &x : graph[i])
		{
			std::cout << x << " ";
			total++;
		}
		std::cout << ";" << graph[i].size() << ";" << std::endl;
	}
	std::cout << graph[0].size() * graph[1].size() * graph[2].size() << std::endl;
	return (0);
}

