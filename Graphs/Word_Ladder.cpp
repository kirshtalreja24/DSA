/*
    Word Ladder (LeetCode 127)

    Transform beginWord into endWord by changing one letter at a time, where every
    intermediate word must be in wordList. Return the number of words in the
    shortest sequence (including both ends), or 0 if there is none.

    Input:  beginWord = "hit", endWord = "cog",
            wordList = ["hot", "dot", "dog", "lot", "log", "cog"]
    Output: 5
    (hit -> hot -> dot -> dog -> cog)

    Input:  beginWord = "hit", endWord = "cog",
            wordList = ["hot", "dot", "dog", "lot", "log"]
    Output: 0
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
    return 0;
}
