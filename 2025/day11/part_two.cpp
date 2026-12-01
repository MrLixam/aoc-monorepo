#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>

struct path_info {
	std::string device;
	bool has_dac;
	bool has_fft;
};
bool operator==(const path_info &a, const path_info &b) {
	return (a.device == b.device && a.has_dac == b.has_dac && a.has_fft == b.has_fft);
}

struct path_info_hash {
	std::size_t operator()(const path_info &p) const
	{
		std::hash<std::string>  hash;
		return hash(p.device) ^ p.has_fft ^ p.has_dac;
	}
};

typedef std::unordered_map<path_info, int64_t, path_info_hash> memo_t;
typedef std::unordered_map<std::string, std::vector<std::string>> graph_t;

int64_t dfs(const std::string &current, const std::string &target, bool has_dac, bool has_fft, const graph_t &graph, memo_t &visited)
{
	if (current == "dac") has_dac = true;
	if (current == "fft") has_fft = true;

	if (current == target)
	{
		if (has_dac && has_fft)
			return 1;
		return 0;
	}
	path_info pinfo{current, has_dac, has_fft};
	if (visited.count(pinfo))
		return visited[pinfo];
	
	int64_t path_count = 0;
	if (graph.count(current))
		for (const auto &next : graph.at(current))
			path_count += dfs(next, target, has_dac, has_fft, graph, visited);

	visited[pinfo] = path_count;
	return path_count;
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
			connections.push_back(connected_device);
		device_list[device] = connections;
	}
	memo_t visited;
	int64_t paths = dfs("svr", "out", false, false, device_list, visited);

	std::cout << "Number of paths svr -> out by dac and fft: " << paths << std::endl;
	return (0);
}

