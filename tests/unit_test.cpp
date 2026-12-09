// Chương trình đọc bộ test nhỏ để kiểm tra tính đúng đắn.

#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
#include "../src/utils.h"

using namespace std;

int main()
{
    cout << "=== KIEM TRA TINH DUNG DAN TREN BO TEST NHO CO DAP AN BIET TRUOC ===\n\n";

    ifstream in("tests/small_test.txt");
    if (!in.is_open())
    {
        cerr << "Loi: Khong tim thay tep tests/small_test.txt! Hay chay gen_tests.cpp truoc.\n";
        return 1;
    }

    int num_tests;
    in >> num_tests;

    for (int t = 1; t <= num_tests; t++)
    {
        int n, m, expected_ans;
        string T, P;

        in >> n >> m >> expected_ans;
        in.ignore();
        getline(in, T);
        getline(in, P);

        int res_naive = naive_string_match(T, P).match_count;
        int res_kmp = kmp_string_match(T, P).match_count;
        int res_rk = rabin_karp_double(T, P).match_count;
        int res_bmh = bmh_string_match(T, P).match_count;

        assert(res_naive == expected_ans && "Sai o thuat toan Vet can!");
        assert(res_kmp == expected_ans && "Sai o thuat toan KMP!");
        assert(res_rk == expected_ans && "Sai o thuat toan Rabin-Karp!");
        assert(res_bmh == expected_ans && "Sai o thuat toan BMH!");

        cout << "[PASS] Test nho " << t << " (N=" << n << ", M=" << m
             << ") -> Dap an chuan: " << expected_ans << " | Ca 4 thuat toan deu khop!\n";
    }
// Chương trình kiểm thử tính đúng đắn:
// 1. Kiểm thử trên bộ test nhỏ có đáp án biết trước (tests/small_test.txt)
// 2. Đối chiếu kết quả giữa 4 thuật toán trên dữ liệu ngẫu nhiên (DNA, Nhị phân, Tiếng Anh)

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cassert>
#include "../src/utils.h"

using namespace std;

int main()
{
    cout << "=== PHAN 1: KIEM TRA TREN BO TEST NHO CO DAP AN BIET TRUOC ===\n\n";

    ifstream in("tests/small_test.txt");
    if (!in.is_open())
    {
        cerr << "Loi: Khong tim thay tep tests/small_test.txt! Hay chay gen_tests.cpp truoc.\n";
        return 1;
    }

    int num_tests;
    in >> num_tests;

    for (int t = 1; t <= num_tests; t++)
    {
        int n, m, expected_ans;
        string T, P;

        in >> n >> m >> expected_ans;
        in.ignore();
        getline(in, T);
        getline(in, P);

        int res_naive = naive_string_match(T, P).match_count;
        int res_kmp   = kmp_string_match(T, P).match_count;
        int res_rk    = rabin_karp_double(T, P).match_count;
        int res_bmh   = bmh_string_match(T, P).match_count;

        assert(res_naive == expected_ans && "Sai o thuat toan Vet can!");
        assert(res_kmp == expected_ans && "Sai o thuat toan KMP!");
        assert(res_rk == expected_ans && "Sai o thuat toan Rabin-Karp!");
        assert(res_bmh == expected_ans && "Sai o thuat toan BMH!");

        cout << "[PASS] Test nho " << t << " (N=" << n << ", M=" << m
             << ") -> Dap an chuan: " << expected_ans << " | Ca 4 thuat toan deu khop!\n";
    }
    in.close();

    cout << "\n=== PHAN 2: DOI CHIEU 4 THUAT TOAN TREN 60 BO DU LIEU NGAU NHIEN ===\n\n";

    vector<string> alphabets = {"ATCG", "01", "abcdefghijklmnopqrstuvwxyz "};
    int total_random_tests = 60;

    for (int t = 1; t <= total_random_tests; t++)
    {
        string alpha = alphabets[t % 3];
        string T = generate_random_string(1000, alpha);
        // Nửa số test lấy mẫu cắt từ T (đảm bảo có khớp), nửa còn lại sinh ngẫu nhiên hoàn toàn
        string P = (t % 2 == 0) ? T.substr((t * 13) % 900, 10) : generate_random_string(5, alpha);

        int res_naive = naive_string_match(T, P).match_count;
        int res_kmp   = kmp_string_match(T, P).match_count;
        int res_rk    = rabin_karp_double(T, P).match_count;
        int res_bmh   = bmh_string_match(T, P).match_count;

        assert(res_naive == res_kmp && "Sai lech giua Naive va KMP tren du lieu ngau nhien!");
        assert(res_naive == res_rk  && "Sai lech giua Naive va Rabin-Karp tren du lieu ngau nhien!");
        assert(res_naive == res_bmh && "Sai lech giua Naive va BMH tren du lieu ngau nhien!");
    }

    cout << "[PASS] Ca 4 thuat toan cho ket qua khop 100% tren ca " << total_random_tests << " bo test ngau nhien!\n";
    cout << "\n=== TAT CA CAC THUAT TOAN DEU DAT CHUAN 100% ===\n";
    return 0;
}
    in.close();
    cout << "\n=== TAT CA CAC THUAT TOAN DEU DAT CHUAN 100% ===\n";
    return 0;
}
