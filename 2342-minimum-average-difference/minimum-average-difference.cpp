class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        vector<long long> prefix(n, 0);

        prefix[0] = nums[0];

        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + nums[i];
        }

        int ans = 0;
        int miniDiff = INT_MAX;
        int diff = 0;

        for (int i = 0; i < n; i++) {

            if (i == n - 1) {
                diff = prefix[n - 1] / n;
            } else {
                diff = abs((prefix[i] / (i + 1)) -
                           (prefix[n - 1] - prefix[i]) / (n - i - 1));
            }

            if (miniDiff > diff) {
                miniDiff = diff;
                ans = i;
            }
        }
        return ans;
    }
};