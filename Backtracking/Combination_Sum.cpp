/*
    Combination Sum (LeetCode 39)

    Given an array of distinct integers candidates and a target, return all unique
    combinations of candidates that sum to target. The same number may be chosen
    any number of times.

    Input:  candidates = [2, 3, 6, 7], target = 7
    Output: [[2, 2, 3], [7]]
*/

#include <iostream>
#include <vector>
using namespace std;

// At each index: take the number again (stay on the index) or move on to the next number
void findCombinations(int index, int target, const vector<int>& candidates,
                      vector<int>& current, vector<vector<int>>& result) {
    if (target == 0) {
        result.push_back(current);
        return;
    }
    if (index == (int)candidates.size() || target < 0) return;

    current.push_back(candidates[index]);
    findCombinations(index, target - candidates[index], candidates, current, result);
    current.pop_back();

    findCombinations(index + 1, target, candidates, current, result);
}

vector<vector<int>> combinationSum(const vector<int>& candidates, int target) {
    vector<vector<int>> result;
    vector<int> current;
    findCombinations(0, target, candidates, current, result);
    return result;
}

int main() {
    for (auto& combo : combinationSum({2, 3, 6, 7}, 7)) {
        for (int x : combo) cout << x << " ";
        cout << endl;
    }
    return 0;
}
