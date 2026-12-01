#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <cmath>
#include <chrono>

size_t count_digits(size_t number)
{
	if (number == 0)
		return 1;
	size_t length = 0;
	while (number > 0)
	{
		number /= 10;
		length++;
	}
	return length;
}

struct s_result
{
	size_t first;
	size_t second;
};

s_result split(size_t original, std::unordered_map<size_t, s_result>& unique_split, size_t length)
{
	size_t divide = pow(10, length / 2);
	size_t first = original / divide;
	size_t second = original % divide;
	unique_split[original] = {first, second};
	return {first, second};
}

int main(void)
{
	auto start = std::chrono::high_resolution_clock::now();

	std::ifstream file;
	file.open("input");

	std::string line;
	getline(file, line);
	std::stringstream sstream(line);
	size_t result = 0, num;
	std::unordered_map<size_t, size_t> unique_numbers;
	std::unordered_map<size_t, s_result> unique_split;

	while (sstream >> num)
		unique_numbers[num]++;
	for (int i = 0; i < 75; i++)
	{
		std::unordered_map<size_t, size_t> new_unique_numbers;
		for (auto &it : unique_numbers)
		{
			size_t number = it.first;
			size_t count = it.second;
			size_t digits = count_digits(number);
			if (number == 0)
				new_unique_numbers[1] += count;
			else if (digits % 2 == 0)
			{
				s_result splitted;
				if (unique_split.find(number) != unique_split.end())
					splitted = unique_split[number];
				else
					splitted = split(number, unique_split, digits);
				new_unique_numbers[splitted.first] += count;
				new_unique_numbers[splitted.second] += count;
			}
			else
				new_unique_numbers[it.first * 2024] += count;
		}
		std::swap(unique_numbers, new_unique_numbers);
	}
	for (auto &it : unique_numbers)
		result += it.second;
	std::cout << result << std::endl;

	auto end = std::chrono::high_resolution_clock::now();
	std::cout << "Execution time: " << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << "ms" << std::endl;
}