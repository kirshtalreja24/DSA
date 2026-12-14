/*
    Top K Frequent Elements (LeetCode 347)

    Given an integer array nums and an integer k, return the k most frequent
    elements. The answer may be returned in any order; this program prints it
    from the highest frequency down, with equal frequencies in ascending order.

    Follow up: the algorithm's time complexity must be better than O(n log n),
    where n is the array's size.

    Constraints:
        1 <= nums.length <= 10^5
        -10^4 <= nums[i] <= 10^4
        k is in the range [1, the number of unique elements in the array].
        It is guaranteed that the answer is unique.

    Input:  nums = [1, 1, 1, 2, 2, 3], k = 2
    Output: [1, 2]

    Input:  nums = [1], k = 1
    Output: [1]

    Input:  nums = [1, 2, 1, 2, 1, 2, 3, 1, 3, 2], k = 2
    Output: [1, 2]
    Explanation: 1 and 2 both appear 4 times, 3 appears twice.

    Input:  nums = [-1, -1, -2, -2, -2, 5], k = 1
    Output: [-2]

    Input:  nums = [4, 4, 4, 4], k = 1
    Output: [4]

    Input:  nums = [5, 5, 5, 2, 2, 9], k = 2
    Output: [5, 2]
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

// Count with a hash map, then bucket by frequency and read buckets from the highest (ties sorted for a fixed order)
vector<int> topKFrequent(const vector<int>& nums, int k) {
    unordered_map<int, int> freq;
    for (int x : nums) freq[x]++;

    vector<vector<int>> buckets(nums.size() + 1);
    for (auto& entry : freq) {
        buckets[entry.second].push_back(entry.first);
    }

    vector<int> result;
    for (int f = nums.size(); f >= 1 && (int)result.size() < k; f--) {
        sort(buckets[f].begin(), buckets[f].end());
        for (int x : buckets[f]) {
            result.push_back(x);
            if ((int)result.size() == k) break;
        }
    }
    return result;
}

// Prints a vector as [a, b, c]
void printVector(const vector<int>& v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]" << endl;
}

int main() {
    printVector(topKFrequent({1, 1, 1, 2, 2, 3}, 2));
    printVector(topKFrequent({1}, 1));
    printVector(topKFrequent({1, 2, 1, 2, 1, 2, 3, 1, 3, 2}, 2));
    printVector(topKFrequent({-1, -1, -2, -2, -2, 5}, 1));
    printVector(topKFrequent({4, 4, 4, 4}, 1));
    printVector(topKFrequent({5, 5, 5, 2, 2, 9}, 2));
    return 0;
}
