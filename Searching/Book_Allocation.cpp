/*
    Allocate Minimum Number of Pages (GeeksforGeeks)

    You are given an array pages[], where pages[i] is the number of pages in the
    i-th book, and an integer m, the number of students. Allocate the books to the
    students so that:
    - each student gets at least one book,
    - each book is given to exactly one student,
    - each student gets a contiguous sequence of books.

    Out of all valid allocations, find the one where the student with the most
    pages has as few pages as possible, and return that number of pages.
    If it is not possible to give every student at least one book, return -1.

    Constraints:
    1 <= pages.size() <= 10^6
    1 <= pages[i] <= 10^3
    1 <= m <= 10^3

    Input:  pages = [12, 34, 67, 90], m = 2
    Output: 113
    Explanation: student 1 gets 12 + 34 + 67 = 113, student 2 gets 90.

    Input:  pages = [15, 17, 20], m = 5
    Output: -1
    Explanation: there are fewer books than students.

    Input:  pages = [22, 23, 67], m = 1
    Output: 112
    Explanation: the only student gets all the books.

    Input:  pages = [10, 20, 30, 40], m = 4
    Output: 40
    Explanation: each student gets exactly one book.

    Input:  pages = [10, 20, 30, 40], m = 2
    Output: 60
    Explanation: student 1 gets 10 + 20 + 30 = 60, student 2 gets 40.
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
    cout << findPages({15, 17, 20}, 5) << endl;
    cout << findPages({22, 23, 67}, 1) << endl;
    cout << findPages({10, 20, 30, 40}, 4) << endl;
    cout << findPages({10, 20, 30, 40}, 2) << endl;
    return 0;
}
