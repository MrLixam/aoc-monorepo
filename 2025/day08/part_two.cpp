#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <array>
#include <vector>
#include <utility>
#include <algorithm>
#include <set>

class dsu {
	public:
		std::vector<size_t> parent;
		size_t components;
		dsu(size_t n): parent(n), components(n)
		{
			for (size_t i = 0; i < n; i++)
			{
				parent[i] = i;
			}
		}

		size_t find(size_t x)
		{
			if (parent[x] != x)	// as we don't need the full representation we flatten the parent "path" to avoid unnecessary lookups
				parent[x] = find(parent[x]);
			return (parent[x]);
		}
		bool unite(size_t a, size_t b)
		{
			a = find(a);
			b = find(b);	// find the root of both components
			if (a == b)
				return false; // if both are in the same set we don't do anything
			parent[b] = a; // make a b's parent, so they are in the same tree
			components--;  // we now made 2 trees into 1
			return true;
		}
};

bool comp(std::array<size_t, 3> a, std::array<size_t, 3> b)
{
	return (a[2] < b[2]);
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

	std::vector<std::array<size_t, 3>> edges;
	edges.reserve(coords.size() * coords.size() / 2);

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
			edges.push_back({i, j, dist});
		}
	}

	std::sort(edges.begin(), edges.end(), comp);

	dsu tree(coords.size());

	size_t last_a = 0, last_b = 0;

	for (auto &tmp : edges)
	{
		if (tree.unite(tmp[0], tmp[1]))
		{
			last_a = tmp[0];
			last_b = tmp[1];
			if (tree.components == 1)
				break;
		}
	}

	std::cout << coords[last_a][0] * coords[last_b][0] << std::endl;

	// for (auto &x: edges)
	// {
	// 	std::cout << coords[x[0]][0] << "," << coords[x[0]][1] << "," << coords[x[0]][2] << " " << coords[x[1]][0] << "," << coords[x[0]][1] << "," << coords[x[0]][2] << " " << x[2] << std::endl;
	// }


	return (0);
}

