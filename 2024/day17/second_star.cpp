#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>

void printVector(std::vector<unsigned long> &vec)
{
	for (int i = 0; i < vec.size(); i++)
	{
		std::cout << vec[i];
	}
	std::cout << '\n';
}

std::vector<unsigned long> instruction_list;

unsigned long combo_value(int opcode, unsigned long combo, unsigned long* reg)
{
	if (opcode == 0 || opcode == 2 || opcode == 5 || opcode == 6 || opcode == 7 )
	{
		if (combo <= 3)
			return combo;
		else if (combo <= 6)
			return reg[combo - 4];
		else
			return -1;
	}
	else
		return combo;
}

std::vector<unsigned long> run_program(unsigned long* reg)
{
	std::vector<unsigned long> output_list;
	for (int i = 0; i < instruction_list.size();)
	{
		int instruction = instruction_list[i];
		unsigned long combo = combo_value(instruction_list[i], instruction_list[i + 1], reg);
		// std::cout << combo << std::endl;
		switch (instruction)
		{
			case 0:
				reg[0] = (reg[0] >> combo); break;
			case 1:
				reg[1] ^= combo; break;
			case 2:
				reg[1] = combo % 8; break;
			case 3:
				i = reg[0] == 0 ? i + 2 : combo - 2; break;
			case 4:
				reg[1] ^= reg[2]; break;
			case 5:
				output_list.push_back(combo % 8); break;
			case 6:
				reg[1] = (reg[0] >> combo); break;
			case 7:
				reg[2] = (reg[0] >> combo); break;
		}
		i += 2;
	}
	return output_list;
}

bool find_a_value(unsigned long a, int index, unsigned long* reg)
{
	for (int i = 0; i < 8; i++)
	{
		unsigned long nextA = (a << 3) + i;
		reg[0] = nextA;
		reg[1] = 0;
		reg[2] = 0;
		std::vector<unsigned long> output_list = run_program(reg);

		if (std::equal(instruction_list.begin() + index, instruction_list.end(), output_list.begin()))
		{
			if (index == 0)
			{
				std::cout << nextA << std::endl;
				return true;
			}
			if (find_a_value(nextA, index - 1, reg))
			{
				return true;
			}
		}
	}
	return false;
}

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::string line;

	unsigned long reg[3] = {0, 0, 0};

	//We don't care about the registers here, they will all start at 0, we only need instructions
	std::getline(file, line);
	std::getline(file, line);
	std::getline(file, line);
	std::getline(file, line);
	std::getline(file, line);
	line = line.substr(9, line.size() - 9);
	std::istringstream sstream;
	sstream.str(line);

	while (true)
	{
		int instruction = -1;
		sstream >> instruction;
		if (instruction == -1)
			break;
		instruction_list.push_back(instruction);
		sstream.ignore(1);
	}
	
	find_a_value(0, instruction_list.size() - 1, reg);
}