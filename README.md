# Đề tài 14: Phân tích và Thực nghiệm Các Thuật toán So khớp Chuỗi (String Matching)

Dự án cài đặt, kiểm thử tính đúng đắn và đánh giá hiệu năng thực nghiệm 4 thuật toán so khớp chuỗi kinh điển bằng ngôn ngữ **C++**, kết hợp phân tích trực quan bằng **Python (Matplotlib)**.

---

## 1. Danh sách Thuật toán Triển khai

1. **Vét cạn (Naive / Brute-Force):** Đối chiếu trực tiếp từng vị trí trượt trên văn bản ($O(nm)$).
2. **Knuth–Morris–Pratt (KMP):** Tận dụng mảng tiền tố – hậu tố dài nhất `LPS` để tránh quay lui con trỏ văn bản ($\Theta(n + m)$).
3. **Boyer–Moore–Horspool (BMH):** Đối chiếu từ phải sang trái kết hợp bảng dịch chuyển ký tự xấu `shift` (đạt hiệu năng dưới tuyến tính $\Omega(n/m)$ trong trường hợp tốt nhất).
4. **Rabin–Karp (Double Rolling Hash):** Sử dụng băm cuộn với hai cặp cơ số – modulo độc lập $(256, 10^9+7)$ và $(313, 10^9+9)$ để triệt tiêu xung đột băm ($\Theta(n + m)$ kỳ vọng).

---

## 2. Cấu trúc Thư mục Dự án

```text
Algorithm_String_Matching/
├── src/                        # Mã nguồn 4 thuật toán và chương trình đo đạc chính
│   ├── utils.h                 # Cấu trúc dữ liệu RunResult và bộ đếm phép so sánh
│   ├── naive.cpp               # Cài đặt thuật toán Vét cạn
│   ├── kmp.cpp                 # Cài đặt thuật toán KMP
│   ├── bmh.cpp                 # Cài đặt thuật toán Boyer–Moore–Horspool
│   ├── rabin_karp.cpp          # Cài đặt thuật toán Rabin–Karp (Double Hashing)
│   └── main.cpp                # Chạy benchmark 5 lần/test, tính trung bình & độ lệch chuẩn
├── tests/                      # Bộ sinh dữ liệu và kiểm thử tự động
│   ├── gen_tests.cpp           # Sinh 40 bộ dữ liệu (5 kịch bản × 8 kích thước n)
│   ├── unit_test.cpp           # Kiểm thử đơn vị (Unit Test) xác minh tính đúng đắn
│   ├── small_test.txt          # Dữ liệu kiểm thử nhanh
│   └── inputs/                 # Thư mục chứa 40 file dữ liệu đầu vào (.txt)
├── data/                       # Kết quả đo đạc và biểu đồ phân tích
│   ├── raw/                    # 5 file CSV lưu thời gian chạy & số phép so sánh
│   └── charts/                 # 9 biểu đồ PNG so sánh hiệu năng
├── scripts/
│   └── plot_charts.py          # Script Python vẽ biểu đồ tự động từ dữ liệu CSV
├── documents/                  # Báo cáo lý thuyết chi tiết cho từng nhóm thuật toán
│   ├── theory_TV1.md           # Phát biểu bài toán, Vét cạn & KMP
│   ├── theory_TV2.md           # Giải thuật Boyer–Moore–Horspool
│   └── theory_TV3.md           # Giải thuật Rabin–Karp & phân tích xung đột băm
├── leetcode/                   # Mã nguồn và minh chứng Accepted trên LeetCode
│   ├── code/                   # Code giải các bài tập ứng dụng trên LeetCode
│   └── accepted/               # Ảnh chụp màn hình kết quả Accepted
└── README.md                   # Tài liệu tổng quan dự án
```

---

## 3. Hướng dẫn Biên dịch và Chạy Thực nghiệm

Yêu cầu trình biên dịch hỗ trợ **C++17** trở lên (`g++`) và **Python 3** (có thư viện `pandas`, `matplotlib`).

### Bước 1: Kiểm thử tính đúng đắn (Unit Test)
```bash
g++ -O2 -std=c++17 tests/unit_test.cpp src/naive.cpp src/kmp.cpp src/bmh.cpp src/rabin_karp.cpp -o unit_test
./unit_test
```

### Bước 2: Sinh dữ liệu thực nghiệm (từ $n = 500$ đến $n = 500{,}000$)
```bash
g++ -O2 -std=c++17 tests/gen_tests.cpp -o gen_tests
./gen_tests
```

### Bước 3: Chạy đo đạc hiệu năng (Benchmark) và xuất CSV
```bash
g++ -O2 -std=c++17 src/main.cpp src/naive.cpp src/kmp.cpp src/bmh.cpp src/rabin_karp.cpp -o run_benchmark
./run_benchmark
```

### Bước 4: Vẽ biểu đồ phân tích
```bash
python scripts/plot_charts.py
```

---

## 4. Bài tập Ứng dụng Trực tuyến (LeetCode)

Nhóm đã cài đặt và nộp **Accepted** các bài toán chuẩn theo yêu cầu đề tài:
* **LeetCode 28** — *Find the Index of the First Occurrence in a String* (Naive / BMH / Rabin–Karp)
* **LeetCode 214** — *Shortest Palindrome* (KMP — mảng tiền tố `LPS`)
* **LeetCode 187** — *Repeated DNA Sequences* (Rabin-Karp)
* **LeetCode 1044** — *Longest Duplicate Substring* (Rabin–Karp Double Hashing + Tìm kiếm nhị phân)

