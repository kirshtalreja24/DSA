/*
    Allocate Minimum Number of Pages (GeeksforGeeks)

    pages[i] is the number of pages in book i. Allocate the books to m students so
    that each student gets at least one book, each book goes to exactly one student,
    and every student gets a contiguous range of books. Minimize the maximum number
    of pages given to any one student. Return -1 if allocation is not possible.

    Input:  pages = [12, 34, 67, 90], m = 2
    Output: 113
    (student 1 gets 12 + 34 + 67 = 113, student 2 gets 90)
*/

#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

// Counts how many students are needed if no student may get more than limit pages
int studentsNeeded(const vector<int>& pages, int limit) {
    int students = 1;
    int current = 0;

    for (int p : pages) {
        if (current + p > limit) {
            students++;
            current = p;
        } else {
            current += p;
        }
    }
    return students;
}

// Binary search on the answer between the largest book and the total pages
int findPages(const vector<int>& pages, int m) {
    if (m > (int)pages.size()) return -1;

    int low = *max_element(pages.begin(), pages.end());
    int high = accumulate(pages.begin(), pages.end(), 0);
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (studentsNeeded(pages, mid) <= m) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

int main() {
    cout << findPages({12, 34, 67, 90}, 2) << endl;
    return 0;
}
