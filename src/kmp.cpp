#include "utils.h"
#include <chrono>

// Hàm phụ: Xây dựng mảng lps (bảng tiền tố) cho mẫu P
// lps[i] = độ dài đoạn đầu dài nhất của P[0..i] mà cũng là đoạn cuối của P[0..i]
vector<int> buildLPS(const string &P, long long &comp)
{
    int m = P.length();
    vector<int> lps(m, 0); // Tạo mảng gồm m số 0 (vì lps[0] luôn bằng 0)

    int len = 0; // Độ dài của đoạn đầu-cuối khớp nhau trước đó
    int i = 1;   // Bắt đầu xét từ ký tự thứ 2 của mẫu P

    while (i < m)
    {
        if (compareChar(P[i], P[len], comp))
        {
            // Nếu 2 ký tự giống nhau -> tăng độ dài khớp lên 1 và lưu vào lps[i]
            len++;
            lps[i] = len;
            i++;
        }
        else
        {
            // Nếu khác nhau:
            if (len != 0)
            {
                // Lùi len về vị trí khớp ngắn hơn trước đó (KHÔNG tăng i)
                len = lps[len - 1];
            }
            else
            {
                // Không thể lùi thêm được nữa -> lps[i] = 0 và đi tiếp sang ký tự sau
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

// Hàm chính: Tìm kiếm KMP - Độ phức tạp O(n + m)
vector<int> kmpSearch(const string &T, const string &P, long long &comp)
{
    vector<int> result;
    int n = T.length();
    int m = P.length();

    if (m == 0 || m > n)
    {
        return result;
    }

    // Bước 1: Tạo mảng lps cho mẫu P
    vector<int> lps = buildLPS(P, comp);

    int i = 0; // Vị trí đang đứng trên văn bản T (chỉ tăng, không bao giờ lùi)
    int j = 0; // Vị trí đang đứng trên mẫu P

    // Bước 2: Duyệt văn bản T
    while (i < n)
    {
        if (compareChar(T[i], P[j], comp))
        {
            // Khớp ký tự -> cả hai cùng tiến lên 1 bước
            i++;
            j++;
        }

        if (j == m)
        {
            // Đã khớp đủ m ký tự -> lưu vị trí bắt đầu (i - j)
            result.push_back(i - j);
            // Nhảy j về lps[j - 1] để tiếp tục tìm các vị trí khớp tiếp theo (kể cả chồng lấn)
            j = lps[j - 1];
        }
        else if (i < n && !compareChar(T[i], P[j], comp))
        {
            // Nếu không khớp sau khi đã khớp được vài ký tự (j != 0)
            if (j != 0)
            {
                // Nhảy j về lps[j - 1], giữ nguyên i để so tiếp
                j = lps[j - 1];
            }
            else
            {
                // Nếu sai ngay từ ký tự đầu tiên của P (j == 0) -> chỉ cần dịch i lên 1
                i++;
            }
        }
    }

    return result;
}

RunResult kmp_string_match(const string &T, const string &P)
{
    long long comp = 0;
    auto start = chrono::high_resolution_clock::now();

    vector<int> matches = kmpSearch(T, P, comp);

    auto end = chrono::high_resolution_clock::now();
    long long duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

    return {duration, comp, (int)matches.size()};
}
