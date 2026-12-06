#include <iostream>
#include <vector>
#include <cassert>
#include <set>

std::vector<int> findMissingNumbers(const std::vector<int>& nums, int N) {
    std::set<int> missing;

    for (int i = 1; i <= N; i++) {
        missing.insert(i);
    }

    for (int num : nums) {
        missing.erase(num);
    }

    return std::vector<int>(missing.begin(), missing.end());
}

void test_findMissingNumbers() {
    assert(findMissingNumbers({ 1, 3, 5, 6 }, 6) == std::vector<int>({ 2, 4 }));

    assert(findMissingNumbers({ 1, 2, 3 }, 3).empty());

    assert(findMissingNumbers({}, 5) == std::vector<int>({ 1, 2, 3, 4, 5 }));

    assert(findMissingNumbers({ 2 }, 3) == std::vector<int>({ 1, 3 }));

    assert(findMissingNumbers({ 1, 3, 3, 5 }, 5) == std::vector<int>({ 2, 4 }));
}

int main() {
    test_findMissingNumbers();

    std::cout << "All tests passed" << std::endl;

    return 0;
}
