/*
    Word Search (LeetCode 79)

    Given a grid of characters and a word, return true if the word can be built
    from letters of sequentially adjacent cells (up, down, left, right). A cell
    may not be used more than once.

    Input:  board = [['A', 'B', 'C', 'E'],
                     ['S', 'F', 'C', 'S'],
                     ['A', 'D', 'E', 'E']]
            word = "ABCCED"
    Output: true

    Input:  same board, word = "ABCB"
    Output: false
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Matches word[index] at (i, j), marks the cell as used, and tries all four neighbours
bool search(vector<vector<char>>& board, const string& word, int index, int i, int j) {
    if (index == (int)word.size()) return true;
    if (i < 0 || j < 0 || i >= (int)board.size() || j >= (int)board[0].size()) return false;
    if (board[i][j] != word[index]) return false;

    char saved = board[i][j];
    board[i][j] = '#';

    bool found = search(board, word, index + 1, i + 1, j) ||
                 search(board, word, index + 1, i - 1, j) ||
                 search(board, word, index + 1, i, j + 1) ||
                 search(board, word, index + 1, i, j - 1);

    board[i][j] = saved;
    return found;
}

bool exist(vector<vector<char>>& board, const string& word) {
    for (int i = 0; i < (int)board.size(); i++) {
        for (int j = 0; j < (int)board[0].size(); j++) {
            if (search(board, word, 0, i, j)) return true;
        }
    }
    return false;
}

int main() {
    vector<vector<char>> board = {
        {'A', 'B', 'C', 'E'},
        {'S', 'F', 'C', 'S'},
        {'A', 'D', 'E', 'E'}
    };

    cout << boolalpha;
    cout << exist(board, "ABCCED") << endl;
    cout << exist(board, "ABCB") << endl;
    return 0;
}
