#include "utils.h"
#include <chrono>

vector<int> bmhSearch(const string &T, const string &P, long long &comp)
{
    vector<int> result;
    int n = T.length();
    int m = P.length();

    if (m == 0 || m > n)
    {
        return result;
    }

    // Bước 1: Tạo bảng dịch chuyển cho 256 ký tự ASCII
    // Mặc định: ký tự không có trong P sẽ nhảy hết cả độ dài m
    vector<int> shift(256, m);

    // Với các ký tự có trong P (trừ ký tự cuối cùng P[m - 1]):
    // khoảng cách nhảy = khoảng cách từ ký tự đó đến cuối mẫu P
    for (int i = 0; i < m - 1; i++)
    {
        shift[(unsigned char)P[i]] = m - 1 - i;
    }

    // Bước 2: Duyệt văn bản T bằng các bước nhảy
    int i = 0;
    while (i <= n - m)
    {
        int j = m - 1; // Bắt đầu so từ ký tự CUỐI CÙNG của P

        // So ngược từ phải sang trái
        while (j >= 0 && compareChar(T[i + j], P[j], comp))
        {
            j--;
        }

        // Nếu j giảm xuống -1 nghĩa là đã khớp toàn bộ từ cuối về đầu
        if (j < 0)
        {
            result.push_back(i);
        }

        // Tra bảng shift theo ký tự nằm ở vị trí cuối đoạn hiện tại của T để nhảy tiếp
        i += shift[(unsigned char)T[i + m - 1]];
    }

    return result;
}

RunResult bmh_string_match(const string &T, const string &P)
{
    long long comp = 0;
    auto start = chrono::high_resolution_clock::now();

    vector<int> matches = bmhSearch(T, P, comp);

    auto end = chrono::high_resolution_clock::now();
    long long duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

    return {duration, comp, (int)matches.size()};
}
