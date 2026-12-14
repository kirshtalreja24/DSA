/*
    Kth Largest Element in a Stream (LeetCode 703)

    Design a class that is created with k and an initial array, and whose add(val)
    adds a number and returns the kth largest number seen so far.

    Input:  k = 3, nums = [4, 5, 8, 2]
            add(3), add(5), add(10), add(9), add(4)
    Output: 4 5 5 8 8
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

int main() {
    KthLargest kth(3, {4, 5, 8, 2});
    for (int val : {3, 5, 10, 9, 4}) {
        cout << kth.add(val) << " ";
    }
    cout << endl;
    return 0;
}
