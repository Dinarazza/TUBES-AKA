# TUBES-AKA – Proyeksi Penjualan Produk Viral dengan Perpangkatan Cepat

Tugas Besar Analisis Kompleksitas Algoritma (AKA) – Topik 21: Perpangkatan Cepat (Fast Exponentiation)

- Kelas: S1IF-13-06
- Dosen: MIH
- Anggota:
  - Dhiva Pratista (109082530021)
  - Sigit Rohmatulloh (109082500185)
  - Dinar Azzahra Putri Setiadi (109082500176)

## Deskripsi
Memproyeksikan pertumbuhan eksponensial jumlah ulasan produk viral di e-commerce dengan model
`P(n) = P0 x (1 + g)^n`, lalu membandingkan algoritma perpangkatan:

| Algoritma | Waktu | Ruang |
|---|---|---|
| Cepat iteratif | O(log n) | O(1) |
| Cepat rekursif | O(log n) | O(log n) |
| Naif iteratif | O(n) | O(1) |
| Naif rekursif | O(n) | O(n) |

Dataset: [Amazon Products Dataset 2023 (Kaggle)](https://www.kaggle.com/datasets/asaniczka/amazon-products-dataset-2023-1-4m-products).
Parameter g per produk diasumsikan `boughtInLastMonth / reviews` (asumsi model).

## Isi repositori
| File | Fungsi |
|---|---|
| `clean_data.cpp` | Preprocessing: mengambil 1000 sampel acak (seed 42) dari `amazon_products.csv` |
| `fast_power.cpp` | Implementasi 4 algoritma, verifikasi hasil, benchmark, dan proyeksi ulasan |
| `amazon_clean_sample.csv` | Sampel data hasil cleaning |
| `hasil_benchmark.csv` | Hasil benchmark running time (ns) |
| `hasil_proyeksi_produk.csv` | Proyeksi ulasan 12 bulan untuk 5 produk teratas |
| `index.html` | Aplikasi web (iteratif/rekursif, input size, tabel, grafik) |
