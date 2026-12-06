#include <iostream>
#include <vector>
#include <cassert>
#include <map>
#include <algorithm>

int firstUniqueChar(const std::string& s) {
	std::map<char, int> frequency;

	for (int i = 0; i < s.size(); i++) {
		frequency[s[i]]++;
	}

	for (int i = 0; i < s.size(); i++) {
		if (frequency[s[i]] == 1) {
			return i;
		}
	}

	return -1;
}

void test_firstUniqueChar() {
	assert(firstUniqueChar("leetcode") == 0);
	assert(firstUniqueChar("loveleetcode") == 2);
	assert(firstUniqueChar("aabb") == -1);
	assert(firstUniqueChar("a") == 0);
	assert(firstUniqueChar("aabbc") == 4);
	assert(firstUniqueChar("") == -1);
}

int main() {
	test_firstUniqueChar();
	std::cout << "All tests passed" << std::endl;

	return 0;
}
