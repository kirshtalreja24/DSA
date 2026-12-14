/*
    3Sum (LeetCode 15)

    Given an integer array nums, return all the triplets
    [nums[i], nums[j], nums[k]] such that i != j, i != k, j != k and
    nums[i] + nums[j] + nums[k] == 0.

    The solution set must not contain duplicate triplets: two triplets with the
    same values count as one, even if they use different indices. The order of
    the output and of the numbers inside a triplet does not matter; here each
    triplet is listed in increasing order and the triplets are listed in
    increasing order too.

    Constraints:
        3 <= nums.length <= 3000
        -10^5 <= nums[i] <= 10^5

    Input:  nums = [-1, 0, 1, 2, -1, -4]
    Output: [[-1, -1, 2], [-1, 0, 1]]
    Explanation: -1 + 0 + 1 = 0 and -1 + -1 + 2 = 0. The triplet [-1, 0, 1] can be
    formed with either -1, but it is listed only once.

    Input:  nums = [0, 1, 1]
    Output: []
    Explanation: the only triplet sums to 2, so there is no answer.

    Input:  nums = [0, 0, 0]
    Output: [[0, 0, 0]]

    Input:  nums = [0, 0, 0, 0]
    Output: [[0, 0, 0]]
    Explanation: many index choices give [0, 0, 0], but duplicates are removed.

    Input:  nums = [-2, 0, 1, 1, 2]
    Output: [[-2, 0, 2], [-2, 1, 1]]

    Input:  nums = [100000, -100000, 0, 1]
    Output: [[-100000, 0, 100000]]
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Sort, fix the first number, then find the other two with two pointers, skipping duplicates: O(n^2)
vector<vector<int>> threeSum(vector<int> nums) {
    sort(nums.begin(), nums.end());
    int n = nums.size();
    vector<vector<int>> result;

    for (int i = 0; i < n - 2; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;

        int left = i + 1, right = n - 1;
        while (left < right) {
            int sum = nums[i] + nums[left] + nums[right];
            if (sum < 0) {
                left++;
            } else if (sum > 0) {
                right--;
            } else {
                result.push_back({nums[i], nums[left], nums[right]});
                while (left < right && nums[left] == nums[left + 1]) left++;
                while (left < right && nums[right] == nums[right - 1]) right--;
                left++;
                right--;
            }
        }
    }
    return result;
}

int main() {
    vector<vector<int>> tests = {
        {-1, 0, 1, 2, -1, -4},
        {0, 1, 1},
        {0, 0, 0},
        {0, 0, 0, 0},
        {-2, 0, 1, 1, 2},
        {100000, -100000, 0, 1}
    };

    for (auto& nums : tests) {
        vector<vector<int>> triplets = threeSum(nums);
        cout << "[";
        for (int i = 0; i < (int)triplets.size(); i++) {
            if (i > 0) cout << ", ";
            vector<int>& t = triplets[i];
            cout << "[" << t[0] << ", " << t[1] << ", " << t[2] << "]";
        }
        cout << "]" << endl;
    }
    return 0;
}
