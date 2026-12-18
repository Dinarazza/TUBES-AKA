// Tugas Besar AKA - Topik 21 (Fast Exponentiation)
// Kelas: S1IF-13-06 | Dosen: MIH
// Anggota:
// - Dhiva Pratista (109082530021)
// - Sigit Rohmatulloh (109082500185)
// - Dinar Azzahra Putri Setiadi (109082500176)

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <chrono>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// ---------- Algoritma ----------
// 1. Fast Exponentiation Iteratif - waktu O(log n), ruang O(1)
double powerIterative(double base, long long exp) {
    if (exp < 0) return 1.0 / powerIterative(base, -exp); // eksponen negatif
    double result = 1.0;
    while (exp > 0) {
        if (exp % 2 == 1) result *= base;
        base *= base;
        exp /= 2;
    }
    return result;
}

// 2. Fast Exponentiation Rekursif - waktu O(log n), ruang tumpukan O(log n)
double powerRecursive(double base, long long exp) {
    if (exp < 0) return 1.0 / powerRecursive(base, -exp);
    if (exp == 0) return 1.0;
    double half = powerRecursive(base, exp / 2);
    return (exp % 2 == 0) ? half * half : base * half * half;
}


// 3. Naif Iteratif - waktu O(n), ruang O(1)
double powerNaive(double base, long long exp) {
    if (exp < 0) return 1.0 / powerNaive(base, -exp);
    double result = 1.0;
    for (long long i = 0; i < exp; i++) result *= base;
    return result;
}

// 4. Naif Rekursif - waktu O(n), ruang tumpukan O(n)
double powerNaiveRecursive(double base, long long exp) {
    if (exp < 0) return 1.0 / powerNaiveRecursive(base, -exp);
    if (exp == 0) return 1.0;
    return base * powerNaiveRecursive(base, exp - 1);
}

// ---------- Pengukuran waktu ----------
// base dan n dibaca dari variabel volatile di DALAM loop, sehingga compiler
// tidak bisa menghitung hasil sekali saja di luar loop (penyebab 0.00 ns).
volatile double vBase = 1.0001;
volatile long long vN = 1;
volatile double sink = 0.0;

template <class F>
double measureNs(F f, int runs) {
    auto start = steady_clock::now();
    for (int r = 0; r < runs; r++) {
        double b = vBase;
        long long e = vN;
        sink = f(b, e);
    }
    auto end = steady_clock::now();
    return duration_cast<nanoseconds>(end - start).count() / (double)runs;
}

int main() {
    const double baseGrowth = 1.0001;  // basis benchmark (waktu tidak bergantung nilai basis)
    const long long NAIVE_REC_LIMIT = 10000; // batas aman agar tidak stack overflow
    vector<long long> testSizes = {1, 10, 50, 100, 500, 1000, 5000, 10000, 50000, 100000};
    vBase = baseGrowth;

    // Estimasi overhead loop (dikurangkan dari hasil)
    vN = 0;
    double overhead = measureNs([](double, long long) { return 1.0; }, 2000000);

    // ===== Bagian 1: verifikasi kebenaran =====
    cout << "== Verifikasi hasil (dibanding std::pow) ==\n";
    bool allOk = true;
    for (long long n : testSizes) {
        double ref = pow(baseGrowth, (double)n);
        double a = powerIterative(baseGrowth, n), b = powerRecursive(baseGrowth, n);
        double c = powerNaive(baseGrowth, n);
        double d = (n <= NAIVE_REC_LIMIT) ? powerNaiveRecursive(baseGrowth, n) : ref;
        double worst = max({fabs(a - ref), fabs(b - ref), fabs(c - ref), fabs(d - ref)}) / ref;
        bool ok = worst < 1e-9;
        allOk = allOk && ok;
        cout << "n=" << setw(7) << n << "  galat relatif maks = " << scientific << setprecision(2)
             << worst << (ok ? "  OK\n" : "  BEDA!\n");
    }
    cout << (allOk ? "Semua algoritma konsisten.\n\n" : "PERINGATAN: ada hasil yang berbeda.\n\n");

    // ===== Bagian 2: benchmark =====
    ofstream csvOut("hasil_benchmark.csv");
    csvOut << "input_n,waktu_iteratif_ns,waktu_rekursif_ns,waktu_naif_ns,waktu_naif_rekursif_ns,hasil_proyeksi\n";
    cout << "== Benchmark (ns per pemanggilan, rata-rata) ==\n" << fixed << setprecision(2);
    cout << left << setw(9) << "n" << setw(16) << "Iteratif" << setw(16) << "Rekursif"
         << setw(16) << "Naif Iter" << setw(16) << "Naif Rekur" << "Proyeksi\n"
         << string(90, '-') << "\n";

    for (long long n : testSizes) {
        vN = n;
        const int fastRuns = 200000;
        int naiveRuns = (int)max(100LL, 20000000LL / (n + 1)); // total kerja ~konstan
        double tIter = max(0.0, measureNs(powerIterative, fastRuns) - overhead);
        double tRec = max(0.0, measureNs(powerRecursive, fastRuns) - overhead);
        double tNaive = max(0.0, measureNs(powerNaive, naiveRuns) - overhead);
        double tNaiveRec = -1;
        if (n <= NAIVE_REC_LIMIT) tNaiveRec = max(0.0, measureNs(powerNaiveRecursive, naiveRuns) - overhead);
        double result = powerIterative(baseGrowth, n);

        cout << left << setw(9) << n << setw(16) << tIter << setw(16) << tRec << setw(16) << tNaive;
        csvOut << n << "," << fixed << setprecision(2) << tIter << "," << tRec << "," << tNaive << ",";
        if (tNaiveRec < 0) { cout << setw(16) << "N/A"; csvOut << ","; }
        else { cout << setw(16) << tNaiveRec; csvOut << tNaiveRec << ","; }
        cout << setprecision(6) << result << setprecision(2) << "\n";
        csvOut << setprecision(6) << result << "\n" << setprecision(2);
    }
    csvOut.close();
    cout << "\nData disimpan ke hasil_benchmark.csv (N/A = dilewati, rawan stack overflow)\n\n";

    // ===== Bagian 3: proyeksi ulasan dari dataset =====
    // P(n) = ulasan x (1+g)^n, dengan g = boughtInLastMonth / ulasan (asumsi model).
    ifstream in("amazon_clean_sample.csv");
    if (!in.is_open()) { cout << "amazon_clean_sample.csv tidak ditemukan, bagian proyeksi dilewati.\n"; return 0; }
    struct Prod { string title; double reviews, bought; };
    vector<Prod> prods;
    string line;
    getline(in, line); // header
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        vector<string> f; string cur; stringstream ss(line);
        while (getline(ss, cur, ',')) f.push_back(cur);
        if (f.size() < 5) continue;
        try { prods.push_back({f[0], stod(f[2]), stod(f[4])}); } catch (...) { continue; }
    }
    sort(prods.begin(), prods.end(), [](const Prod& a, const Prod& b) { return a.reviews > b.reviews; });

    const long long months = 12;
    ofstream pOut("hasil_proyeksi_produk.csv");
    pOut << "title,ulasan_awal,g_per_bulan,proyeksi_12_bulan\n";
    cout << "== Proyeksi ulasan 12 bulan: 5 produk dengan ulasan terbanyak ==\n";
    for (size_t i = 0; i < prods.size() && i < 5; i++) {
        double g = prods[i].bought / prods[i].reviews;
        double proj = prods[i].reviews * powerIterative(1.0 + g, months);
        cout << (i + 1) << ". " << prods[i].title.substr(0, 45) << " | P0=" << (long long)prods[i].reviews
             << " | g=" << setprecision(4) << g << " | P(12)=" << setprecision(0) << proj << "\n";
        pOut << prods[i].title << "," << (long long)prods[i].reviews << "," << setprecision(6) << g << ","
             << setprecision(2) << proj << "\n";
    }
    return 0;
}
