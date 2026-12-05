class Solution {
public:
    string resultingString(string s) {

        int n = s.length();
        stack<char> st;

        for (int i = 0; i < n; i++) {

            if (!st.empty() &&
                (abs(st.top() - s[i]) == 1 || abs(st.top() - s[i]) == 25)) {
                st.pop();
            } else {
                st.push(s[i]);
            }
        }

        string result = "";

        while (!st.empty()) {
            result.push_back(st.top());
            st.pop();
        }

        reverse(result.begin(), result.end());
        return result;
    }
};