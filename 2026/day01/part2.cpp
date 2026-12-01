#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <map>
#include <type_traits>
#include <vector>
#include <algorithm>

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);
	
	std::string line;
	std::map<std::string, int> count;

	while(getline(file, line))
	{
		count[line]++;
	}
	std::vector<std::pair<std::string, int>> vec(count.begin(), count.end());
	std::sort(vec.begin(), vec.end(), [](const auto& a, const auto& b) { return a.second < b.second;});
	for (auto it : vec)
	{
		std::cout << it.first << ": " << it.second << std::endl;
	}
	std::cout << std::stoi(vec[0].first) * std::stoi(vec[1].first) * std::stoi(vec[2].first) << std::endl;
	return (1);
}