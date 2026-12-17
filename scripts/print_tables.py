import pandas as pd

files = [
    ("BANG DU LIEU DNA (results_1_dna.csv)", "data/raw/results_1_dna.csv"),
    ("BANG DU LIEU CHUỖI NHỊ PHÂN (results_2_binary.csv)", "data/raw/results_2_binary.csv"),
    ("BANG DU LIEU TIENG ANH (results_3_english.csv)", "data/raw/results_3_english.csv"),
    ("BANG TRUONG HOP XAU NHAT (results_4_best.csv)", "data/raw/results_4_best.csv"),
    ("BANG TRUONG HOP XAU NHAT (results_5_worst.csv)", "data/raw/results_5_worst.csv")
]

for title, path in files:
    print(f"\n==================== {title} ====================")
    df = pd.read_csv(path)
    for _, r in df.iterrows():
        n = int(r['Size_N'])
        naive_t = f"{r['Naive_Time_Avg']/1e6:.3f} ± {r['Naive_Time_Std']/1e6:.3f}"
        kmp_t   = f"{r['KMP_Time_Avg']/1e6:.3f} ± {r['KMP_Time_Std']/1e6:.3f}"
        rk_t    = f"{r['RK_Time_Avg']/1e6:.3f} ± {r['RK_Time_Std']/1e6:.3f}"
        bmh_t   = f"{r['BMH_Time_Avg']/1e6:.3f} ± {r['BMH_Time_Std']/1e6:.3f}"
        
        print(f"N={n:<7} | Naive: {naive_t:<15} ({int(r['Naive_Ops'])} ops) "
              f"| KMP: {kmp_t:<15} ({int(r['KMP_Ops'])} ops) "
              f"| RK: {rk_t:<15} ({int(r['RK_Ops'])} ops) "
              f"| BMH: {bmh_t:<15} ({int(r['BMH_Ops'])} ops)")
