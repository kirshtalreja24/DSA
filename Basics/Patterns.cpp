#include <iostream>
using namespace std;

// Prints an inverted right-angled triangle of stars
void invertedStar(int n) {
    for (int line = 1; line <= n; line++) {
        for (int star = 1; star <= n - line + 1; star++) {
            cout << "*";
        }
        cout << endl;
    }
}

// Prints a rectangle with stars only on the border
void hollowRectangle(int rows, int cols) {
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= cols; j++) {
            if (i == 1 || i == rows || j == 1 || j == cols) {
                cout << "*";
            } else {
                cout << " ";
            }
        }
        cout << endl;
    }
}

// Prints one row of the butterfly: i stars, 2*(n-i) spaces, i stars
void butterflyRow(int n, int i) {
    for (int j = 1; j <= i; j++) cout << "*";
    for (int k = 1; k <= 2 * (n - i); k++) cout << " ";
    for (int j = 1; j <= i; j++) cout << "*";
    cout << endl;
}

// Prints a butterfly pattern of height 2n
void butterfly(int n) {
    for (int i = 1; i <= n; i++) butterflyRow(n, i);
    for (int i = n; i >= 1; i--) butterflyRow(n, i);
}

// Prints a centered star pyramid
void pyramid(int rows) {
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= rows - i; j++) {
            cout << " ";
        }
        for (int k = 1; k <= 2 * i - 1; k++) {
            cout << "*";
        }
        cout << endl;
    }
}

int main() {
    invertedStar(4);
    cout << endl;

    hollowRectangle(4, 6);
    cout << endl;

    butterfly(4);
    cout << endl;

    pyramid(4);

    return 0;
}
