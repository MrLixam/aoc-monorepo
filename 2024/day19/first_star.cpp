#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <map>

#define SIZE 5

struct TrieNode
{
	TrieNode* children[SIZE] = {nullptr, nullptr, nullptr, nullptr, nullptr};
	bool isEnd;
	TrieNode(): isEnd(false) {};
};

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

bool isWordBuildable(const std::string& word, TrieNode* root) {
    int n = (int)word.size();
    std::vector<bool> dp(n + 1, false);
    dp[0] = true; // Empty prefix can always be formed

    // For each dp position that is true, walk down the trie as far as possible.
    for (int i = 0; i < n; i++) {
        if (!dp[i]) continue; // If we can't form prefix up to i, skip
        TrieNode* current = root;
        for (int j = i; j < n; j++) {
            int idx = charIndex(word[j]);
            if (idx == -1 || !current->children[idx]) {
                // No path further in the trie
                break;
            }
            current = current->children[idx];
            if (current->isEnd) {
                dp[j + 1] = true; 
            }
        }
    }

    return dp[n];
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
		if (isWordBuildable(line, dict))
		{
			result++;
		}
	}
	std::cout << result << std::endl;
}