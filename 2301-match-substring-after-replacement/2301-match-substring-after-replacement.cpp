class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[256][256] = {};

        for (int i = 0; i < 256; ++i) {
            can[i][i] = true;
        }

        for (const auto& m : mappings) {
            can[(unsigned char)m[0]][(unsigned char)m[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int start = 0; start + m <= n; ++start) {
            bool ok = true;

            for (int j = 0; j < m; ++j) {
                unsigned char from = sub[j];
                unsigned char to = s[start + j];

                if (!can[from][to]) {
                    ok = false;
                    break;
                }
            }

            if (ok) return true;
        }
        return false;
    }
};