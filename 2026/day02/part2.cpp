#include <iostream>
#include <iterator>
#include <string>
#include <fstream>
#include <sstream>
#include <map>

int run_program (const std::map<char, int> &map, std::string &program)
{
	size_t total_distance = 0; //counting the total distance travelled
	char last_position = 'r';	//position inside string
	
	for (size_t i = 0; i < program.size(); i++)
	{
		char current = program[i];
		int local_distance = map.at(current) - map.at(last_position);
		if (local_distance <= 0) local_distance += 6;
		if (local_distance != 6)
			std::cout << "added " << local_distance << "to the total" << std::endl;
		total_distance += local_distance;
		last_position = current;
	}
	return total_distance;
}

std::string best_next_positions(char current)
{
	switch (current)
	{
		case 'r': return ("rvbgyo");
		case 'o': return ("orvbgy");
		case 'y': return ("yorvbg");
		case 'g': return ("gyorvb");
		case 'b': return ("bgyorv");
		case 'v': return ("vbgyor");
		default: return "";
	}
}

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line; //keeps the program

	std::map<char, int> waypoints = {{'r', 0},{'o', 1},{'y', 2},{'g', 3},{'b', 4},{'v', 5}};
	getline(file, line);
	char current = 'r';
	int which = 0;
	bool target_change = false;
	std::string best = best_next_positions(current);

	for (size_t i = 1; i < line.size() - 1; i++)
	{
		if (target_change)
		{
			which = 0;
			best = best_next_positions(current);
		}
		while (true)
		{
			auto it = line.find_first_of(best[which], i);
			if (it == line.npos)
			{
				target_change = true;
				if (which == 5)
					return 1;
				which++;
				continue;
			}
			else {
				char tmp = line[i];
				line[i] = line[it];
				line[it] = tmp;
				current = line[i];
				break;
			}
		}
	}
	std::cout << run_program(waypoints, line) << std::endl;
	return (1);
}