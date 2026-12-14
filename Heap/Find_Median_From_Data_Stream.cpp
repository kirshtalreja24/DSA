/*
    Find Median from Data Stream (LeetCode 295)

    Design a class with addNum(num), which adds a number, and findMedian(), which
    returns the median of all numbers added so far.

    Input:  addNum(1), addNum(2), findMedian(), addNum(3), findMedian()
    Output: 1.5 2
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

// The max-heap holds the smaller half and the min-heap the larger half.
// The max-heap is the same size or one bigger, so the median is at the tops: O(log n) per add
class MedianFinder {
    priority_queue<int> lower;
    priority_queue<int, vector<int>, greater<int>> upper;

public:
    void addNum(int num) {
        lower.push(num);
        upper.push(lower.top());
        lower.pop();

        if (upper.size() > lower.size()) {
            lower.push(upper.top());
            upper.pop();
        }
    }

    double findMedian() {
        if (lower.size() > upper.size()) return lower.top();
        return (lower.top() + (double)upper.top()) / 2.0;
    }
};

int main() {
    MedianFinder mf;
    mf.addNum(1);
    mf.addNum(2);
    cout << mf.findMedian() << " ";
    mf.addNum(3);
    cout << mf.findMedian() << endl;
    return 0;
}
