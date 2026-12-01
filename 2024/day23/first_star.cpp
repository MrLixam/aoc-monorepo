#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <map>
#include <set>
#include <tuple>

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
	std::set<std::set<std::string>> result;
	for (auto& key : connexions)
	{
		for (std::string value : key.second)
		{
			for (std::string value2 : connexions[value])
			{
				if (value2 != key.first && key.second.count(value2))
				{
					std::string first = key.first;
					std::string second = value;
					std::string third = value2;
					result.insert({ first, second, third });
				}
			}
		}
	}
	//print all the tuples
	for (auto& tuple : result)
	{
		for (std::string value : tuple)
		{
			std::cout << value << " ";
		}
		std::cout << std::endl;
	}

	size_t count = 0;
	for (auto& set : result)
	{
		for (std::string value : set)
		{
			if (value[0] == 't')
			{
				count++;
				break;
			}
		}
	}
	std::cout << count << std::endl;
}