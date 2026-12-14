/*
    Surrounded Regions (LeetCode 130)

    You are given an m x n matrix board containing letters 'X' and 'O'. Capture
    regions that are surrounded:
        - Connect: a cell is connected to adjacent cells horizontally or
          vertically.
        - Region: to form a region, connect every 'O' cell.
        - Surround: the region is surrounded with 'X' cells if you can connect
          the region with 'X' cells and none of the region cells are on the
          edge of the board.

    To capture a surrounded region, replace all 'O's with 'X's in-place within
    the original board. You do not need to return anything. A region that has
    at least one cell on the edge of the board is never captured, and neither
    is any 'O' connected to it.

    Constraints:
        m == board.length
        n == board[i].length
        1 <= m, n <= 200
        board[i][j] is 'X' or 'O'.

    Input:  X X X X
            X O O X
            X X O X
            X O X X
    Output: X X X X
            X X X X
            X X X X
            X O X X
    Explanation: The bottom 'O' is on the edge, so it is not captured.

    Input:  X
    Output: X

    Input:  O O O
            O X O
            O O O
    Output: O O O
            O X O
            O O O
    Explanation: Every 'O' is on the edge.

    Input:  X X X X X
            X O O O X
            X O X O X
            X O O O X
            X X X X X
    Output: X X X X X
            X X X X X
            X X X X X
            X X X X X
            X X X X X
    Explanation: The ring of 'O's does not touch the edge, so all of it is captured.

    Input:  X O X
            X O X
            X X X
    Output: X O X
            X O X
            X X X
    Explanation: The middle 'O' is connected to the 'O' on the top edge.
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
    vector<vector<string>> examples = {
        {"XXXX", "XOOX", "XXOX", "XOXX"},
        {"X"},
        {"OOO", "OXO", "OOO"},
        {"XXXXX", "XOOOX", "XOXOX", "XOOOX", "XXXXX"},
        {"XOX", "XOX", "XXX"}
    };

    for (int k = 0; k < (int)examples.size(); k++) {
        if (k > 0) cout << endl;
        vector<string>& board = examples[k];
        solve(board);
        for (const string& row : board) {
            for (int j = 0; j < (int)row.size(); j++) cout << (j > 0 ? " " : "") << row[j];
            cout << endl;
        }
    }
    return 0;
}
