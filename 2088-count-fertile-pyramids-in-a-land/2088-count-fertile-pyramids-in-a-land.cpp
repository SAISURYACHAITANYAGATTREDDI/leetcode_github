class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        auto countDown = [](const vector<vector<int>>& g) -> int {
            int m = g.size(), n = g[0].size();
            vector<vector<int>> dp(m + 1, vector<int>(n + 2, 0));
            int total = 0;

            for (int i = m - 1; i >= 0; --i) {
                for (int j = 0; j < n; ++j) {
                    if (g[i][j] == 1) {
                        dp[i][j + 1] = 1 + min({
                            dp[i + 1][j],
                            dp[i + 1][j + 1],
                            dp[i + 1][j + 2]
                        });

                        total += dp[i][j + 1] - 1;
                    }
                }
            }

            return total;
        };
        int ans = countDown(grid);

        reverse(grid.begin(), grid.end());
        ans += countDown(grid);

        return ans;
    }
};