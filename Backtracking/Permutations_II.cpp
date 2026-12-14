/*
    Permutations II (LeetCode 47)

    Given an array that may contain duplicates, return all unique permutations.

    Input:  nums = [1, 1, 2]
    Output: [[1, 1, 2], [1, 2, 1], [2, 1, 1]]
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Sorted input: use an equal value only if its previous copy is already used in this permutation
void permute(const vector<int>& nums, vector<bool>& used, vector<int>& current, vector<vector<int>>& result) {
    if (current.size() == nums.size()) {
        result.push_back(current);
        return;
    }

    for (int i = 0; i < (int)nums.size(); i++) {
        if (used[i]) continue;
        if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) continue;

        used[i] = true;
        current.push_back(nums[i]);
        permute(nums, used, current, result);
        current.pop_back();
        used[i] = false;
    }
}

vector<vector<int>> permuteUnique(vector<int> nums) {
    sort(nums.begin(), nums.end());
    vector<vector<int>> result;
    vector<int> current;
    vector<bool> used(nums.size(), false);
    permute(nums, used, current, result);
    return result;
}

int main() {
    for (auto& p : permuteUnique({1, 1, 2})) {
        for (int x : p) cout << x << " ";
        cout << endl;
    }
    return 0;
}
