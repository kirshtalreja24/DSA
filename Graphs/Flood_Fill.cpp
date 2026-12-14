/*
    Flood Fill (LeetCode 733)

    Starting from pixel (sr, sc), change the color of that pixel and every pixel
    connected to it (up, down, left, right) that has the same original color.

    Input:  image = [[1, 1, 1], [1, 1, 0], [1, 0, 1]], sr = 1, sc = 1, color = 2
    Output: [[2, 2, 2], [2, 2, 0], [2, 0, 1]]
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

int main() {
    for (auto& row : floodFill({{1, 1, 1}, {1, 1, 0}, {1, 0, 1}}, 1, 1, 2)) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    return 0;
}
