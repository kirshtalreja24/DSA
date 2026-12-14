/*
    Asteroid Collision (LeetCode 735)

    Each asteroid's size is its absolute value and its sign is its direction
    (positive = right, negative = left). When two collide, the smaller one
    explodes; if they are the same size, both explode. Return the asteroids
    left after all collisions.

    Input:  asteroids = [5, 10, -5]
    Output: [5, 10]

    Input:  asteroids = [8, -8]
    Output: []

    Input:  asteroids = [10, 2, -5]
    Output: [10]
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
    cout << "[ ";
    for (int x : v) cout << x << " ";
    cout << "]" << endl;
}

int main() {
    print(asteroidCollision({5, 10, -5}));
    print(asteroidCollision({8, -8}));
    print(asteroidCollision({10, 2, -5}));
    return 0;
}
