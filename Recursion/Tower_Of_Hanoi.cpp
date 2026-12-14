/*
    Tower of Hanoi (GeeksforGeeks)

    You are given n disks of different sizes stacked on rod A, the largest at
    the bottom and the smallest at the top. The disks are numbered 1 to n from
    the smallest to the largest. The task is to move the whole stack from rod A
    to rod C, using rod B as the helper rod, following these rules:
        1. Only one disk can be moved at a time.
        2. A move takes the top disk of one rod and places it on top of
           another rod.
        3. A larger disk can never be placed on top of a smaller disk.

    Print every move in the form "Move disk d from X to Y" and return the total
    number of moves, which is always 2^n - 1 (the minimum possible).

    Constraints:
        0 <= n <= 16

    Input:  n = 3
    Output: Move disk 1 from A to C
            Move disk 2 from A to B
            Move disk 1 from C to B
            Move disk 3 from A to C
            Move disk 1 from B to A
            Move disk 2 from B to C
            Move disk 1 from A to C
            Total moves: 7

    Input:  n = 0
    Output: Total moves: 0
    Explanation: There are no disks, so nothing moves.

    Input:  n = 1
    Output: Move disk 1 from A to C
            Total moves: 1

    Input:  n = 2
    Output: Move disk 1 from A to B
            Move disk 2 from A to C
            Move disk 1 from B to C
            Total moves: 3

    Input:  n = 16 (moves not printed)
    Output: Total moves: 65535
    Explanation: 2^16 - 1 = 65535.
*/

#include <iostream>
using namespace std;

// Move n-1 disks out of the way, move the largest disk, then move the n-1 disks on top of it: 2^n - 1 moves
int towerOfHanoi(int n, char from, char to, char via, bool print = true) {
    if (n == 0) return 0;

    int moves = towerOfHanoi(n - 1, from, via, to, print);
    if (print) cout << "Move disk " << n << " from " << from << " to " << to << endl;
    moves += 1 + towerOfHanoi(n - 1, via, to, from, print);
    return moves;
}

int main() {
    int tests[] = {3, 0, 1, 2};
    for (int n : tests) {
        int moves = towerOfHanoi(n, 'A', 'C', 'B');
        cout << "Total moves: " << moves << endl;
    }
    cout << "Total moves: " << towerOfHanoi(16, 'A', 'C', 'B', false) << endl;
    return 0;
}
