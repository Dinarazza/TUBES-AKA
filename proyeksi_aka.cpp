#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <chrono>

using namespace std;

// Struct untuk menampung data produk (Amazon Products Dataset 2023)
struct Product {
    string title;
    double rating;
    int reviews;
    double price;
};

// 1. Fungsi Perpangkatan Naif - Kompleksitas O(n)
double power_naive(double base, int exp) {
    double result = 1.0;
    for (int i = 0; i < exp; ++i) {
        result *= base;
    }
    return result;
}

// 2. Fungsi Perpangkatan Cepat (Binary Exponentiation) - Kompleksitas O(log n)
double power_fast(double base, int exp) {
    double result = 1.0;
    double b = base;
    int e = exp;
    while (e > 0) {
        if (e % 2 == 1) {
            result *= b;
        }
        b *= b;
        e /= 2;
    }
    return result;
}

// Fungsi menghitung laju pertumbuhan (r) dari rating dan jumlah ulasan
double hitung_laju_pertumbuhan(double rating, int reviews) {
    // Rumus kombinasi skala agar pertumbuhan eksponensial realistis
    return 1.0 + (rating / 100.0) + (log1p(reviews) / 200.0);
}

int main() {
    // Data sampel representatif (jika nanti diganti data Sigit, cukup sesuaikan vector ini)
    vector<Product> produk = {
        {"Wireless Bluetooth Earbuds", 4.6, 12500, 25.99},
        {"Portable Blender USB",       4.3, 4200,  19.50},
        {"LED Strip Lights 10m",       4.5, 8900,  14.99},
        {"Stainless Steel Tumbler 40oz", 4.8, 21000, 34.00},
        {"Mini Thermal Printer",       4.2, 3100,  29.99}
    };

    // =========================================================================
    // BAGIAN A: PROYEKSI PENJUALAN EKSPONENSIAL -> simpan ke proyeksi_penjualan.csv
    // =========================================================================
    int pilihIdx = 0; // Menggunakan produk pertama (Wireless Bluetooth Earbuds)
    double p0 = 100.0; // Penjualan awal
    int maxPeriode = 12; // 12 periode proyeksi

    double r = hitung_laju_pertumbuhan(produk[pilihIdx].rating, produk[pilihIdx].reviews);

    ofstream fileProyeksi("proyeksi_penjualan.csv");
    fileProyeksi << "Produk,Rating,Reviews,Periode_t,Laju_r,r_pangkat_t,Proyeksi_Penjualan_Pt\n";

    cout << "========================================================\n";
    cout << "   PROYEKSI PENJUALAN EKSPONENSIAL (O(log n))\n";
    cout << "========================================================\n";
    cout << "Produk : " << produk[pilihIdx].title << "\n";
    cout << "Rating : " << produk[pilihIdx].rating << " | Ulasan: " << produk[pilihIdx].reviews << "\n";
    cout << fixed << setprecision(4);
    cout << "Laju r : " << r << " | P0: " << p0 << "\n\n";
    cout << left << setw(12) << "Periode (t)" << setw(15) << "r^t" << "Proyeksi P(t)\n";
    cout << "--------------------------------------------------------\n";

    for (int t = 0; t <= maxPeriode; ++t) {
        double rt = power_fast(r, t);
        double pt = p0 * rt;

        cout << left << setw(12) << t
             << setw(15) << setprecision(4) << rt
             << setprecision(2) << pt << "\n";

        fileProyeksi << "\"" << produk[pilihIdx].title << "\","
                     << produk[pilihIdx].rating << ","
                     << produk[pilihIdx].reviews << ","
                     << t << ","
                     << setprecision(4) << r << ","
                     << setprecision(4) << rt << ","
                     << setprecision(2) << pt << "\n";
    }
    fileProyeksi.close();

    // =========================================================================
    // BAGIAN B: BENCHMARK WAKTU EKSEKUSI -> simpan ke benchmark_aka.csv
    // =========================================================================
    vector<int> n_values = {100, 500, 1000, 5000, 10000, 20000, 50000};
    double base_test = 1.0001; // Agar tidak overflow saat n besar
    int repeats = 100;         // Ulangi 100x agar waktu terukur akurat

    ofstream fileBench("benchmark_aka.csv");
    fileBench << "n_Eksponen,Waktu_Naive_ms,Waktu_Fast_ms\n";

    cout << "\n========================================================\n";
    cout << "   PERBANDINGAN WAKTU EKSEKUSI: NAIVE O(n) vs FAST O(log n)\n";
    cout << "========================================================\n";
    cout << left << setw(15) << "n (Eksponen)" << setw(20) << "Naive O(n) (ms)" << "Fast O(log n) (ms)\n";
    cout << "--------------------------------------------------------\n";

    for (int n : n_values) {
        // Ukur Naive
        auto start_naive = chrono::high_resolution_clock::now();
        volatile double res_n = 0;
        for (int i = 0; i < repeats; ++i) {
            res_n = power_naive(base_test, n);
        }
        auto end_naive = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> dur_naive = end_naive - start_naive;
        double avg_naive = dur_naive.count() / repeats;

        // Ukur Fast
        auto start_fast = chrono::high_resolution_clock::now();
        volatile double res_f = 0;
        for (int i = 0; i < repeats; ++i) {
            res_f = power_fast(base_test, n);
        }
        auto end_fast = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> dur_fast = end_fast - start_fast;
        double avg_fast = dur_fast.count() / repeats;

        cout << left << setw(15) << n
             << setw(20) << setprecision(6) << avg_naive
             << setprecision(6) << avg_fast << "\n";

        fileBench << n << ","
                  << fixed << setprecision(6) << avg_naive << ","
                  << fixed << setprecision(6) << avg_fast << "\n";
    }
    fileBench.close();

    cout << "\nSelesai! File CSV berhasil dibuat:\n";
    cout << "1. proyeksi_penjualan.csv\n";
    cout << "2. benchmark_aka.csv\n";

    return 0;
}
