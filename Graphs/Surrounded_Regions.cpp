/*
    Surrounded Regions (LeetCode 130)

    Capture every region of 'O' that is completely surrounded by 'X' (not
    connected to the border) by flipping it to 'X'.

    Input:  X X X X
            X O O X
            X X O X
            X O X X
    Output: X X X X
            X X X X
            X X X X
            X O X X
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

void markSafe(vector<string>& board, int i, int j) {
    if (i < 0 || j < 0 || i >= (int)board.size() || j >= (int)board[0].size() || board[i][j] != 'O') return;

    board[i][j] = '#';
    markSafe(board, i + 1, j);
    markSafe(board, i - 1, j);
    markSafe(board, i, j + 1);
    markSafe(board, i, j - 1);
}

// Only regions touching the border survive: mark them from the border, flip the rest, then restore the marks
void solve(vector<string>& board) {
    int rows = board.size(), cols = board[0].size();
    for (int i = 0; i < rows; i++) {
        markSafe(board, i, 0);
        markSafe(board, i, cols - 1);
    }
    for (int j = 0; j < cols; j++) {
        markSafe(board, 0, j);
        markSafe(board, rows - 1, j);
    }

    for (string& row : board) {
        for (char& c : row) {
            if (c == 'O') c = 'X';
            else if (c == '#') c = 'O';
        }
    }
}

int main() {
    vector<string> board = {"XXXX", "XOOX", "XXOX", "XOXX"};
    solve(board);
    for (const string& row : board) {
        for (char c : row) cout << c << " ";
        cout << endl;
    }
    return 0;
}
