/*
    priority_queue with Custom Comparators

    By default priority_queue is a max-heap. The comparator decides which element
    is on top: it should return true when a has LOWER priority than b (so the
    order looks reversed compared to sort).

    Declaration
        priority_queue<T>                                  max-heap using less<T> (operator<)
        priority_queue<T, vector<T>, greater<T>>           min-heap using operator>
        priority_queue<T, vector<T>, Cmp>                  Cmp is a struct with bool operator()(a, b)
        priority_queue<T, vector<T>, decltype(f)> pq(f)    lambda f, it must also be passed to the constructor
        priority_queue<T> pq(v.begin(), v.end())           builds the heap from a range in O(n)

    Operations
        push(x)      insert, O(log n)
        top()        highest priority element, O(1), undefined on an empty queue
        pop()        remove the top, O(log n), returns nothing, read top() first
        size(), empty()
        there is no iteration, no find and no erase of a middle element

    Gotchas
        cmp(a, b) == true means a goes BELOW b, so "a < b" gives a max-heap while sort
        with the same comparator gives ascending order
        the comparator must be a strict weak ordering: use < or >, never <= or >=
        equal elements come out in no guaranteed order, add a tie-break to make it fixed
        greater<pair<int, int>> compares first, then second
        a set with a custom comparator gives the same order, plus find and erase in O(log n),
        but it drops elements the comparator considers equal (use multiset to keep them)

    Output:
    --- min-heap of pairs (smallest first, then by second) ---
    (1, 2) (1, 9) (2, 5) (3, 1)

    --- default max-heap and greater<int> min-heap ---
    max-heap: 9 5 5 3 -1 -4
    min-heap: -4 -1 3 5 5 9
    built from a range: top 9, size 6

    --- empty queue ---
    empty: 1, size: 0

    --- comparator struct ---
    fix bug (5)
    write report (2)
    lunch (1)

    --- comparator with a tie-break ---
    deploy (3)
    review (3)
    test (3)
    email (1)

    --- lambda comparator: shortest string first ---
    fig kiwi apple banana

    --- overloaded operator< ---
    (1, 0) (-2, 2) (3, 3)

    --- k largest with a min-heap of size k ---
    3 largest of 7 2 9 4 9 1 8: 8 9 9

    --- set with the same comparator ---
    set order: fix bug write report lunch
    find priority 2: write report
    find priority 4: not found
    erase the top, new top: write report
    a second task with priority 5 is ignored, size stays 3
*/

#include <iostream>
#include <vector>
#include <queue>
#include <set>
#include <string>
#include <functional>
using namespace std;

struct Task {
    string name;
    int priority;
};

// Comparator struct: the task with the higher priority number comes out first
struct ByPriority {
    bool operator()(const Task& a, const Task& b) const {
        return a.priority < b.priority;
    }
};

// Higher priority first, equal priorities in alphabetical order
struct ByPriorityThenName {
    bool operator()(const Task& a, const Task& b) const {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.name > b.name;
    }
};

// Set comparator: returns true when a should come before b, so it is the opposite of ByPriority
struct ByPriorityDesc {
    bool operator()(const Task& a, const Task& b) const {
        return a.priority > b.priority;
    }
};

struct Point {
    int x, y;

    // Used by the default less<Point>: the point closest to the origin has the highest priority
    bool operator<(const Point& other) const {
        return x * x + y * y > other.x * other.x + other.y * other.y;
    }
};

// Pops and prints every element of an int heap
template <typename PQ>
void drain(const string& label, PQ pq) {
    cout << label << ": ";
    while (!pq.empty()) {
        cout << pq.top() << " ";
        pq.pop();
    }
    cout << endl;
}

int main() {
    cout << "--- min-heap of pairs (smallest first, then by second) ---\n";
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pairs;
    for (auto p : vector<pair<int, int>>{{3, 1}, {1, 9}, {1, 2}, {2, 5}}) pairs.push(p);
    while (!pairs.empty()) {
        cout << "(" << pairs.top().first << ", " << pairs.top().second << ") ";
        pairs.pop();
    }
    cout << endl;

    cout << "\n--- default max-heap and greater<int> min-heap ---\n";
    vector<int> nums = {5, -1, 9, 3, 5, -4};
    priority_queue<int> maxHeap;
    priority_queue<int, vector<int>, greater<int>> minHeap;
    for (int x : nums) {
        maxHeap.push(x);
        minHeap.push(x);
    }
    drain("max-heap", maxHeap);
    drain("min-heap", minHeap);
    priority_queue<int> fromRange(nums.begin(), nums.end());
    cout << "built from a range: top " << fromRange.top() << ", size " << fromRange.size() << endl;

    cout << "\n--- empty queue ---\n";
    priority_queue<int> emptyHeap;
    cout << "empty: " << emptyHeap.empty() << ", size: " << emptyHeap.size() << endl;

    cout << "\n--- comparator struct ---\n";
    priority_queue<Task, vector<Task>, ByPriority> tasks;
    tasks.push({"write report", 2});
    tasks.push({"fix bug", 5});
    tasks.push({"lunch", 1});
    while (!tasks.empty()) {
        cout << tasks.top().name << " (" << tasks.top().priority << ")" << endl;
        tasks.pop();
    }

    cout << "\n--- comparator with a tie-break ---\n";
    priority_queue<Task, vector<Task>, ByPriorityThenName> ties;
    for (Task t : vector<Task>{{"test", 3}, {"email", 1}, {"deploy", 3}, {"review", 3}}) ties.push(t);
    while (!ties.empty()) {
        cout << ties.top().name << " (" << ties.top().priority << ")" << endl;
        ties.pop();
    }

    cout << "\n--- lambda comparator: shortest string first ---\n";
    auto shorter = [](const string& a, const string& b) { return a.size() > b.size(); };
    priority_queue<string, vector<string>, decltype(shorter)> words(shorter);
    for (string w : {"banana", "fig", "apple", "kiwi"}) words.push(w);
    while (!words.empty()) {
        cout << words.top() << " ";
        words.pop();
    }
    cout << endl;

    cout << "\n--- overloaded operator< ---\n";
    priority_queue<Point> points;
    for (Point p : vector<Point>{{3, 3}, {1, 0}, {-2, 2}}) points.push(p);
    while (!points.empty()) {
        cout << "(" << points.top().x << ", " << points.top().y << ") ";
        points.pop();
    }
    cout << endl;

    cout << "\n--- k largest with a min-heap of size k ---\n";
    vector<int> data = {7, 2, 9, 4, 9, 1, 8};
    int k = 3;
    priority_queue<int, vector<int>, greater<int>> topK;
    for (int x : data) {
        topK.push(x);
        if ((int)topK.size() > k) topK.pop();
    }
    cout << k << " largest of 7 2 9 4 9 1 8: ";
    while (!topK.empty()) {
        cout << topK.top() << " ";
        topK.pop();
    }
    cout << endl;

    cout << "\n--- set with the same comparator ---\n";
    set<Task, ByPriorityDesc> taskSet = {{"write report", 2}, {"fix bug", 5}, {"lunch", 1}};
    cout << "set order: ";
    for (const Task& t : taskSet) cout << t.name << " ";
    cout << endl;
    auto it = taskSet.find({"", 2});
    cout << "find priority 2: " << (it != taskSet.end() ? it->name : "not found") << endl;
    it = taskSet.find({"", 4});
    cout << "find priority 4: " << (it != taskSet.end() ? it->name : "not found") << endl;
    taskSet.erase(taskSet.begin());
    cout << "erase the top, new top: " << taskSet.begin()->name << endl;
    taskSet.insert({"ship release", 5});
    taskSet.insert({"call client", 5});
    cout << "a second task with priority 5 is ignored, size stays " << taskSet.size() << endl;

    return 0;
}
