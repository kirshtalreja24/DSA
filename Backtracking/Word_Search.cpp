/*
    Word Search (LeetCode 79)

    Given an m x n grid of characters board and a string word, return true if word
    exists in the grid.

    The word can be constructed from letters of sequentially adjacent cells, where
    adjacent cells are horizontally or vertically neighboring (not diagonal). The
    same letter cell may not be used more than once in the word.

    Constraints:
        m == board.length
        n == board[i].length
        1 <= m, n <= 6
        1 <= word.length <= 15
        board and word consist of only lowercase and uppercase English letters.

    Input:  board = [['A', 'B', 'C', 'E'],
                     ['S', 'F', 'C', 'S'],
                     ['A', 'D', 'E', 'E']]
            word = "ABCCED"
    Output: true

    Input:  same board, word = "SEE"
    Output: true

    Input:  same board, word = "ABCB"
    Output: false
    Explanation: The second B would need the B cell to be used again.

    Input:  board = [['A']], word = "A"
    Output: true

    Input:  board = [['a', 'b'],
                     ['c', 'd']]
            word = "abcd"
    Output: false
    Explanation: b and c are only diagonal neighbours.

    Input:  same board, word = "acdb"
    Output: true

    Input:  board = [['a', 'a']], word = "aaa"
    Output: false
    Explanation: The board has only two cells, so a third letter would reuse one.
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
    vector<vector<char>> single = {{'A'}};
    vector<vector<char>> square = {{'a', 'b'}, {'c', 'd'}};
    vector<vector<char>> twoCells = {{'a', 'a'}};

    cout << boolalpha;
    cout << exist(board, "ABCCED") << endl;
    cout << exist(board, "SEE") << endl;
    cout << exist(board, "ABCB") << endl;
    cout << exist(single, "A") << endl;
    cout << exist(square, "abcd") << endl;
    cout << exist(square, "acdb") << endl;
    cout << exist(twoCells, "aaa") << endl;
    return 0;
}
