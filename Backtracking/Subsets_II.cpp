/*
    Subsets II (LeetCode 90)

    Given an integer array nums that may contain duplicates, return all possible
    subsets (the power set). The solution set must not contain duplicate subsets.
    Return the solution in any order.

    A subset may take any number of elements from nums, including none (the empty
    subset) and all of them. Two subsets that contain the same values the same
    number of times count as one.

    Here each subset is listed in ascending order, and the subsets themselves are
    listed in ascending (lexicographic) order.

    Constraints:
        1 <= nums.length <= 10
        -10 <= nums[i] <= 10

    Input:  nums = [1, 2, 2]
    Output: [[], [1], [1, 2], [1, 2, 2], [2], [2, 2]]

    Input:  nums = [0]
    Output: [[], [0]]

    Input:  nums = [2, 2, 2]
    Output: [[], [2], [2, 2], [2, 2, 2]]
    Explanation: Only the number of 2s taken matters, so there are 4 subsets.

    Input:  nums = [4, 4, 1]
    Output: [[], [1], [1, 4], [1, 4, 4], [4], [4, 4]]

    Input:  nums = [1, 2, 3]
    Output: [[], [1], [1, 2], [1, 2, 3], [1, 3], [2], [2, 3], [3]]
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

// Prints the subsets as [[], [a], [a, b]]
void printSubsets(const vector<vector<int>>& subsets) {
    cout << "[";
    for (int i = 0; i < (int)subsets.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "[";
        for (int j = 0; j < (int)subsets[i].size(); j++) {
            if (j > 0) cout << ", ";
            cout << subsets[i][j];
        }
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    printSubsets(subsetsWithDup({1, 2, 2}));
    printSubsets(subsetsWithDup({0}));
    printSubsets(subsetsWithDup({2, 2, 2}));
    printSubsets(subsetsWithDup({4, 4, 1}));
    printSubsets(subsetsWithDup({1, 2, 3}));
    return 0;
}
