#include <iostream>
#include <vector>
#include <cassert>
#include <map>
#include <algorithm>

bool isIsomorphic(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) {
        return false;
    }

    std::map<char, char> map1;
    std::map<char, char> map2;

    for (int i = 0; i < s.size(); i++) {
        if (map1.find(s[i]) != map1.end() && map1[s[i]] != t[i]) {
            return false;
        }

        if (map2.find(t[i]) != map2.end() && map2[t[i]] != s[i]) 
        {
            return false;
        }

        map1[s[i]] = t[i];
        map2[t[i]] = s[i];
    }

    return true;
}

void test_isIsomorphic() {
    assert(isIsomorphic("egg", "add") == true);
    assert(isIsomorphic("foo", "bar") == false);
    assert(isIsomorphic("paper", "title") == true);
    assert(isIsomorphic("ab", "aa") == false);
    assert(isIsomorphic("", "") == true);
    assert(isIsomorphic("abc", "def") == true);
}

int main() {
    test_isIsomorphic();

    std::cout << "All tests passed" << std::endl;

    return 0;
}
