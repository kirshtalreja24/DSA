/*
    Online Stock Span (LeetCode 901)

    Prices arrive one day at a time. For each day, return the span: the number of
    consecutive days up to and including today with a price <= today's price.

    Input:  prices = 100, 80, 60, 70, 60, 75, 85
    Output: 1 1 1 2 1 4 6
*/

#include <iostream>
#include <stack>
#include <utility>
using namespace std;

// Stack of (price, span); a higher price absorbs the spans of all lower prices before it.
// Each price is pushed and popped once, so it is O(1) amortized per day
class StockSpanner {
    stack<pair<int, int>> st;

public:
    int next(int price) {
        int span = 1;
        while (!st.empty() && st.top().first <= price) {
            span += st.top().second;
            st.pop();
        }
        st.push({price, span});
        return span;
    }
};

int main() {
    StockSpanner spanner;
    for (int price : {100, 80, 60, 70, 60, 75, 85}) {
        cout << spanner.next(price) << " ";
    }
    cout << endl;
    return 0;
}
