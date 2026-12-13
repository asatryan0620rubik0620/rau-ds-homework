#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <cassert>

class Transaction {
public:
    std::string category;
    double amount;
    int timestamp;

    Transaction(std::string category, double amount, int timestamp)
        : category(category), amount(amount), timestamp(timestamp) {}

    bool operator<(const Transaction& other) const {
        if (category != other.category) return category < other.category;
        return timestamp < other.timestamp;
    }
};

class TransactionManager {
private:
    std::map<std::string, std::set<Transaction>> transactions;

public:
    void addTransaction(const Transaction& t) {
        transactions[t.category].insert(t);
    }

    double getTotalByCategory(const std::string& category) {
        double total = 0.0;
        auto it = transactions.find(category);

        if (it == transactions.end()) return 0.0;

        for (const Transaction& t : it->second) {
            total += t.amount;
        }

        return total;
    }

    double getTotalByCategoryInTimeRange(
        const std::string& category, int start, int end) {

        double total = 0.0;
        auto it = transactions.find(category);

        if (it == transactions.end() || start > end) return 0.0;

        for (const Transaction& t : it->second) {
            if (t.timestamp >= start && t.timestamp <= end) {
                total += t.amount;
            }
        }

        return total;
    }

    std::vector<std::string> getAllCategories() {
        std::vector<std::string> result;

        for (const auto& item : transactions) {
            result.push_back(item.first);
        }

        return result;
    }
};

void test_TransactionManager() {
    TransactionManager manager;

    manager.addTransaction(Transaction("Food", 50.0, 1000));
    manager.addTransaction(Transaction("Transport", 20.0, 1001));
    manager.addTransaction(Transaction("Food", 30.0, 1002));
    manager.addTransaction(Transaction("Food", 25.0, 1500));

    assert(manager.getTotalByCategory("Food") == 105.0);
    assert(manager.getTotalByCategory("Transport") == 20.0);
    assert(manager.getTotalByCategory("Shopping") == 0.0);

    assert(manager.getTotalByCategoryInTimeRange("Food", 1000, 1002) == 80.0);
    assert(manager.getTotalByCategoryInTimeRange("Food", 1000, 1000) == 50.0);
    assert(manager.getTotalByCategoryInTimeRange("Food", 1500, 1500) == 25.0);
    assert(manager.getTotalByCategoryInTimeRange("Food", 2000, 3000) == 0.0);
    assert(manager.getTotalByCategoryInTimeRange("Shopping", 1000, 2000) == 0.0);
    assert(manager.getTotalByCategoryInTimeRange("Food", 2000, 1000) == 0.0);

    std::vector<std::string> categories = manager.getAllCategories();

    assert(categories.size() == 2);
    assert(categories[0] == "Food");
    assert(categories[1] == "Transport");

    TransactionManager emptyManager;

    assert(emptyManager.getTotalByCategory("Food") == 0.0);
    assert(emptyManager.getAllCategories().empty());
}

int main() {
    test_TransactionManager();
    std::cout << "All tests passed" << std::endl;
    return 0;
}
