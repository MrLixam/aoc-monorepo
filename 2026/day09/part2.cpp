#include <bitset>
#include <cstddef>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <sys/types.h>
#include <utility>
#include <vector>
#include <map>

enum direction {NORTH, SOUTH, EAST, WEST};
std::vector<direction> dir_vec = {NORTH, SOUTH, EAST, WEST};

std::vector<std::pair<ssize_t, ssize_t>> delta = {
	{0, -1},
	{0, 1},
	{1, 0},
	{-1, 0}
};

// check if the neighbor at dir has a pipe that connects to cell
bool has_port_from(char piece, direction dir)
{
	switch (dir)
	{
		case direction::NORTH: return (piece == '|' || piece == 'F' || piece == '7' );
		case direction::SOUTH: return (piece == '|' || piece == 'L' || piece == 'J' );
		case direction::EAST: return (piece == '-' || piece == '7' || piece == 'J' );
		case direction::WEST: return (piece == '-' || piece == 'F' || piece == 'L' );
	}
}

// check if cell can connect to dir
bool has_port_to(char piece, direction dir)
{
	switch (dir)
	{
		case direction::NORTH: return (piece == '|' || piece == 'L' || piece == 'J' );
		case direction::SOUTH: return (piece == '|' || piece == '7' || piece == 'F' );
		case direction::EAST: return (piece == '-' || piece == 'F' || piece == 'L' );
		case direction::WEST: return (piece == '-' || piece == 'J' || piece == '7' );
	}
}

bool can_connect(std::vector<std::string> &map, ssize_t x, ssize_t y, direction neighbor, bool allow_damaged)
{
	auto [dx, dy] = delta[neighbor];
	ssize_t nx = x + dx, ny = y +dy;
	if (ny < 0 || ny >= map.size() || nx < 0 || nx >= map[ny].size())
		return false;

	if (allow_damaged && map[ny][nx] == '.')
		return true;
	
	return (has_port_from(map[ny][nx], neighbor));
}

constexpr size_t NUM_DIRS = 4;

char find_piece(std::bitset<NUM_DIRS> connectable)
{
	if (connectable[0] && connectable[1]) return '|';
	if (connectable[2] && connectable[3]) return '-';
	if (connectable[0] && connectable[2]) return 'L';
	if (connectable[1] && connectable[3]) return '7';
	if (connectable[0] && connectable[3]) return 'J';
	if (connectable[1] && connectable[2]) return 'F';
	return '.';
}

size_t get_loop_size(const std::vector<std::string> &map, size_t start_row, size_t start_col)
{
	ssize_t cur_row = start_row, cur_col = start_col;
	ssize_t prev_row = -1, prev_col = -1;
	size_t count = 0;

	while (true)
	{
		count++;
		bool moved = false;

		for (size_t dir = 0; dir < NUM_DIRS; dir++)
		{
			if (!has_port_to(map[cur_row][cur_col], dir_vec[dir]))
				continue;

			ssize_t ni = cur_row + delta[dir].second;
			ssize_t nj = cur_col + delta[dir].first;

			if (ni == prev_row && nj == prev_col)
				continue;

			if (ni < 0 || nj < 0 || (size_t)ni >= map.size() || (size_t)nj >= map[ni].size())
				return 0;

			if (map[ni][nj] == '.' || map[ni][nj] == '#')
				return 0;

			prev_row = cur_row;
			prev_col = cur_col;
			cur_row = ni;
			cur_col = nj;
			moved = true;
			break;
		}

		if (!moved)
			return 0;

		if (cur_row == (ssize_t)start_row && cur_col == (ssize_t)start_col)
			return count;
	}
}

bool has_premature_loop(const std::vector<std::string> &map, const std::vector<std::pair<size_t, size_t>> &changes, size_t total_playable)
{
	for (auto [row, col]: changes)
	{
		size_t loop_size = get_loop_size(map,row,col);
		if (loop_size != 0 && loop_size != total_playable)
			return true;
	}
	return false;
}

bool propagate(std::vector<std::string> &map, std::vector<std::pair<size_t, size_t>> &changes, size_t total_playable)
{
	bool change = true;

	while (change)
	{
		change = false;
		for (size_t i = 0; i < map.size(); i++)
		{
			for (size_t j = 0; j < map[i].size(); j++)
			{
				char cur = map[i][j];
				if (cur == '.')
				{
					std::bitset<NUM_DIRS> possible, forced;
					for (size_t dir = 0; dir < NUM_DIRS; dir++)
					{
						possible[dir] = can_connect(map, j, i, dir_vec[dir], true);
						forced[dir] = can_connect(map, j, i, dir_vec[dir], false);
					}
					if (possible.count() < 2 || forced.count() > 2)
						return false;

					if(possible.count() == 2)
					{
						map[i][j] = find_piece(possible);
						changes.push_back({i, j});
						change = true;
					}
					else if (forced.count() == 2)
					{
						map[i][j] = find_piece(forced);
						changes.push_back({i, j});
						change = true;
					}
				}
				else if (cur != '#')
				{
					for (size_t dir = 0; dir < NUM_DIRS; dir++)
					{
						bool wants = has_port_to(cur, dir_vec[dir]);
						if (wants && !can_connect(map, j, i, dir_vec[dir], true))
							return false;
						if (!wants && can_connect(map, j, i, dir_vec[dir], false))
							return false;
					}
				}
			}
		}
	}
	return !has_premature_loop(map, changes, total_playable);
}

bool is_single_loop(const std::vector<std::string> &map, size_t total_playable, size_t start_row, size_t start_col)
{
	std::vector<std::vector<bool>> visited(map.size(), std::vector<bool>(map[0].size(), false));
	size_t i = start_row, j = start_col;
	size_t total = 0;

	while (!visited[i][j])
	{
		visited[i][j] = true;
		total++;
		bool moved = false;
		for (size_t dir = 0; dir < NUM_DIRS; dir++)
		{
			if (has_port_to(map[i][j], dir_vec[dir]))
			{
				ssize_t ni = i + delta[dir].second;
				ssize_t nj = j + delta[dir].first;
				if (ni < 0 || nj < 0 || ni >= map.size() || nj >= map[0].size())
					continue;
				if (!visited[ni][nj])
				{
					i = ni;
					j = nj;
					moved = true;
					break;
				}
			}
		}
		if (!moved)
			break;
	}

	return total == total_playable;
}

const std::vector<char> ALL_PIECES = {'|', '-', 'L', '7', 'J', 'F'};

bool solve(std::vector<std::string> &map, size_t total_playable, size_t start_row, size_t start_col)
{
	std::vector<std::pair<size_t, size_t>> changes;
	if (!propagate(map, changes, total_playable))
	{
		for (auto [row, col]: changes)
			map[row][col] = '.';
		return false;
	}

	ssize_t target_row = -1, target_col = -1;
	for (size_t i = 0; i < map.size() && target_row == -1; i++) {
		for (size_t j = 0; j < map[i].size(); j++) {
			if (map[i][j] == '.') {
				target_row = i;
				target_col = j;
				break;
			}
		}
	}

	if (target_row == -1)
	{
		if (is_single_loop(map, total_playable, start_row, start_col))
			return true;
		for (auto [row, col]: changes)
			map[row][col] = '.';
		return false; 
	}

	for (char c: ALL_PIECES)
	{
		bool valid = true;
		for (size_t dir = 0; dir < NUM_DIRS; dir++)
		{
			bool has_connection = has_port_to(c, dir_vec[dir]);
			// neighbor must be able to accept connection if piece has one in this direction
			if (has_connection && !can_connect(map, target_col, target_row, dir_vec[dir], true))
			{
				// otherwise this means the piece is not valid
				valid = false;
				break;
			}
			// neighbor must not expect a connexion if the piece doesn't have one
			if (!has_connection && can_connect(map, target_col, target_row, dir_vec[dir], false))
			{
				// otherwise this means the piece is not valid
				valid = false;
				break;
			}
		}
		if (!valid)	//if the piece can't be a candidate we prune immediately
			continue;
		
		map[target_row][target_col] = c;
		if (solve(map, total_playable, start_row, start_col))
		{
			return true;
		}
		map[target_row][target_col] = '.';
	}
	for (auto [row, col]: changes)
	{
		map[row][col] = '.';
	}
	return false;
}

int main(int argc, char **argv)
{
	std::ifstream file;
	if (argc > 1)
		file.open(argv[1], std::ifstream::in);
	else
		file.open("input", std::ifstream::in);

	std::string line;
	std::vector<std::string> map;
	while(getline(file, line))
	{
		map.push_back(line);
	}

	size_t total_playable = 0, start_col = 0, start_row = 0;
	bool found_start = false;

	for (size_t i = 0; i < map.size(); i++)
	{
		for (size_t j = 0; j < map[i].size(); j++)
		{
			if (map[i][j] != '#')
			{
				total_playable++;
				if (!found_start)
				{
					found_start = true;
					start_row = i;
					start_col = j;
				}
			}
		}
	}

	solve(map, total_playable, start_row, start_col);

	for (auto &x: map)
		std::cout << x << '\n';

	size_t total = 0;
	std::map<char, size_t> base_cost = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};
	for (size_t i = 0; i < map.size(); i++)
	{
		for (size_t j = 0; j < map[i].size(); j++)
		{
			if (base_cost.find(map[i][j]) == base_cost.end())
				continue;
			total += (1 + i + (j * 1000)) * base_cost[map[i][j]];
		}
	}
	std::cout << total << std::endl;
	return (1);
}