#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

bool in_range(unsigned long long nbr, std::pair<unsigned long long, unsigned long long> &range)
{
	return (nbr >= range.first && nbr <= range.second);
}

int main(int argc, char **argv)
{
	std::ifstream file;
	
	file.open("input", std::fstream::in);

	std::string line;
	std::vector<std::pair<unsigned long long,unsigned long long>> ranges;

	while(true)
	{
		getline(file, line);
		if (line == "")
			break;
		
		std::stringstream is(line);

		unsigned long long i, j;

		is >> i;
		is.ignore(1);
		is >> j;

		ranges.push_back(std::make_pair(i, j));
	}

	size_t total = 0;
	while (getline(file, line))
	{
		unsigned long long nbr;
		std::stringstream is(line);

		is >> nbr;
		for (auto it = ranges.begin(); it != ranges.end(); it++)
		{
			if (in_range(nbr, *it))
			{
				total++;
				break;
			}
		}
	}
	std::cout << total << std::endl;
	return (0);
}

