#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

int main(int argc, char **argv)
{
	std::ifstream file;

	file.open("input", std::fstream::in);

	std::string current;
	unsigned long long total = 0;

	while(getline(file, current, ','))
	{
		std::stringstream is(current);
		long long n, m;
		is >> n;
		is.ignore(1);
		is >> m;
		
		for (long long i = n; i <= m; i++)
		{
			std::string tmp = std::to_string(i);
			std::size_t length = tmp.length();

			if (tmp.length() % 2 != 0)
				continue;
			if (tmp.substr(0, length / 2) == tmp.substr(length / 2, length))
				total += i;
		}

	}
	std::cout << total << std::endl;
	return (0);
}

