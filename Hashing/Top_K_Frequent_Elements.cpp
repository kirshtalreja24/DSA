/*
    Top K Frequent Elements (LeetCode 347)

    Return the k most frequent elements. The answer can be in any order.

    Input:  nums = [1, 1, 1, 2, 2, 3], k = 2
    Output: [1, 2]
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// Count with a hash map, then bucket by frequency and read buckets from the highest: O(n)
vector<int> topKFrequent(const vector<int>& nums, int k) {
    unordered_map<int, int> freq;
    for (int x : nums) freq[x]++;

    vector<vector<int>> buckets(nums.size() + 1);
    for (auto& entry : freq) {
        buckets[entry.second].push_back(entry.first);
    }

    vector<int> result;
    for (int f = nums.size(); f >= 1 && (int)result.size() < k; f--) {
        for (int x : buckets[f]) {
            result.push_back(x);
            if ((int)result.size() == k) break;
        }
    }
    return result;
}

int main() {
    for (int x : topKFrequent({1, 1, 1, 2, 2, 3}, 2)) cout << x << " ";
    cout << endl;
    return 0;
}
