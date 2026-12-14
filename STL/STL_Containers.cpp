#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <stack>
#include <queue>
#include <string>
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

int main() {
    vectorsAndPairs();
    maps();
    sets();
    stacksAndQueues();
    return 0;
}
