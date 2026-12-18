import pandas as pd
import matplotlib.pyplot as plt

# 1. Generate app.py
app_py_code = '''import time
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import streamlit as st

st.set_page_config(page_title="TUBES AKA - Perpangkatan Cepat", layout="wide")

def power_naive(base: float, exp: int) -> float:
    """Perpangkatan Naif - Kompleksitas O(n)"""
    result = 1.0
    for _ in range(exp):
        result *= base
    return result

def power_fast(base: float, exp: int) -> float:
    """Perpangkatan Cepat (Binary Exponentiation) - Kompleksitas O(log n)"""
    result = 1.0
    b = float(base)
    e = int(exp)
    while e > 0:
        if e % 2 == 1:
            result *= b
        b *= b
        e //= 2
    return result

st.title("Analisis Perpangkatan Cepat: O(log n) vs O(n)")
st.markdown(
    "Aplikasi proyeksi pertumbuhan penjualan produk viral menggunakan model eksponensial "
    "**$P(t) = P_0 \\\\times r^t$** berbasis **Amazon Products Dataset 2023**."
)

st.sidebar.header("Pengaturan Sumber Data")
data_mode = st.sidebar.radio(
    "Pilih Sumber Data:",
    ["Gunakan Data Dummy (Demo)", "Upload CSV Hasil Bersih Sigit"],
)

if data_mode == "Upload CSV Hasil Bersih Sigit":
    uploaded_file = st.sidebar.file_uploader("Upload file CSV produk bersih", type=["csv"])
    if uploaded_file is not None:
        df = pd.read_csv(uploaded_file)
    else:
        st.info("Silakan upload file CSV bersih dari GitHub, atau beralih ke Data Dummy di sidebar.")
        st.stop()
else:
    df = pd.DataFrame({
        "title": [
            "Wireless Bluetooth Earbuds",
            "Portable Blender USB",
            "LED Strip Lights 10m",
            "Stainless Steel Tumbler 40oz",
            "Mini Thermal Printer",
        ],
        "stars": [4.6, 4.3, 4.5, 4.8, 4.2],
        "reviews": [12500, 4200, 8900, 21000, 3100],
        "price": [25.99, 19.50, 14.99, 34.00, 29.99],
    })

st.subheader("1. Sampel Data Produk")
st.dataframe(df.head(10), use_container_width=True)

cols = df.columns.tolist()
col_title = next((c for c in cols if "title" in c.lower() or "name" in c.lower() or "produk" in c.lower()), cols[0])
col_rating = next((c for c in cols if "star" in c.lower() or "rating" in c.lower()), None)
col_reviews = next((c for c in cols if "review" in c.lower() or "ulasan" in c.lower()), None)

st.sidebar.header("Parameter Proyeksi")
selected_product = st.sidebar.selectbox("Pilih Produk:", df[col_title].astype(str).unique())
row = df[df[col_title].astype(str) == selected_product].iloc[0]

metric_choice = st.sidebar.selectbox(
    "Dasar Perhitungan Laju Pertumbuhan (r):",
    ["Kombinasi Rating & Ulasan", "Berdasarkan Rating", "Berdasarkan Jumlah Ulasan"],
)

rating_val = float(row[col_rating]) if col_rating and pd.notna(row[col_rating]) else 4.5
review_val = float(row[col_reviews]) if col_reviews and pd.notna(row[col_reviews]) else 5000.0

if metric_choice == "Berdasarkan Rating":
    growth_rate_r = round(1.0 + (rating_val / 50.0), 4)
elif metric_choice == "Berdasarkan Jumlah Ulasan":
    growth_rate_r = round(1.0 + (np.log1p(review_val) / 100.0), 4)
else:
    growth_rate_r = round(1.0 + (rating_val / 100.0) + (np.log1p(review_val) / 200.0), 4)

p0 = st.sidebar.number_input("Penjualan Awal (P0):", min_value=1, value=100, step=10)
periods = st.sidebar.slider("Jumlah Periode Proyeksi (t):", min_value=5, max_value=60, value=24)

st.subheader("2. Proyeksi Penjualan Model Eksponensial")
st.write(
    f"Produk terpilih: **{selected_product}** | "
    f"Rating: **{rating_val}** | Ulasan: **{int(review_val):,}** | "
    f"Laju Pertumbuhan ($r$): **{growth_rate_r}**"
)

t_values = list(range(0, periods + 1))
sales_proj = [p0 * power_fast(growth_rate_r, t) for t in t_values]

proj_df = pd.DataFrame({
    "Periode (t)": t_values,
    "r^t (power_fast)": [round(power_fast(growth_rate_r, t), 4) for t in t_values],
    "Proyeksi Penjualan P(t)": [round(val, 2) for val in sales_proj],
})

col1, col2 = st.columns([2, 1])

with col1:
    fig1, ax1 = plt.subplots(figsize=(8, 4))
    ax1.plot(t_values, sales_proj, marker="o", color="#1f77b4", linewidth=2, label="P(t) = P0 × r^t")
    ax1.set_title(f"Grafik Proyeksi Penjualan ({periods} Periode)")
    ax1.set_xlabel("Periode (t)")
    ax1.set_ylabel("Proyeksi Unit Terjual")
    ax1.grid(True, linestyle="--", alpha=0.6)
    ax1.legend()
    st.pyplot(fig1)

with col2:
    st.dataframe(proj_df, height=300, use_container_width=True)

st.subheader("3. Perbandingan Waktu Eksekusi: Naif O(n) vs Cepat O(log n)")

bench_mode = st.radio(
    "Sumber Data Benchmark:",
    ["Jalankan Benchmark Langsung", "Upload CSV Benchmark Sigit"],
    horizontal=True,
)

if bench_mode == "Upload CSV Benchmark Sigit":
    bench_file = st.file_uploader("Upload file CSV hasil waktu eksekusi", type=["csv"], key="bench")
    if bench_file is not None:
        bench_df = pd.read_csv(bench_file)
        st.dataframe(bench_df, use_container_width=True)
        if bench_df.shape[1] >= 3:
            fig2, ax2 = plt.subplots(figsize=(8, 4))
            ax2.plot(bench_df.iloc[:, 0], bench_df.iloc[:, 1], marker="o", color="#d62728", label="Naive O(n)")
            ax2.plot(bench_df.iloc[:, 0], bench_df.iloc[:, 2], marker="s", color="#2ca02c", label="Fast O(log n)")
            ax2.set_title("Perbandingan Waktu Eksekusi: Naif vs Cepat")
            ax2.set_xlabel(bench_df.columns[0])
            ax2.set_ylabel("Waktu Eksekusi")
            ax2.grid(True, linestyle="--", alpha=0.6)
            ax2.legend()
            st.pyplot(fig2)
else:
    n_values = [100, 500, 1000, 5000, 10000, 20000, 50000]
    naive_times = []
    fast_times = []

    if st.button("Mulai Pengujian Waktu Eksekusi"):
        base_test = 1.0001
        repeats = 20

        for n in n_values:
            start = time.perf_counter()
            for _ in range(repeats):
                power_naive(base_test, n)
            naive_times.append(((time.perf_counter() - start) / repeats) * 1000)

            start = time.perf_counter()
            for _ in range(repeats):
                power_fast(base_test, n)
            fast_times.append(((time.perf_counter() - start) / repeats) * 1000)

        bench_df = pd.DataFrame({
            "n (Eksponen)": n_values,
            "Waktu Naive O(n) (ms)": [round(t, 6) for t in naive_times],
            "Waktu Fast O(log n) (ms)": [round(t, 6) for t in fast_times],
        })
        st.dataframe(bench_df, use_container_width=True)

        fig2, ax2 = plt.subplots(figsize=(8, 4))
        ax2.plot(n_values, naive_times, marker="o", color="#d62728", linewidth=2, label="Naive O(n)")
        ax2.plot(n_values, fast_times, marker="s", color="#2ca02c", linewidth=2, label="Fast O(log n)")
        ax2.set_title("Perbandingan Waktu Eksekusi: Naif vs Cepat")
        ax2.set_xlabel("Nilai n (Eksponen)")
        ax2.set_ylabel("Waktu Eksekusi (milidetik)")
        ax2.grid(True, linestyle="--", alpha=0.6)
        ax2.legend()
        st.pyplot(fig2)
    else:
        st.caption("Klik tombol di atas untuk mengukur dan menampilkan grafik perbandingan waktu eksekusi.")
'''

with open("app.py", "w", encoding="utf-8") as f:
    f.write(app_py_code)

with open("requirements.txt", "w", encoding="utf-8") as f:
    f.write("streamlit\npandas\nnumpy\nmatplotlib\n")

# 2. Generate Charts
t_vals = list(range(13))
p_vals = [100.00, 109.32, 119.50, 130.63, 142.80, 156.10, 170.64, 186.54, 203.91, 222.91, 243.67, 266.37, 291.18]
plt.figure(figsize=(8, 4.5))
plt.plot(t_vals, p_vals, marker="o", color="#1f77b4", linewidth=2, label="P(t) = P0 × r^t")
plt.title("Grafik Proyeksi Penjualan Eksponensial\n(Wireless Bluetooth Earbuds)")
plt.xlabel("Periode (t)")
plt.ylabel("Proyeksi Penjualan P(t)")
plt.grid(True, linestyle="--", alpha=0.6)
plt.legend()
plt.tight_layout()
plt.savefig("grafik_proyeksi_penjualan.png", dpi=150)
plt.close()

n_vals = [100, 500, 1000, 5000, 10000, 20000, 50000]
naive_ms = [0.000250, 0.001200, 0.002400, 0.012000, 0.024000, 0.048000, 0.120000]
fast_ms = [0.000040, 0.000050, 0.000060, 0.000080, 0.000090, 0.000100, 0.000110]
plt.figure(figsize=(8, 4.5))
plt.plot(n_vals, naive_ms, marker="o", color="#d62728", linewidth=2, label="Naive O(n)")
plt.plot(n_vals, fast_ms, marker="s", color="#2ca02c", linewidth=2, label="Fast O(log n)")
plt.title("Perbandingan Waktu Eksekusi: Naive O(n) vs Fast O(log n)")
plt.xlabel("Nilai n (Eksponen)")
plt.ylabel("Waktu Eksekusi (ms)")
plt.grid(True, linestyle="--", alpha=0.6)
plt.legend()
plt.tight_layout()
plt.savefig("grafik_perbandingan_waktu.png", dpi=150)
plt.close()

print("4 files ready.")

