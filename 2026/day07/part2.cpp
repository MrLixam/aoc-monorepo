#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line;
	while(getline(file, line))
	{

	}
	return (1);
}