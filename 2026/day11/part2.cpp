#include <iostream>
#include <ostream>
#include <string>
#include <fstream>
#include <sstream>
#include <sys/types.h>
#include <vector>
#include <algorithm>

enum Mode {ADD, NEGATE};
enum Comp {GREATER, LOWER};

struct ParsedOperation
{
	Mode mode;
	ssize_t delta;
	Comp comp;
	bool has_comp = false;
	ssize_t threshold;
};

ParsedOperation parse_line(const std::string& line)
{
	ParsedOperation op;
	std::stringstream ss(line);
	ss.ignore(6);

	std::string token;
	ss >> token; //either acc or the constant;
	if (token == "acc")
	{
		op.mode = Mode::ADD;
		ss >> token >> op.delta;
	}
	else {
		op.delta = std::stoll(token);
		op.mode = Mode::NEGATE;
		ss >> token >> token;
	}

	if (ss >> token)
	{
		op.has_comp = true;
		ss >> token >> token >> op.threshold;
		op.comp = (token == "<") ? Comp::LOWER : Comp::GREATER;
	}

	return op;
}

struct Range {
	ssize_t low, high;
};

bool range_comp(const Range& x, const Range& y)
{
	return x.low < y.low;
}

void merge_range(std::vector<Range>& ranges)
{
	std::sort(ranges.begin(), ranges.end(), range_comp);

	std::vector<Range> merged;
	for (auto &range : ranges)
	{
		if (!merged.empty() && merged.back().high == range.low)
			merged.back().high = range.high;
		else
		 	merged.push_back(range);
	}
	ranges = merged;
}

std::vector<Range> solve(const std::vector<ParsedOperation> &ops, ssize_t target)
{
	std::vector<Range> candidates {{target, target + 1}};

	for (auto it = ops.rbegin(); it != ops.rend(); it++)
	{
		const auto& op = *it;
		std::vector<Range> next;

		for (const auto &range: candidates)
		{
			ssize_t pre_low, pre_high;
			if (op.mode == Mode::ADD)
			{
				pre_low  = range.low  - op.delta;
				pre_high = range.high - op.delta;
			}
			else
			{
				pre_low  = op.delta - range.high + 1;
				pre_high = op.delta - range.low  + 1;
			}

			if (!op.has_comp)
			{
				if (pre_low < pre_high)
					next.push_back({pre_low, pre_high});
				continue;
			}

			ssize_t true_low = pre_low, true_high = pre_high;
			ssize_t false_low = range.low, false_high = range.high;
			if (op.comp == Comp::GREATER)
			{
				true_low = std::max(true_low, op.threshold + 1);
				false_high = std::min(false_high, op.threshold + 1);
			}
			else
			{
				true_high = std::min(true_high, op.threshold);
				false_low = std::max(false_low, op.threshold);
			}
			if (true_low < true_high)
				next.push_back({true_low, true_high});

			if (false_low < false_high)
				next.push_back({false_low, false_high});
		}
		merge_range(next);
		candidates = std::move(next);
	}

	std::sort(candidates.begin(), candidates.end(), range_comp);
	return candidates;
}

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line;
	std::vector<ParsedOperation> ops;
	while(getline(file, line))
		ops.push_back(parse_line(line));
	std::vector<Range> candidates = solve(ops, 2026);
	
	size_t total = 0;
	for (auto &r: candidates)
		total += r.high - r.low;

	std::cout << total << std::endl;
	return (1);
}