/*
    Iterators

    Iterators point to elements of a container. They connect containers to the
    STL algorithms.

    Getting iterators
        c.begin() / c.end()        first element / one past the last element, end() must not be dereferenced
        c.rbegin() / c.rend()      reverse iterators, rbegin() is the last element
        c.cbegin() / c.cend()      const iterators, the elements cannot be changed through them
        on an empty container begin() == end(), so loops written with != end() run zero times

    Iterator categories
        random access (vector, deque, string, array)   it + n, it - n, it2 - it1, it[n], <, all O(1)
        bidirectional (list, set, map)                 only ++ and --, no + n and no <
        forward (forward_list, unordered containers)   only ++

    Moving iterators (in <iterator>)
        advance(it, n)       moves it by n in place, n may be negative for bidirectional iterators
                             O(1) for random access, O(n) otherwise
        next(it, n = 1)      returns a copy moved forward, it is not changed
        prev(it, n = 1)      returns a copy moved backward, prev(c.end()) is the last element
        distance(a, b)       number of steps from a to b, O(1) for random access, O(n) otherwise
        none of these check bounds, moving past end() or before begin() is undefined

    Invalidation
        vector::erase(it) invalidates it and everything after it, it returns the next valid iterator
        vector::push_back may reallocate and invalidate every iterator
        list, set and map erase only invalidate the erased element
        find on a container returns end() when the value is not there, always check before using *it

    Iterator adapters
        back_inserter(c)               writing to it calls c.push_back, lets copy fill an empty vector
        front_inserter(c)              calls c.push_front (list, deque)
        inserter(c, it)                calls c.insert(it, x), works for set
        ostream_iterator<T>(cout, " ") writing to it prints the value followed by " "
        istream_iterator<T>            reads values from a stream, used as a range

    Output:
    --- forward and reverse ---
    10 20 30 40 50
    50 40 30 20 10
    reverse iterator base: rbegin().base() == end(): 1

    --- moving iterators ---
    after advance(2): 30
    next: 40, prev: 20
    next(it, 2): 50, prev(it, 2): 10
    after advance(-1): 20
    distance from begin: 1
    distance end to begin: -5
    random access: *(v.begin() + 4) = 50, v.begin()[3] = 40
    v.begin() < v.end(): 1

    --- empty container ---
    begin() == end(): 1
    loop ran 0 times
    distance: 0

    --- find returns end() when missing ---
    find 30: found at index 2
    find 35: not found
    find on empty vector: not found

    --- const iterators ---
    sum through cbegin/cend: 150

    --- modifying through an iterator ---
    11 21 31 41 51

    --- erasing while iterating ---
    11 21

    --- erasing every element ---
    size after erasing all: 0

    --- map iterator and the last element ---
    Ali=20 Omar=19 Sara=22
    largest key: Sara
    find "Omar": 19
    find "Zara": not found
    first key >= "B": Omar

    --- set: smallest and largest ---
    smallest 1, largest 9
    set with duplicates {5, 5, 2}: 2 5
    erase 3 then walk: 1 7 9

    --- list iterators (bidirectional, no + n) ---
    1 2 99 3 4
    erase the 99: 1 2 3 4
    backwards: 4 3 2 1

    --- insert iterators and stream iterators ---
    2 4 6
    copy_if with no matches: size 0
    front_inserter: 3 2 1
    inserter into a set: 1 2 3
    read from a stream: 5 8 13
    sum of read values: 26
*/

#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <list>
#include <iterator>
#include <algorithm>
#include <sstream>
#include <numeric>
using namespace std;

// Prints where a value is in v, or that it is missing
void findAndReport(const vector<int>& v, int target, const string& label) {
    auto it = find(v.begin(), v.end(), target);
    cout << label << ": ";
    if (it == v.end()) cout << "not found" << endl;
    else cout << "found at index " << (it - v.begin()) << endl;
}

int main() {
    vector<int> v = {10, 20, 30, 40, 50};

    cout << "--- forward and reverse ---\n";
    for (auto it = v.begin(); it != v.end(); ++it) cout << *it << " ";
    cout << endl;
    for (auto it = v.rbegin(); it != v.rend(); ++it) cout << *it << " ";
    cout << endl;
    cout << "reverse iterator base: rbegin().base() == end(): " << (v.rbegin().base() == v.end()) << endl;

    cout << "\n--- moving iterators ---\n";
    auto it = v.begin();
    advance(it, 2);
    cout << "after advance(2): " << *it << endl;
    cout << "next: " << *next(it) << ", prev: " << *prev(it) << endl;
    cout << "next(it, 2): " << *next(it, 2) << ", prev(it, 2): " << *prev(it, 2) << endl;
    advance(it, -1);
    cout << "after advance(-1): " << *it << endl;
    cout << "distance from begin: " << distance(v.begin(), it) << endl;
    cout << "distance end to begin: " << distance(v.end(), v.begin()) << endl;
    cout << "random access: *(v.begin() + 4) = " << *(v.begin() + 4) << ", v.begin()[3] = " << v.begin()[3] << endl;
    cout << "v.begin() < v.end(): " << (v.begin() < v.end()) << endl;

    cout << "\n--- empty container ---\n";
    vector<int> none;
    cout << "begin() == end(): " << (none.begin() == none.end()) << endl;
    int runs = 0;
    for (auto i = none.begin(); i != none.end(); ++i) runs++;
    cout << "loop ran " << runs << " times" << endl;
    cout << "distance: " << distance(none.begin(), none.end()) << endl;

    cout << "\n--- find returns end() when missing ---\n";
    findAndReport(v, 30, "find 30");
    findAndReport(v, 35, "find 35");
    findAndReport(none, 1, "find on empty vector");

    cout << "\n--- const iterators ---\n";
    int total = 0;
    for (auto i = v.cbegin(); i != v.cend(); ++i) total += *i;
    cout << "sum through cbegin/cend: " << total << endl;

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

    cout << "\n--- erasing every element ---\n";
    vector<int> w = {1, 2, 3};
    for (auto i = w.begin(); i != w.end();) i = w.erase(i);
    cout << "size after erasing all: " << w.size() << endl;

    cout << "\n--- map iterator and the last element ---\n";
    map<string, int> ages = {{"Ali", 20}, {"Sara", 22}, {"Omar", 19}};
    for (auto i = ages.begin(); i != ages.end(); ++i) cout << i->first << "=" << i->second << " ";
    cout << endl;
    cout << "largest key: " << prev(ages.end())->first << endl;
    auto found = ages.find("Omar");
    if (found != ages.end()) cout << "find \"Omar\": " << found->second << endl;
    if (ages.find("Zara") == ages.end()) cout << "find \"Zara\": not found" << endl;
    cout << "first key >= \"B\": " << ages.lower_bound("B")->first << endl;

    cout << "\n--- set: smallest and largest ---\n";
    set<int> s = {7, 3, 9, 1};
    cout << "smallest " << *s.begin() << ", largest " << *s.rbegin() << endl;
    set<int> dup = {5, 5, 2};
    cout << "set with duplicates {5, 5, 2}: ";
    for (int x : dup) cout << x << " ";
    cout << endl;
    s.erase(s.find(3));
    cout << "erase 3 then walk: ";
    for (auto i = s.begin(); i != s.end(); ++i) cout << *i << " ";
    cout << endl;

    cout << "\n--- list iterators (bidirectional, no + n) ---\n";
    list<int> ls = {1, 2, 3, 4};
    auto li = ls.begin();
    advance(li, 2);
    auto inserted = ls.insert(li, 99);
    for (int x : ls) cout << x << " ";
    cout << endl;
    ls.erase(inserted);
    cout << "erase the 99: ";
    for (int x : ls) cout << x << " ";
    cout << endl;
    cout << "backwards: ";
    for (auto i = ls.rbegin(); i != ls.rend(); ++i) cout << *i << " ";
    cout << endl;

    cout << "\n--- insert iterators and stream iterators ---\n";
    vector<int> evens;
    vector<int> all = {1, 2, 3, 4, 5, 6};
    copy_if(all.begin(), all.end(), back_inserter(evens), [](int x) { return x % 2 == 0; });
    copy(evens.begin(), evens.end(), ostream_iterator<int>(cout, " "));
    cout << endl;

    vector<int> big;
    copy_if(all.begin(), all.end(), back_inserter(big), [](int x) { return x > 100; });
    cout << "copy_if with no matches: size " << big.size() << endl;

    list<int> front;
    vector<int> src = {1, 2, 3};
    copy(src.begin(), src.end(), front_inserter(front));
    cout << "front_inserter: ";
    copy(front.begin(), front.end(), ostream_iterator<int>(cout, " "));
    cout << endl;

    set<int> target;
    vector<int> withDups = {3, 1, 2, 3, 1};
    copy(withDups.begin(), withDups.end(), inserter(target, target.end()));
    cout << "inserter into a set: ";
    copy(target.begin(), target.end(), ostream_iterator<int>(cout, " "));
    cout << endl;

    istringstream input("5 8 13");
    vector<int> read((istream_iterator<int>(input)), istream_iterator<int>());
    cout << "read from a stream: ";
    copy(read.begin(), read.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
    cout << "sum of read values: " << accumulate(read.begin(), read.end(), 0) << endl;

    return 0;
}
