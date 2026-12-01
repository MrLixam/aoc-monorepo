#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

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
		int first = 0, second = 0;

		for (int i = 0; i < line.length() - 1; i++)
		{
			if (line[first] == '9')
				break;
			
			if (line[i] > line[first])
				first = i;
		}
		second = first + 1;
		for (int i = first + 1; i < line.length(); i++)
		{
			if (line[second] == '9')
				break;
			
			if (line[i] > line[second])
				second = i;
		}

		int n = line[first] - 48, m = line[second] - 48;
		total += n * 10 + m;

		std::cout << total << std::endl;
	}
}

