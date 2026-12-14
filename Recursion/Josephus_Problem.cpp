/*
    Josephus Problem / Find the Winner of the Circular Game (LeetCode 1823)

    There are n friends playing a game. They sit in a circle and are numbered
    from 1 to n in clockwise order. Moving clockwise from the i-th friend brings
    you to the (i + 1)-th friend for 1 <= i < n, and moving clockwise from the
    n-th friend brings you back to the 1st friend.

    The rules of the game are:
        1. Start at the 1st friend.
        2. Count the next k friends in the clockwise direction, including the
           friend you started at. The counting wraps around the circle and may
           count some friends more than once.
        3. The last friend counted leaves the circle and loses the game.
        4. If there is still more than one friend in the circle, go back to
           step 2 starting from the friend immediately clockwise of the friend
           who just lost, and repeat.
        5. Otherwise, the last friend left in the circle wins the game.

    Given the number of friends n and an integer k, return the winner of the
    game.

    Constraints:
        1 <= k <= n <= 500

    Input:  n = 5, k = 2
    Output: 3
    Explanation: Friends leave in the order 2, 4, 1, 5, so friend 3 wins.

    Input:  n = 6, k = 5
    Output: 1
    Explanation: Friends leave in the order 5, 4, 6, 2, 3, so friend 1 wins.

    Input:  n = 1, k = 1
    Output: 1

    Input:  n = 7, k = 3
    Output: 4

    Input:  n = 500, k = 500
    Output: 69
*/

#include <iostream>
using namespace std;

// 0-based recurrence: J(1) = 0, J(n) = (J(n - 1) + k) % n
int josephus(int n, int k) {
    if (n == 1) return 0;
    return (josephus(n - 1, k) + k) % n;
}

int findTheWinner(int n, int k) {
    return josephus(n, k) + 1;
}

int main() {
    cout << findTheWinner(5, 2) << endl;
    cout << findTheWinner(6, 5) << endl;
    cout << findTheWinner(1, 1) << endl;
    cout << findTheWinner(7, 3) << endl;
    cout << findTheWinner(500, 500) << endl;
    return 0;
}
