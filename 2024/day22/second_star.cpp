#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <climits>
#include <tuple>
#include <map>

template <typename T>
void printVector(std::vector<T> vec)
{
	for (auto i : vec)
	{
		std::cout << i << '\n';
	}
	std::cout << std::endl;
}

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
	for (int i = 0; i < numbers.size(); i++)
		for (int j = 0; j < 2000; j++)
			numbers[i].push_back(new_secret(numbers[i][j]));
	
	for (int i = 0; i < numbers.size(); i++)
	{
		for (int j = 0; j < numbers[i].size(); j++)
			numbers[i][j] = numbers[i][j] % 10;
		numbers[i].insert(numbers[i].begin(), 0);
	}
	std::vector<std::map<std::tuple<int, int, int, int>, int>> diffs(numbers.size());
	
	for (int i = 0; i < numbers.size(); i++)
	{
		for (int j = 4; j < numbers[i].size(); j++)
		{
			auto current = std::make_tuple(numbers[i][j - 3] - numbers[i][j - 4], numbers[i][j - 2] - numbers[i][j - 3], numbers[i][j - 1] - numbers[i][j - 2], numbers[i][j] - numbers[i][j - 1]);
			if (!diffs[i].count(current))
			{
				diffs[i].insert(std::pair<std::tuple<int, int, int, int>, int>(current, numbers[i][j]));
			}
		}
	}
	std::map<std::tuple<int, int, int, int>, int> diff_final;
	for (auto diffmap : diffs)
	{
		for (auto diff : diffmap)
		{
			diff_final[diff.first] += diff.second;
		}
	}
	size_t max = 0;
	for (auto diff : diff_final)
	{
		if (diff.second > max)
		{
			max = diff.second;
		}
	}
	std::cout << max << std::endl;
}