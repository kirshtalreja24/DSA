#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Prints all subsets of the characters of str
void findSubsets(const string& str, int index, const string& ans) {
    if (index == (int)str.size()) {
        cout << (ans.empty() ? "{}" : ans) << endl;
        return;
    }

    findSubsets(str, index + 1, ans + str[index]);
    findSubsets(str, index + 1, ans);
}

// Prints all subsequences of arr
void printSubsequences(int index, vector<int>& current, const vector<int>& arr) {
    if (index == (int)arr.size()) {
        if (current.empty()) cout << "{}";
        for (int x : current) cout << x << " ";
        cout << endl;
        return;
    }

    current.push_back(arr[index]);
    printSubsequences(index + 1, current, arr);

    current.pop_back();
    printSubsequences(index + 1, current, arr);
}

// Prints all permutations of the characters of str
void findPermutations(const string& str, const string& ans) {
    if (str.empty()) {
        cout << ans << endl;
        return;
    }

    for (int i = 0; i < (int)str.size(); i++) {
        string remaining = str.substr(0, i) + str.substr(i + 1);
        findPermutations(remaining, ans + str[i]);
    }
}

// Prints all permutations of arr (elements must be distinct)
void findPermutations(const vector<int>& arr, vector<int>& current, vector<bool>& used) {
    if (current.size() == arr.size()) {
        for (int x : current) cout << x << " ";
        cout << endl;
        return;
    }

    for (int i = 0; i < (int)arr.size(); i++) {
        if (used[i]) continue;

        used[i] = true;
        current.push_back(arr[i]);
        findPermutations(arr, current, used);
        current.pop_back();
        used[i] = false;
    }
}

int main() {
    cout << "Subsets of \"abc\":\n";
    findSubsets("abc", 0, "");

    vector<int> arr = {1, 2, 3};
    vector<int> current;

    cout << "\nSubsequences of {1, 2, 3}:\n";
    printSubsequences(0, current, arr);

    cout << "\nPermutations of \"abc\":\n";
    findPermutations("abc", "");

    vector<bool> used(arr.size(), false);
    current.clear();
    cout << "\nPermutations of {1, 2, 3}:\n";
    findPermutations(arr, current, used);

    return 0;
}
