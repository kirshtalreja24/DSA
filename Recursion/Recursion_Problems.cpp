#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Reverses arr[left..right] using two pointers
void reverseArray(int arr[], int left, int right) {
    if (left >= right) return;
    swap(arr[left], arr[right]);
    reverseArray(arr, left + 1, right - 1);
}

// Checks whether str is a palindrome, comparing from both ends
bool isPalindrome(const string& str, int i = 0) {
    int n = str.length();
    if (i >= n / 2) return true;
    if (str[i] != str[n - i - 1]) return false;
    return isPalindrome(str, i + 1);
}

// Prints every subsequence whose sum equals target
void printSubsequencesWithSum(int index, vector<int>& current, int sum, int target, const int arr[], int n) {
    if (index == n) {
        if (sum == target) {
            for (int x : current) cout << x << " ";
            cout << endl;
        }
        return;
    }

    current.push_back(arr[index]);
    printSubsequencesWithSum(index + 1, current, sum + arr[index], target, arr, n);
    current.pop_back();

    printSubsequencesWithSum(index + 1, current, sum, target, arr, n);
}

// Prints only the first subsequence whose sum equals target
bool printAnySubsequenceWithSum(int index, vector<int>& current, int sum, int target, const int arr[], int n) {
    if (index == n) {
        if (sum == target) {
            for (int x : current) cout << x << " ";
            cout << endl;
            return true;
        }
        return false;
    }

    current.push_back(arr[index]);
    if (printAnySubsequenceWithSum(index + 1, current, sum + arr[index], target, arr, n)) return true;
    current.pop_back();

    return printAnySubsequenceWithSum(index + 1, current, sum, target, arr, n);
}

// Counts the subsequences whose sum equals target
int countSubsequencesWithSum(int index, int sum, int target, const int arr[], int n) {
    if (index == n) {
        return sum == target ? 1 : 0;
    }

    int take = countSubsequencesWithSum(index + 1, sum + arr[index], target, arr, n);
    int skip = countSubsequencesWithSum(index + 1, sum, target, arr, n);
    return take + skip;
}

// Prints all binary strings of length n with no two consecutive 1s
void binaryStrings(int n, int lastPlaced, const string& str) {
    if (n == 0) {
        cout << str << endl;
        return;
    }

    binaryStrings(n - 1, 0, str + "0");
    if (lastPlaced == 0) {
        binaryStrings(n - 1, 1, str + "1");
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    reverseArray(arr, 0, 4);
    cout << "Reversed array: ";
    for (int x : arr) cout << x << " ";
    cout << endl;

    cout << "Is 'racecar' a palindrome? " << (isPalindrome("racecar") ? "Yes" : "No") << endl;

    int nums[] = {1, 2, 1};
    vector<int> current;
    cout << "\nSubsequences of {1, 2, 1} with sum 2:\n";
    printSubsequencesWithSum(0, current, 0, 2, nums, 3);

    current.clear();
    cout << "\nAny one subsequence with sum 2:\n";
    printAnySubsequenceWithSum(0, current, 0, 2, nums, 3);

    int values[] = {3, 5, 6, 7};
    cout << "\nCount of subsequences of {3, 5, 6, 7} with sum 9: "
         << countSubsequencesWithSum(0, 0, 9, values, 4) << endl;

    cout << "\nBinary strings of length 3 with no consecutive 1s:\n";
    binaryStrings(3, 0, "");

    return 0;
}
