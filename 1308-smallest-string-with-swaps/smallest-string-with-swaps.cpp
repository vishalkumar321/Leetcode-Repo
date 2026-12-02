class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n = s.size();

        vector<vector<int>> adj(n);
        vector<bool> visited(n, false);

        for (auto& p : pairs) {
            int a = p[0];
            int b = p[1];

            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        for (int i = 0; i < n; i++) {
            if (visited[i])
                continue;

            queue<int> q;
            vector<int> indices;

            q.push(i);
            visited[i] = true;

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                indices.push_back(node);

                for (int next : adj[node]) {
                    if (!visited[next]) {
                        visited[next] = true;
                        q.push(next);
                    }
                }
            }

            string chars = "";

            for (int idx : indices) {
                chars += s[idx];
            }

            sort(indices.begin(), indices.end());
            sort(chars.begin(), chars.end());

            for (int j = 0; j < indices.size(); j++) {
                s[indices[j]] = chars[j];
            }
        }
        return s;
    }
};