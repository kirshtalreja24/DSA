/*
    priority_queue with Custom Comparators

    By default priority_queue is a max-heap. The comparator decides which element
    is on top: it should return true when a has LOWER priority than b (so the
    order looks reversed compared to sort).
*/

#include <iostream>
#include <vector>
#include <queue>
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

struct Point {
    int x, y;

    // Used by the default less<Point>: the point closest to the origin has the highest priority
    bool operator<(const Point& other) const {
        return x * x + y * y > other.x * other.x + other.y * other.y;
    }
};

int main() {
    cout << "--- min-heap of pairs (smallest first, then by second) ---\n";
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pairs;
    for (auto p : vector<pair<int, int>>{{3, 1}, {1, 9}, {1, 2}, {2, 5}}) pairs.push(p);
    while (!pairs.empty()) {
        cout << "(" << pairs.top().first << ", " << pairs.top().second << ") ";
        pairs.pop();
    }
    cout << endl;

    cout << "\n--- comparator struct ---\n";
    priority_queue<Task, vector<Task>, ByPriority> tasks;
    tasks.push({"write report", 2});
    tasks.push({"fix bug", 5});
    tasks.push({"lunch", 1});
    while (!tasks.empty()) {
        cout << tasks.top().name << " (" << tasks.top().priority << ")" << endl;
        tasks.pop();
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

    return 0;
}
