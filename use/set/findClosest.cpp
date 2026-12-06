#include <iostream>
#include <vector>
#include <cassert>
#include <set>

int findClosest(const std::set<int>& s, int target) {
    if (s.empty()) {
        return -1;
    }

    auto it = s.lower_bound(target);

    if (it == s.begin()) {
        return *it;
    }

    if (it == s.end()) {
        it--;
        return *it;
    }

    int right = *it;
    int left = *(--it);

    if (target - left <= right - target) {
        return left;
    }

    return right;
}


void test_findClosest() {
    std::set<int> s = { 1, 5, 10, 15, 20 };

    assert(findClosest(s, 12) == 10);
    assert(findClosest(s, 13) == 15);

    assert(findClosest(s, 1) == 1);
    assert(findClosest(s, 20) == 20);

    assert(findClosest(s, 0) == 1);
    assert(findClosest(s, 100) == 20);

    assert(findClosest(s, 7) == 5);

    assert(findClosest({ 4, 10 }, 7) == 4);

    assert(findClosest({ 8 }, 100) == 8);

    assert(findClosest({}, 10) == -1);
}

int main() {
    test_findClosest();

	  std::cout << "All tests passed" << std::endl;

    return 0;
}
