/*
    Find Median from Data Stream (LeetCode 295)

    The median is the middle value in an ordered list of integers. If the size of
    the list is even, there is no single middle value, and the median is the mean
    of the two middle values.
    For example, for arr = [2, 3, 4] the median is 3, and for arr = [2, 3] the
    median is (2 + 3) / 2 = 2.5.

    Implement the MedianFinder class:
    - MedianFinder() initializes the MedianFinder object.
    - void addNum(int num) adds the integer num from the data stream to the data
      structure.
    - double findMedian() returns the median of all elements so far. Answers
      within 10^-5 of the actual answer are accepted.

    Constraints:
    - -10^5 <= num <= 10^5
    - There will be at least one element in the data structure before calling
      findMedian.
    - At most 5 * 10^4 calls will be made to addNum and findMedian.

    Input:  addNum(1), addNum(2), findMedian(), addNum(3), findMedian()
    Output: 1.5 2
    Explanation: after [1, 2] the median is (1 + 2) / 2 = 1.5; after [1, 2, 3] it is 2.

    Input:  addNum(-1), findMedian(), addNum(-2), findMedian(), addNum(-3), findMedian(),
            addNum(-4), findMedian(), addNum(-5), findMedian()
    Output: -1 -1.5 -2 -2.5 -3

    Input:  addNum(5), findMedian()
    Output: 5

    Input:  addNum(2), addNum(2), addNum(2), findMedian()
    Output: 2

    Input:  addNum(6), addNum(10), addNum(2), addNum(6), addNum(5), findMedian(),
            addNum(0), findMedian()
    Output: 6 5.5
    Explanation: [2, 5, 6, 6, 10] has median 6; [0, 2, 5, 6, 6, 10] has median (5 + 6) / 2 = 5.5.

    Input:  addNum(100000), addNum(-100000), findMedian()
    Output: 0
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

    MedianFinder negatives;
    for (int num = -1; num >= -5; num--) {
        negatives.addNum(num);
        cout << negatives.findMedian() << (num > -5 ? " " : "\n");
    }

    MedianFinder single;
    single.addNum(5);
    cout << single.findMedian() << endl;

    MedianFinder same;
    for (int num : {2, 2, 2}) same.addNum(num);
    cout << same.findMedian() << endl;

    MedianFinder mixed;
    for (int num : {6, 10, 2, 6, 5}) mixed.addNum(num);
    cout << mixed.findMedian() << " ";
    mixed.addNum(0);
    cout << mixed.findMedian() << endl;

    MedianFinder extremes;
    extremes.addNum(100000);
    extremes.addNum(-100000);
    cout << extremes.findMedian() << endl;
    return 0;
}
