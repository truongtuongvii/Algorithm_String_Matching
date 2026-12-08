# BÁO CÁO LÝ THUYẾT — ĐỀ 14: SO KHỚP CHUỖI (THÀNH VIÊN 2)
**Phụ trách:** Giải thuật Boyer–Moore–Horspool (BMH).

---

## 1. Giải thuật Boyer–Moore–Horspool (BMH)

### 1.1. Ý tưởng
Boyer–Moore–Horspool là phiên bản rút gọn và thực dụng của thuật toán Boyer–Moore, chỉ sử dụng **quy tắc ký tự xấu (Bad Character Heuristic)**. Thuật toán đối chiếu các ký tự của mẫu $P$ với cửa sổ văn bản $T[i..i+m-1]$ theo chiều từ **phải sang trái** (từ $m - 1$ về $0$). Bất kể sai lệch xảy ra ở vị trí nào (hoặc khi đã khớp toàn bộ mẫu), thuật toán luôn tra bảng dịch chuyển `shift` dựa trên **ký tự cuối cùng của cửa sổ trên văn bản** là $T[i + m - 1]$ để nhảy mẫu sang phải một khoảng an toàn (tối đa $m$ bước).

### 1.2. Mã giả
```text
BUILD-SHIFT-TABLE(P):
  m = length(P)
  shift = mảng 256 phần tử khởi tạo bằng m
  for k = 0 to m - 2:
      shift[P[k]] = m - 1 - k
  return shift

BMH-SEARCH(T, P):
  n = length(T)
  m = length(P)
  result = []
  if m == 0 or m > n:
      return result

  shift = BUILD-SHIFT-TABLE(P)
  i = 0
  while i <= n - m:
      j = m - 1
      while j >= 0 and T[i + j] == P[j]:
          j = j - 1
      if j < 0:
          result.append(i)
      i = i + shift[T[i + m - 1]]
  return result
```

### 1.3. Ví dụ chạy tay
Cho $T = \text{"TRUSTHARDTOOTHBRUSHES"}$ ($n = 21$) và $P = \text{"TOOTH"}$ ($m = 5$).

**Bước 1: Xây dựng bảng dịch chuyển `shift` cho $P = \text{"TOOTH"}$**
* Xét các chỉ số $k \in \{0, 1, 2, 3\}$ (bỏ qua ký tự cuối `P[4] = 'H'`):
  * $k = 0$ (`'T'`): `shift['T'] = 5 - 1 - 0 = 4`
  * $k = 1$ (`'O'`): `shift['O'] = 5 - 1 - 1 = 3`
  * $k = 2$ (`'O'`): `shift['O'] = 5 - 1 - 2 = 2` (ghi đè bằng lần xuất hiện gần cuối nhất)
  * $k = 3$ (`'T'`): `shift['T'] = 5 - 1 - 3 = 1`
* Các ký tự khác (kể cả `'H'` vì chỉ nằm ở cuối): `shift[*] = 5`.

**Bước 2: So khớp trên $T$**
* **$i = 0$** (`"TRUST"`): So $T[4]='T' \ne P[4]='H'$. Tra `shift[T[4]] = shift['T'] = 1` $\Rightarrow i = 1$.
* **$i = 1$** (`"RUSTH"`): So $T[5]='H' == P[4]='H'$, tiếp $T[4]='T' == P[3]='T'$, tiếp $T[3]='S' \ne P[2]='O'$. Tra `shift[T[5]] = shift['H'] = 5` $\Rightarrow i = 6$.
* **$i = 6$** (`"ARDTO"`): So $T[10]='O' \ne P[4]='H'$. Tra `shift[T[10]] = shift['O'] = 2` $\Rightarrow i = 8$.
* **$i = 8$** (`"DTOOT"`): So $T[12]='T' \ne P[4]='H'$. Tra `shift[T[12]] = shift['T'] = 1` $\Rightarrow i = 9$.
* **$i = 9$** (`"TOOTH"`): So ngược từ $j = 4$ về $0$ đều khớp $\Rightarrow j = -1$ $\rightarrow$ **Ghi nhận vị trí $s = 9$**. Tra `shift[T[13]] = shift['H'] = 5` $\Rightarrow i = 14$.
* **$i = 14$** (`"BRUSH"`): Khớp `'H'`, sai `'S' != 'T'`. Tra `shift['H'] = 5` $\Rightarrow i = 19 > 16$, dừng.
* **Kết quả:** `[9]`.

### 1.4. Chứng minh tính đúng đắn
* Giả sử cửa sổ đang đặt tại vị trí $i$ và ký tự cuối cửa sổ là $c = T[i + m - 1]$.
* Mọi vị trí khớp hợp lệ tiếp theo $i' > i$ bắt buộc phải căn chỉnh một ký tự $P[k] = c$ (với $0 \le k \le m - 2$) vào đúng vị trí $i + m - 1$, hoặc đẩy toàn bộ mẫu $P$ vượt qua vị trí $i + m - 1$ (nếu $c$ không xuất hiện trong $P[0..m-2]$).
* Khoảng dịch chuyển nhỏ nhất thỏa mãn điều kiện trên chính là $m - 1 - k_{\max}$ (hoặc $m$ nếu không có), đúng bằng giá trị lưu trong `shift[c]`.
* Vì `shift[c] >= 1` với mọi $c$, chỉ số $i$ luôn tăng nghiêm ngặt nên thuật toán luôn dừng và không bao giờ bỏ sót nghiệm nào.

### 1.5. Phân tích độ phức tạp
Gọi $|\Sigma|$ là kích thước bảng chữ cái (trong cài đặt ASCII là $256$):
* **Tiền xử lý:** Khởi tạo mảng `shift` tốn $\Theta(|\Sigma|)$ và duyệt $P[0..m-2]$ tốn $\Theta(m)$. Tổng tiền xử lý: $\Theta(m + |\Sigma|)$.
* **Trường hợp tốt nhất ($\Omega(n / m)$ — Dưới tuyến tính):** Xảy ra khi các ký tự ở vị trí $T[i + m - 1]$ không nằm trong $P$. Mỗi lần so sánh tốn đúng $1$ phép so sánh và nhảy ngay $m$ bước:
  $$C_{\text{best}} = \left\lfloor \frac{n}{m} \right\rfloor = \Omega\left(\frac{n}{m}\right)$$
* **Trường hợp xấu nhất ($O(nm)$):** Xảy ra khi $T = \text{"A"}^n$ và $P = \text{"B"}\text{"A"}^{m-1}$. Tại mỗi vị trí $i$, thuật toán khớp $m - 1$ ký tự từ phải sang trái rồi sai ở $P[0]$, nhưng `shift['A'] = 1` nên chỉ dịch được $1$ bước. Tổng số phép so sánh là $m(n - m + 1) = \Theta(nm)$.
* **Trường hợp trung bình ($\Theta(n)$ hoặc dưới tuyến tính trên bảng chữ cái lớn):** Trên văn bản ngẫu nhiên có bảng chữ cái lớn (như tiếng Anh), độ dài bước nhảy trung bình lớn hơn $1$ đáng kể, giúp BMH thường đạt tốc độ thực tế nhanh nhất trong 4 giải thuật.
* **Độ phức tạp bộ nhớ phụ:** $\Theta(|\Sigma|)$ (cố định $256$ phần tử nguyên $\Rightarrow \Theta(1)$ theo $n$ và $m$).
