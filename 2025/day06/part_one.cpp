#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

int main(int argc, char **argv)
{
	std::ifstream file;

	file.open("input", std::fstream::in);

	std::string line;
	std::vector<std::vector<size_t>> numbers;

	while(getline(file, line))
	{
		if (!isdigit(line[0]) && !isspace(line[0]))
			break;

		std::stringstream is(line);
		size_t x;
		std::vector<size_t> tmp_vec;
		while (is >> x)
		{
			tmp_vec.push_back(x);
		}
		if (numbers.empty())
			numbers.resize(tmp_vec.size());
		for (size_t i = 0; i < tmp_vec.size(); i++)
			numbers[i].push_back(tmp_vec[i]);
	}

	size_t total = 0;
	std::stringstream is(line);
	char op;
	for(size_t i = 0; i < numbers.size(); i++)
	{
		is >> op;
		switch(op)
		{
			case '*':
			{
				size_t result = numbers[i][0];
				for (size_t j = 1; j < numbers[i].size(); j++)
				{
					result *= numbers[i][j];
				}
				total += result;
				break;
			}
			case '+':
			{
				size_t result = numbers[i][0];
				for (size_t j = 1; j < numbers[i].size(); j++)
				{
					result += numbers[i][j];
				}
				total += result;
				break;
			}
			default:
				return 1;
		}
	}
	std::cout << total << std::endl;
	return (0);
}

