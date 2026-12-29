class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        vector<int> posS[26], posT[26];

        for (int i = 0; i < s.size(); i++) {
            posS[s[i] - 'a'].push_back(i);
            posT[t[i] - 'a'].push_back(i);
        }

        long long ans = 0;

        for (int i = 0; i < 26; i++) {
            for (int j = 0; j < posT[i].size(); j++) {
                ans += abs(posS[i][j] - posT[i][j]);
            }
        }
        return ans;
    }
};