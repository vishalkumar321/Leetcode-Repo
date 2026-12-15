class Solution {
public:
    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {

        int n = nums.size();
        unordered_map<int, int> mp;

        for (int i = 0; i < n; i++) {
            mp.insert({nums[i], i});
        }

        for (auto& it : operations) {
            int val = it[0];
            int upd = it[1];
            nums[mp[val]] = upd;
            mp[upd] = mp[val];
        }
        return nums;
    }
};