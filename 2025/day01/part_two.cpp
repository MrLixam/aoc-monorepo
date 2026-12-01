#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <utility>

// std::pair<int, int> rotate(int input, int rotation, char direction)
// {
// 	std::pair<int, int> result;

// 	result.second = 0;
// 	result.first = 0;

// 	if (direction == 'L')
// 	{
// 		int tmp = input - rotation;
// 		while (tmp < 0)
// 		{
// 			result.second++;
// 			tmp += 100;
// 		}
// 		result.first = tmp;
// 		if (input == 0 && result.second != 0)
// 			result.second -= 1;
// 		return (result);
// 	}

// 	int tmp = input + rotation;
// 	while (tmp > 99)
// 	{
// 		result.second++;
// 		tmp -= 100;
// 	}
// 	result.first = tmp;
// 	if (input == 0 && result.second != 0)
// 		result.second -= 1;
// 	return (result);
// }

std::pair<int, int> rotate(int input, int rotation, char direction)
{
	int passes = 0;

	if (direction == 'L')
	{
		int first_hit;
		if (input == 0)
			first_hit = 100;
		else
			first_hit = input;
		if (rotation >= first_hit)
			passes = 1 + ((rotation - first_hit) / 100);
		
		int tmp = input - rotation; 
		int new_pos = (tmp % 100);

		if (new_pos < 0)
			new_pos += 100;
		return (std::make_pair(new_pos, passes));
	}
	int first_hit;
	if (input == 0)
		first_hit = 100;
	else
		first_hit = 100 - input;
	if (rotation >= first_hit)
		passes = 1 + ((rotation - first_hit) / 100);

	int new_pos = ((input + rotation) % 100);
	return (std::make_pair(new_pos, passes));
}

int main(void)
{
	std::ifstream file;

	file.open("input", std::ifstream::in);

	std::string current;
	int rotation = 50;
	int count = 0;

	while (getline(file, current))
	{

		std::cout << count << "; " << rotation << "; ";
		std::istringstream is(current);

		char direction;
		is.get(direction);

		int n;
		is >> n;

		std::cout << direction << "; " << n << "; ";

		std::pair<int, int> result = rotate(rotation, n, direction);
		rotation = result.first;
		count += result.second;
		std::cout << count << "; " << rotation << std::endl;
	}

	std::cout << count << std::endl;
	return (0);
}