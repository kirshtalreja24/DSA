/*
    Flood Fill (LeetCode 733)

    You are given an image represented by an m x n grid of integers image,
    where image[i][j] represents the pixel value of the image. You are also
    given three integers sr, sc, and color. Your task is to perform a flood fill
    on the image starting from the pixel image[sr][sc].

    To perform a flood fill:
        1. Begin with the starting pixel and change its color to color.
        2. Perform the same process for each pixel that is directly adjacent
           (pixels that share a side with the original pixel, either
           horizontally or vertically) and shares the same color as the
           starting pixel.
        3. Keep repeating this process by checking neighboring pixels of the
           updated pixels and modifying their color if it matches the original
           color of the starting pixel.
        4. The process stops when there are no more adjacent pixels of the
           original color to update.

    Return the modified image after performing the flood fill.

    Constraints:
        m == image.length
        n == image[i].length
        1 <= m, n <= 50
        0 <= image[i][j], color < 2^16
        0 <= sr < m
        0 <= sc < n

    Input:  image = [[1, 1, 1], [1, 1, 0], [1, 0, 1]], sr = 1, sc = 1, color = 2
    Output: [[2, 2, 2], [2, 2, 0], [2, 0, 1]]
    Explanation: The bottom-right 1 touches the region only diagonally, so it
                 is not changed.

    Input:  image = [[0, 0, 0], [0, 0, 0]], sr = 0, sc = 0, color = 0
    Output: [[0, 0, 0], [0, 0, 0]]
    Explanation: The starting pixel already has the new color, nothing changes.

    Input:  image = [[5]], sr = 0, sc = 0, color = 3
    Output: [[3]]

    Input:  image = [[1, 0], [0, 1]], sr = 0, sc = 0, color = 3
    Output: [[3, 0], [0, 1]]

    Input:  image = [[4, 4], [4, 4]], sr = 1, sc = 0, color = 7
    Output: [[7, 7], [7, 7]]
*/

#include <iostream>
#include <vector>
using namespace std;

void fill(vector<vector<int>>& image, int i, int j, int original, int color) {
    if (i < 0 || j < 0 || i >= (int)image.size() || j >= (int)image[0].size()) return;
    if (image[i][j] != original) return;

    image[i][j] = color;
    fill(image, i + 1, j, original, color);
    fill(image, i - 1, j, original, color);
    fill(image, i, j + 1, original, color);
    fill(image, i, j - 1, original, color);
}

// If the pixel already has the new color there is nothing to do (and the DFS would never stop)
vector<vector<int>> floodFill(vector<vector<int>> image, int sr, int sc, int color) {
    if (image[sr][sc] != color) fill(image, sr, sc, image[sr][sc], color);
    return image;
}

void printImage(const vector<vector<int>>& image) {
    cout << "[";
    for (int i = 0; i < (int)image.size(); i++) {
        cout << (i > 0 ? ", [" : "[");
        for (int j = 0; j < (int)image[i].size(); j++) cout << (j > 0 ? ", " : "") << image[i][j];
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    printImage(floodFill({{1, 1, 1}, {1, 1, 0}, {1, 0, 1}}, 1, 1, 2));
    printImage(floodFill({{0, 0, 0}, {0, 0, 0}}, 0, 0, 0));
    printImage(floodFill({{5}}, 0, 0, 3));
    printImage(floodFill({{1, 0}, {0, 1}}, 0, 0, 3));
    printImage(floodFill({{4, 4}, {4, 4}}, 1, 0, 7));
    return 0;
}
