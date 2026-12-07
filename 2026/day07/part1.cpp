#include <cstdio>
#include <iostream>
#include <ostream>
#include <string>
#include <fstream>
#include <sstream>
#include <typeindex>
#include <vector>
#include <unordered_map>
#include <optional>
#include <utility>
#include <queue>

enum type {AT, BETWEEN, FROM};

struct Location {
	type type;
	long long x = 0, y = 0;	//AT positions

	std::string from; //key to check for FROM
	long long dx = 0, dy = 0;
	
	std::string a, b;	//BETWEEN positions
	bool resolved = false;
};

type find_type(std::string instruction)
{
	if (instruction.find("at") != std::string::npos)
		return type::AT;
	if (instruction.find("between") != std::string::npos)
		return type::BETWEEN;
	return type::FROM;
}

std::pair<long long, long long> resolve(const std::string &name, std::unordered_map<std::string, std::vector<Location>> &locations)
{
	Location &loc = locations.at(name)[0];

	if (loc.resolved) return {loc.x, loc.y};

	switch (loc.type) {
		case type::FROM:
		{
			auto [bx, by] = resolve(loc.from, locations);
			loc.x = bx + loc.dx;
			loc.y = by + loc.dy;
			break;
		}
		case type::BETWEEN:
		{
			auto [ax, ay] = resolve(loc.a, locations);
			auto [bx, by] = resolve(loc.b, locations);
			
			loc.x = (ax + bx) / 2;
			loc.y = (ay + by) / 2;
			break;
		}
		default: break;
	}
	loc.resolved = true;
	return {loc.x, loc.y};
}

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line;
	std::vector<std::pair<std::string, std::string>> instructions;
	while(getline(file, line))
	{
		size_t split = line.find_first_of(' ');
		std::string key = line.substr(0, split);
		std::string definition = line.substr(split + 1);
		instructions.push_back({key, definition});
	}

	std::unordered_map<std::string, std::vector<Location>> parsed_locations;
	for (auto &instruction : instructions)
	{
		Location tmp;
		tmp.type = find_type(instruction.second);
		switch(tmp.type)
		{
			case type::AT:	//is at 11623,11221
			{
				std::string str = instruction.second;
				str.erase(0, 6);
				std::stringstream ss(str);
				size_t x, y;
				char comma;
				ss >> x >> comma >> y;
				tmp.x = x; tmp.y = y;
				tmp.resolved = true;
				break;
			}
			case type::BETWEEN:	//is between QNN and NQBBHW
			{
				std::string str = instruction.second;
				str.erase(0,11);
				std::stringstream ss(str);
				std::string a, b;
				getline(ss, a, ' ');
				ss.ignore(4);
				getline(ss, b);
				tmp.a = a; tmp.b = b;
				break;
			}
			case type::FROM: //is -162,-155 from HMDPF
			{
				std::string str = instruction.second;
				str.erase(0,3);
				std::stringstream ss(str);
				long long x = 0, y = 0;
				char comma;
				std::string from;
				ss >> x >> comma >> y;
				ss.ignore(6);
				getline(ss, from, ' ');
				tmp.from = from;
				tmp.dx = x; tmp.dy = y;
				break;
			}
		}
		parsed_locations[instruction.first].push_back(tmp);
	}
	auto [x, y] = resolve("HF", parsed_locations);
	std::cout << x << ',' << y << std::endl;
	return (1);
}