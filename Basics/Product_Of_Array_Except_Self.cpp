/*
    Product of Array Except Self (LeetCode 238)

    Return an array where answer[i] is the product of all elements except nums[i],
    without using division, in O(n).

    Input:  nums = [1, 2, 3, 4]
    Output: [24, 12, 8, 6]
*/

#include <iostream>
#include <vector>
using namespace std;

// answer[i] = (product of everything left of i) * (product of everything right of i)
vector<int> productExceptSelf(const vector<int>& nums) {
    int n = nums.size();
    vector<int> answer(n, 1);

    int prefix = 1;
    for (int i = 0; i < n; i++) {
        answer[i] = prefix;
        prefix *= nums[i];
    }

    int suffix = 1;
    for (int i = n - 1; i >= 0; i--) {
        answer[i] *= suffix;
        suffix *= nums[i];
    }
    return answer;
}

int main() {
    vector<int> nums = {1, 2, 3, 4};

    for (int x : productExceptSelf(nums)) cout << x << " ";
    cout << endl;
    return 0;
}
