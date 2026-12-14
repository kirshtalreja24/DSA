/*
    Combination Sum II (LeetCode 40)

    Given candidates (which may contain duplicates) and a target, return all unique
    combinations that sum to target. Each number may be used only once.

    Input:  candidates = [10, 1, 2, 7, 6, 1, 5], target = 8
    Output: [[1, 1, 6], [1, 2, 5], [1, 7], [2, 6]]
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Sorted input: at each level, skip a value equal to the previous one to avoid duplicate combinations
void findCombinations(int index, int target, const vector<int>& candidates,
                      vector<int>& current, vector<vector<int>>& result) {
    if (target == 0) {
        result.push_back(current);
        return;
    }

    for (int i = index; i < (int)candidates.size(); i++) {
        if (i > index && candidates[i] == candidates[i - 1]) continue;
        if (candidates[i] > target) break;

        current.push_back(candidates[i]);
        findCombinations(i + 1, target - candidates[i], candidates, current, result);
        current.pop_back();
    }
}

vector<vector<int>> combinationSum2(vector<int> candidates, int target) {
    sort(candidates.begin(), candidates.end());
    vector<vector<int>> result;
    vector<int> current;
    findCombinations(0, target, candidates, current, result);
    return result;
}

int main() {
    for (auto& combo : combinationSum2({10, 1, 2, 7, 6, 1, 5}, 8)) {
        for (int x : combo) cout << x << " ";
        cout << endl;
    }
    return 0;
}
