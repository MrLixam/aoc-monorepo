#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <cmath>
#include <vector>
#include <chrono>

size_t count_digits(size_t number)
{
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

std::pair<size_t, size_t> split(size_t original, size_t length)
{
	size_t divide = pow(10, length / 2);
	size_t first = original / divide;
	size_t second = original % divide;
	return {first, second};
}

size_t blink(size_t number, int blinks, std::unordered_map<int, size_t> &unique_value)
{
	if (blinks == 0)
		return 1;
	if (unique_value.find(((75 - blinks) * 7500) + number) != unique_value.end())
		return (unique_value[((75 - blinks) * 7500) + number]);
	
	size_t result = 0;
	size_t digits = count_digits(number);
	if (number == 0)
		result += blink(1, blinks - 1, unique_value);
	else if (digits % 2 == 0)
	{
		std::pair<size_t, size_t> result_pair;
		result_pair = split(number, digits);
		result += blink(result_pair.first, blinks - 1, unique_value);
		result += blink(result_pair.second, blinks - 1, unique_value);
	}
	else
		result += blink(number * 2024, blinks - 1, unique_value);
	unique_value[((75 - blinks) * 7500) + number] = result;
	return (result);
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
	std::unordered_map<int, size_t> unique_value;
	std::vector<size_t> vectorvalue;

	unique_value.reserve(10000);
	while (sstream >> num)
		vectorvalue.push_back(num);
	for (auto& it : vectorvalue)
	{
		result += blink (it, 75, unique_value);
	}
	std::cout << result << std::endl;

	auto end = std::chrono::high_resolution_clock::now();
	std::cout << "Execution time: " << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << "ms" << std::endl;
}