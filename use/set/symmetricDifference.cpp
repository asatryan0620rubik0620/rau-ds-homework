#include <iostream>
#include <vector>
#include <cassert>
#include <set>
#include <algorithm>

std::vector<int> symmetricDifference(const std::vector<int>& arr1,
	const std::vector<int>& arr2) {
	std::set<int> set1(arr1.begin(), arr1.end());
	std::set<int> set2(arr2.begin(), arr2.end());

	std::vector<int> result;

	for (int num : set1) {
		if (set2.find(num) == set2.end()) {
			result.push_back(num);
		}
	}

	for (int num : set2) {
		if (set1.find(num) == set1.end()) {
			result.push_back(num);
		}
	}

	std::sort(result.begin(), result.end());

	return result;
}

void test_symmetricDifference() {
	std::vector<int> arr1 = { 1, 2, 3, 4 };
	std::vector<int> arr2 = { 3, 4, 5, 6 };

	assert((symmetricDifference(arr1, arr2) == std::vector<int>{1, 2, 5, 6}));

	assert((symmetricDifference({ 1, 2, 3 }, { 2, 3, 4 }) == std::vector<int>{1, 4}));

	assert((symmetricDifference({ 1, 2 }, { 1, 2 }) == std::vector<int>{}));

	assert((symmetricDifference({}, { 1, 2 }) == std::vector<int>{1, 2}));

	assert((symmetricDifference({}, {}) == std::vector<int>{}));

	assert((symmetricDifference({ 5, 5, 3 }, { 3, 7, 7 }) == std::vector<int>{5, 7}));

	std::cout << "All tests passed" << std::endl;
}

int main() {
	test_symmetricDifference();

	return 0;
}
