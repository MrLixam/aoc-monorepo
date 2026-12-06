#include <ios>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <vector>
#include <queue>

enum class kind {APPEND, MULT, DIV, REPL, OCT, BKSP};

struct button {
	kind button_type;
	std::string a, b;
};

std::vector<button> parse_buttons(std::string entry)
{
	std::istringstream iss(entry);
	std::string token;
	std::vector<button> button_list;

	while (getline(iss, token, ' '))
	{
		token.erase(0, 1);
		token.erase(token.size() -1, 1);
		if (token == "oct")
		{
			button_list.push_back({kind::OCT, "", ""});
			continue;
		}
		if (token == "bksp")
		{
			button_list.push_back({kind::BKSP, "", ""});
			continue;
		}

		switch (token[0])
		{
			case '*':
				token.erase(0,1);
				button_list.push_back({kind::MULT, token, ""});
				break;
			case '/':
				token.erase(0, 1);
				button_list.push_back({kind::DIV, token, ""});
				break;
			default:
				size_t arrow = token.find("->");
				if (arrow != std::string::npos)
					button_list.push_back({kind::REPL, token.substr(0, arrow), token.substr(arrow + 2)});
				else
					button_list.push_back({kind::APPEND, token, ""});
		}
	}
	return button_list;
}

void applyButton(std::string &value, const button &btn)
{
	switch (btn.button_type)
	{
		case kind::APPEND:
		{
			if (value == "0")
			{
				value = btn.a;
				break;
			}
			value += btn.a;
			break;
		}
		case kind::MULT:
		{
			size_t litteral = std::stoll(value);
			size_t button = std::stoll(btn.a);
			std::stringstream stream;
			stream << litteral * button;
			value = stream.str();
			break;
		}
		case kind::DIV:
		{
			size_t litteral = std::stoll(value);
			size_t button = std::stoll(btn.a);
			std::stringstream stream;
			stream << litteral / button;
			value = stream.str();
			break;
		}
		case kind::REPL:
		{
			std::string result;
			size_t pos = 0;
			while (pos < value.size())
			{
				if (value.compare(pos, btn.a.size(), btn.a) == 0)
				{
					result += btn.b;
					pos+= btn.a.size();		
				}
				else {
					result.push_back(value[pos]);
					pos++;
				}
			}
			value = result;
			break;
		}
		case kind::OCT:
		{
			if (value == "0")
				break;
			std::ostringstream oss;
			oss << std::oct << std::stoll(value);
			value = oss.str();
			break;
		}
		case kind::BKSP:
		{
			if (value.size() <= 1)
				value = "0";
			else
				value.erase(value.size() -1);
			break;
		}
	}
}

size_t reachable_total(const std::string &start, const std::vector<button> &buttons, size_t max_digits)
{
	std::unordered_set<std::string> visited;
	std::queue<std::string> front;

	visited.insert(start);
	front.push(start);

	while (!front.empty())
	{
		std::string current = front.front();
		front.pop();

		for (const button &btn: buttons)
		{
			std::string next = current;
			applyButton(next, btn);

			if (next.size() > max_digits)
				continue;
			if (visited.find(next) == visited.end())
			{
				visited.insert(next);
				front.push(next);
			}
		}
	}

	size_t total = 0;
	for (const std::string &val: visited)
	{
		// std::cout << val << std::endl;
		total += std::stoll(val);
	}
	return total;
}


int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line;
	getline(file, line);

	std::vector<button> vec = parse_buttons(line);
	// for (auto button: vec)
	// {
	// 	std::cout << static_cast<int>(button.button_type) << " " << button.a << " " << button.b << std::endl;
	// }

	std::cout << reachable_total("0", vec, 4);

	return (1);
}