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
					for (size_t i = 1; i < content.size() - 1; i++)
					{
						if (content[i] == '#')
							target.push_back(1);
						else if (content[i] == '.')
							target.push_back(0);
					}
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
					break;
				}
			}
		}
		int target_size = target.size();
		int button_count = buttons.size();

		z3::context c;
		z3::optimize opt(c);

		std::vector<z3::expr> button_vars;
		for (int i = 0; i < button_count; i++)
		{
			button_vars.push_back(c.int_const(("x_" + std::to_string(i)).c_str()));
			opt.add(button_vars[i] >= 0);
		}

		std::vector<z3::expr> target_vars;
		target_vars.reserve(target_size);

		for (int i = 0; i < target_size; i++)
		{
			target_vars.push_back(c.int_const(("t_" + std::to_string(i)).c_str()));
			opt.add(target_vars[i] >= 0);
		}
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
			// We add all presses to flip the position on or off, and contrain it to be equal to the target
			// this works because pressing a button twice is equivalent to not pressing it at all
			// so we get S mod 2 == target
			// which is equivalent to S = 2k + target
			// rearranging gives S - 2k = target
			opt.add(sum - 2 * target_vars[i] == target[i]);
		}
		if (skip)
			continue;
		z3::expr total = c.int_val(0);
		for (int i = 0; i < button_count; i++)
		{
			total = total + button_vars[i];
		}
		opt.minimize(total);

		if (opt.check() == z3::sat)
		{
			z3::model m = opt.get_model();
			total_presses_file += m.eval(total).get_numeral_int();
		}
	}
	std::cout << "Total presses for file: " << total_presses_file << std::endl;
	return (0);
}

