#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <functional>
#include <map>
#include <chrono>

std::unordered_map<char, std::pair<int, int>> numpad = {
	
	{'1', {2, 0}},
	{'2', {2, 1}},
	{'3', {2, 2}},
	{'4', {1, 0}},
	{'5', {1, 1}},
	{'6', {1, 2}},
	{'7', {0, 0}},
	{'8', {0, 1}},
	{'9', {0, 2}},
	{'0', {3, 1}},
	{'A', {3, 2}}
};

std::unordered_map<char, std::pair<int, int>> dirpad = {
	
	{'^', {0, 1}},
	{'v', {1, 1}},
	{'>', {1, 2}},
	{'<', {1, 0}},
	{'A', {0, 2}}
};

bool is_valid_numpad(std::pair<int, int> pos)
{
	if (pos == std::make_pair(3, 0))
		return false;
	return (pos.first >= 0 && pos.first <= 3) && (pos.second >= 0 && pos.second <= 2);
}

bool is_valid_dirpad(std::pair<int, int> pos)
{
	if (pos == std::make_pair(0, 0))
		return false;
	return (pos.first >= 0 && pos.first <= 1) && (pos.second >= 0 && pos.second <= 2);
}

typedef std::unordered_map<char, std::pair<int, int>> pad;
typedef std::function<bool(std::pair<int, int>)> valid_func;

std::vector<std::string> generate_path(std::pair<int, int> start, std::pair<int, int> end, valid_func is_valid)
{
	if (!is_valid(start))
		return {};
	if (start == end)
		return {"A"};

	std::vector<std::string> paths;
	if (start.first < end.first)
	{
		std::vector<std::string> down = generate_path({start.first + 1, start.second}, end, is_valid);
		for (auto& path : down)
			paths.push_back("v" + path);
	}
	if (start.first > end.first)
	{
		std::vector<std::string> up = generate_path({start.first - 1, start.second}, end, is_valid);
		for (auto& path : up)
			paths.push_back("^" + path);
	}
	if (start.second < end.second)
	{
		std::vector<std::string> right = generate_path({start.first, start.second + 1}, end, is_valid);
		for (auto& path : right)
			paths.push_back(">" + path);
	}
	if (start.second > end.second)
	{
		std::vector<std::string> left = generate_path({start.first, start.second - 1}, end, is_valid);
		for (auto& path : left)
			paths.push_back("<" + path);
	}
	return paths;
}

int max_layer = 27;

std::map<std::pair<std::pair<char, char>, int>, long long> cache;
long long get_path(char start, char end, int layer)
{
	if (layer == max_layer - 1)
		return 1;
	
	std::pair<std::pair<char, char>, int> key = std::make_pair(std::make_pair(start, end), layer);
	if (cache.find(key) != cache.end())
		return cache[key];
	
	long long best = -1;
	std::vector<std::string> paths = (layer == 0 ? generate_path(numpad[start], numpad[end], is_valid_numpad) : generate_path(dirpad[start], dirpad[end], is_valid_dirpad));
	for (std::string path : paths)
	{
		long long len = 0;
		char current = 'A';
		for (char c : path)
		{
			len += get_path(current, c, layer + 1);
			current = c;
		}
		if (best == -1 || len < best)
			best = len;
	}
	cache[key] = best;
	return best;
}

int main(void)
{
	auto start = std::chrono::high_resolution_clock::now();
	std::ifstream file;
	file.open("input");

	std::vector<std::string> lines;
	std::vector<int> numbers;
	std::string line;
	while (std::getline(file, line))
	{
		lines.push_back(line);
		std::istringstream iss(line);
		int number;
		iss >> number;
		numbers.push_back(number);
	}

	long long result = 0;
	for (int i = 0; i < lines.size(); i++)
	{
		std::string code = lines[i];
		long long len = 0;
		char start = 'A';
		for (char end : code)
		{
			len += get_path(start, end, 0);
			start = end;
		}
		result += len * numbers[i];
	}
	std::cout << result << std::endl;
	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
	std::cout << "Execution took " << duration.count() << " milliseconds" << std::endl;
}