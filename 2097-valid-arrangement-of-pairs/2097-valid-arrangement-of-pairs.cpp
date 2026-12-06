class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> indegree, outdegree;

        for (auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outdegree[u]++;
            indegree[v]++;
        }

        int start = pairs[0][0];
        for (auto& [u, deg] : outdegree) {
            if (outdegree[u] - indegree[u] == 1) {
                start = u;
                break;
            }
        }

        vector<int> stack = {start};
        vector<int> route;

        while (!stack.empty()) {
            int u = stack.back();

            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                stack.push_back(v);
            } else {
                route.push_back(u);
                stack.pop_back();
            }
        }

        reverse(route.begin(), route.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());

        for (int i = 0; i + 1 < route.size(); i++) {
            ans.push_back({route[i], route[i + 1]});
        }
        return ans;
    }
};