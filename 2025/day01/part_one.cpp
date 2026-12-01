#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

int rotate(int input, int rotation, char direction)
{
	if (direction == 'L')
	{
		int tmp = input - rotation;

		while (tmp < 0)
		{
			tmp += 100;
		}
		return (tmp);
	}

	int tmp = input + rotation;
	while (tmp > 99)
	{
		tmp -= 100;
	}
	return (tmp);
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
		std::cout << rotation << std::endl;
		std::istringstream is(current);

		char direction;
		is.get(direction);

		int n;
		is >> n;
		rotation = rotate(rotation, n, direction);
		if (rotation == 0)
			count++;
	}

	std::cout << count << std::endl;
	return (0);
}