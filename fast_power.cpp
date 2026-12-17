#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <cmath>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// 1. Naive Power - O(n)
double powerNaive(double base, long long exp) {
    double result = 1.0;
    for (long long i = 0; i < exp; ++i) {
        result *= base;
    }
    return result;
}

// 2. Fast Exponentiation Iteratif - O(log n)
double fastPowerIterative(double base, long long exp) {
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

// 3. Fast Exponentiation Rekursif (Divide & Conquer) - O(log n)
double fastPowerRecursive(double base, long long exp) {
    if (exp == 0) return 1.0;
    double half = fastPowerRecursive(base, exp / 2);
    if (exp % 2 == 0) {
        return half * half;
    } else {
        return base * half * half;
    }
}

int main() {
    double baseGrowth = 1.0001; // Basis pertumbuhan halus agar tetap presisi sampai n = 100.000
    vector<long long> testSizes = {1, 10, 50, 100, 500, 1000, 5000, 10000, 50000, 100000};
    int repeatRuns = 200000;    // 200 ribu kali pengulangan agar waktu O(log n) terukur jelas

    ofstream csvOut("../data/hasil_benchmark.csv");
    csvOut << "input_n,waktu_iteratif_ns,waktu_rekursif_ns,waktu_naif_ns,hasil_proyeksi\n";

    cout << left << setw(10) << "n"
         << setw(18) << "Iteratif (ns)"
         << setw(18) << "Rekursif (ns)"
         << setw(18) << "Naif (ns)"
         << "Hasil (1.0001^n)" << endl;
    cout << string(80, '-') << endl;

    volatile double sink = 0.0;
    volatile double b = baseGrowth;

    for (long long n : testSizes) {
        // --- Uji Kebenaran (Relative Error) ---
        double resIter = fastPowerIterative(baseGrowth, n);
        double resRec = fastPowerRecursive(baseGrowth, n);
        double resNaive = powerNaive(baseGrowth, n);

        if (fabs(resIter - resRec) / resIter > 1e-9 || fabs(resIter - resNaive) / resIter > 1e-9) {
            cerr << "Peringatan: Perbedaan hasil signifikan pada n = " << n << endl;
        }

        // --- Ukur Waktu Iteratif ---
        auto startIter = high_resolution_clock::now();
        for (int r = 0; r < repeatRuns; ++r) {
            sink = fastPowerIterative(b, n);
        }
        auto endIter = high_resolution_clock::now();
        double avgIterNs = duration_cast<nanoseconds>(endIter - startIter).count() / (double)repeatRuns;

        // --- Ukur Waktu Rekursif ---
        auto startRec = high_resolution_clock::now();
        for (int r = 0; r < repeatRuns; ++r) {
            sink = fastPowerRecursive(b, n);
        }
        auto endRec = high_resolution_clock::now();
        double avgRecNs = duration_cast<nanoseconds>(endRec - startRec).count() / (double)repeatRuns;

        // --- Ukur Waktu Naif (dikurangi pengulangannya khusus n besar agar tidak lama) ---
        int naiveRuns = (n >= 10000) ? 5000 : repeatRuns;
        auto startNaive = high_resolution_clock::now();
        for (int r = 0; r < naiveRuns; ++r) {
            sink = powerNaive(b, n);
        }
        auto endNaive = high_resolution_clock::now();
        double avgNaiveNs = duration_cast<nanoseconds>(endNaive - startNaive).count() / (double)naiveRuns;

        cout << left << setw(10) << n
             << setw(18) << fixed << setprecision(2) << avgIterNs
             << setw(18) << avgRecNs
             << setw(18) << avgNaiveNs
             << setprecision(4) << resIter << endl;

        csvOut << n << ","
               << fixed << setprecision(2) << avgIterNs << ","
               << avgRecNs << ","
               << avgNaiveNs << ","
               << setprecision(6) << resIter << "\n";
    }

    csvOut.close();
    cout << "\nTabel benchmark berhasil disimpan ke: ../data/hasil_benchmark.csv" << endl;
    return 0;
}
