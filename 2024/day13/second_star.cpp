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

long int solve(std::pair<size_t, size_t> a, std::pair<size_t, size_t> b, std::pair<size_t, size_t> prize)
{
	long int Ax = a.first, Ay = a.second;
	long int Bx = b.first, By = b.second;
	long int X = prize.first, Y = prize.second;

	long int det = (Ax * By) - (Bx * Ay);
	
	if (det == 0)
		return -1;
	
	long int m_num = Y * Ax - X * Ay;
	
	if (m_num % det != 0)
		return -1;
	
	long int m = m_num / det;
	
	long int n_num = X - Bx * m;

	if (n_num % Ax != 0)
		return -1;

	long int n = n_num / Ax;

	if (n < 0 || m < 0)
		return -1;

	return (m + (3 * n));
}

int main(void)
{
	std::ifstream file;
	file.open("input");
	std::vector<std::pair<size_t, size_t>> inputs_raw;
	std::vector<std::pair<size_t, size_t>> coordinates;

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

			std::pair<size_t, size_t> p;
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
			std::pair<size_t, size_t> p;
			word = word.substr(2, word.size() - 3);
			p.first = std::stoul(word) + 10000000000000;
			iss >> word;
			word = word.substr(2, word.size() - 2);
			p.second = std::stoul(word) + 10000000000000;
			coordinates.push_back(p);
		}
	}
	std::vector<std::pair<std::pair<size_t, size_t>, std::pair<size_t, size_t>>> inputs;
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