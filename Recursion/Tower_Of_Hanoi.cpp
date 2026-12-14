/*
    Tower of Hanoi

    Move n disks from rod A to rod C using rod B, following these rules:
    only one disk moves at a time, and a larger disk can never be placed on a
    smaller one. Print every move and the total number of moves.

    Input:  n = 3
    Output: Move disk 1 from A to C
            Move disk 2 from A to B
            Move disk 1 from C to B
            Move disk 3 from A to C
            Move disk 1 from B to A
            Move disk 2 from B to C
            Move disk 1 from A to C
            Total moves: 7
*/

#include <iostream>
using namespace std;

// Move n-1 disks out of the way, move the largest disk, then move the n-1 disks on top of it: 2^n - 1 moves
int towerOfHanoi(int n, char from, char to, char via) {
    if (n == 0) return 0;

    int moves = towerOfHanoi(n - 1, from, via, to);
    cout << "Move disk " << n << " from " << from << " to " << to << endl;
    moves += 1 + towerOfHanoi(n - 1, via, to, from);
    return moves;
}

int main() {
    int moves = towerOfHanoi(3, 'A', 'C', 'B');
    cout << "Total moves: " << moves << endl;
    return 0;
}
