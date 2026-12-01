#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <map>
#include <set>
#include <tuple>

void biggestNetwork(std::set<std::string> p_nodes, std::set<std::string> current, std::set<std::string> excluded,
					std::set<std::string> &largest, std::map<std::string, std::set<std::string>> &connexions)
{
	if (p_nodes.empty() && excluded.empty())
	{
		if (current.size() > largest.size())
		{
			largest = current;
		}
		return;
	}
	std::set<std::string> p_nodes_copy = p_nodes;
	for (std::string node : p_nodes_copy)
	{
		std::set<std::string> new_current = current;
		new_current.insert(node);

		std::set<std::string> new_p_nodes;
		std::set_intersection(p_nodes.begin(), p_nodes.end(), connexions[node].begin(), connexions[node].end(),
							  std::inserter(new_p_nodes, new_p_nodes.begin()));

		std::set<std::string> new_excluded;
		std::set_intersection(excluded.begin(), excluded.end(), connexions[node].begin(), connexions[node].end(),
							  std::inserter(new_excluded, new_excluded.begin()));
		
		biggestNetwork(new_p_nodes, new_current, new_excluded, largest, connexions);
		p_nodes.erase(node);
		excluded.insert(node);
	}
}

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::string line;
	std::map<std::string, std::set<std::string>> connexions;
	while (getline(file, line))
	{
		std::string first = line.substr(0, 2);
		std::string second = line.substr(3, 2);
		connexions[first].insert(second);
		connexions[second].insert(first);
	}
	std::set<std::string> p_nodes, current, excluded, largest;
	for (auto& node : connexions)
	{
		p_nodes.insert(node.first);
	}
	biggestNetwork(p_nodes, current, excluded, largest, connexions);

	for (std::string node : largest)
	{
		std::cout << node << ',';
	}
}