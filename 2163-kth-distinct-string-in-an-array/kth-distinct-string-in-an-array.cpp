class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {

        int n = arr.size();
        unordered_map<string, int> mp;

        for (int i = 0; i < n; i++) {
            mp[arr[i]]++;
        }

        int j = 0;
        string ans = "";

        for (int i = 0; i < n; i++) {
            if (mp[arr[i]] > 1) {
                continue;
            } else if (j == k - 1) {
                ans = arr[i];
            }
            j++;
        }
        return ans;
    }
};