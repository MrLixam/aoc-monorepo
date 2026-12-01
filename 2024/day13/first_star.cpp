#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <map>

/*
```
Button A: X+94, Y+34
Button B: X+22, Y+67
Prize: X=8400, Y=5400

Button A: X+26, Y+66
Button B: X+67, Y+21
Prize: X=12748, Y=12176

Button A: X+17, Y+86
Button B: X+84, Y+37
Prize: X=7870, Y=6450

Button A: X+69, Y+23
Button B: X+27, Y+71
Prize: X=18641, Y=10279

```
*/

int solve(std::pair<int, int> a, std::pair<int, int> b, std::pair<int, int> prize)
{
	for (int i = 100; i > 0; i--)
	{
		for (int j = 100; j > 0; j--)
		{
			if (a.first * j + b.first * i == prize.first && a.second * j + b.second * i == prize.second)
			{
				return (i + 3 * j);
			}
		}
	}
	return -1;
}

int main(void)
{
	std::ifstream file;
	file.open("input");
	std::vector<std::pair<int, int>> inputs_raw;
	std::vector<std::pair<int, int>> coordinates;

	std::string line;
	while (std::getline(file, line))
	{
		std::istringstream iss(line);
		std::string word;
		iss >> word;
		int i = 0;
		if (word == "Button")
		{
			iss >> word;
			iss >> word;

			std::pair<int, int> p;
			word = word.substr(2, word.size() - 3);
			p.first = std::stoi(word);
			iss >> word;
			word = word.substr(2, word.size() - 2);
			p.second = std::stoi(word);
			inputs_raw.push_back(p);
		}
		else if (word == "Prize:")
		{
			iss >> word;
			std::pair<int, int> p;
			word = word.substr(2, word.size() - 3);
			p.first = std::stoi(word);
			iss >> word;
			word = word.substr(2, word.size() - 2);
			p.second = std::stoi(word);
			coordinates.push_back(p);
		}
	}
	std::vector<std::pair<std::pair<int, int>, std::pair<int, int>>> inputs;
	for (int i = 0; i < inputs_raw.size(); i += 2)
	{
		inputs.push_back({inputs_raw[i], inputs_raw[i + 1]});
	}
	size_t result = 0;
	for (int i = 0; i < inputs.size(); i++)
	{
		size_t tmp = solve(inputs[i].first, inputs[i].second, coordinates[i]);
		if (tmp == -1)
		{
			std::cout << "No solution found for: " << inputs[i].first.first << " " << inputs[i].first.second << " " << inputs[i].second.first << " " << inputs[i].second.second << " " << coordinates[i].first << " " << coordinates[i].second << std::endl;
		}
		else
		{
			result += tmp;
		}
	}
	std::cout << "Result: " << result << std::endl;
	
}