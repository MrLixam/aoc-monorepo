#include <cmath>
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
#include <unordered_set>
#include <eigen3/Eigen/Dense>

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

std::pair<long long, long long> resolve(std::string &name, std::unordered_map<std::string, std::vector<Location>> &locations)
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

bool setKnown(const std::string& name, long long x, long long y, std::unordered_map<std::string, std::pair<long long, long long>> &known)
{
	if (known.count(name)) return false;
	known[name] = {x, y};
	return true;
}

bool propagate_constraint(std::unordered_map<std::string, std::pair<long long, long long>> &known, std::unordered_map<std::string, std::vector<Location>> &locations)
{
	bool has_change = false;
	for (auto &pairs : locations)
	{
		for ( auto& loc: pairs.second)
		{
			if (loc.type == type::AT)
			{
				if (setKnown(pairs.first, loc.x, loc.y, known))
					has_change = true;
			}
			else if (loc.type == type::FROM)
			{
				auto it_name = known.find(pairs.first);
				auto it_from = known.find(loc.from);
				if (it_from != known.end() && it_name == known.end())
				{
					if (setKnown(pairs.first, it_from->second.first + loc.dx,it_from->second.second + loc.dy ,known))
						has_change = true;
				}
				if (it_from == known.end() && it_name != known.end())
				{
					if (setKnown(loc.from, it_name->second.first - loc.dx,it_name->second.second - loc.dy ,known))
						has_change = true;
				}
			}
			else
			{
				auto it_name = known.find(pairs.first);
				auto it_a = known.find(loc.a);
				auto it_b = known.find(loc.b);
				bool know_name = it_name != known.end(), know_a = it_a != known.end(), know_b = it_b != known.end();
				if (!know_name && know_a && know_b)
				{
					if (setKnown(pairs.first, (it_a->second.first + it_b->second.first) / 2, (it_a->second.second + it_b->second.second) / 2, known))
						has_change = true;
				}
				else if (know_name && !know_a && know_b)
				{
					if (setKnown(loc.a, 2 * it_name->second.first - it_b->second.first, 2 * it_name->second.second - it_b->second.second, known))
						has_change = true;
				}
				else if (know_name && know_a && !know_b)
				{
					if (setKnown(loc.b, 2 * it_name->second.first - it_a->second.first, 2 * it_name->second.second - it_a->second.second, known))
						has_change = true;
				}
			}
		}
	}
	return has_change;
}

std::unordered_set<std::string>	get_components(std::string &start, std::unordered_map<std::string, std::vector<Location>> &locations)
{
	std::unordered_set<std::string> visited;
	std::queue<std::string> queue;

	queue.push(start);
	visited.insert(start);

	while (!queue.empty())
	{
		std::string current = queue.front();
		queue.pop();

		auto it = locations.find(current);
		if (it != locations.end())
		{
			for (auto &loc: it->second)
			{
				if (loc.type == type::FROM && visited.insert(loc.from).second)
					queue.push(loc.from);
				if (loc.type == type::BETWEEN)
				{
					if (visited.insert(loc.a).second)
						queue.push(loc.a);
					if (visited.insert(loc.b).second)
						queue.push(loc.b);
				}
			}
		}
		for (auto &pairs: locations)
		{
			for (auto &loc: pairs.second)
			{
				bool refs_current = (loc.from == current || loc.a == current || loc.b == current);
				if (refs_current && visited.insert(pairs.first).second)
					queue.push(pairs.first);
			}
		}
	}
	return visited;
}

using component_thing = std::unordered_set<std::string>;
using location_thing = std::unordered_map<std::string, std::vector<Location>>;
using known_thing = std::unordered_map<std::string, std::pair<long long, long long>>;

void solve_components(const component_thing &component, location_thing &locations, known_thing &known)
{
	std::unordered_map<std::string, int> index;
	int idx = 0;
	for (auto &name: component)	//map an index for every component to define one of the matrices dimensions?
		index[name] = idx++;

	std::vector<std::vector<double>> coefficient_rows;	//we fetch all coefficients to get the second dimension value for the matrix
	std::vector<double>	right_x, right_y;
	for (const std::string &name: component)
	{
		auto found = locations.find(name);
		if (found == locations.end())
			continue;
		for (const Location &loc: found->second)
		{
			std::vector<double> row(idx, 0.0);
			double row_right_x = 0.0;
			double row_right_y = 0.0;

			switch (loc.type)
			{
				case type::AT:	//simplest case we have point(x,y) directly
				{
					row[index[name]] = 1;
					row_right_x = loc.x;
					row_right_y = loc.y;
					break;
				}
				case type::FROM:	//point(x,y) = from(x,y) + (dx, dy) so point(x,y) - from(x,y) = (dx, dy)
				{
					row[index[name]] = 1;
					row[index[loc.from]] = -1;
					row_right_x = loc.dx;
					row_right_y = loc.dy;
					break;
				}
				case type::BETWEEN:	//2(name(x,y)) - a(x,y) - b() = 0, i'm not writing the whole equation it took like 6 lines for me to figure out
				{
					row[index[name]] = 2;
					row[index[loc.a]] -= 1;	//if for some reason we get X is between A and A, you need to have the correct coefficient 
					row[index[loc.b]] -= 1;
					break;
				}
			}
			coefficient_rows.push_back(row);
			right_x.push_back(row_right_x);
			right_y.push_back(row_right_y);
		}
	}
	int equation_number = coefficient_rows.size();
	Eigen::MatrixXd coefficient_matrix(equation_number, idx);
	Eigen::VectorXd x_target(equation_number);
	Eigen::VectorXd y_target(equation_number);

	for (int i = 0; i < equation_number; i++)
	{
		for (int j = 0; j < idx; j++)
			coefficient_matrix(i, j) = coefficient_rows[i][j];
		x_target(i) = right_x[i];
		y_target(i) = right_y[i];
	}

	Eigen::VectorXd solved_x = coefficient_matrix.colPivHouseholderQr().solve(x_target);
	Eigen::VectorXd solved_y = coefficient_matrix.colPivHouseholderQr().solve(y_target);

	for (const std::string &name: component)
	{
		if (known.count(name))
			continue;
		int col = index[name];
		known[name] = {std::llround(solved_x(col)), std::llround(solved_y(col))};
	}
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
				std::string a, b, useless;
				getline(ss, a, ' ');
				getline(ss, useless, ' ');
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
	std::unordered_map<std::string, std::pair<long long, long long>> known;
	std::string needed = "X";
	while (!known.count("X"))
	{
		propagate_constraint(known, parsed_locations);
		const auto &component = get_components(needed, parsed_locations);
		solve_components(component, parsed_locations, known);
	}
	const auto &x = known.find(needed);
	std::cout << x->second.first << ',' << x->second.second << std::endl; 
	return (1);
}