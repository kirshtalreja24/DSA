/*
    Count Subarrays with XOR K (InterviewBit)

    Return the number of contiguous subarrays whose XOR equals k.

    Input:  arr = [4, 2, 2, 6, 4], k = 6
    Output: 4
    ([4, 2], [4, 2, 2, 6, 4], [2, 2, 6], [6])
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// prefix ^ earlierPrefix = k means earlierPrefix = prefix ^ k, so count earlier prefixes with that value: O(n)
int countSubarraysWithXor(const vector<int>& arr, int k) {
    unordered_map<int, int> prefixCount;
    prefixCount[0] = 1;

    int prefix = 0, count = 0;
    for (int x : arr) {
        prefix ^= x;
        if (prefixCount.count(prefix ^ k)) {
            count += prefixCount[prefix ^ k];
        }
        prefixCount[prefix]++;
    }
    return count;
}

int main() {
    cout << countSubarraysWithXor({4, 2, 2, 6, 4}, 6) << endl;
    return 0;
}
