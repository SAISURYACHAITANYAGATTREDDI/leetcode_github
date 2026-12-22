class Solution {
public:
    int minDeletion(string s, int k) {
        int n = s.length();
        map<char, int> mpp;
        for (int i = 0; i < n; i++) {
            mpp[s[i]]++;
        }

        int m = mpp.size();
        if (m <= k) return 0;

        vector<int> freq;
        for (auto &it : mpp) {
            freq.push_back(it.second);
        }
        sort(freq.begin(), freq.end());

        int deletions = 0;
        int toRemove = m - k;
        for (int i = 0; i < toRemove; i++) {
            deletions += freq[i];
        }
        return deletions;
    }
};