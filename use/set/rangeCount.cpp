#include <iostream>
#include <vector>
#include <cassert>
#include <set>

int rangeCount(const std::set<int>& s, int low, int high) {
    if (low > high) {
        return 0;
    }

	auto start = s.lower_bound(low);
	auto finish = s.upper_bound(high);

	int count = 0;

	while (start != finish)
	{
		count++;
		start++;
	}

	return count;
}

void test_rangeCount() {
    std::set<int> s = { 1, 3, 5, 7, 9, 11, 13, 15 };

    assert(rangeCount(s, 5, 11) == 4);
    assert(rangeCount(s, 1, 15) == 8);
    assert(rangeCount(s, 5, 5) == 1);
    assert(rangeCount(s, 6, 10) == 2);
    assert(rangeCount(s, 0, 2) == 1);
    assert(rangeCount(s, 20, 30) == 0);
    assert(rangeCount(s, 10, 5) == 0);

    assert(rangeCount({}, 1, 10) == 0);

    std::cout << "All tests passed" << std::endl;
}

int main() {
    test_rangeCount();

    return 0;
}
