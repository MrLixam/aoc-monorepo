#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>

bool check_square(std::vector<std::string> &array, size_t height, size_t first, size_t second)
{
	size_t side_length = second - first;

	//std::cout << "testing for indices " << first << " " << second << " at height " << height << std::endl;
	if (height + side_length >= array.size())
		return false;
	if (array[height + side_length][first] == '#' && array[height + side_length][second] == '#')
		return true;
	return false;
}

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line;
	std::vector<std::string> array;

	while(getline(file, line))
	{
		array.push_back(line);
	}
	size_t total = 0;

	size_t tmp = 0;
	for (auto it : array)
	{
		size_t current = current = it.find_first_of('#');
		size_t next;
		while (true)
		{
			if (current >= it.size() - 1 || current == std::string::npos)
				break;
			next = current;
			while (true)
			{
				// std::cout << current + 1 << std::endl;
				next = it.find_first_of('#', next + 1);
				if (next == std::string::npos)
					break;
				if (check_square(array, tmp, current, next))
					total++;
			}
			current = it.find_first_of('#', current + 1);
		}
		tmp++;
	}

	std::cout << total << std::endl;
	return (1);
}