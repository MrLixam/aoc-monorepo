#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <z3++.h>

int main(int argc, char **argv)
{
	std::ifstream file("input", std::ifstream::in);
	
	std::string line;
	size_t total_presses_file = 0;
	while (std::getline(file, line))
	{
		/* Parsing line */

		std::istringstream is(line);
		std::string content;
		std::vector<int> target;
		std::vector<std::vector<size_t>> buttons;

		while(is >> content)
		{
			switch (content[0])
			{
				case ('['):
				{
					break;
				}
				case ('('):
				{
					std::vector<size_t> button;
					size_t button_value;
					std::stringstream ss(content);
					ss.ignore(1);
					while (ss >> button_value)
					{
						button.push_back(button_value);
						ss.ignore(1);
					}
					buttons.push_back(button);
					break;
				}
				case ('{'):
				{
					size_t joltage;
					std::stringstream ss(content);
					ss.ignore(1);
					while (ss >> joltage)
					{
						target.push_back(joltage);
						ss.ignore(1);
					}
					break;
				}
			}
		}


		/* Solver stuff */

		int target_size = target.size();
		int button_count = buttons.size();

		z3::context c;
		z3::optimize opt(c);

		// Get a variable to count presses for each button
		std::vector<z3::expr> button_vars;
		for (int i = 0; i < button_count; i++)
		{
			button_vars.push_back(c.int_const(("x_" + std::to_string(i)).c_str()));
			opt.add(button_vars[i] >= 0);
		}

		// For each target position, find all buttons that affect it and sum their presses to count to the target
		bool skip = false;
		for (int i = 0; i < target_size; i++)
		{
			z3::expr sum = c.int_val(0);
			bool any = false;

			for (int j = 0; j < button_count; j++)
			{
				for (const auto &btn_val : buttons[j])
				{
					if (btn_val == i)
					{
						sum = sum + button_vars[j];
						any = true;
					}
				}
			}

			// if no buttons affect this target and the target is anything other than 0, then no solution is possible
			if (!any)
			{
				if (target[i] != 0)
				{
					std::cout << "No solution found." << std::endl;
					skip = true;
					break;
				}
				continue;
			}

			// Constraint that the sum of all presses affecting this target equals the target value
			opt.add(sum == c.int_val(target[i]));
		}
		if (skip)
			continue;
		z3::expr total = c.int_val(0);
		// The total number of presses is the sum of all button presses
		for (int i = 0; i < button_count; i++)
		{
			total = total + button_vars[i];
		}

		// ask z3 to minimize the total presses
		opt.minimize(total);

		// if optimize finds a satisfiable solution, add it to the total presses for the file
		if (opt.check() == z3::sat)
		{
			z3::model m = opt.get_model();
			total_presses_file += m.eval(total).get_numeral_int();
		}
	}
	std::cout << "Total presses for file: " << total_presses_file << std::endl;
	return (0);
}

