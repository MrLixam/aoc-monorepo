#include <cmath>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <chrono>

	/*
	- the size of the string at step i is defined as L(i) = len(seed) + (i * (i + 1)) / 2

	-  to find the letter at index n, if its smaller than the base size then its base[n]
	-  otherwise i need n <= L(i) and L(i - 1) < n, which defines in which "chunk" n stands (so in triangular numbers that would be the line n is in)

	-  now that we know which chunk n is in, we need its position inside said chunk, so we remove L(i - 1) to get the "local" index
	-  the window a chunk is writen from defined as [i, 2 * i - 1]
	-  the local coordinate is local = n - L(i -1)
	-  since the string is reversed each time, we use 2i - local as the global position str[n] was derived from
	-  expanding this gives q = 2i - (n - L(i - 1)), where str[q] == str[n]
	-  so q is always smaller than n
	-  recursing our function for q until the result is smaller than the base length gives us which character in the base maps to str[n]
*/

char char_at(size_t n, std::string &base)
{
	if (n <= base.size())
		return base[n - 1];
	size_t target = n - base.size();
	size_t steps = 0;

	double intermediate = (-1 + std::sqrt(1 + 8 * target)) / 2;

	steps = static_cast<size_t>(intermediate);
	while (steps > 0 && steps * (steps + 1) / 2 >= target)
		steps--;
	while (steps * (steps + 1) / 2 < target)
		steps++;

	size_t length_im1 = base.size() + (steps - 1) * steps / 2;

	return (char_at(steps * 2 - (n - length_im1), base));
}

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

	size_t final_size, tmp;
	ss.clear();
	ss.str(password_info[1]);
	ss.ignore(16);
	ss >> final_size;
	ss.clear();
	ss.str(password_info[2]);
	ss.ignore(17);
	ss >> tmp;
	final_size += + 100000000000000;

	auto start = std::chrono::steady_clock::now();
	std::string result;
	for (size_t i = 0; i < tmp; i++)
	{
		result += char_at(final_size + i, seed);
	}
	auto end = std::chrono::steady_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
	std::cout << result << std::endl;
	std::cout << "Took: " << duration.count() << " microseconds" << std::endl;
	return (1);
}