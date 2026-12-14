#include <iostream>
#include <vector>
using namespace std;

// Prints the board
void printBoard(const vector<vector<char>>& board) {
    for (const auto& row : board) {
        for (char cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    cout << endl;
}

// Checks whether a queen can be placed at (row, col), looking only at columns to the left
bool isSafe(int row, int col, const vector<vector<char>>& board, int n) {
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j] == 'Q') return false;
    }

    for (int j = col; j >= 0; j--) {
        if (board[row][j] == 'Q') return false;
    }

    for (int i = row, j = col; i < n && j >= 0; i++, j--) {
        if (board[i][j] == 'Q') return false;
    }

    return true;
}

// Places one queen per column and prints every valid board, returns the number of solutions
int solve(int col, vector<vector<char>>& board, int n) {
    if (col == n) {
        printBoard(board);
        return 1;
    }

    int count = 0;
    for (int row = 0; row < n; row++) {
        if (isSafe(row, col, board, n)) {
            board[row][col] = 'Q';
            count += solve(col + 1, board, n);
            board[row][col] = '.';
        }
    }
    return count;
}

int main() {
    int n = 4;
    vector<vector<char>> board(n, vector<char>(n, '.'));

    int solutions = solve(0, board, n);
    cout << "Total solutions for " << n << " queens: " << solutions << endl;

    return 0;
}
