/*
    Contains Duplicate (LeetCode 217) and Contains Duplicate II (LeetCode 219)

    I:  Given an integer array nums, return true if any value appears at least
        twice in the array, and return false if every element is distinct.

        Constraints:
            1 <= nums.length <= 10^5
            -10^9 <= nums[i] <= 10^9

        Input:  nums = [1, 2, 3, 1]          Output: true
        Explanation: the value 1 appears at indices 0 and 3.

        Input:  nums = [1, 2, 3, 4]          Output: false
        Explanation: all elements are distinct.

        Input:  nums = [7]                   Output: false
        Explanation: a single element cannot have a duplicate.

    II: Given an integer array nums and an integer k, return true if there are
        two distinct indices i and j in the array such that nums[i] == nums[j]
        and abs(i - j) <= k. Otherwise return false.

        Constraints:
            1 <= nums.length <= 10^5
            -10^9 <= nums[i] <= 10^9
            0 <= k <= 10^5

        Input:  nums = [1, 2, 3, 1], k = 3          Output: true
        Explanation: nums[0] == nums[3] and 3 - 0 = 3 <= 3.

        Input:  nums = [1, 2, 3, 1, 2, 3], k = 2    Output: false
        Explanation: every pair of equal values is 3 indices apart.

        Input:  nums = [1, 1], k = 0                Output: false
        Explanation: with k = 0 the indices would have to be equal, which is not allowed.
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
    cout << containsDuplicate({7}) << endl;
    cout << containsNearbyDuplicate({1, 2, 3, 1}, 3) << endl;
    cout << containsNearbyDuplicate({1, 2, 3, 1, 2, 3}, 2) << endl;
    cout << containsNearbyDuplicate({1, 1}, 0) << endl;
    return 0;
}
