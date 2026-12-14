/*
    Subsets II (LeetCode 90)

    Given an array that may contain duplicates, return all possible subsets
    without duplicate subsets.

    Input:  nums = [1, 2, 2]
    Output: [[], [1], [1, 2], [1, 2, 2], [2], [2, 2]]
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Every recursion node is a subset; skip equal values at the same level to avoid repeats
void findSubsets(int index, const vector<int>& nums, vector<int>& current, vector<vector<int>>& result) {
    result.push_back(current);

    for (int i = index; i < (int)nums.size(); i++) {
        if (i > index && nums[i] == nums[i - 1]) continue;

        current.push_back(nums[i]);
        findSubsets(i + 1, nums, current, result);
        current.pop_back();
    }
}

vector<vector<int>> subsetsWithDup(vector<int> nums) {
    sort(nums.begin(), nums.end());
    vector<vector<int>> result;
    vector<int> current;
    findSubsets(0, nums, current, result);
    return result;
}

int main() {
    for (auto& subset : subsetsWithDup({1, 2, 2})) {
        cout << "[ ";
        for (int x : subset) cout << x << " ";
        cout << "]" << endl;
    }
    return 0;
}
