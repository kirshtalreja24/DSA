/*
    Contains Duplicate (LeetCode 217) and Contains Duplicate II (LeetCode 219)

    I:  Return true if any value appears at least twice in the array.
        Input:  nums = [1, 2, 3, 1]          Output: true
        Input:  nums = [1, 2, 3, 4]          Output: false

    II: Return true if two equal values are at indices i and j with |i - j| <= k.
        Input:  nums = [1, 2, 3, 1], k = 3          Output: true
        Input:  nums = [1, 2, 3, 1, 2, 3], k = 2    Output: false
*/

#include <iostream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
using namespace std;

// A value already in the set means it is a duplicate: O(n)
bool containsDuplicate(const vector<int>& nums) {
    unordered_set<int> seen;
    for (int x : nums) {
        if (!seen.insert(x).second) return true;
    }
    return false;
}

// Remembers the last index of each value and checks the distance to the current index: O(n)
bool containsNearbyDuplicate(const vector<int>& nums, int k) {
    unordered_map<int, int> lastIndex;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (lastIndex.count(nums[i]) && i - lastIndex[nums[i]] <= k) return true;
        lastIndex[nums[i]] = i;
    }
    return false;
}

int main() {
    cout << boolalpha;
    cout << containsDuplicate({1, 2, 3, 1}) << endl;
    cout << containsDuplicate({1, 2, 3, 4}) << endl;
    cout << containsNearbyDuplicate({1, 2, 3, 1}, 3) << endl;
    cout << containsNearbyDuplicate({1, 2, 3, 1, 2, 3}, 2) << endl;
    return 0;
}
