class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();
        vector<vector<int>> result;

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (land[i][j] == 1 &&
                    (i == 0 || land[i - 1][j] == 0) &&
                    (j == 0 || land[i][j - 1] == 0)) {

                    int bottom = i;
                    int right = j;

                    while (bottom + 1 < m && land[bottom + 1][j] == 1) {
                        ++bottom;
                    }

                    while (right + 1 < n && land[i][right + 1] == 1) {
                        ++right;
                    }
                    result.push_back({i, j, bottom, right});
                }
            }
        }
        return result;
    }
};