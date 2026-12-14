/*
    Word Ladder (LeetCode 127)

    A transformation sequence from word beginWord to word endWord using a
    dictionary wordList is a sequence of words
    beginWord -> s1 -> s2 -> ... -> sk such that:
        - Every adjacent pair of words differs by a single letter.
        - Every s_i for 1 <= i <= k is in wordList. Note that beginWord does
          not need to be in wordList.
        - sk == endWord

    Given two words, beginWord and endWord, and a dictionary wordList, return
    the number of words in the shortest transformation sequence from beginWord
    to endWord, or 0 if no such sequence exists.

    Constraints:
        1 <= beginWord.length <= 10
        endWord.length == beginWord.length
        1 <= wordList.length <= 5000
        wordList[i].length == beginWord.length
        beginWord, endWord, and wordList[i] consist of lowercase English letters.
        beginWord != endWord
        All the words in wordList are unique.

    Input:  beginWord = "hit", endWord = "cog",
            wordList = ["hot", "dot", "dog", "lot", "log", "cog"]
    Output: 5
    Explanation: hit -> hot -> dot -> dog -> cog has 5 words.

    Input:  beginWord = "hit", endWord = "cog",
            wordList = ["hot", "dot", "dog", "lot", "log"]
    Output: 0
    Explanation: endWord "cog" is not in wordList.

    Input:  beginWord = "a", endWord = "c", wordList = ["a", "b", "c"]
    Output: 2
    Explanation: a -> c changes one letter.

    Input:  beginWord = "hot", endWord = "dog", wordList = ["hot", "dog"]
    Output: 0
    Explanation: "hot" and "dog" differ in two letters and there is no word between them.

    Input:  beginWord = "hit", endWord = "hot", wordList = ["hot"]
    Output: 2
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_set>
using namespace std;

// BFS where each word is a node and neighbours differ by one letter.
// A word is removed from the set when first reached, so it is never visited twice
int ladderLength(const string& beginWord, const string& endWord, const vector<string>& wordList) {
    unordered_set<string> words(wordList.begin(), wordList.end());
    if (!words.count(endWord)) return 0;

    queue<pair<string, int>> q;
    q.push({beginWord, 1});
    words.erase(beginWord);

    while (!q.empty()) {
        string word = q.front().first;
        int steps = q.front().second;
        q.pop();
        if (word == endWord) return steps;

        for (int i = 0; i < (int)word.size(); i++) {
            char original = word[i];
            for (char c = 'a'; c <= 'z'; c++) {
                word[i] = c;
                if (words.count(word)) {
                    words.erase(word);
                    q.push({word, steps + 1});
                }
            }
            word[i] = original;
        }
    }
    return 0;
}

int main() {
    cout << ladderLength("hit", "cog", {"hot", "dot", "dog", "lot", "log", "cog"}) << endl;
    cout << ladderLength("hit", "cog", {"hot", "dot", "dog", "lot", "log"}) << endl;
    cout << ladderLength("a", "c", {"a", "b", "c"}) << endl;
    cout << ladderLength("hot", "dog", {"hot", "dog"}) << endl;
    cout << ladderLength("hit", "hot", {"hot"}) << endl;
    return 0;
}
