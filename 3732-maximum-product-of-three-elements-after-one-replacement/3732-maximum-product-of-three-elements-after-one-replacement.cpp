class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        const long long M = 100000; 
        vector<long long> a(nums.begin(), nums.end());

        long long max1 = 0, max2 = 0;
        for (long long x : a) {
            long long ax = llabs(x);
            if (ax >= max1) {
                max2 = max1;
                max1 = ax;
            } else if (ax > max2) {
                max2 = ax;
            }
        }

        long long maxPairAbs = max1 * max2;
        long long replacementBest = M * maxPairAbs;

        if (n == 3) {
            return replacementBest;
        }

        sort(a.begin(), a.end());

        long long bestOriginal = max(
            a[n - 1] * a[n - 2] * a[n - 3],
            a[0] * a[1] * a[n - 1]
        );
        return max(bestOriginal, replacementBest);
    }
};