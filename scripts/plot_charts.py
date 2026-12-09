import os
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

os.makedirs("data/charts", exist_ok=True)

plt.style.use('seaborn-v0_8-whitegrid')
plt.rcParams['font.sans-serif'] = 'DejaVu Sans'
plt.rcParams['axes.unicode_minus'] = False

M = 15


def plot_individual_with_theory(df_dna, df_worst):
    """
    Nhóm 1: Vẽ 4 biểu đồ đơn lẻ cho 4 thuật toán, có vẽ chồng đường lý thuyết.
    """
    print("Dang ve 4 bieu do don le doi chieu ly thuyet...")

    # 1. Vét cạn (Naive) trên Trường hợp xấu nhất -> Lý thuyết O(n * m)
    n = df_worst['Size_N'].values
    ops_naive = df_worst['Naive_Ops'].values
    theory_naive_base = n * M
    c_naive = ops_naive[-1] / theory_naive_base[-1]

    plt.figure(figsize=(8, 5))
    plt.plot(n, ops_naive, 'ro-', linewidth=2, markersize=6, label='Thực nghiệm (Số phép so sánh)')
    plt.plot(n, c_naive * theory_naive_base, 'k--', linewidth=2,
             label=f'Lý thuyết $c \\cdot (n \\cdot m)$ với $c = {c_naive:.2f}$')
    plt.title('1. Vét cạn (Naive) - Trường hợp xấu nhất: Thực nghiệm vs Lý thuyết', fontweight='bold')
    plt.xlabel('Kích thước văn bản n (ký tự)')
    plt.ylabel('Số phép so sánh ký tự')
    plt.legend()
    plt.tight_layout()
    plt.savefig('data/charts/1_individual_naive.png', dpi=300)
    plt.close()

    n_dna = df_dna['Size_N'].values
    theory_linear_base = n_dna + M

    # 2 & 4. KMP và BMH trên dữ liệu DNA theo số phép so sánh -> Lý thuyết O(n + m)
    ops_algos = [
        ('KMP', 'KMP_Ops', 'bo-', '2. Knuth-Morris-Pratt (KMP) - Dữ liệu DNA', '2_individual_kmp.png'),
        ('Boyer-Moore-Horspool', 'BMH_Ops', 'mo-', '4. Boyer-Moore-Horspool (BMH) - Dữ liệu DNA', '4_individual_bmh.png')
    ]

    for name, col, style, title, filename in ops_algos:
        ops = df_dna[col].values
        c = ops[-1] / theory_linear_base[-1]

        plt.figure(figsize=(8, 5))
        plt.plot(n_dna, ops, style, linewidth=2, markersize=6, label=f'Thực nghiệm {name}')
        plt.plot(n_dna, c * theory_linear_base, 'k--', linewidth=2,
                 label=f'Lý thuyết $c \\cdot (n + m)$ với $c = {c:.4f}$')
        plt.title(f'{title}: Thực nghiệm vs Lý thuyết', fontweight='bold')
        plt.xlabel('Kích thước văn bản n (ký tự)')
        plt.ylabel('Số phép so sánh ký tự')
        plt.legend()
        plt.tight_layout()
        plt.savefig(f'data/charts/{filename}', dpi=300)
        plt.close()

    # 3. Rabin-Karp (Băm kép) trên dữ liệu DNA theo Thời gian chạy (ms) -> Lý thuyết O(n + m)
    # (Do Băm kép không xảy ra xung đột băm nên RK_Ops = 0; dùng thời gian chạy để phản ánh đúng chi phí băm cuộn)
    rk_time_ms = df_dna['RK_Time_Avg'].values / 1e6
    c_rk = rk_time_ms[-1] / theory_linear_base[-1]

    plt.figure(figsize=(8, 5))
    plt.plot(n_dna, rk_time_ms, 'go-', linewidth=2, markersize=6, label='Thực nghiệm Rabin-Karp (Băm kép)')
    plt.plot(n_dna, c_rk * theory_linear_base, 'k--', linewidth=2,
             label=f'Lý thuyết $c \\cdot (n + m)$ với $c = {c_rk:.2e}$')
    plt.title('3. Rabin-Karp Băm kép - Dữ liệu DNA: Thực nghiệm vs Lý thuyết', fontweight='bold')
    plt.xlabel('Kích thước văn bản n (ký tự)')
    plt.ylabel('Thời gian thực thi trung bình (ms)')
    plt.legend()
    plt.tight_layout()
    plt.savefig('data/charts/3_individual_rk.png', dpi=300)
    plt.close()


def plot_comparison_chart(csv_path, title, filename, use_log=False, metric='Time'):
    """
    Nhóm 2: Hàm vẽ biểu đồ so sánh tổng hợp cả 4 thuật toán trên một kịch bản
    """
    df = pd.read_csv(csv_path)
    n = df['Size_N'].values

    plt.figure(figsize=(9, 5.5))

    if metric == 'Time':
        y_naive = df['Naive_Time_Avg'].values / 1e6
        y_kmp   = df['KMP_Time_Avg'].values / 1e6
        y_rk    = df['RK_Time_Avg'].values / 1e6
        y_bmh   = df['BMH_Time_Avg'].values / 1e6
        ylabel = 'Thời gian thực thi trung bình (ms)'
    else:
        y_naive = df['Naive_Ops'].values
        y_kmp   = df['KMP_Ops'].values
        y_rk    = df['RK_Ops'].values
        y_bmh   = df['BMH_Ops'].values
        ylabel = 'Số phép so sánh ký tự'

    plt.plot(n, y_naive, 'rs-', linewidth=2, markersize=6, label='Vét cạn (Naive)')
    plt.plot(n, y_kmp,   'bo-', linewidth=2, markersize=6, label='KMP')
    plt.plot(n, y_rk,    'g^-', linewidth=2, markersize=6, label='Rabin-Karp (Băm kép)')
    plt.plot(n, y_bmh,   'md-', linewidth=2, markersize=6, label='Boyer-Moore-Horspool')

    if use_log:
        plt.yscale('log')
        ylabel += ' [Thang Log]'

    plt.title(title, fontweight='bold', fontsize=12)
    plt.xlabel('Kích thước văn bản n (ký tự)', fontsize=11)
    plt.ylabel(ylabel, fontsize=11)
    plt.legend(fontsize=10)
    plt.grid(True, which="both", ls="-", alpha=0.6)
    plt.tight_layout()
    plt.savefig(f'data/charts/{filename}', dpi=300)
    plt.close()


def main():
    print("=== BAT DAU VE TOAN BO BIEU DO THUC NGHIEM ===\n")

    df_dna   = pd.read_csv("data/raw/results_1_dna.csv")
    df_worst = pd.read_csv("data/raw/results_5_worst.csv")

    # 1. Vẽ 4 biểu đồ đơn lẻ có chồng đường lý thuyết
    plot_individual_with_theory(df_dna, df_worst)

    # 2. Vẽ các biểu đồ so sánh tổng hợp cả 4 thuật toán
    print("Dang ve cac bieu do so sanh tong hop...")

    plot_comparison_chart("data/raw/results_1_dna.csv",
                          "So sánh Thời gian chạy trên Chuỗi DNA (Bảng chữ cái 4 ký tự)",
                          "5_compare_dna_time.png", use_log=False, metric='Time')

    plot_comparison_chart("data/raw/results_3_english.csv",
                          "So sánh Thời gian chạy trên Văn bản Tiếng Anh (27 ký tự)",
                          "6_compare_english_time.png", use_log=False, metric='Time')

    plot_comparison_chart("data/raw/results_5_worst.csv",
                          "So sánh Thời gian chạy - Trường hợp xấu nhất (Thang Log)",
                          "7_compare_worst_log.png", use_log=True, metric='Time')

    plot_comparison_chart("data/raw/results_2_binary.csv",
                          "So sánh Số phép so sánh ký tự trên Chuỗi Nhị phân (2 ký tự)",
                          "8_compare_binary_ops.png", use_log=False, metric='Ops')

    plot_comparison_chart("data/raw/results_4_best.csv",
                          "So sánh Thời gian chạy - Trường hợp tốt nhất (Best-case)",
                          "9_compare_best_time.png", use_log=False, metric='Time')

    print("\n=== HOAN TAT! Kiem tra thu muc data/charts/ ===")


if __name__ == "__main__":
    main()
