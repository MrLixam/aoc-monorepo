#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <utility>
#include <queue>

enum class direction {UNKNOWN, NORTH, EAST, SOUTH, WEST};

direction opposite(direction d)
{
	switch (d)
	{
		case direction::NORTH: return direction::SOUTH;
		case direction::SOUTH: return direction::NORTH;
		case direction::WEST: return direction::EAST;
		case direction::EAST: return direction::WEST;
		default: return direction::UNKNOWN;
	}
}

direction clockwise(direction d)
{
	switch (d)
	{
		case direction::NORTH: return direction::EAST;
		case direction::SOUTH: return direction::WEST;
		case direction::WEST: return direction::NORTH;
		case direction::EAST: return direction::SOUTH;
		default: return direction::UNKNOWN;
	}
}

class Graph {
	public:
	std::unordered_map<size_t ,std::vector<std::pair<size_t, direction>>> adj;

	void addEdge(size_t a, size_t b)
	{
		for (auto &x: adj[a])
			if (x.first == b)
				return;
		this->adj[a].push_back({b, direction::UNKNOWN});
		this->adj[b].push_back({a, direction::UNKNOWN});
	}
	std::optional<size_t> common_neighbor(size_t base, size_t a, size_t b)
	{
		for (const auto &i: this->adj[a])
		{
			for (const auto &j: this->adj[b])
			{
				if (i.first != base && i.first == j.first)
					return i.first;	//found a common neighbor that isn't the known one
			}	
		}
		return std::nullopt;	//didn't find shiiii
	}

	void assign_direction(size_t node, size_t base, direction dir) // when you assign a direction to node inside base, this helps assign the reverse direction inside node
	{
		for (auto &x: this->adj[node])
		{
			if (x.first == base)
				x.second = dir;
		}
	}

	void figure_neighbors(size_t node)
	{
		std::pair<size_t, direction> *base = nullptr; //if a node with a direction exists in the connexion we start from there
		for (auto &x: adj[node])
		{
			if (x.second != direction::UNKNOWN)
			{
				base = &x;
				break;
			}
		}
		if (!base)
		{
			auto &first = adj[node][0];
			first.second = direction::NORTH;
			assign_direction(first.first, node, direction::SOUTH);
			base = &first;
		}
		size_t base_id = base->first;
		direction base_dir = base->second;

		std::vector<std::pair<size_t, direction>*> perpendicular;
		for (auto& x : adj[node])
		{
			if (&x == base || x.second != direction::UNKNOWN)
				continue;

			auto common = common_neighbor(node, base_id, x.first);

			if (!common.has_value())
			{
				x.second = opposite(base_dir);
				assign_direction(x.first, node, opposite(x.second));
			}
			else
			{
				perpendicular.push_back(&x);
			}
		}

		for (auto &x: perpendicular)
		{
			if (x->second != direction::UNKNOWN)
				continue;
			auto c = common_neighbor(node, base_id, x->first);
			direction resolved = direction::UNKNOWN;
			if (c.has_value())
			{
				for (auto &y: adj[base_id])
				{
					if (y.first == *c && y.second != direction::UNKNOWN)
					{
						resolved = y.second;
						break;
					}
				}
			}

			if (resolved == direction::UNKNOWN)
				resolved = clockwise(base_dir);
			x->second = resolved;
			assign_direction(x->first, node, opposite(resolved));

			for (auto &y: perpendicular)
			{
				if (y != x && y->second == direction::UNKNOWN)
				{
					y->second = opposite(resolved);
					assign_direction(y->first, node, opposite(y->second));
				}
			}
		}
	}
};

void assign_all_nodes(Graph &g, size_t start)
{
	std::unordered_map<size_t, bool> visited;
	std::queue<size_t> queue;

	queue.push(start);
	visited[start] = true;

	while (!queue.empty())
	{
		size_t current = queue.front();
		queue.pop();

		g.figure_neighbors(current);
		for (auto &x: g.adj[current])
		{
			if (!visited[x.first])
			{
				visited[x.first] = true;
				queue.push(x.first);
			}
		}
	}
}

std::unordered_map<size_t, std::pair<long long, long long>>	generate_coordinates(Graph &g, size_t start)
{
	std::unordered_map<size_t, bool> visited;
	std::unordered_map<size_t, std::pair<long long, long long>>	result;
	std::queue<size_t>	queue;
	queue.push(start);
	visited[start] = true;
	result[start] = {0, 0};
	while (!queue.empty())
	{
		size_t current = queue.front();
		queue.pop();

		long long x = result[current].first;
		long long y = result[current].second;
		for (const auto &neighbor: g.adj[current])
		{
			if (visited.find(neighbor.first) != visited.end())
				continue;
			long long nx = x;
			long long ny = y;
			switch (neighbor.second)
			{
				case direction::NORTH:
					nx++;
					break;
				case direction::EAST:
					ny++;
					break;
				case direction::SOUTH:
					nx--;
					break;
				case direction::WEST:
					ny--;
					break;
				default:
					std::cerr << "what the fuck" << std::endl;
					throw "fuck you";
			}
			visited[neighbor.first] = true;
			result[neighbor.first] = {nx, ny};
			queue.push(neighbor.first);
		}
	}

	return result;
}

void normalize(std::unordered_map<size_t, std::pair<long long, long long>> &coordinates)
{
	long long minx = 0, miny = 0;
	for (auto &x: coordinates)
	{
		if (x.second.first < minx)
			minx = x.second.first;
		if (x.second.second < miny)
			miny = x.second.second;
	}
	minx = std::abs(minx);
	miny = std::abs(miny);
	for (auto &x: coordinates)
	{
		x.second.first += minx;
		x.second.second += miny;
	}
}

bool check_validity(std::unordered_map<size_t, std::pair<long long, long long>> &coordinates)
{
	auto c1 = coordinates.at(1);
	auto c2 = coordinates.at(2);
	auto c3 = coordinates.at(3);

	long long vector1_2x = c2.first - c1.first;
	long long vector1_2y = c2.second - c1.second;
	long long vector1_3x = c3.first - c1.first;
	long long vector1_3y = c3.second - c1.second;
	
	const long long target1_2x = 29 - 47;
	const long long target1_2y = 59 - 30;
	const long long target1_3x = 56 - 47;
	const long long target1_3y = 35 - 30;
	return (vector1_2x == target1_2x && vector1_2y == target1_2y && vector1_3x == target1_3x && vector1_3y == target1_3y);
}

std::unordered_map<size_t, std::pair<long long, long long>> rotate_clockwise(const std::unordered_map<size_t, std::pair<long long, long long>> &coords)
{
	std::unordered_map<size_t, std::pair<long long, long long>> result;
	for (const auto &entry : coords)
	{
		size_t id = entry.first;
		long long x = entry.second.first;
		long long y = entry.second.second;

		result[id] = {-y, x};
	}
	return (result);
}

std::unordered_map<size_t, std::pair<long long, long long>> mirror(const std::unordered_map<size_t, std::pair<long long, long long>> &coords)
{
	std::unordered_map<size_t, std::pair<long long, long long>> result;
	for (const auto &entry : coords)
		result[entry.first] = {entry.second.first, -entry.second.second};
	return result;
}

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
	assign_all_nodes(lights, 1);
	auto coordinates = generate_coordinates(lights, 1);

	bool found = false;
	std::pair<long long, long long> answer;
	for (int flip = 0; flip < 2 && !found; flip++)
	{
		auto coords = flip ? mirror(coordinates) : coordinates;
		for (int rot = 0; rot < 4; rot++)
		{
			if (check_validity(coords))
			{
				long long dx = 47 - coords[1].first;
				long long dy = 30 - coords[1].second;
				answer = {coords[2026].first + dx, coords[2026].second + dy};
				found = true;
				break;
			}
			coords = rotate_clockwise(coords);
		}
	}
	if (found)
		std::cout << answer.first << " " << answer.second << std::endl;
	else
		std::cout << "stoopid" << std::endl;
	return 0;
}