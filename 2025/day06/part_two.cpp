#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <vector>

int main(int argc, char **argv)
{
	std::ifstream file;

	file.open("input", std::fstream::in);

	std::string line;
	std::vector<std::string> num_array;

	while(getline(file, line))
	{
		if (!isdigit(line[0]) && !isspace(line[0]))
			break;
		num_array.push_back(line);
	}

	std::vector<std::vector<size_t>> numbers;

	size_t column = num_array[0].length() - 1;
	std::vector<size_t> tmp_vector;
	while (true)
	{
		bool found_num = false;
		std::string digit;
		for (short i = 0; i < num_array.size(); i ++)
		{
			if (isdigit(num_array[i][column]))
			{
				found_num = true;
				digit.push_back(num_array[i][column]);
			}
		}
		if (!found_num)
		{
			numbers.push_back(tmp_vector);
			tmp_vector.clear();
		}
		else
		{
			tmp_vector.push_back(std::stoul(digit));
			if (column == 0)
			{
				numbers.push_back(tmp_vector);
				break;
			}
		}
		column--;
	}

	std::reverse(numbers.begin(), numbers.end());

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

