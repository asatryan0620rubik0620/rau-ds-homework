#include <iostream>
#include <vector>
#include <cassert>
#include <map>
#include <algorithm>

std::vector<int> topKFrequent(const std::vector<int>& nums, int k) {
    std::map<int, int> frequency;

    for (int i = 0; i < nums.size(); i++) {
        frequency[nums[i]]++;
    }

    std::vector<int> result;

    while (k > 0 && !frequency.empty()) {
        int maxFreq = 0;
        int maxNum = 0;

        for (auto it = frequency.begin(); it != frequency.end(); it++) {
            if (it->second > maxFreq) {
                maxFreq = it->second;
                maxNum = it->first;
            }
        }

        result.push_back(maxNum);
        frequency.erase(maxNum);
        k--;
    }

    return result;
}

void test_topKFrequent() {
    assert((topKFrequent({ 1, 1, 1, 2, 2, 3 }, 2) == std::vector<int>{1, 2}));
    assert((topKFrequent({ 1, 1, 2, 2, 3, 3 }, 1) == std::vector<int>{1}));
    assert((topKFrequent({ 5, 5, 5 }, 1) == std::vector<int>{5}));
    assert(topKFrequent({}, 2).empty());
    assert(topKFrequent({ 1, 2, 3 }, 0).empty());
}

int main() {
    test_topKFrequent();
    std::cout << "All tests passed" << std::endl;
    return 0;
}
