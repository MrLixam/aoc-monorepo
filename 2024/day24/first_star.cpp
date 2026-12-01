#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <map>
#include <queue>
#include <cmath>

int main(void)
{
	std::ifstream file;
	file.open("input");
	std::map<std::string, bool> data;
	std::string line;
	while (getline(file, line))
	{
		if (line.empty())
			break;
		std::string pos = line.substr(0, line.find(':'));
		std::string value = line.substr(line.size() - 1, 1);
		data[pos] = value == "1";
	}
	std::queue<std::string> instructions;
	while (getline(file, line))
	{
		instructions.push(line);
	}
	while (!instructions.empty())
	{
		std::string instruction = instructions.front();
		instructions.pop();
		std::string operand1 = instruction.substr(0, instruction.find(" "));
		std::string operation = instruction.substr(operand1.size() + 1, instruction.find(" ", operand1.size() + 1) - operand1.size() - 1);
		std::string operand2 = instruction.substr(operand1.size() + operation.size() + 2, instruction.find(" ", operand1.size() + operation.size() + 2) - operand1.size() - operation.size() - 2);
		std::string result = instruction.substr(instruction.find("->") + 3);
		if (data.find(operand1) == data.end() || data.find(operand2) == data.end())
		{
			instructions.push(instruction);
			continue;
		}
		if (operation == "AND")
		{
			data[result] = data[operand1] & data[operand2];
		}
		else if (operation == "OR")
		{
			data[result] = data[operand1] | data[operand2];
		}
		else if (operation == "XOR")
		{
			data[result] = data[operand1] != data[operand2];
		}
	}
	std::vector<bool> result;
	for (auto it : data)
	{
		if (it.first[0] == 'z')
		{
			//std::cout << it.second;
			result.push_back(it.second);
		}
	}
	size_t result2 = 0;
	std::cout << result.size() << std::endl;
	for (size_t i = 0; i < result.size(); i++)
	{
		std::cout << result[i];
		if (result[i])
		{
			result2 += pow(2, i);
		}
	}
	std::cout << std::endl;
	std::cout << result2 << std::endl;
}