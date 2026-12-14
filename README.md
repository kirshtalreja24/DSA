# Data Structures and Algorithms in C++

Clean, runnable C++ implementations of common data structures and algorithms, plus 160+ classic interview problems from LeetCode, GeeksforGeeks and other sources, organized by topic. Every file has its own `main()`, so you can compile and run any file on its own.

## How each problem file is organized

Every problem file starts with a comment block that you can read without opening the problem online:

- **Title and source**, e.g. `Two Sum (LeetCode 1)`
- **Full problem statement**, including rules, notes and follow-ups
- **Constraints**, the input limits from the original problem
- **4-6 examples** with `Input`, `Output` and a short `Explanation`, covering edge cases such as empty input, a single element, negatives, duplicates, overflow and "no answer"

Below that is the solution, with a one-line comment above each function giving the idea and its time complexity. `main()` runs every example from the header and prints exactly the outputs listed there, so you can check your own solution against the same cases.

```cpp
/*
    Two Sum (LeetCode 1)

    Given an array of integers nums and an integer target, return the indices
    of the two numbers such that they add up to target.
    ...
    Constraints:
        2 <= nums.length <= 10^4
        -10^9 <= nums[i] <= 10^9
    ...
    Input:  nums = [2, 7, 11, 15], target = 9
    Output: [0, 1]
    Explanation: nums[0] + nums[1] = 2 + 7 = 9.
*/
```

Files about a technique rather than a single problem (sorting algorithms, heap, BST and graph basics, STL demos) show each operation on sample data instead.

## Topics

| Folder | What's inside |
|---|---|
| [Basics](Basics) | Arrays: Two Sum, stock buy/sell, Kadane's, sliding window, prefix sums, Dutch flag, 3Sum, merge intervals, trapping rain water, matrix spiral/rotation, patterns |
| [Math](Math) | Sieve, prime factorization, GCD/LCM, fast power, nCr mod p, Sqrt(x), reverse integer, happy number, Excel columns, bit manipulation (Single Number, counting bits, power of two) |
| [Recursion](Recursion) | Tower of Hanoi, generate parentheses, phone letter combinations, Josephus problem, K-th symbol in grammar, subsequences with a given sum, binary strings, grid paths |
| [Backtracking](Backtracking) | Subsets I/II, permutations I/II, combination sum I/II, N-Queens, Sudoku solver, word search, rat in a maze, palindrome partitioning, M-coloring |
| [Searching](Searching) | Binary search, lower/upper bound, rotated array, first/last position, peak element, 2D matrix, binary search on answer (Koko, aggressive cows, book allocation), median of two sorted arrays |
| [Sorting](Sorting) | Selection, bubble, insertion, merge, quick, shell, counting and radix sort on arrays; bubble, selection, insertion, merge, quick, counting and radix sort on linked lists; merge sorted array, kth largest (quickselect), count inversions, reverse pairs, largest number, sort by frequency |
| [Strings](Strings) | Pattern searching (brute force, KMP, Rabin-Karp, Z-algorithm), anagrams, palindromes, longest substring without repeats, minimum window substring, longest common prefix, atoi, Roman to integer |
| [Linked_List](Linked_List) | Singly, doubly and doubly circular linked lists, reverse, middle, cycle detection, merge two lists, remove nth from end, intersection, add two numbers, reverse in k-groups, rotate, odd-even, copy with random pointer, LRU cache, palindrome check |
| [Stack](Stack) | Array stack, min stack, stack using queues, next greater/smaller element, valid parentheses, infix to postfix/prefix, evaluate RPN, largest rectangle in histogram, daily temperatures, stock span, asteroid collision, remove K digits |
| [Queue](Queue) | Array queue, circular queue, circular deque, queue using stacks, queue reversal, sliding window maximum (deque), rotting oranges (BFS), first negative in every window, first non-repeating character, gas station, recent calls, binary numbers |
| [Hashing](Hashing) | Separate chaining, linear probing, double hashing, rehashing; contains duplicate, longest consecutive sequence, top K frequent, isomorphic strings, longest subarray with sum K, subarrays with XOR K, 4Sum II |
| [Heap](Heap) | Max/min heap, heapify, delete by value, heap sort, kth largest in a stream, merge K sorted lists, median from data stream, K closest points, task scheduler, last stone weight, reorganize string, kth smallest in sorted matrix |
| [Trees](Trees) | Traversals (recursive, iterative, Morris, zigzag, vertical, boundary), left/right/top/bottom views, tree properties, tree construction, serialize/deserialize, diameter, balanced check, same/symmetric tree, LCA, path sum, maximum path sum, BST operations, AVL tree |
| [Graphs](Graphs) | BFS/DFS, bipartite check, cycle detection, topological sort, shortest paths (Dijkstra, Bellman-Ford, Floyd-Warshall, 0-1 BFS, DAG), MST (Prim, Kruskal, Boruvka), DSU, bridges, articulation points, SCC (Kosaraju, Tarjan), Euler path (Hierholzer); islands, flood fill, clone graph, course schedule, word ladder, network delay, cheapest flights, provinces, surrounded regions, 01 matrix, min cost to connect points, minimum effort path, redundant connection, alien dictionary |
| [Dynamic_Programming](Dynamic_Programming) | Fibonacci (recursion, memoization, tabulation), climbing stairs, house robber, coin change, LIS, word break, subset sum / partition, 0/1 and unbounded knapsack, rod cutting, LCS and longest common substring, edit distance, unique paths, minimum path sum, triangle, longest palindromic subsequence, matrix chain multiplication, burst balloons, egg dropping, decode ways, stock with cooldown |
| [STL](STL) | Containers (vector, pair, tuple, map, set, unordered, stack, queue, deque, list, priority_queue), algorithms, iterators, string functions, bitset and bit builtins, lambdas, custom comparators for sort and priority_queue |

## How to run

You need a C++14 (or newer) compiler, such as g++.

```bash
g++ -std=c++14 Sorting/Sorting_Algorithms.cpp -o sorting
./sorting
```

All files compile with `g++ -std=c++14 -Wall -Wextra` with no warnings. A few use GCC builtins (`__builtin_popcount`, `__gcd`), so use g++ or clang rather than MSVC.

A few programs are interactive and read input from the keyboard: `Linked_List/Palindrome_Linked_List.cpp`, `Linked_List/Airline_Reservation_Sorted_List.cpp` and `Trees/BST_Insert_Search_Menu.cpp`.
