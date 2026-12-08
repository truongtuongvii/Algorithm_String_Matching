# BÁO CÁO LÝ THUYẾT — ĐỀ 14: SO KHỚP CHUỖI (THÀNH VIÊN 3)
**Phụ trách:** Giải thuật Rabin–Karp (Double Rolling Hash) và phân tích hiện tượng xung đột băm.

---

## 1. Giải thuật Rabin–Karp (Double Rolling Hash)

### 1.1. Ý tưởng
Biểu diễn mẫu $P$ và từng cửa sổ độ dài $m$ của văn bản $T$ thành các giá trị nguyên (mã băm) theo đa thức cơ số $d$ lấy phần dư modulo một số nguyên tố lớn $q$:
$$H(S) = \left( \sum_{k=0}^{m-1} S[k] \cdot d^{m-1-k} \right) \bmod q$$
Khi trượt cửa sổ từ vị trí $i$ sang $i + 1$, thay vì tính lại mã băm từ đầu tốn $O(m)$, ta cập nhật trong $O(1)$ bằng **công thức băm cuộn (Rolling Hash)**:
$$H(T_{i+1}) = \Big( d \cdot \big(H(T_i) - T[i] \cdot h\big) + T[i + m] \Big) \bmod q \quad \text{với } h = d^{m-1} \bmod q$$
Để triệt tiêu gần như hoàn toàn xác suất xung đột băm trên dữ liệu lớn, nhóm sử dụng kỹ thuật **Băm kép (Double Hashing)** với hai cặp cơ số – modulo độc lập $(d_1 = 256, q_1 = 10^9 + 7)$ và $(d_2 = 313, q_2 = 10^9 + 9)$. Chỉ khi cả hai cặp mã băm đều khớp, thuật toán mới so sánh từng ký tự để xác nhận.

### 1.2. Mã giả
```text
RABIN-KARP-DOUBLE(T, P):
  n = length(T), m = length(P)
  if m == 0 or m > n:
      return []

  d1 = 256, q1 = 1000000007
  d2 = 313, q2 = 1000000009
  h1 = 1, h2 = 1
  p1 = 0, p2 = 0, t1 = 0, t2 = 0
  result = []

  for i = 0 to m - 2:
      h1 = (h1 * d1) mod q1
      h2 = (h2 * d2) mod q2

  for i = 0 to m - 1:
      p1 = (d1 * p1 + P[i]) mod q1
      p2 = (d2 * p2 + P[i]) mod q2
      t1 = (d1 * t1 + T[i]) mod q1
      t2 = (d2 * t2 + T[i]) mod q2

  for i = 0 to n - m:
      if p1 == t1 and p2 == t2:
          if T[i..i+m-1] == P[0..m-1]:
              result.append(i)
      if i < n - m:
          t1 = (d1 * (t1 - T[i] * h1) + T[i + m]) mod q1
          if t1 < 0: t1 = t1 + q1
          t2 = (d2 * (t2 - T[i] * h2) + T[i + m]) mod q2
          if t2 < 0: t2 = t2 + q2
  return result
```

### 1.3. Ví dụ chạy tay (minh họa băm đơn)
Quy ước mã hóa `'A' = 1`, `'B' = 2`, chọn cơ số $d = 10$, modulo $q = 13$. Tìm $P = \text{"AB"}$ ($m = 2$) trong $T = \text{"AAAB"}$ ($n = 4$).
* **Tiền xử lý:**
  * $h = 10^{2-1} \bmod 13 = 10$.
  * $H(P) = (1 \cdot 10 + 2) \bmod 13 = 12$.
  * $H(T_0) = H(\text{"AA"}) = (1 \cdot 10 + 1) \bmod 13 = 11$.
* **Trượt cửa sổ:**
  * **$i = 0$ (`"AA"`):** $t = 11 \ne 12 \rightarrow$ Bỏ qua (0 phép so sánh ký tự).
  * **$i = 1$ (`"AA"`):** Cập nhật $t = (10 \cdot (11 - 1 \cdot 10) + 1) \bmod 13 = 11 \ne 12 \rightarrow$ Bỏ qua.
  * **$i = 2$ (`"AB"`):** Cập nhật $t = (10 \cdot (11 - 1 \cdot 10) + 2) \bmod 13 = 12 = H(P) \rightarrow$ So sánh từng ký tự: `'A' == 'A'`, `'B' == 'B'` $\rightarrow$ **Ghi nhận vị trí $s = 2$**.
* **Kết quả:** `[2]`.

### 1.4. Chứng minh tính đúng đắn
* **Không bỏ sót (Completeness):** Nếu $T[i..i+m-1] = P[0..m-1]$ thì giá trị đa thức nguyên của hai chuỗi giống hệt nhau, suy ra đồng dư theo cả hai modulo $q_1$ và $q_2$ ($t_1 = p_1$ và $t_2 = p_2$). Do đó thuật toán chắc chắn tiến vào bước kiểm tra ký tự và ghi nhận $i$.
* **Không báo sai (Soundness):** Khi cả hai cặp mã băm khớp nhau, thuật toán luôn kiểm tra đối chiếu từng ký tự $T[i+j] == P[j]$ với mọi $0 \le j < m$, loại bỏ hoàn toàn các trường hợp trùng mã băm nhưng khác chuỗi.

### 1.5. Phân tích Xung đột băm (Hash Collision) và Độ phức tạp
* **Hiện tượng xung đột băm (Spurious Hit / Khớp giả):**
  * Không gian các chuỗi có độ dài $m$ là $|\Sigma|^m$, lớn hơn rất nhiều so với tập giá trị băm $\{0, 1, \dots, q - 1\}$. Theo nguyên lý Dirichlet, luôn tồn tại hai chuỗi khác nhau $S_1 \ne S_2$ nhưng có cùng mã băm $H(S_1) = H(S_2)$.
  * Khi gặp khớp giả tại vị trí $i$, thuật toán phải tốn thêm $O(m)$ để so sánh từng ký tự rồi mới phát hiện không khớp.
  * Với giả thiết hàm băm phân bố đều, xác suất xảy ra khớp giả tại một vị trí đối với băm đơn là $1/q$. Khi nâng cấp lên **Băm kép (Double Hashing)** với $q_1 = 10^9 + 7$ và $q_2 = 10^9 + 9$, xác suất xung đột giảm xuống còn:
    $$P(\text{collision}) \approx \frac{1}{q_1 \cdot q_2} \approx 10^{-18}$$
* **Độ phức tạp thời gian:**
  * **Tiền xử lý:** $\Theta(m)$ — Tính $h_1, h_2$ và mã băm ban đầu cho $P$ cùng cửa sổ đầu tiên của $T$.
  * **Kỳ vọng:** $\Theta(n + m)$ — Gọi $v$ là số lần khớp thật. Tổng số phép toán kỳ vọng là:
    $$T_{\text{expected}} = \Theta(m) + \Theta(n - m + 1) + O\!\left(m \cdot \left(v + \frac{n - m + 1}{q_1 \cdot q_2}\right)\right)$$
    Khi số lần khớp thật $v = O(1)$ và $q_1 \cdot q_2 \gg n \cdot m$, thời gian chạy đạt $\Theta(n + m)$.
  * **Tốt nhất:** $\Omega(n + m)$ — Khi không có vị trí khớp và không có xung đột băm, chỉ tốn chi phí tính băm cuộn qua toàn bộ văn bản.
  * **Xấu nhất:** $O(nm)$ — Xảy ra khi mọi cửa sổ đều khớp mã băm (ví dụ $T = \text{"A"}^n, P = \text{"A"}^m$ có $n - m + 1$ lần khớp thật, hoặc trường hợp dữ liệu cố tình gây xung đột băm liên tục khi chọn $q$ nhỏ), buộc phải kiểm tra $m$ ký tự ở mọi bước.
* **Độ phức tạp bộ nhớ phụ:** $\Theta(1)$ — Chỉ dùng các biến số nguyên 64-bit lưu mã băm và hệ số lũy thừa.
