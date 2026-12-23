class Solution {
public:
    long long appealSum(string s) {
        int n = s.size();
        vector<int> last(26, -1);
        long long total = 0;
        long long endingSum = 0;

        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            endingSum += i - last[c];
            last[c] = i;
            total += endingSum;
        }

        return total;
    }
};