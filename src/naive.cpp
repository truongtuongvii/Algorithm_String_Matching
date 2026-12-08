#include "utils.h"
#include <chrono>

// vector<int> naiveSearch(const string &T, const string &P, long long &comp)
// {
//     vector<int> result; // Mảng lưu các vị trí tìm thấy
//     int n = T.length(); // Độ dài văn bản T
//     int m = P.length(); // Độ dài mẫu P

//     // Nếu mẫu P rỗng hoặc dài hơn văn bản T thì chắc chắn không tìm thấy
//     if (m == 0 || m > n)
//     {
//         return result;
//     }

//     // Vòng lặp ngoài: thử mọi vị trí bắt đầu i từ 0 đến (n - m)
//     // Ví dụ: T dài 4 ("AAAB"), P dài 2 ("AB") -> chỉ cần thử i = 0, 1, 2 (vì 4 - 2 = 2)
//     for (int i = 0; i <= n - m; i++)
//     {
//         int j = 0; // j là vị trí ký tự đang xét trong mẫu P

//         // Vòng lặp trong: so sánh từng ký tự của T (từ vị trí i+j) với P (từ vị trí j)
//         // Nếu vẫn còn ký tự để so (j < m) VÀ 2 ký tự giống nhau -> tăng j lên để so tiếp
//         while (j < m && compareChar(T[i + j], P[j], comp))
//         {
//             j++;
//         }

//         // Nếu vòng lặp dừng mà j đi hết được độ dài m -> nghĩa là khớp toàn bộ mẫu P!
//         if (j == m)
//         {
//             result.push_back(i); // Lưu vị trí i vào danh sách kết quả
//         }
//     }

//     return result;
// }

RunResult naive_string_match(const string &T, const string &P)
{
    long long comp = 0;
    auto start = chrono::high_resolution_clock::now();

    vector<int> matches = naiveSearch(T, P, comp);

    auto end = chrono::high_resolution_clock::now();
    long long duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

    return {duration, comp, (int)matches.size()};
}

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
