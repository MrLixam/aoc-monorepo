#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <map>

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line; //keeps the program

	const std::map<char, int> waypoints = {{'r', 0},{'o', 1},{'y', 2},{'g', 3},{'b', 4},{'v', 5}};
	getline(file, line);
	
	size_t total_distance = 0; //counting the total distance travelled
	char last_position = 'r';	//position inside string
	
	for (size_t i = 0; i < line.size(); i++)
	{
		char current = line[i];
		int local_distance = waypoints.at(current) - waypoints.at(last_position);
		if (local_distance <= 0) local_distance += 6;
		std::cout << "added" << local_distance << "to the total" << std::endl;
		total_distance += local_distance;
		last_position = current;
	}
	std::cout << total_distance << std::endl;
	return (1);
}