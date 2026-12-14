# Time Complexity: Nested Loop Example

```cpp
for (i = 0; i < n; i++) {           // runs n times
    for (j = 1; j < n; j = j * 2) { // runs log(n) times per outer iteration
        stmt;                       // runs n * log(n) times
    }
}
```

Total: `n + 2n·log(n)`, so the time complexity is **O(n log n)**.

## Why the inner loop is log(n)

`j` takes the values 1, 2, 4, 8, 16, ... that is, 2^0, 2^1, 2^2, ...

The loop stops when `2^k = n`, so `k = log₂(n)`.
