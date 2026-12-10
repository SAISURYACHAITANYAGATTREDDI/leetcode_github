class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;
        for (int i = 0; i < nums.size(); i++) {
            pos[nums[i]] = i;
        }

        for (auto& op : operations) {
            int oldValue = op[0];
            int newValue = op[1];

            int idx = pos[oldValue];
            nums[idx] = newValue;

            pos[newValue] = idx;
            pos.erase(oldValue);
        }

        return nums;
    }
};