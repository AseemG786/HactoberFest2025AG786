#include<iostream>
#include<vector>
using namespace std;

pair<int, vector<int>> maxTrianglePath(vector<vector<int>> triangle) {
    int n = triangle.size();
    if (n == 0) return {0, {}};
    vector<vector<int>> dp = triangle;
    vector<vector<int>> parent(n);
    for (int i = 0; i < n; i++) parent[i].resize(triangle[i].size(), -1);

    for (int i = n - 2; i >= 0; i--) {
        for (int j = 0; j < triangle[i].size(); j++) {
            if (dp[i + 1][j] >= dp[i + 1][j + 1]) {
                dp[i][j] = triangle[i][j] + dp[i + 1][j];
                parent[i][j] = j;
            } else {
                dp[i][j] = triangle[i][j] + dp[i + 1][j + 1];
                parent[i][j] = j + 1;
            }
        }
    }

    int maxSum = dp[0][0];
    vector<int> path;
    int row = 0, col = 0;
    while (row < n) {
        path.push_back(triangle[row][col]);
        if (row == n - 1) break;
        col = parent[row][col];
        row++;
    }
    return {maxSum, path};
}

int main() {
    int n;
    cout << "Enter number of rows: ";
    cin >> n;
    vector<vector<int>> triangle(n);

    cout << "Enter triangle values row by row:\n";
    for (int i = 0; i < n; i++) {
        triangle[i].resize(i + 1);
        for (int j = 0; j <= i; j++) cin >> triangle[i][j];
    }

    auto result = maxTrianglePath(triangle);

    cout << "\nMaximum Sum = " << result.first << endl;
    cout << "Path = ";
    for (int val : result.second) cout << val << " ";
    cout << endl;

    return 0;
}
