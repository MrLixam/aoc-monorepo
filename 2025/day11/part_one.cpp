#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

typedef std::unordered_map<std::string, std::vector<std::string>> graph_t;
typedef std::unordered_set<std::string> visited_t;
typedef std::vector<std::string> path_t;
typedef std::vector<path_t> all_paths_t;

void dfs( const std::string &current, const std::string &target, const graph_t &graph, path_t &path, all_paths_t&all_paths, visited_t &visited )
{
	path.push_back(current);
	visited.insert(current);
	if (current == target)
		all_paths.push_back(path);
	else
	{
		auto it = graph.find(current);
		if (it != graph.end())
			for (const auto &next : it->second)
				if (!visited.count(next))
					dfs(next, target, graph, path, all_paths, visited);
	}

	visited.erase(current);
	path.pop_back();
}

int main(int argc, char **argv)
{
	std::fstream file("input", std::fstream::in);

	std::string line;
	graph_t device_list;
	while(std::getline(file, line))
	{
		std::stringstream is(line);
		std::string device;
		std::string connected_device;
		std::vector<std::string> connections;

		is >> device;
		device.pop_back();

		while (is >> connected_device)
		{
			connections.push_back(connected_device);
		}
		device_list[device] = connections;
	}
	std::unordered_set<std::string> visited;
	std::vector<std::vector<std::string>> all_paths;
	std::vector<std::string> path;
	dfs("you", "out", device_list, path, all_paths, visited);

	std::cout << "number of paths from 'you' to 'out': " << all_paths.size() << std::endl;
	return (0);
}

