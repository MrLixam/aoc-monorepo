#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include <algorithm>

typedef unsigned long long t_nbr;

bool compare(const std::pair<t_nbr, t_nbr> &a, const std::pair<t_nbr, t_nbr> &b)
{
	if (a.first != b.first)
		return (a.first < b.first);
	return (a.second < b.second);
}

int main(int argc, char **argv)
{
	std::ifstream file;
	
	file.open("input", std::fstream::in);

	std::string line;
	std::vector<std::pair<t_nbr,t_nbr>> ranges;

	while(true)
	{
		getline(file, line);
		if (line == "")
			break;
		
		std::stringstream is(line);

		t_nbr i, j;

		is >> i;
		is.ignore(1);
		is >> j;

		ranges.push_back(std::make_pair(i, j));
	}

	std::sort(ranges.begin(), ranges.end(), compare);

	// for (auto it = ranges.begin(); it != ranges.end(); it++)
	// {
	// 	std::cout << it->first << "-" << it->second << std::endl;
	// }
	std::vector<std::pair<t_nbr, t_nbr>> result;

	t_nbr current_start = ranges[0].first;
	t_nbr current_end = ranges[0].second;

	for (size_t i = 1; i < ranges.size(); i++)
	{
		t_nbr start = ranges[i].first;
		t_nbr end = ranges[i].second;

		if (start <= current_end)
		{
			if (end > current_end)
				current_end = end;
		}
		else
		{
			result.push_back(std::make_pair(current_start, current_end));
			current_start = start;
			current_end = end;
		}
	}
	result.push_back(std::make_pair(current_start, current_end));

	t_nbr total = 0;
	for (auto it = result.begin(); it != result.end(); it++)
	{
		std::cout << it->first << "-" << it->second << std::endl;
		total += it->second - it->first + 1;
	}
	std::cout << total << std::endl;
	return (0);
}

