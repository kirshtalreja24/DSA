/*
    Iterators

    Iterators point to elements of a container. They connect containers to the
    STL algorithms.
*/

#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <list>
#include <iterator>
#include <algorithm>
using namespace std;

int main() {
    vector<int> v = {10, 20, 30, 40, 50};

    cout << "--- forward and reverse ---\n";
    for (auto it = v.begin(); it != v.end(); ++it) cout << *it << " ";
    cout << endl;
    for (auto it = v.rbegin(); it != v.rend(); ++it) cout << *it << " ";
    cout << endl;

    cout << "\n--- moving iterators ---\n";
    auto it = v.begin();
    advance(it, 2);
    cout << "after advance(2): " << *it << endl;
    cout << "next: " << *next(it) << ", prev: " << *prev(it) << endl;
    cout << "distance from begin: " << distance(v.begin(), it) << endl;
    cout << "random access: *(v.begin() + 4) = " << *(v.begin() + 4) << endl;

    cout << "\n--- modifying through an iterator ---\n";
    for (auto i = v.begin(); i != v.end(); ++i) *i += 1;
    for (int x : v) cout << x << " ";
    cout << endl;

    cout << "\n--- erasing while iterating ---\n";
    // erase returns the iterator to the next element, so do not increment after erasing
    for (auto i = v.begin(); i != v.end();) {
        if (*i % 2 == 1 && *i > 30) i = v.erase(i);
        else ++i;
    }
    for (int x : v) cout << x << " ";
    cout << endl;

    cout << "\n--- map iterator and the last element ---\n";
    map<string, int> ages = {{"Ali", 20}, {"Sara", 22}, {"Omar", 19}};
    for (auto i = ages.begin(); i != ages.end(); ++i) cout << i->first << "=" << i->second << " ";
    cout << endl;
    cout << "largest key: " << prev(ages.end())->first << endl;

    cout << "\n--- set: smallest and largest ---\n";
    set<int> s = {7, 3, 9, 1};
    cout << "smallest " << *s.begin() << ", largest " << *s.rbegin() << endl;

    cout << "\n--- list iterators (bidirectional, no + n) ---\n";
    list<int> ls = {1, 2, 3, 4};
    auto li = ls.begin();
    advance(li, 2);
    ls.insert(li, 99);
    for (int x : ls) cout << x << " ";
    cout << endl;

    cout << "\n--- insert iterators and stream iterators ---\n";
    vector<int> evens;
    vector<int> all = {1, 2, 3, 4, 5, 6};
    copy_if(all.begin(), all.end(), back_inserter(evens), [](int x) { return x % 2 == 0; });
    copy(evens.begin(), evens.end(), ostream_iterator<int>(cout, " "));
    cout << endl;

    return 0;
}
