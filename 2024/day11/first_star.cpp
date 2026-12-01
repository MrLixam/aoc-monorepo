#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>

struct result
{
	size_t first;
	size_t second;
};

void print_vector(std::vector<size_t> &v)
{
	for(auto &i : v)
	{
		std::cout << i << " ";
	}
	std::cout << std::endl;
}

result split(size_t original)
{
	std::string str = std::to_string(original);
	std::string first = str.substr(0, str.length() / 2);
	std::string second = str.substr(str.length() / 2, str.length());
	return {std::stoul(first), std::stoul(second)};
}

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::string line;
	std::vector<size_t> numbers;
	getline(file, line);
	std::stringstream ss(line);
	std::string token;
	while (getline(ss, token, ' '))
		numbers.push_back(std::stoll(token));
	for (int i = 0; i < 25; i++)
	{
		std::vector<size_t> new_numbers;
		for (int j = 0; j < numbers.size(); j++)
		{
			if (numbers[j] == 0)
				new_numbers.push_back(1);
			else if (std::to_string(numbers[j]).length() % 2 == 0)
			{
				result splitted = split(numbers[j]);
				new_numbers.push_back(splitted.first);
				new_numbers.push_back(splitted.second);
			}
			else
			{
				new_numbers.push_back(numbers[j] * 2024);
			}
		}
		numbers = new_numbers;
	}
	std::cout << numbers.size() << std::endl;
}