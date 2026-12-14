/*
    STL Algorithms

    The most used functions from <algorithm> and <numeric>, each shown on a
    small vector.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <functional>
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
    cout << "lower_bound 2 (first >= 2) at index " << lower_bound(v.begin(), v.end(), 2) - v.begin() << endl;
    cout << "upper_bound 2 (first > 2) at index " << upper_bound(v.begin(), v.end(), 2) - v.begin() << endl;
    cout << "count of 2: " << count(v.begin(), v.end(), 2) << endl;

    auto it = find(v.begin(), v.end(), 9);
    cout << "find 9 at index " << (it - v.begin()) << endl;
}

void minMaxAndSums() {
    cout << "\n--- min, max and sums ---\n";

    vector<int> v = {4, 7, 1, 9, 3};
    cout << "max element: " << *max_element(v.begin(), v.end()) << endl;
    cout << "min element: " << *min_element(v.begin(), v.end()) << endl;
    cout << "sum: " << accumulate(v.begin(), v.end(), 0) << endl;
    cout << "product: " << accumulate(v.begin(), v.end(), 1LL, multiplies<long long>()) << endl;
    cout << "max(3, 8) = " << max(3, 8) << ", min({4, 2, 6}) = " << min({4, 2, 6}) << endl;
    cout << "gcd(12, 18) = " << __gcd(12, 18) << endl;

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

    vector<int> d = {3, 1, 3, 2, 1, 2};
    sort(d.begin(), d.end());
    d.erase(unique(d.begin(), d.end()), d.end());
    print("sort + unique + erase", d);

    vector<int> r = {1, 2, 3, 2, 4};
    r.erase(remove(r.begin(), r.end(), 2), r.end());
    print("remove all 2s", r);

    vector<int> sq(r.size());
    transform(r.begin(), r.end(), sq.begin(), [](int x) { return x * x; });
    print("transform (square)", sq);

    vector<int> a = {1, 2, 3};
    vector<int> b(3);
    copy(a.begin(), a.end(), b.begin());
    print("copy", b);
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

    cout << "\n--- partial sorting and selection ---\n";

    vector<int> v = {9, 4, 7, 1, 8, 2};
    nth_element(v.begin(), v.begin() + 2, v.end());
    cout << "3rd smallest (nth_element): " << v[2] << endl;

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

    vector<int> merged;
    merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(merged));
    print("merge", merged);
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
