#include <cstddef>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <utility>
#include <queue>

struct Graph {
	std::unordered_map<size_t ,std::vector<size_t>> adj;
		void addEdge(size_t a, size_t b)
	{
		for (auto &x: adj[a])
			if (x == b)
				return;
		this->adj[a].push_back(b);
		this->adj[b].push_back(a);
	}
};

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line;
	Graph lights;
	while(getline(file, line))
	{
		std::string number, connexion;
		std::stringstream ss(line);
		getline(ss, number, '-');
		while(getline(ss, connexion, ','))
		{
			lights.addEdge(std::stoll(number), std::stoll(connexion));
		}
	}

	std::vector<std::unordered_map<size_t, size_t>> distances_from_corners;
	std::vector<size_t> corners;

	for (auto &x: lights.adj)
	{
		if (x.second.size() == 2)
			corners.push_back(x.first);
	}

	for (size_t corner: corners)
	{
		std::unordered_map<size_t, size_t> distance;
		std::queue<size_t> queue;

		distance[corner] = 0;
		queue.push(corner);

		while (!queue.empty())
		{
			size_t current = queue.front();
			queue.pop();

			for (size_t neighbor: lights.adj[current])
			{
				if (distance.find(neighbor) == distance.end())
				{
					distance[neighbor] = distance[current] + 1;
					queue.push(neighbor);
				}
			}
		}
		distances_from_corners.push_back(distance);
	}
	std::vector<std::pair<size_t, size_t>> equidistant_points;

	if (!distances_from_corners.empty())
	{
		for (auto &x : distances_from_corners[0])
		{
			bool is_equidistant = true;

			for (size_t i = 1; i < distances_from_corners.size(); i++)
			{
				auto it = distances_from_corners[i].find(x.first);

				if (it == distances_from_corners[i].end() || it->second != x.second)
				{
					is_equidistant = false;
					break;
				}
			}
			if (is_equidistant)
				std::cout << x.first << std::endl;
		}
	}
	
	return (1);
}