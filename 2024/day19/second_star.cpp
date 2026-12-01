#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <unordered_map>


#define SIZE 5

struct TrieNode
{
	TrieNode* children[SIZE] = {nullptr, nullptr, nullptr, nullptr, nullptr};
	bool isEnd;
	TrieNode(): isEnd(false) {};
};

struct memo_hash
{
	size_t operator()(const std::pair<int, TrieNode*>& p) const
	{
		return std::hash<int>()(p.first) ^ std::hash<TrieNode*>()(p.second);
	}
};

using Memo = std::unordered_map<std::pair<int, TrieNode*>, size_t, memo_hash>;

int charIndex(char c)
{
	switch(c)
	{
		case 'w': return 0;
		case 'u': return 1;
		case 'b': return 2;
		case 'r': return 3;
		case 'g': return 4;
		default: return -1;
	}
}

void insertPattern(TrieNode* root, std::string pattern)
{
	TrieNode* current = root;
	for (char c : pattern)
	{
		int index = charIndex(c);
		if (index == -1)
		{
			std::cout << "Invalid character in pattern" << std::endl;
			return;
		}
		if (!current->children[index])
		{
			current->children[index] = new TrieNode();
		}
		current = current->children[index];
	}
	current->isEnd = true;
}

size_t getAllMatches(const std::string& word, size_t index, TrieNode* root, Memo& memo)
{
	if (index == word.size())
	{
		return 1;
	}

	std::pair<int, TrieNode*> key = {index, root};
	if (memo.find(key) != memo.end())
	{
		return memo[key];
	}

	size_t result = 0;
	TrieNode* current = root;
	for (size_t i = index; i < word.size(); i++)
	{
		int idx = charIndex(word[i]);
		if (idx == -1 || !current->children[idx])
		{
			break;
		}
		current = current->children[idx];
		if (current->isEnd)
		{
			result += getAllMatches(word, i + 1, root, memo);
		}
	}
	memo[key] = result;
	return result;
}

int main(void)
{
	std::ifstream file;
	file.open("input");

	std::string line;
	getline(file, line);
	std::istringstream sstream(line);
	std::string tmp;
	TrieNode* dict = new TrieNode();
	while (getline(sstream, tmp, ','))
	{
		insertPattern(dict, tmp);
		sstream.ignore(1);
	}
	getline(file, line);
	size_t result = 0;
	while (getline(file, line))
	{
		Memo memo;
		result += getAllMatches(line, 0, dict, memo);
	}
	std::cout << result << std::endl;
}