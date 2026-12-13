#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <sys/types.h>
#include <vector>

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);


	ssize_t id = 2026;
	std::string line;
	while(getline(file, line))
	{
		line.erase(0, 6);
		std::cout << line << std::endl;
		size_t has_if = line.find("if");
		std::vector<std::string> operation, condition;
		std::stringstream ss(line);
		std::string tmp;
		for (int i = 0; i < 3; i++)
		{
			getline(ss, tmp, ' ');
			operation.push_back(tmp);
		}
		if (has_if != std::string::npos)	// if
		{
			getline(ss, tmp, ' ');
			for (int i = 0; i < 3; i++)
			{
				getline(ss, tmp, ' ');
				condition.push_back(tmp);
			}
		}
		else {
			condition.push_back("0");
			condition.push_back("<");
			condition.push_back("1");
		}

		if (operation[0] == "acc")
			operation[0] = std::to_string(id);
		else
			operation[2] = std::to_string(id);
		if (condition[0] == "acc")
			condition[0] = std::to_string(id);
		else if (condition[2] == "acc")
			condition[2] = std::to_string(id);
		
		ssize_t operand_1 = std::stoll(operation[0]), operand_2 = std::stoll(operation[2]);
		ssize_t condition_1 = std::stoll(condition[0]), condition_2 = std::stoll(condition[2]);
		bool cond = condition[1][0] == '<' ? (condition_1 < condition_2) : (condition_1 > condition_2);
		ssize_t result = operation[1][0] == '+' ? (operand_1 + operand_2) : (operand_1 - operand_2);
		if (cond)
		{
			id = result;
		}
		
	}
	std::cout << id << std::endl;
	return (1);
}