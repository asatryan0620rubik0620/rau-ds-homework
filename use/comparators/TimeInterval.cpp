#include <iostream>
#include <vector>
#include <cassert>
#include <set>
#include <algorithm>

class TimeInterval {
public:
    int start;
    int end;

    TimeInterval(int start, int end) {
        this->start = start;
        this->end = end;
    }

    bool operator<(const TimeInterval& other) const {
        return start < other.start;
    }
};

std::vector<TimeInterval> getNonOverlapingIntervals(
    const std::vector<TimeInterval>& intervals) {

    std::set<TimeInterval> sortedIntervals(
        intervals.begin(), intervals.end()
    );

    std::vector<TimeInterval> result;

    for (auto it = sortedIntervals.begin();
        it != sortedIntervals.end(); it++) {

        if (result.empty() || result.back().end <= it->start) {
            result.push_back(*it);
        }
    }

    return result;
}

void test_getNonOverlapingIntervals() {
    std::vector<TimeInterval> intervals = {
        TimeInterval(60, 120),
        TimeInterval(100, 180),
        TimeInterval(200, 240)
    };

    std::vector<TimeInterval> result =
        getNonOverlapingIntervals(intervals);

    assert(result.size() == 2);
    assert(result[0].start == 60 && result[0].end == 120);
    assert(result[1].start == 200 && result[1].end == 240);

    std::vector<TimeInterval> intervals2 = {
        TimeInterval(10, 20),
        TimeInterval(30, 40),
        TimeInterval(50, 60)
    };

    result = getNonOverlapingIntervals(intervals2);

    assert(result.size() == 3);

    std::vector<TimeInterval> intervals3 = {
        TimeInterval(10, 50),
        TimeInterval(20, 30),
        TimeInterval(35, 60)
    };

    result = getNonOverlapingIntervals(intervals3);

    assert(result.size() == 1);
    assert(result[0].start == 10 && result[0].end == 50);

    assert(getNonOverlapingIntervals({}).empty());

    std::vector<TimeInterval> intervals4 = {
        TimeInterval(10, 20),
        TimeInterval(20, 30)
    };

    result = getNonOverlapingIntervals(intervals4);

    assert(result.size() == 2);
}

int main() {
    test_getNonOverlapingIntervals();

    std::cout << "All tests passed" << std::endl;

    return 0;
}
