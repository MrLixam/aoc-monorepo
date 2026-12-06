#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

size_t find_shortest(std::string &input)
{
	size_t max = input.size();
	for (size_t i = 1; i < max; i++)
	{
		std::string repeating(i, '?'); // we get a string that is fully unconstrained that we specify going over the initial string
		bool valid = true;
		for (size_t j = 0; j < max && valid; j++)
		{
			char c = input[j];
			if (c == '?') continue;
			size_t constraint = j % i; // we get what position inside our made string maps to the input
			if (repeating[constraint] == '?')
				repeating[constraint] = c;
			else if (repeating[constraint] != c)
				valid = false;
		}
		if (valid)
			return i;
	}
	return max;
}

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line;
	size_t count = 0;
	while (getline(file, line))
	{
		count += find_shortest(line);
	}
	std::cout << count << std::endl;
	return (1);
}