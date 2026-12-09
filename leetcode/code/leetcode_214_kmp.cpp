class Solution {
private:
    
    vector<int> buildLPS(const string& P) {
        int m = P.length();
        vector<int> lps(m, 0);

        int len = 0;
        int i = 1;

        while (i < m) {
            if (P[i] == P[len]) {
                len++;
                lps[i] = len;
                i++;
            } else {
                if (len != 0) {
                    len = lps[len - 1];
                } else {
                    lps[i] = 0;
                    i++;
                }
            }
        }
        return lps;
    }

public:
    string shortestPalindrome(string s) {
        string rev = s;
        reverse(rev.begin(), rev.end());
        string combined = s + "#" + rev;
        vector<int> lps = buildLPS(combined);

        int longestPalinPrefix = lps.back();
        return rev.substr(0, s.length() - longestPalinPrefix) + s;
    }
};
