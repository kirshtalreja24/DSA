/*
    Kth Largest Element in a Stream (LeetCode 703)

    You are part of a university admissions office and need to keep track of the
    kth highest test score from applicants in real time. Scores arrive one at a
    time, and after each new score you must report the kth largest score seen so
    far. This is the kth largest in sorted order, not the kth distinct value.

    Implement the KthLargest class:
    - KthLargest(int k, int[] nums) initializes the object with the integer k and
      the stream of test scores nums.
    - int add(int val) adds a new test score val to the stream and returns the
      element representing the kth largest element in the pool of test scores so far.

    Constraints:
    - 0 <= nums.length <= 10^4
    - 1 <= k <= nums.length + 1
    - -10^4 <= nums[i] <= 10^4
    - -10^4 <= val <= 10^4
    - At most 10^4 calls will be made to add.

    Input:  k = 3, nums = [4, 5, 8, 2]
            add(3), add(5), add(10), add(9), add(4)
    Output: 4 5 5 8 8
    Explanation: after add(3) the scores are [2, 3, 4, 5, 8] and the 3rd largest is 4.

    Input:  k = 4, nums = [7, 7, 7, 7, 8, 3]
            add(2), add(10), add(9), add(9)
    Output: 7 7 7 8

    Input:  k = 1, nums = []
            add(-3), add(-2), add(-4), add(0)
    Output: -3 -2 -2 0
    Explanation: with k = 1 the answer is the largest value seen so far.

    Input:  k = 2, nums = [0]
            add(-1), add(1), add(-2), add(-4), add(3)
    Output: -1 0 0 0 1

    Input:  k = 3, nums = [5, 5, 5]
            add(5), add(1), add(6)
    Output: 5 5 5
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

// A min-heap that keeps only the k largest numbers; its top is the kth largest: O(log k) per add
class KthLargest {
    priority_queue<int, vector<int>, greater<int>> minHeap;
    int k;

public:
    KthLargest(int k, const vector<int>& nums) : k(k) {
        for (int x : nums) add(x);
    }

    int add(int val) {
        minHeap.push(val);
        if ((int)minHeap.size() > k) minHeap.pop();
        return minHeap.top();
    }
};

void run(int k, const vector<int>& nums, const vector<int>& vals) {
    KthLargest kth(k, nums);
    for (int i = 0; i < (int)vals.size(); i++) {
        if (i > 0) cout << " ";
        cout << kth.add(vals[i]);
    }
    cout << endl;
}

int main() {
    run(3, {4, 5, 8, 2}, {3, 5, 10, 9, 4});
    run(4, {7, 7, 7, 7, 8, 3}, {2, 10, 9, 9});
    run(1, {}, {-3, -2, -4, 0});
    run(2, {0}, {-1, 1, -2, -4, 3});
    run(3, {5, 5, 5}, {5, 1, 6});
    return 0;
}
