/*
    Permutations II (LeetCode 47)

    Given a collection of numbers, nums, that might contain duplicates, return all
    possible unique permutations in any order.

    A permutation uses every element of nums exactly once. Two permutations that
    give the same sequence of values count as one, even if equal values were
    swapped.

    Here the permutations are listed in ascending (lexicographic) order.

    Constraints:
        1 <= nums.length <= 8
        -10 <= nums[i] <= 10

    Input:  nums = [1, 1, 2]
    Output: [[1, 1, 2], [1, 2, 1], [2, 1, 1]]

    Input:  nums = [1, 2, 3]
    Output: [[1, 2, 3], [1, 3, 2], [2, 1, 3], [2, 3, 1], [3, 1, 2], [3, 2, 1]]
    Explanation: With no duplicates, all 3! = 6 orderings are unique.

    Input:  nums = [1]
    Output: [[1]]

    Input:  nums = [2, 2, 2]
    Output: [[2, 2, 2]]

    Input:  nums = [1, 1, 2, 2]
    Output: [[1, 1, 2, 2], [1, 2, 1, 2], [1, 2, 2, 1], [2, 1, 1, 2], [2, 1, 2, 1], [2, 2, 1, 1]]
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

// Prints the permutations as [[a, b], [b, a]]
void printPermutations(const vector<vector<int>>& perms) {
    cout << "[";
    for (int i = 0; i < (int)perms.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "[";
        for (int j = 0; j < (int)perms[i].size(); j++) {
            if (j > 0) cout << ", ";
            cout << perms[i][j];
        }
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    printPermutations(permuteUnique({1, 1, 2}));
    printPermutations(permuteUnique({1, 2, 3}));
    printPermutations(permuteUnique({1}));
    printPermutations(permuteUnique({2, 2, 2}));
    printPermutations(permuteUnique({1, 1, 2, 2}));
    return 0;
}
