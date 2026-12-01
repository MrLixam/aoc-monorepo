#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#define NUMBER_SIZE 12

int main(int argc, char **argv)
{
	std::ifstream file;
	file.open("input", std::fstream::in);

	unsigned long long total = 0;
	std::string line;
	while (getline(file, line))
	{
		if (line.length() == 0)
			continue;
		
		std::string number;
		int last_position = -1;
		for (int i = NUMBER_SIZE - 1; i >= 0; i--)
		{
			int saved_pos = last_position + 1;
			for (int j = last_position + 1; j < line.length() - i; j++)
			{
				if (line[saved_pos] == '9')
				break;
			
				if (line[j] > line[saved_pos])
					saved_pos = j;
			}
			number.push_back(line[saved_pos]);
			last_position = saved_pos;
		}
		// std::cout << number << std::endl;
		total += std::stoll(number);
	}
	std::cout << total << std::endl;
}