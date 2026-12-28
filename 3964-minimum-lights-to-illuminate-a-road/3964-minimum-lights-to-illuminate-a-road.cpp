class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> counts(n, 0);

        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int start = max(0, i - lights[i]);
                int end   = min(n - 1, i + lights[i]);
                counts[start]++;
                if (end + 1 < n) {
                    counts[end + 1]--;
                }
            }
        }

        for (int i = 1; i < n; ++i) {
            counts[i] += counts[i - 1];
        }

        int bulbs = 0;
        int consecutiveDark = 0;

        for (int i = 0; i < n; ++i) {
            if (counts[i] == 0) {
                consecutiveDark++;
                if (i == n - 1 || counts[i + 1] > 0) {
                    bulbs += (consecutiveDark + 2) / 3;
                    consecutiveDark = 0;
                }
            }
        }
        return bulbs;
    }
};