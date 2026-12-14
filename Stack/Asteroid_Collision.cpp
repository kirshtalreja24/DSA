/*
    Asteroid Collision (LeetCode 735)

    We are given an array asteroids of integers representing asteroids in a row.
    The index of an asteroid in the array is its relative position in space.

    For each asteroid, the absolute value is its size and the sign is its
    direction: positive means it moves right, negative means it moves left.
    All asteroids move at the same speed.

    Find the state of the asteroids after all collisions:
    - If two asteroids meet, the smaller one explodes.
    - If both are the same size, both explode.
    - Two asteroids moving in the same direction never meet.

    Return the remaining asteroids in their original left to right order.

    Constraints:
    - 2 <= asteroids.length <= 10^4
    - -1000 <= asteroids[i] <= 1000
    - asteroids[i] != 0

    Input:  asteroids = [5, 10, -5]
    Output: [5, 10]
    Explanation: 10 and -5 collide and -5 explodes; 5 and 10 never meet.

    Input:  asteroids = [8, -8]
    Output: []
    Explanation: Same size, so both explode.

    Input:  asteroids = [10, 2, -5]
    Output: [10]
    Explanation: -5 destroys 2, then 10 destroys -5.

    Input:  asteroids = [-2, -1, 1, 2]
    Output: [-2, -1, 1, 2]
    Explanation: Left movers are already on the left, so nothing ever meets.

    Input:  asteroids = [1, -2, -2, -2]
    Output: [-2, -2, -2]
    Explanation: The first -2 destroys 1, the rest have nothing to hit.

    Input:  asteroids = [3, 5, -6, 2, -1, 4]
    Output: [-6, 2, 4]
    Explanation: -6 destroys 5 and 3; 2 destroys -1; 4 moves right with 2.
*/

#include <iostream>
#include <vector>
using namespace std;

// The result works as a stack: a left-moving asteroid only collides with right-moving ones on top
vector<int> asteroidCollision(const vector<int>& asteroids) {
    vector<int> st;

    for (int a : asteroids) {
        bool alive = true;
        while (alive && a < 0 && !st.empty() && st.back() > 0) {
            if (st.back() < -a) {
                st.pop_back();
            } else {
                if (st.back() == -a) st.pop_back();
                alive = false;
            }
        }
        if (alive) st.push_back(a);
    }
    return st;
}

void print(const vector<int>& v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]" << endl;
}

int main() {
    print(asteroidCollision({5, 10, -5}));
    print(asteroidCollision({8, -8}));
    print(asteroidCollision({10, 2, -5}));
    print(asteroidCollision({-2, -1, 1, 2}));
    print(asteroidCollision({1, -2, -2, -2}));
    print(asteroidCollision({3, 5, -6, 2, -1, 4}));
    return 0;
}
