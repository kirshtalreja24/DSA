/*
    Combination Sum (LeetCode 39)

    Given an array of distinct integers candidates and a target integer target,
    return a list of all unique combinations of candidates where the chosen numbers
    sum to target. You may return the combinations in any order.

    The same number may be chosen from candidates an unlimited number of times.
    Two combinations are unique if the frequency of at least one of the chosen
    numbers is different. The test cases are generated such that the number of
    unique combinations that sum up to target is less than 150.

    Here the numbers in each combination appear in the same order as in candidates,
    and the combinations are listed in the order the program finds them.

    Constraints:
        1 <= candidates.length <= 30
        2 <= candidates[i] <= 40
        All elements of candidates are distinct.
        1 <= target <= 40

    Input:  candidates = [2, 3, 6, 7], target = 7
    Output: [[2, 2, 3], [7]]
    Explanation: 2 + 2 + 3 = 7 (2 is used twice) and 7 = 7.

    Input:  candidates = [2, 3, 5], target = 8
    Output: [[2, 2, 2, 2], [2, 3, 3], [3, 5]]

    Input:  candidates = [2], target = 1
    Output: []
    Explanation: No combination of 2s can add up to 1.

    Input:  candidates = [7], target = 7
    Output: [[7]]

    Input:  candidates = [8, 7, 4, 3], target = 11
    Output: [[8, 3], [7, 4], [4, 4, 3]]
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
    printCombinations(combinationSum({2, 3, 6, 7}, 7));
    printCombinations(combinationSum({2, 3, 5}, 8));
    printCombinations(combinationSum({2}, 1));
    printCombinations(combinationSum({7}, 7));
    printCombinations(combinationSum({8, 7, 4, 3}, 11));
    return 0;
}
