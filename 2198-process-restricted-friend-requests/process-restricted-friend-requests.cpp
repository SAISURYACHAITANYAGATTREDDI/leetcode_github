class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n), rank(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;

        function<int(int)> find = [&](int x) {
            if (parent[x] != x) parent[x] = find(parent[x]);
            return parent[x];
        };

        vector<bool> ans;

        for (auto &req : requests) {
            int u = req[0], v = req[1];
            int ru = find(u), rv = find(v);

            if (ru == rv) {
                ans.push_back(true);
                continue;
            }

            bool ok = true;
            for (auto &res : restrictions) {
                int a = res[0], b = res[1];
                int ra = find(a), rb = find(b);

                if ((ra == ru && rb == rv) || (ra == rv && rb == ru)) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                if (rank[ru] < rank[rv]) swap(ru, rv);
                parent[rv] = ru;
                if (rank[ru] == rank[rv]) rank[ru]++;
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};