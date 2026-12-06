#include <iostream>
#include <vector>
#include <cassert>

template <typename T>
class MaxHeap {
    std::vector<T> heap;


public:
    MaxHeap() = default;

    size_t parent(size_t i) const {
        return (i - 1) / 2;
    }

    size_t leftChild(size_t i) const {
        return 2 * i + 1;
    }

    size_t rightChild(size_t i) const {
        return 2 * i + 2;
    }

    void siftUp(size_t i) {
        while (i > 0 && heap[i] > heap[parent(i)])
        {
            std::swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }

    void siftDown(size_t i) {
        while (leftChild(i) < heap.size())
        {
            size_t max = leftChild(i);
            if (rightChild(i) < heap.size() && heap[rightChild(i)] > heap[max]) {
                max = rightChild(i);
            }

            if (heap[i] >= heap[max]) {
                break;
            }

            std::swap(heap[i], heap[max]);
            i = max;
        }
    }

    void push(const T& value) {
        heap.push_back(value);
        siftUp(heap.size() - 1);
    }

    void pop() {
        if (heap.empty()) {
            return;
        }

        heap[0] = heap.back();
        heap.pop_back();
        siftDown(0);
    }

    const T& top() const {
        return heap[0];
    }

    size_t size() const {
        return heap.size();
    }

    bool empty() const {
        return heap.empty();
    }

    void clear() {
        heap.clear();
    }

    static bool isHeap(const std::vector<T>& data) {
        for (size_t i = 0; i < data.size() / 2; i++) {
            size_t left = 2 * i + 1;
            size_t right = 2 * i + 2;

            if (data[left] > data[i]) {
                return false;
            }

            if (right < data.size() && data[right] > data[i]) {
                return false;
            }
        }

        return true;
    }

    MaxHeap(const std::vector<T>& data) {
        heap = data;

        for (size_t i = heap.size() / 2; i > 0; i--) {
            siftDown(i - 1);
        }
    }
};

void test_default_constructor() {
    MaxHeap<int> heap;

    assert(heap.empty());
    assert(heap.size() == 0);
}

void test_constructor() {
    MaxHeap<int> heap({4, 10, 3, 5, 1});

    assert(heap.size() == 5);
    assert(heap.top() == 10);

    MaxHeap<int> emptyHeap({});
    assert(emptyHeap.empty());

    MaxHeap<int> oneElement({7});
    assert(oneElement.top() == 7);

    MaxHeap<int> repeated({5, 5, 5, 5});
    assert(repeated.top() == 5);
}

void test_push() {
    MaxHeap<int> heap;

    heap.push(10);
    assert(heap.top() == 10);

    heap.push(30);
    assert(heap.top() == 30);

    heap.push(20);
    assert(heap.top() == 30);

    assert(heap.size() == 3);

    MaxHeap<int> repeated;
    repeated.push(5);
    repeated.push(5);
    assert(repeated.top() == 5);
    assert(repeated.size() == 2);
}

void test_pop() {
    MaxHeap<int> heap;

    heap.push(50);
    heap.push(30);
    heap.push(20);
    heap.push(10);
    heap.push(5);
    heap.pop();
    assert(heap.top() == 30);
    assert(heap.size() == 4);

    heap.pop();
    assert(heap.top() == 20);

    heap.pop();
    heap.pop();
    assert(heap.top() == 5);

    heap.pop();
    assert(heap.empty());

    heap.pop();
    assert(heap.empty());
}

void test_top() {
    MaxHeap<int> heap;

    heap.push(10);
    heap.push(40);
    heap.push(20);

    assert(heap.top() == 40);
    heap.pop();
    assert(heap.top() == 20);
}

void test_size() {
    MaxHeap<int> heap;

    assert(heap.size() == 0);

    heap.push(10);
    assert(heap.size() == 1);

    heap.push(20);
    assert(heap.size() == 2);

    heap.pop();
    assert(heap.size() == 1);
}

void test_empty() {
    MaxHeap<int> heap;

    assert(heap.empty());

    heap.push(10);
    assert(!heap.empty());

    heap.pop();
    assert(heap.empty());
}

void test_clear() {
    MaxHeap<int> heap;
    heap.push(10);
    heap.push(20);
    heap.push(30);

    heap.clear();

  
    assert(heap.empty());
    assert(heap.size() == 0);

    heap.clear();
    assert(heap.empty());
}

void test_isHeap() {
    std::vector<int> validHeap = {50, 30, 20, 10, 5};
    std::vector<int> invalidHeap = {10, 30, 20, 50, 5};

    assert(MaxHeap<int>::isHeap(validHeap));
    assert(!MaxHeap<int>::isHeap(invalidHeap));

    assert(MaxHeap<int>::isHeap({}));
    assert(MaxHeap<int>::isHeap({10}));
    assert(MaxHeap<int>::isHeap({10, 10, 10, 10}));

    assert(MaxHeap<int>::isHeap({100, 50}));
    assert(!MaxHeap<int>::isHeap({10, 20}));
}

int main() {
    test_default_constructor();
    test_constructor();
    test_push();
    test_pop();
    test_top();
    test_size();
    test_empty();
    test_clear();
    test_isHeap();

    std::cout << "All tets passed" << std::endl;


    return 0;
}
