#include <iostream>
#include <vector>
#include <cassert>
#include <map>
#include <algorithm>
#include <string>

std::vector<std::vector<std::string>> groupAnagrams(
	const std::vector<std::string>& words) {
	std::map<std::string, std::vector<std::string>> groups;

	for (int i = 0; i < words.size(); i++) {
		std::string key = words[i];

		std::sort(key.begin(), key.end());
		groups[key].push_back(words[i]);
	}

	std::vector<std::vector<std::string>> result;

	for (auto it = groups.begin(); it != groups.end(); it++) {
		result.push_back(it->second);
	}

	return result;
}

void test_groupAnagrams() {
	std::vector<std::string> words = {
		"eat", "tea", "tan", "ate", "nat", "bat"
	};

	std::vector<std::vector<std::string>> result = groupAnagrams(words);

	assert(result.size() == 3);
	assert((result[0] == std::vector<std::string>{"bat"}));
	assert((result[2] == std::vector<std::string>{"tan", "nat"}));
	assert((result[1] == std::vector<std::string>{"eat", "tea", "ate"}));

	assert(groupAnagrams({}).empty());
}

int main() {
	test_groupAnagrams();

	std::cout << "All tests passed" << std::endl;

	return 0;
}
