class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree) {

        int n = adj.size();

        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int next : adj[node]) {

                indegree[next]--;

                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        if (order.size() != n) {
            return {};
        }

        return order;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Assign unique groups to ungrouped items

        int groups = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = groups++;
            }
        }

        // Step 2: Create two graphs

        vector<vector<int>> groupAdj(groups);
        vector<vector<int>> itemAdj(n);

        vector<int> groupIndegree(groups, 0);
        vector<int> itemIndegree(n, 0);

        // Step 3: Build both graphs

        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                if (group[i] == group[prev]) {

                    itemAdj[prev].push_back(i);
                    itemIndegree[i]++;

                } else {

                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topological sort of groups

        vector<int> groupOrder = topoSort(groupAdj, groupIndegree);

        if (groupOrder.empty()) {
            return {};
        }

        // Step 5: Store items belonging to each group

        vector<vector<int>> groupItems(groups);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        // Step 6: Topological sort items inside each group

        vector<int> ans;

        for (int g : groupOrder) {

            queue<int> q;

            for (int item : groupItems[g]) {
                if (itemIndegree[item] == 0) {
                    q.push(item);
                }
            }

            int count = 0;

            while (!q.empty()) {

                int node = q.front();
                q.pop();

                ans.push_back(node);
                count++;

                for (int next : itemAdj[node]) {

                    itemIndegree[next]--;

                    if (itemIndegree[next] == 0) {
                        q.push(next);
                    }
                }
            }

            // Cycle detected inside this group

            if (count != groupItems[g].size()) {
                return {};
            }
        }

        return ans;
    }
};
