class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string curr = "";
        int n = words.size();
        int i = 0;

        while (curr.size() < s.size() && i<n) {
            curr += words[i];
            i++;
        }
        return s == curr;
    }
};