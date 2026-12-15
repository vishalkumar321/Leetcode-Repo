class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> ans;

        vector<vector<bool>> visited(m, vector<bool>(n, false));
        queue<pair<int, int>> q;

        int delRow[4] = {0, 1, 0, -1};
        int delCol[4] = {1, 0, -1, 0};

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                vector<int> curr(4, 0);

                if (land[i][j] == 1 && !visited[i][j]) {
                    q.push({i, j});
                    visited[i][j] = true;
                    curr[0] = i;
                    curr[1] = j;

                    while (!q.empty()) {
                        int row = q.front().first;
                        int col = q.front().second;
                        q.pop();

                        for (int k = 0; k < 4; k++) {
                            int nrow = row + delRow[k];
                            int ncol = col + delCol[k];

                            if (nrow >= 0 && nrow < m && ncol >= 0 &&
                                ncol < n && land[nrow][ncol] == 1 &&
                                !visited[nrow][ncol]) {
                                visited[nrow][ncol] = true;
                                q.push({nrow, ncol});

                                if (curr[2] < nrow || curr[3] < ncol) {
                                    curr[2] = nrow;
                                    curr[3] = ncol;
                                }
                            }
                        }
                    }
                    if (curr[2] == 0 && curr[3] == 0) {
                        curr[2] = i;
                        curr[3] = j;
                    }
                    ans.push_back(curr);
                }
            }
        }
        return ans;
    }
};