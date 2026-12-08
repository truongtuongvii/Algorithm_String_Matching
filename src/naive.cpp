#include "utils.h" 

vector<int> naiveSearch(const string& T, const string& P, long long& comp) {
    vector<int> result; 
    int n = T.length(); 
    int m = P.length(); 
    if (m == 0 || m > n) {
        return result;
    }
    for (int i = 0; i <= n - m; i++) {
        int j = 0; 
        while (j < m && compareChar(T[i + j], P[j], comp)) {
            j++;
        }

        if (j == m) {
            result.push_back(i);
        }
    }

    return result;
}
