#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <climits>

template <typename T>
void printVector(std::vector<T> vec)
{
	for (auto i : vec)
	{
		std::cout << i << '\n';
	}
	std::cout << std::endl;
}

struct KeyHash
{
	std::size_t operator()(const std::pair<int, int>& key) const
	{
		return std::hash<int>()(key.first) ^ (std::hash<int>()(key.second) << 1);
	}
};

int new_secret(int number)
{
	number = (number ^ (number << 6)) & 0xFFFFFF;
	number = (number ^ (number >> 5)) & 0xFFFFFF;
	number = (number ^ (number << 11)) & 0xFFFFFF;
	return number;
}

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::vector<std::vector<int>> numbers;
	std::string line;

	while (getline(file, line))
	{
		std::istringstream sstream(line);
		int number;
		sstream >> number;
		numbers.push_back({number});
	}
	size_t result = 0;
	for (int i = 0; i < numbers.size(); i++)
	{
		for (int j = 0; j < 2000; j++)
			numbers[i].push_back(new_secret(numbers[i][j]));
		result += numbers[i].back();
	}
	std::cout << result;
	for (int i = 0; i < numbers.size(); i++)
		for (int j = 0; j < numbers[i].size(); j++)
			numbers[i][j] = numbers[i][j] % 10;
	
	std::vector<std::vector<int>> monkey_price;
	for (int i = 0; i < numbers.size(); i++)
	{
		monkey_price.push_back({numbers[i][0]});
		for (int j = 1; j < numbers[i].size(); j++)
			monkey_price[i].push_back(numbers[i][j] - numbers[i][j - 1]);
	}

}