# BÁO CÁO LÝ THUYẾT — ĐỀ 14: SO KHỚP CHUỖI (THÀNH VIÊN 1)
**Phụ trách:** Phát biểu bài toán hình thức, Giải thuật Vét cạn (Naive / Brute Force) và Giải thuật Knuth–Morris–Pratt (KMP).

---

## 1. Phát biểu bài toán hình thức
* **Đầu vào (Input):**
  * Văn bản $T[0..n-1]$ có độ dài $n$.
  * Chuỗi mẫu $P[0..m-1]$ có độ dài $m$.
  * Các ký tự của $T$ và $P$ thuộc cùng một bảng chữ cái hữu hạn $\Sigma$ (tiếng Anh/Việt, chuỗi DNA $\{A, C, G, T\}$, hoặc chuỗi nhị phân $\{0, 1\}$).
* **Ràng buộc:** $1 \le m \le n$.
* **Đầu ra (Output):** Tập hợp tất cả các chỉ số dịch chuyển $s \in [0, n - m]$ thỏa mãn $T[s + j] = P[j]$ với mọi $0 \le j \le m - 1$.
* **Kích thước đầu vào:** Được đo bằng cặp $(n, m)$, trong đó $n = \vert{}T\vert{}$ và $m = \vert{}P\vert{}$.

---

## 2. Giải thuật Vét cạn (Naive / Brute Force)

### 2.1. Ý tưởng
Kiểm tra tuần tự mọi vị trí dịch chuyển hợp lệ $i \in [0, n - m]$. Tại mỗi vị trí $i$, so sánh trực tiếp từng ký tự của $P$ với đoạn con $T[i..i+m-1]$ từ trái sang phải. Khi phát hiện ký tự không khớp, dừng kiểm tra tại $i$ và dịch cửa sổ sang phải $1$ vị trí ($i + 1$).

### 2.2. Mã giả
```text
NAIVE-SEARCH(T, P):
  n = length(T)
  m = length(P)
  result = []
  if m == 0 or m > n:
      return result

  for i = 0 to n - m:
      j = 0
      while j < m and T[i + j] == P[j]:
          j = j + 1
      if j == m:
          result.append(i)
  return result
```

### 2.3. Ví dụ chạy tay
Cho $T = \text{"AAAB"}$ ($n = 4$) và $P = \text{"AB"}$ ($m = 2$). Các vị trí dịch chuyển hợp lệ: $i \in \{0, 1, 2\}$.
* **$i = 0$:** So sánh $T[0] = P[0]$ (`'A' == 'A'`, khớp, $j = 1$); $T[1] \ne P[1]$ (`'A' != 'B'`, lệch) $\rightarrow$ Dừng (2 phép so sánh).
* **$i = 1$:** So sánh $T[1] = P[0]$ (`'A' == 'A'`, khớp, $j = 1$); $T[2] \ne P[1]$ (`'A' != 'B'`, lệch) $\rightarrow$ Dừng (2 phép so sánh).
* **$i = 2$:** So sánh $T[2] = P[0]$ (`'A' == 'A'`, khớp, $j = 1$); $T[3] = P[1]$ (`'B' == 'B'`, khớp, $j = 2 = m$) $\rightarrow$ Ghi nhận vị trí $s = 2$ (2 phép so sánh).
* **Kết quả:** `[2]`. Tổng số phép so sánh ký tự: $6$.

### 2.4. Chứng minh tính đúng đắn
* **Bất biến vòng lặp trong:** Trước mỗi lần lặp của vòng `while` tại vị trí $i$, đoạn tiền tố độ dài $j$ đã khớp hoàn toàn: $T[i..i+j-1] = P[0..j-1]$.
* **Kết thúc vòng lặp trong:** Vòng lặp chỉ dừng khi $j = m$ (khớp đủ $m$ ký tự, tức $i$ là nghiệm hợp lệ) hoặc $T[i+j] \ne P[j]$ ($i$ không phải nghiệm).
* **Tính đầy đủ:** Vòng lặp ngoài duyệt toàn bộ miền dịch chuyển $[0, n - m]$ nên thuật toán luôn trả về đúng và đủ mọi vị trí xuất hiện của $P$ trong $T$.

### 2.5. Phân tích độ phức tạp và trường hợp xấu nhất
Gọi $C(n, m)$ là tổng số phép so sánh ký tự:
$$C(n, m) = \sum_{i=0}^{n-m} c_i \quad \text{với } 1 \le c_i \le m$$
* **Trường hợp tốt nhất ($\Omega(n)$):** Khi ký tự đầu $P[0]$ không xuất hiện trong $T$, mỗi vị trí $i$ chỉ tốn $c_i = 1$ phép so sánh:
  $$C_{\text{best}} = \sum_{i=0}^{n-m} 1 = n - m + 1 = \Omega(n)$$
* **Trường hợp xấu nhất ($O(nm)$ — Phân tích trọng tâm):** Xảy ra khi $T = \text{"A"}^n$ và $P = \text{"A"}^{m-1}\text{"B"}$. Tại mọi vị trí $i \in [0, n - m]$, thuật toán khớp liên tiếp $m - 1$ ký tự đầu rồi mới sai ở ký tự cuối cùng ($c_i = m$):
  $$C_{\text{worst}} = \sum_{i=0}^{n-m} m = m(n - m + 1) = \Theta(nm) = O(nm)$$
  Khi $m \approx n/2$, số phép so sánh đạt cực đại $\approx n^2 / 4$.
* **Trường hợp trung bình ($\Theta(n)$):** Với bảng chữ cái kích thước $\vert{}\Sigma\vert{}$ phân bố đều ngẫu nhiên, xác suất khớp $k$ ký tự đầu là $\vert{}\Sigma\vert{}^{-k}$. Số phép so sánh kỳ vọng tại mỗi vị trí là $\sum_{k=0}^{m-1} \vert{}\Sigma\vert{}^{-k} < \frac{\vert{}\Sigma\vert{}}{\vert{}\Sigma\vert{} - 1} \le 2$, cho thời gian trung bình $\Theta(n)$.
* **Độ phức tạp bộ nhớ phụ:** $\Theta(1)$ (chỉ dùng các biến chỉ số $i, j$, không tính mảng kết quả).

---

## 3. Giải thuật Knuth–Morris–Pratt (KMP)

### 3.1. Ý tưởng
Khắc phục nhược điểm lùi con trỏ văn bản của giải thuật Vét cạn bằng cách tiền xử lý mẫu $P$ để xây dựng **mảng tiền tố `lps` (Longest Proper Prefix which is also Suffix)**. Giá trị `lps[k]` lưu độ dài tiền tố thực sự dài nhất của $P[0..k]$ đồng thời là hậu tố của $P[0..k]$. Khi so khớp gặp sai lệch tại $T[i] \ne P[j]$ (với $j > 0$), thuật toán không lùi chỉ số $i$ trên $T$ mà dịch mẫu bằng cách gán $j = \text{lps}[j - 1]$, tận dụng lại phần tiền tố đã khớp trước đó.

### 3.2. Mã giả
```text
BUILD-LPS(P):
  m = length(P)
  lps = mảng gồm m phần tử bằng 0
  len = 0
  i = 1
  while i < m:
      if P[i] == P[len]:
          len = len + 1
          lps[i] = len
          i = i + 1
      else:
          if len != 0:
              len = lps[len - 1]
          else:
              lps[i] = 0
              i = i + 1
  return lps

KMP-SEARCH(T, P):
  n = length(T)
  m = length(P)
  result = []
  if m == 0 or m > n:
      return result

  lps = BUILD-LPS(P)
  i = 0, j = 0
  while i < n:
      if T[i] == P[j]:
          i = i + 1
          j = j + 1
      if j == m:
          result.append(i - j)
          j = lps[j - 1]
      else if i < n and T[i] != P[j]:
          if j != 0:
              j = lps[j - 1]
          else:
              i = i + 1
  return result
```

### 3.3. Ví dụ chạy tay
Cho $T = \text{"ABABDABAB"}$ ($n = 9$) và $P = \text{"ABAB"}$ ($m = 4$).

**Bước 1: Xây dựng mảng `lps` cho $P = \text{"ABAB"}$**
* `lps[0] = 0` (`"A"`).
* $i = 1$: `P[1]='B' != P[0]='A'`, `len = 0` $\Rightarrow$ `lps[1] = 0`.
* $i = 2$: `P[2]='A' == P[0]='A'` $\Rightarrow$ `len = 1`, `lps[2] = 1`.
* $i = 3$: `P[3]='B' == P[1]='B'` $\Rightarrow$ `len = 2`, `lps[3] = 2`.
* Kết quả mảng: `lps = [0, 0, 1, 2]`.

**Bước 2: So khớp trên $T$**
* $i = 0..3, j = 0..3$: Khớp liên tiếp `'A','B','A','B'` $\Rightarrow j = 4 = m$ $\rightarrow$ Ghi nhận vị trí $4 - 4 = 0$. Lùi $j = \text{lps}[3] = 2$.
* $i = 4, j = 2$: `T[4]='D' != P[2]='A'` $\Rightarrow$ Lùi $j = \text{lps}[1] = 0$.
* $i = 4, j = 0$: `T[4]='D' != P[0]='A'` và $j = 0$ $\Rightarrow$ Tăng $i = 5$.
* $i = 5..8, j = 0..3$: Khớp liên tiếp `'A','B','A','B'` $\Rightarrow j = 4 = m$ $\rightarrow$ Ghi nhận vị trí $9 - 4 = 5$. Lùi $j = \text{lps}[3] = 2$. Kết thúc vì $i = 9 = n$.
* **Kết quả:** `[0, 5]`.

### 3.4. Chứng minh tính đúng đắn
* **Bất biến vòng lặp:** Tại mọi thời điểm trong `KMP-SEARCH`, $j$ luôn là độ dài lớn nhất sao cho tiền tố $P[0..j-1]$ khớp với hậu tố của $T[0..i-1]$.
* Khi xảy ra sai lệch $T[i] \ne P[j]$ với $j > 0$, mọi dịch chuyển trung gian giữa vị trí hiện tại và vị trí mới $j' = \text{lps}[j - 1]$ đều không thể khớp vì vi phạm tính cực đại của `lps[j - 1]`. Do đó việc nhảy $j \leftarrow \text{lps}[j - 1]$ không bao giờ bỏ sót nghiệm hợp lệ.
* Khi $j = m$, ta tìm được vị trí khớp tại $i - m$, và gán $j = \text{lps}[m - 1]$ giúp tiếp tục tìm chính xác cả các vị trí khớp chồng lấn.

### 3.5. Phân tích độ phức tạp
Sử dụng phương pháp thế năng (Amortized Analysis):
* **Giai đoạn tiền xử lý (`BUILD-LPS`):** Biến `i` tăng tối đa $m - 1$ lần. Mỗi lần nhánh khớp chạy, `len` tăng tối đa $1$; mỗi lần nhánh lùi chạy, `len` giảm ít nhất $1$ nhưng luôn $\ge 0$. Do đó tổng số bước lùi không vượt quá $m - 1$. Tổng thời gian tiền xử lý là $\Theta(m)$.
* **Giai đoạn tìm kiếm (`KMP-SEARCH`):** Biến `i` chỉ tăng từ $0$ đến $n$ (tối đa $n$ lần). Biến `j` tăng tối đa $1$ mỗi khi `i` tăng, và giảm ít nhất $1$ mỗi khi lùi ($j \ge 0$). Vậy tổng số lần lặp vòng `while` tối đa là $2n$.
* **Độ phức tạp thời gian:**
  * Tốt nhất: $\Omega(n + m)$.
  * Xấu nhất: $O(n + m)$ (khắc phục hoàn toàn trường hợp $O(nm)$ của Vét cạn).
  * Trung bình: $\Theta(n + m)$.
* **Độ phức tạp bộ nhớ phụ:** $\Theta(m)$ để lưu mảng `lps`.
