#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>

bool is_repeated_pattern(unsigned long long number)
{
	std::string num = std::to_string(number);
	int length = num.length();

	if (length < 2)
		return false;
	
	for (int len = 1; len <= length / 2; len++)
	{
		if (length % len != 0)
			continue;
		
		bool pattern = true;
		for (int i = len; i < length; i++)
		{
			if (num[i] != num[i % len])
			{
				pattern = false;
				break;
			}
		}
		if (pattern)
			return (true);
	}

	return (false);
}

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
			if (is_repeated_pattern(i))
				total += i;

	}
	std::cout << total << std::endl;
	return (0);
}

