// Tugas Besar AKA - Topik 21 (Fast Exponentiation)
// Kelas: S1IF-13-06 | Dosen: MIH
// Anggota:
// - Dhiva Pratista (109082530021)
// - Sigit Rohmatulloh (109082500185)
// - Dinar Azzahra Putri Setiadi (109082500176)

#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// 1. Fast Exponentiation Iteratif - O(log n)
double powerIterative(double base, long long exp) {
    double result = 1.0;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result *= base;
        }
        base *= base;
        exp /= 2;
    }
    return result;
}

// 2. Fast Exponentiation Rekursif - O(log n)
double powerRecursive(double base, long long exp) {
    if (exp == 0) return 1.0;
    double half = powerRecursive(base, exp / 2);
    if (exp % 2 == 0) {
        return half * half;
    } else {
        return base * half * half;
    }
}

// 3. Algoritma Naif - O(n)
double powerNaive(double base, long long exp) {
    double result = 1.0;
    for (long long i = 0; i < exp; i++) {
        result *= base;
    }
    return result;
}

int main() {
    double baseGrowth = 1.0001;
    vector<long long> testSizes = {1, 10, 50, 100, 500, 1000, 5000, 10000, 50000, 100000};
    int repeatRuns = 200000; // jumlah iterasi benchmark

    // export hasil ke CSV
    ofstream csvOut("hasil_benchmark.csv");
    csvOut << "input_n,waktu_iteratif_ns,waktu_rekursif_ns,waktu_naif_ns,hasil_proyeksi\n";

    cout << left << setw(10) << "n"
         << setw(18) << "Iteratif (ns)"
         << setw(18) << "Rekursif (ns)"
         << setw(18) << "Naif (ns)"
         << "Proyeksi\n";
    cout << string(75, '-') << "\n";

    for (long long n : testSizes) {
        volatile double sink = 0.0;

        // Ukur waktu Iteratif
        auto startIter = high_resolution_clock::now();
        for (int r = 0; r < repeatRuns; r++) {
            sink = powerIterative(baseGrowth, n);
        }
        auto endIter = high_resolution_clock::now();
        double avgIterNs = duration_cast<nanoseconds>(endIter - startIter).count() / (double)repeatRuns;

        // Ukur waktu Rekursif
        auto startRec = high_resolution_clock::now();
        for (int r = 0; r < repeatRuns; r++) {
            sink = powerRecursive(baseGrowth, n);
        }
        auto endRec = high_resolution_clock::now();
        double avgRecNs = duration_cast<nanoseconds>(endRec - startRec).count() / (double)repeatRuns;

        // Ukur waktu Naif
        int naiveRuns = (n >= 10000) ? 5000 : repeatRuns;
        auto startNaive = high_resolution_clock::now();
        for (int r = 0; r < naiveRuns; r++) {
            sink = powerNaive(baseGrowth, n);
        }
        auto endNaive = high_resolution_clock::now();
        double avgNaiveNs = duration_cast<nanoseconds>(endNaive - startNaive).count() / (double)naiveRuns;

        double finalResult = powerIterative(baseGrowth, n);

        cout << left << setw(10) << n
             << setw(18) << fixed << setprecision(2) << avgIterNs
             << setw(18) << avgRecNs
             << setw(18) << avgNaiveNs
             << setprecision(6) << finalResult << "\n";

        csvOut << n << ","
               << fixed << setprecision(2) << avgIterNs << ","
               << avgRecNs << ","
               << avgNaiveNs << ","
               << setprecision(6) << finalResult << "\n";
    }

    csvOut.close();
    cout << "\nBenchmark selesai. Data disimpan ke hasil_benchmark.csv\n";
    return 0;
}
