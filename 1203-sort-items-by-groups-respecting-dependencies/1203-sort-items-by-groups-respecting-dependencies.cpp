class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int groupCount = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = groupCount++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndeg(n, 0);

        vector<vector<int>> groupAdj(groupCount);
        vector<int> groupIndeg(groupCount, 0);

        for (int i = 0; i < n; i++) {
            for (int before : beforeItems[i]) {
                itemAdj[before].push_back(i);
                itemIndeg[i]++;

                int gb = group[before];
                int gi = group[i];

                if (gb != gi) {
                    groupAdj[gb].push_back(gi);
                    groupIndeg[gi]++;
                }
            }
        }

        auto topologicalSort = [&](int nodes,
                                   vector<vector<int>>& adj,
                                   vector<int>& indeg) {
            queue<int> q;
            for (int i = 0; i < nodes; i++) {
                if (indeg[i] == 0) q.push(i);
            }

            vector<int> order;
            order.reserve(nodes);

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                order.push_back(u);

                for (int v : adj[u]) {
                    if (--indeg[v] == 0) {
                        q.push(v);
                    }
                }
            }

            if ((int)order.size() != nodes) {
                return vector<int>();
            }

            return order;
        };

        vector<int> itemOrder = topologicalSort(n, itemAdj, itemIndeg);
        if (itemOrder.empty()) return {};

        vector<int> groupOrder = topologicalSort(groupCount, groupAdj, groupIndeg);
        if (groupOrder.empty()) return {};

        vector<vector<int>> itemsInGroup(groupCount);

        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);

        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }
        return ans;
    }
};