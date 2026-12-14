/*
    Combination Sum II (LeetCode 40)

    Given a collection of candidate numbers (candidates) and a target number
    (target), find all unique combinations in candidates where the candidate
    numbers sum to target.

    Each number in candidates may only be used once in the combination.
    candidates may contain duplicate values, but the solution set must not
    contain duplicate combinations.

    Here each combination is listed in ascending order, and the combinations
    themselves are listed in ascending (lexicographic) order.

    Constraints:
        1 <= candidates.length <= 100
        1 <= candidates[i] <= 50
        1 <= target <= 30

    Input:  candidates = [10, 1, 2, 7, 6, 1, 5], target = 8
    Output: [[1, 1, 6], [1, 2, 5], [1, 7], [2, 6]]

    Input:  candidates = [2, 5, 2, 1, 2], target = 5
    Output: [[1, 2, 2], [5]]

    Input:  candidates = [1, 1, 1, 1], target = 2
    Output: [[1, 1]]
    Explanation: Any two of the 1s give the same combination, so it is listed once.

    Input:  candidates = [3, 4], target = 2
    Output: []
    Explanation: Every candidate is larger than the target.

    Input:  candidates = [5], target = 5
    Output: [[5]]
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

// Prints the combinations as [[a, b], [c]]
void printCombinations(const vector<vector<int>>& combos) {
    cout << "[";
    for (int i = 0; i < (int)combos.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "[";
        for (int j = 0; j < (int)combos[i].size(); j++) {
            if (j > 0) cout << ", ";
            cout << combos[i][j];
        }
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    printCombinations(combinationSum2({10, 1, 2, 7, 6, 1, 5}, 8));
    printCombinations(combinationSum2({2, 5, 2, 1, 2}, 5));
    printCombinations(combinationSum2({1, 1, 1, 1}, 2));
    printCombinations(combinationSum2({3, 4}, 2));
    printCombinations(combinationSum2({5}, 5));
    return 0;
}
