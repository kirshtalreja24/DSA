/*
    Online Stock Span (LeetCode 901)

    Design an algorithm that collects daily price quotes for some stock and
    returns the span of that stock's price for the current day.

    The span of the stock's price today is the maximum number of consecutive
    days (starting from today and going backward) for which the stock price
    was less than or equal to today's price.

    Implement the StockSpanner class:
    - StockSpanner()    initializes the object of the class.
    - int next(price)   records today's price and returns the span of the
                        stock's price for that day.

    Constraints:
    - 1 <= price <= 10^5
    - At most 10^4 calls will be made to next

    Input:  prices = 100, 80, 60, 70, 60, 75, 85
    Output: 1 1 1 2 1 4 6
    Explanation: For 75, the prices 60, 70, 60 before it are all <= 75, so the span is 4.

    Input:  prices = 10, 20, 30, 40
    Output: 1 2 3 4
    Explanation: Strictly increasing, so every day covers all days before it.

    Input:  prices = 50, 40, 30
    Output: 1 1 1
    Explanation: Strictly decreasing, so every day covers only itself.

    Input:  prices = 7, 7, 7
    Output: 1 2 3
    Explanation: Equal prices count, since the rule is less than or equal.

    Input:  prices = 5
    Output: 1
*/

#include <iostream>
#include <stack>
#include <utility>
#include <initializer_list>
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

void run(const initializer_list<int>& prices) {
    StockSpanner spanner;
    bool first = true;
    for (int price : prices) {
        if (!first) cout << " ";
        cout << spanner.next(price);
        first = false;
    }
    cout << endl;
}

int main() {
    run({100, 80, 60, 70, 60, 75, 85});
    run({10, 20, 30, 40});
    run({50, 40, 30});
    run({7, 7, 7});
    run({5});
    return 0;
}
