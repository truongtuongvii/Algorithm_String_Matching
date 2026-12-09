#include "utils.h"
#include <chrono>

// Hàm tìm kiếm Vét cạn (Naive / Brute-Force) - Độ phức tạp O(n * m)
vector<int> naiveSearch(const string &T, const string &P, long long &comp)
{
    vector<int> result;
    int n = T.length();
    int m = P.length();

    if (m == 0 || m > n)
    {
        return result;
    }

    for (int i = 0; i <= n - m; i++)
    {
        int j = 0;
        while (j < m && compareChar(T[i + j], P[j], comp))
        {
            j++;
        }

        if (j == m)
        {
            result.push_back(i);
        }
    }

    return result;
}

RunResult naive_string_match(const string &T, const string &P)
{
    long long comp = 0;
    auto start = chrono::high_resolution_clock::now();

    vector<int> matches = naiveSearch(T, P, comp);

    auto end = chrono::high_resolution_clock::now();
    long long duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

    return {duration, comp, (int)matches.size()};
}
