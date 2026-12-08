class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long total = 0;
        for (int x : nums) total += x;

        long long prefix = 0;
        long long minDiff = LLONG_MAX;
        int answer = 0;

        for (int i = 0; i < n; i++) {
            prefix += nums[i];

            long long leftAvg = prefix / (i + 1);

            long long rightAvg = 0;
            int rightCount = n - i - 1;
            if (rightCount > 0) {
                rightAvg = (total - prefix) / rightCount;
            }

            long long diff = llabs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                answer = i;
            }
        }
        return answer;
    }
};