#include <cstdio>
#include <iostream>
#include <iterator>
#include <string>
#include <fstream>
#include <sstream>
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
	std::vector<std::string> password_info;
	while(getline(file, line))
	{
		password_info.push_back(line);
	}
	std::stringstream ss(password_info[0]);
	std::string seed;
	ss.ignore(6);
	getline(ss, seed);

	size_t seed_size, tmp;
	ss.clear();
	ss.str(password_info[1]);
	ss.ignore(16);
	ss >> seed_size;
	ss.clear();
	ss.str(password_info[2]);
	ss.ignore(17);
	ss >> tmp;
	seed_size += tmp;

	// std::cout << seed_size;

	size_t index = 0, size = 1;
	while (seed.size() < seed_size)
	{
		std::string sub = seed.substr(index, size);
		std::reverse(sub.begin(), sub.end());
		seed += sub;
		index++;
		size++;
		std::cout << sub << '\n';
	}
	std::cout << seed.substr(seed_size - tmp - 1, tmp) << std::endl;
	return (1);
}