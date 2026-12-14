/*
    STL Algorithms

    The most used functions from <algorithm> and <numeric>, each shown on a
    small vector. All of them take a range [first, last), last is not included.

    Sorting and searching
        sort(first, last [, cmp])            O(n log n), not stable, cmp must be strict (< not <=)
        stable_sort(first, last [, cmp])     O(n log n), keeps the order of equal elements
        binary_search(first, last, x)        O(log n), returns only true or false, range must be sorted
        lower_bound(first, last, x)          O(log n), first element >= x, last if none, range must be sorted
        upper_bound(first, last, x)          O(log n), first element > x, last if none
        equal_range(first, last, x)          O(log n), pair {lower_bound, upper_bound}, its size is the count of x
        count(first, last, x)                O(n), works on unsorted ranges too
        find(first, last, x)                 O(n), first match or last if not found, always check before *it

    Min, max and sums
        max_element / min_element            O(n), iterator to the first largest/smallest, last on an empty range
        minmax_element                       O(n), pair of iterators {min, max}
        max(a, b [, cmp]), min({list} [, cmp])   O(1) or O(list size), both arguments must have the same type
        accumulate(first, last, init [, op]) O(n), the result type is the type of init:
                                             0 sums as int (can overflow), 0LL as long long, 0.0 as double
                                             works on strings too with string("") as init
        __gcd(a, b)                          GCC function, O(log min(a, b)), __gcd(0, x) = x
        partial_sum(first, last, out)        O(n), prefix sums
        iota(first, last, start)             O(n), fills start, start + 1, ...

    Modifying
        reverse, rotate(first, middle, last), fill    O(n), rotate makes middle the new first element
        unique(first, last)                  O(n), removes only ADJACENT duplicates, sort first to remove all
                                             it does not shrink the container, it returns the new logical end
        remove(first, last, x) / remove_if   O(n), same idea, so use the erase-remove idiom:
                                             v.erase(remove(v.begin(), v.end(), x), v.end())
        transform(first, last, out, f)       O(n), out must have room (or use back_inserter)
        copy(first, last, out)               O(n), out must have room (or use back_inserter)
        swap(a, b)                           O(1) for numbers, O(1) for vectors (swaps the buffers)

    Predicates
        all_of / any_of / none_of            O(n), on an empty range: all_of true, any_of false, none_of true
        count_if, find_if                    O(n), find_if returns last when nothing matches

    Permutations and selection
        next_permutation / prev_permutation  O(n) per call, returns false after the last permutation
                                             start from the sorted order to get every permutation
        nth_element(first, nth, last)        O(n) average, puts the right element at nth, rest is unordered
        partial_sort(first, middle, last)    O(n log k), the first k elements sorted, rest unordered
        stable_partition(first, last, pred)  O(n log n), matching elements first, both groups keep their order

    Set operations (both ranges must be sorted)
        set_union, set_intersection, set_difference   O(n + m), write to an output iterator
        merge                                O(n + m), keeps duplicates
        includes(a, b)                       O(n + m), true if every element of b is in a

    Output:
    --- sorting and binary search ---
    sorted: 1 2 2 5 8 9
    sorted descending: 9 8 5 2 2 1
    binary_search 8: 1
    binary_search 7: 0
    lower_bound 2 (first >= 2) at index 1
    upper_bound 2 (first > 2) at index 3
    equal_range 2: [1, 3), count 2
    lower_bound 7 at index 4 (value 8)
    lower_bound 0 at index 0 (value 1)
    lower_bound 100 at index 6 (== end)
    equal_range 7: [4, 4), count 0
    count of 2: 2
    count of 7: 0
    find 9 at index 5
    find 7: not found (end)
    sorted by absolute value: -1 2 -3 4 -5
    stable_sort by length: is be on cat dog fish
    sorted empty vector, size 0

    --- min, max and sums ---
    max element: 9
    min element: 1
    minmax_element: 1 9
    max element with duplicates (first one): index 1
    max element on empty vector == end: 1
    sum: 24
    product: 756
    max(3, 8) = 8, min({4, 2, 6}) = 2
    max by absolute value of -7 and 5: -7
    longest of {"pear", "fig", "banana"}: banana
    sum with negatives {-3, 5, -2}: 0
    sum of empty vector: 0
    int overflow check: 3000000000 with 0LL as init
    average with 0.0 as init: 2.5
    joined strings: a-b-c
    gcd(12, 18) = 6, gcd(0, 5) = 5, gcd(7, 13) = 1
    prefix sums: 4 11 12 21 24
    iota from 1: 1 2 3 4 5

    --- modifying a range ---
    reverse: 5 4 3 2 1
    rotate left by 2: 3 2 1 5 4
    fill first two with 0: 0 0 1 5 4
    unique without sorting: 1 2 1 3
    sort + unique + erase: 1 2 3
    unique on all equal: 7
    remove all 2s: 1 3 4
    remove 9 (not present): 1 3 4
    remove_if odd: 2 4 6
    transform (square): 1 9 16
    transform two ranges (sum): 11 22 33
    copy: 1 2 3
    copy into back_inserter: 1 2 3
    after swap, a: 4 5
    after swap, e: 1 2 3

    --- predicates ---
    all even: false
    any even: true
    none even: false
    count even: 3
    first odd: 7
    first number > 100: not found
    on an empty vector: all_of true, any_of false, none_of true

    --- permutations ---
    123 132 213 231 312 321
    with duplicates: 112 121 211
    prev_permutation of 321: 312
    next_permutation of 321 returns 0 and wraps to 123

    --- partial sorting and selection ---
    3rd smallest (nth_element): 4
    median of 5 elements: 5
    3 smallest (partial_sort): 1 2 4
    evens first (stable_partition): 2 4 6 1 3 5

    --- set operations on sorted ranges ---
    union: 1 2 3 4 5
    intersection: 3 4
    a - b: 1 2
    b - a: 5
    merge: 1 2 3 3 4 4 5
    intersection with an empty range:
    union with duplicates {1, 1, 2} and {1, 3}: 1 1 2 3
    a includes {2, 4}: 1, a includes {2, 5}: 0
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>
#include <functional>
#include <cstdlib>
using namespace std;

void print(const string& label, const vector<int>& v) {
    cout << label << ": ";
    for (int x : v) cout << x << " ";
    cout << endl;
}

void sortingAndSearching() {
    cout << "--- sorting and binary search ---\n";

    vector<int> v = {5, 2, 8, 2, 9, 1};
    sort(v.begin(), v.end());
    print("sorted", v);

    sort(v.begin(), v.end(), greater<int>());
    print("sorted descending", v);

    sort(v.begin(), v.end());
    // These need a sorted range
    cout << "binary_search 8: " << binary_search(v.begin(), v.end(), 8) << endl;
    cout << "binary_search 7: " << binary_search(v.begin(), v.end(), 7) << endl;
    cout << "lower_bound 2 (first >= 2) at index " << lower_bound(v.begin(), v.end(), 2) - v.begin() << endl;
    cout << "upper_bound 2 (first > 2) at index " << upper_bound(v.begin(), v.end(), 2) - v.begin() << endl;
    auto range = equal_range(v.begin(), v.end(), 2);
    cout << "equal_range 2: [" << range.first - v.begin() << ", " << range.second - v.begin()
         << "), count " << range.second - range.first << endl;

    auto lb = lower_bound(v.begin(), v.end(), 7);
    cout << "lower_bound 7 at index " << lb - v.begin() << " (value " << *lb << ")" << endl;
    lb = lower_bound(v.begin(), v.end(), 0);
    cout << "lower_bound 0 at index " << lb - v.begin() << " (value " << *lb << ")" << endl;
    lb = lower_bound(v.begin(), v.end(), 100);
    if (lb == v.end()) cout << "lower_bound 100 at index " << lb - v.begin() << " (== end)" << endl;
    range = equal_range(v.begin(), v.end(), 7);
    cout << "equal_range 7: [" << range.first - v.begin() << ", " << range.second - v.begin()
         << "), count " << range.second - range.first << endl;

    cout << "count of 2: " << count(v.begin(), v.end(), 2) << endl;
    cout << "count of 7: " << count(v.begin(), v.end(), 7) << endl;

    auto it = find(v.begin(), v.end(), 9);
    cout << "find 9 at index " << (it - v.begin()) << endl;
    if (find(v.begin(), v.end(), 7) == v.end()) cout << "find 7: not found (end)" << endl;

    vector<int> s = {-5, 2, -1, 4, -3};
    sort(s.begin(), s.end(), [](int a, int b) { return abs(a) < abs(b); });
    print("sorted by absolute value", s);

    vector<string> w = {"fish", "is", "cat", "be", "dog", "on"};
    stable_sort(w.begin(), w.end(), [](const string& a, const string& b) { return a.size() < b.size(); });
    cout << "stable_sort by length: ";
    for (const string& x : w) cout << x << " ";
    cout << endl;

    vector<int> empty;
    sort(empty.begin(), empty.end());
    cout << "sorted empty vector, size " << empty.size() << endl;
}

void minMaxAndSums() {
    cout << "\n--- min, max and sums ---\n";

    vector<int> v = {4, 7, 1, 9, 3};
    cout << "max element: " << *max_element(v.begin(), v.end()) << endl;
    cout << "min element: " << *min_element(v.begin(), v.end()) << endl;
    auto mm = minmax_element(v.begin(), v.end());
    cout << "minmax_element: " << *mm.first << " " << *mm.second << endl;

    vector<int> dup = {3, 8, 2, 8};
    cout << "max element with duplicates (first one): index " << max_element(dup.begin(), dup.end()) - dup.begin() << endl;
    vector<int> none;
    cout << "max element on empty vector == end: " << (max_element(none.begin(), none.end()) == none.end()) << endl;

    cout << "sum: " << accumulate(v.begin(), v.end(), 0) << endl;
    cout << "product: " << accumulate(v.begin(), v.end(), 1LL, multiplies<long long>()) << endl;
    cout << "max(3, 8) = " << max(3, 8) << ", min({4, 2, 6}) = " << min({4, 2, 6}) << endl;
    cout << "max by absolute value of -7 and 5: " << max(-7, 5, [](int a, int b) { return abs(a) < abs(b); }) << endl;
    cout << "longest of {\"pear\", \"fig\", \"banana\"}: "
         << max({string("pear"), string("fig"), string("banana")},
                [](const string& a, const string& b) { return a.size() < b.size(); })
         << endl;

    vector<int> mixed = {-3, 5, -2};
    cout << "sum with negatives {-3, 5, -2}: " << accumulate(mixed.begin(), mixed.end(), 0) << endl;
    cout << "sum of empty vector: " << accumulate(none.begin(), none.end(), 0) << endl;
    vector<int> large = {1000000000, 1000000000, 1000000000};
    cout << "int overflow check: " << accumulate(large.begin(), large.end(), 0LL) << " with 0LL as init" << endl;
    vector<int> small = {1, 2, 3, 4};
    cout << "average with 0.0 as init: " << accumulate(small.begin(), small.end(), 0.0) / small.size() << endl;
    vector<string> parts = {"a", "b", "c"};
    string joined = accumulate(next(parts.begin()), parts.end(), parts[0],
                               [](const string& acc, const string& x) { return acc + "-" + x; });
    cout << "joined strings: " << joined << endl;

    cout << "gcd(12, 18) = " << __gcd(12, 18) << ", gcd(0, 5) = " << __gcd(0, 5) << ", gcd(7, 13) = " << __gcd(7, 13) << endl;

    vector<int> prefix(v.size());
    partial_sum(v.begin(), v.end(), prefix.begin());
    print("prefix sums", prefix);

    vector<int> ids(5);
    iota(ids.begin(), ids.end(), 1);
    print("iota from 1", ids);
}

void modifying() {
    cout << "\n--- modifying a range ---\n";

    vector<int> v = {1, 2, 3, 4, 5};
    reverse(v.begin(), v.end());
    print("reverse", v);

    rotate(v.begin(), v.begin() + 2, v.end());
    print("rotate left by 2", v);

    fill(v.begin(), v.begin() + 2, 0);
    print("fill first two with 0", v);

    vector<int> u = {1, 1, 2, 2, 1, 3, 3};
    u.erase(unique(u.begin(), u.end()), u.end());
    print("unique without sorting", u);

    vector<int> d = {3, 1, 3, 2, 1, 2};
    sort(d.begin(), d.end());
    d.erase(unique(d.begin(), d.end()), d.end());
    print("sort + unique + erase", d);

    vector<int> same = {7, 7, 7};
    same.erase(unique(same.begin(), same.end()), same.end());
    print("unique on all equal", same);

    vector<int> r = {1, 2, 3, 2, 4};
    r.erase(remove(r.begin(), r.end(), 2), r.end());
    print("remove all 2s", r);
    r.erase(remove(r.begin(), r.end(), 9), r.end());
    print("remove 9 (not present)", r);

    vector<int> q = {1, 2, 3, 4, 5, 6};
    q.erase(remove_if(q.begin(), q.end(), [](int x) { return x % 2 == 1; }), q.end());
    print("remove_if odd", q);

    vector<int> sq(r.size());
    transform(r.begin(), r.end(), sq.begin(), [](int x) { return x * x; });
    print("transform (square)", sq);

    vector<int> x1 = {1, 2, 3}, x2 = {10, 20, 30}, sums(3);
    transform(x1.begin(), x1.end(), x2.begin(), sums.begin(), plus<int>());
    print("transform two ranges (sum)", sums);

    vector<int> a = {1, 2, 3};
    vector<int> b(3);
    copy(a.begin(), a.end(), b.begin());
    print("copy", b);

    vector<int> c;
    copy(a.begin(), a.end(), back_inserter(c));
    print("copy into back_inserter", c);

    vector<int> e = {4, 5};
    swap(a, e);
    print("after swap, a", a);
    print("after swap, e", e);
}

void predicates() {
    cout << "\n--- predicates ---\n";

    vector<int> v = {2, 4, 6, 7};
    auto isEven = [](int x) { return x % 2 == 0; };
    cout << boolalpha;
    cout << "all even: " << all_of(v.begin(), v.end(), isEven) << endl;
    cout << "any even: " << any_of(v.begin(), v.end(), isEven) << endl;
    cout << "none even: " << none_of(v.begin(), v.end(), isEven) << endl;
    cout << "count even: " << count_if(v.begin(), v.end(), isEven) << endl;
    cout << "first odd: " << *find_if(v.begin(), v.end(), [](int x) { return x % 2 == 1; }) << endl;
    if (find_if(v.begin(), v.end(), [](int x) { return x > 100; }) == v.end()) cout << "first number > 100: not found" << endl;

    vector<int> empty;
    cout << "on an empty vector: all_of " << all_of(empty.begin(), empty.end(), isEven)
         << ", any_of " << any_of(empty.begin(), empty.end(), isEven)
         << ", none_of " << none_of(empty.begin(), empty.end(), isEven) << endl;
    cout << noboolalpha;
}

void permutationsAndSelection() {
    cout << "\n--- permutations ---\n";

    vector<int> p = {1, 2, 3};
    do {
        for (int x : p) cout << x;
        cout << " ";
    } while (next_permutation(p.begin(), p.end()));
    cout << endl;

    vector<int> pd = {1, 1, 2};
    cout << "with duplicates: ";
    do {
        for (int x : pd) cout << x;
        cout << " ";
    } while (next_permutation(pd.begin(), pd.end()));
    cout << endl;

    vector<int> last = {3, 2, 1};
    prev_permutation(last.begin(), last.end());
    cout << "prev_permutation of 321: " << last[0] << last[1] << last[2] << endl;
    last = {3, 2, 1};
    bool more = next_permutation(last.begin(), last.end());
    cout << "next_permutation of 321 returns " << more << " and wraps to " << last[0] << last[1] << last[2] << endl;

    cout << "\n--- partial sorting and selection ---\n";

    vector<int> v = {9, 4, 7, 1, 8, 2};
    nth_element(v.begin(), v.begin() + 2, v.end());
    cout << "3rd smallest (nth_element): " << v[2] << endl;

    vector<int> m = {5, 1, 9, 3, 7};
    nth_element(m.begin(), m.begin() + m.size() / 2, m.end());
    cout << "median of 5 elements: " << m[m.size() / 2] << endl;

    vector<int> w = {9, 4, 7, 1, 8, 2};
    partial_sort(w.begin(), w.begin() + 3, w.end());
    cout << "3 smallest (partial_sort): " << w[0] << " " << w[1] << " " << w[2] << endl;

    vector<int> x = {1, 2, 3, 4, 5, 6};
    stable_partition(x.begin(), x.end(), [](int n) { return n % 2 == 0; });
    print("evens first (stable_partition)", x);
}

void setOperations() {
    cout << "\n--- set operations on sorted ranges ---\n";

    vector<int> a = {1, 2, 3, 4};
    vector<int> b = {3, 4, 5};
    vector<int> result;

    set_union(a.begin(), a.end(), b.begin(), b.end(), back_inserter(result));
    print("union", result);

    result.clear();
    set_intersection(a.begin(), a.end(), b.begin(), b.end(), back_inserter(result));
    print("intersection", result);

    result.clear();
    set_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(result));
    print("a - b", result);

    result.clear();
    set_difference(b.begin(), b.end(), a.begin(), a.end(), back_inserter(result));
    print("b - a", result);

    vector<int> merged;
    merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(merged));
    print("merge", merged);

    vector<int> empty;
    result.clear();
    set_intersection(a.begin(), a.end(), empty.begin(), empty.end(), back_inserter(result));
    print("intersection with an empty range", result);

    vector<int> c = {1, 1, 2}, d = {1, 3};
    result.clear();
    set_union(c.begin(), c.end(), d.begin(), d.end(), back_inserter(result));
    print("union with duplicates {1, 1, 2} and {1, 3}", result);

    vector<int> sub1 = {2, 4}, sub2 = {2, 5};
    cout << "a includes {2, 4}: " << includes(a.begin(), a.end(), sub1.begin(), sub1.end())
         << ", a includes {2, 5}: " << includes(a.begin(), a.end(), sub2.begin(), sub2.end()) << endl;
}

int main() {
    sortingAndSearching();
    minMaxAndSums();
    modifying();
    predicates();
    permutationsAndSelection();
    setOperations();
    return 0;
}
