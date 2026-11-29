class DisjointSet {
public:
    vector<int> parent, rank, size;

    DisjointSet(int n) {
        parent.resize(n + 1);
        rank.resize(n + 1, 0);
        size.resize(n + 1, 1);

        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    int findParent(int node) {
        if (node == parent[node])
            return node;
        return parent[node] = findParent(parent[node]);
    }

    bool find(int u, int v) {
        return findParent(u) == findParent(v);
    }

    void unionByRank(int u, int v) {
        int pu = findParent(u);
        int pv = findParent(v);

        if (pu == pv)
            return;

        if (rank[pv] < rank[pu]) {
            parent[pv] = pu;
        } else if (rank[pv] > rank[pu]) {
            parent[pu] = pv;
        } else {
            parent[pu] = pv;
            rank[pv]++;
        }
    }

    void unionBySize(int u, int v) {
        int pu = findParent(u);
        int pv = findParent(v);

        if (pu == pv)
            return;

        if (size[pu] < size[pv]) {
            parent[pu] = pv;
            size[pv] += size[pu];
        } else {
            parent[pv] = pu;
            size[pu] += size[pv];
        }
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        DisjointSet ds(n);
        vector<bool> ans;

        for (auto& req : requests) {
            int x = ds.findParent(req[0]);
            int y = ds.findParent(req[1]);

            if (x == y) {
                ans.push_back(true);
                continue;
            }

            bool check = true;

            for (auto& res : restrictions) {
                int u = ds.findParent(res[0]);
                int v = ds.findParent(res[1]);

                if ((x == u && y == v) || (x == v && y == u)) {
                    check = false;
                    break;
                }
            }

            if (check) {
                ans.push_back(true);
                ds.unionBySize(x, y);
            } else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};