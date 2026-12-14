#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <stack>
#include <queue>
#include <string>
#include <deque>
#include <list>
#include <unordered_set>
#include <tuple>
using namespace std;

void vectorsAndPairs() {
    cout << "--- vector and pair ---\n";

    vector<vector<int>> grid(3, vector<int>(4, 0));
    grid[1][2] = 5;
    for (auto& row : grid) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }

    vector<pair<int, string>> people = {{1, "Ali"}, {2, "Sara"}};
    people.push_back({3, "Omar"});

    for (vector<pair<int, string>>::iterator it = people.begin(); it != people.end(); ++it) {
        cout << it->first << " " << it->second << endl;
    }

    cout << "\n--- vector operations ---\n";

    vector<int> v = {10, 20, 30};
    v.insert(v.begin() + 1, 15);
    v.erase(v.begin());
    v.emplace_back(40);
    cout << "front " << v.front() << ", back " << v.back() << ", size " << v.size() << endl;
    v.pop_back();
    v.resize(5, 0);
    for (int x : v) cout << x << " ";
    cout << endl;

    cout << "\n--- tuple ---\n";

    tuple<int, string, double> t = make_tuple(1, "Ali", 3.5);
    cout << get<0>(t) << " " << get<1>(t) << " " << get<2>(t) << endl;
    int id;
    string name;
    double gpa;
    tie(id, name, gpa) = t;
    cout << name << " has id " << id << endl;
}

void maps() {
    cout << "\n--- map (sorted keys) ---\n";

    map<int, string> m;
    m[1] = "abc";
    m[3] = "hgf";
    m[5] = "kir";
    m.insert({4, "hgk"});

    auto it = m.find(4);
    if (it != m.end()) {
        cout << "Found key 4: " << it->second << endl;
        m.erase(it);
    }

    for (auto& entry : m) {
        cout << entry.first << " " << entry.second << endl;
    }

    cout << "\n--- unordered_map (frequency count) ---\n";

    vector<int> nums = {1, 3, 1, 2, 3, 1};
    unordered_map<int, int> freq;
    for (int x : nums) freq[x]++;

    for (auto& entry : freq) {
        cout << entry.first << " appears " << entry.second << " times" << endl;
    }

    cout << "\n--- map with pair keys and vector values ---\n";

    map<pair<string, string>, vector<int>> scores;
    scores[{"Ali", "Khan"}].push_back(90);
    scores[{"Ali", "Khan"}].push_back(85);
    scores[{"Sara", "Ahmed"}].push_back(95);

    for (auto& entry : scores) {
        cout << entry.first.first << " " << entry.first.second << ": ";
        for (int s : entry.second) cout << s << " ";
        cout << endl;
    }
}

void sets() {
    cout << "\n--- set (unique, sorted) ---\n";

    set<string> s = {"paro", "rahul", "chandu", "paro"};
    for (auto& value : s) cout << value << " ";
    cout << endl;

    cout << "\n--- multiset (duplicates allowed) ---\n";

    multiset<string> ms = {"abc", "bcd", "gfh", "gfh", "abcd"};
    ms.erase(ms.find("gfh"));
    for (auto& value : ms) cout << value << " ";
    cout << endl;

    ms.erase("gfh");
    for (auto& value : ms) cout << value << " ";
    cout << endl;

    cout << "\n--- lower_bound / upper_bound on a set ---\n";

    set<int> nums = {10, 20, 30, 40};
    cout << "first >= 25: " << *nums.lower_bound(25) << endl;
    cout << "first > 30: " << *nums.upper_bound(30) << endl;
    cout << "count of 20: " << nums.count(20) << endl;

    cout << "\n--- unordered_set (unique, no order, O(1) average lookup) ---\n";

    unordered_set<int> seen;
    for (int x : {4, 1, 4, 2, 1}) {
        if (!seen.insert(x).second) cout << x << " is a duplicate" << endl;
    }
    cout << "size: " << seen.size() << endl;
}

void stacksAndQueues() {
    cout << "\n--- stack (LIFO) ---\n";

    stack<int> st;
    for (int x : {1, 2, 3}) st.push(x);
    st.emplace(4);
    while (!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }
    cout << endl;

    cout << "\n--- queue (FIFO) ---\n";

    queue<int> q;
    for (int x : {1, 2, 3}) q.push(x);
    q.emplace(4);
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << endl;

    cout << "\n--- priority_queue ---\n";

    priority_queue<int> maxHeap;
    priority_queue<int, vector<int>, greater<int>> minHeap;
    for (int x : {5, 1, 8, 3}) {
        maxHeap.push(x);
        minHeap.push(x);
    }
    cout << "Max on top: " << maxHeap.top() << ", min on top: " << minHeap.top() << endl;
}

void dequesAndLists() {
    cout << "\n--- deque (fast insert/remove at both ends) ---\n";

    deque<int> dq = {2, 3};
    dq.push_front(1);
    dq.push_back(4);
    dq.pop_front();
    for (int x : dq) cout << x << " ";
    cout << "| dq[1] = " << dq[1] << endl;

    cout << "\n--- list (doubly linked list) ---\n";

    list<int> ls = {3, 1, 2};
    ls.push_front(0);
    ls.push_back(5);
    ls.remove(1);
    ls.sort();
    ls.reverse();
    for (int x : ls) cout << x << " ";
    cout << endl;
}

int main() {
    vectorsAndPairs();
    maps();
    sets();
    stacksAndQueues();
    dequesAndLists();
    return 0;
}
