#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <cmath>

void printVector(std::vector<int> &vec)
{
	for (int i = 0; i < vec.size(); i++)
	{
		std::cout << vec[i] << " ";
	}
	std::cout << std::endl;
}

void adv(int combo, int* reg)
{
	int denominator = pow(2, combo);
	//std::cout << "denominator: " << denominator << std::endl;
	reg[0] = reg[0] / denominator;
}

void bxl(int combo, int* reg)
{
	//std::cout << combo << std::endl;
	//std::cout << reg[1] << std::endl;
	//std::cout << "reg[1] ^ combo: " << (reg[1] ^ combo) << std::endl;
	reg[1] = reg[1] ^ combo;
}

void bst(int* reg, int combo)
{
	//std::cout << "combo % 8: " << (combo % 8) << std::endl;
	reg[1] = combo % 8;
}

int jnz(int* reg, int combo, int instruction_ptr)
{
	if (reg[0] == 0)
		return instruction_ptr + 2;
	return combo;
}

void bxc(int* reg, int combo)
{
	//std::cout << "regB ^ regC: " << (reg[1] ^ reg[2]) << std::endl;
	reg[1] = reg[1] ^ reg[2];
}

void out(int combo)
{
	std::cout << combo % 8 << ',';
}

void bdv(int combo, int* reg)
{
	int denominator = pow(2, combo);
	//std::cout << "denominator: " << denominator << std::endl;
	reg[1] = reg[0] / denominator;
}

void cdv(int combo, int* reg)
{
	int denominator = pow(2, combo);
	//std::cout << "denominator: " << denominator << std::endl;
	reg[2] = reg[0] / denominator;
}

int combo_value(int opcode, int combo, int* reg)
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

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::string line;

	int reg[3];

	for (int i = 0; i < 3; i++)
	{
		std::istringstream sstream;
		int regval = 0;
		std::getline(file, line);
		sstream.str(line);
		sstream.ignore(12);
		sstream >> regval;
		reg[i] = regval;
	}
	std::getline(file, line);
	std::getline(file, line);
	line = line.substr(9, line.size() - 9);
	std::istringstream sstream;
	sstream.str(line);

	std::vector<int> instruction_list;
	while (true)
	{
		int instruction = -1;
		sstream >> instruction;
		if (instruction == -1)
			break;
		instruction_list.push_back(instruction);
		sstream.ignore(1);
	}

	for (int i = 0; i < instruction_list.size();)
	{
		int instruction = instruction_list[i];
		int combo = combo_value(instruction_list[i], instruction_list[i + 1], reg);

		//std::cout << instruction_list[i] << " " << instruction_list[i + 1] << " " << combo << std::endl;
		switch (instruction)
		{
			case 0:
				adv(combo, reg);
				//std::cout << reg[0] << std::endl;
				i += 2;
				break;
			case 1:
				bxl(combo, reg);
				//std::cout << reg[1] << std::endl;
				i += 2;
				break;
			case 2:
				bst(reg, combo);
				//std::cout << reg[1] << std::endl;
				i += 2;
				break;
			case 3:
				i = jnz(reg, combo, i);
				break;
			case 4:
				bxc(reg, combo);
				//std::cout << reg[1] << std::endl;
				i += 2;
				break;
			case 5:
				out(combo);
				i += 2;
				break;
			case 6:
				bdv(combo, reg);
				//std::cout << reg[1] << std::endl;
				i += 2;
				break;
			case 7:
				cdv(combo, reg);
				//std::cout << reg[2] << std::endl;
				i += 2;
				break;
		}
	}
	//std::cout << reg[1] << std::endl;
}