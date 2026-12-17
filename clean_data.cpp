// Tugas Besar AKA - Topik 21 (Data Preprocessing)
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

using namespace std;

// Parsing baris CSV (menangani tanda kutip pada judul produk)
vector<string> parseCSVLine(const string& line) {
    vector<string> result;
    string current;
    bool inQuotes = false;

    for (char c : line) {
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            result.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }
    result.push_back(current);
    return result;
}

// Hapus koma dan kutip pada title agar format output CSV tetap rapi
string sanitizeTitle(string title) {
    string clean;
    for (char c : title) {
        if (c != ',' && c != '"') {
            clean += c;
        }
    }
    return clean;
}

int main() {
    ifstream inFile("amazon_products.csv");
    ofstream outFile("amazon_clean_sample.csv");

    if (!inFile.is_open()) {
        cerr << "Error: File amazon_products.csv tidak ditemukan.\n";
        return 1;
    }

    string line;
    getline(inFile, line); // lewati header asli

    // Tulis header kolom baru
    outFile << "title,stars,reviews,price,boughtInLastMonth\n";

    int validCount = 0;
    const int TARGET_ROWS = 1000;

    while (getline(inFile, line) && validCount < TARGET_ROWS) {
        vector<string> cols = parseCSVLine(line);
        if (cols.size() < 11) continue;

        string title = sanitizeTitle(cols[1]);
        string starsStr = cols[4];
        string reviewsStr = cols[5];
        string priceStr = cols[6];
        string boughtStr = cols[10];

        try {
            double stars = stod(starsStr);
            int reviews = stoi(reviewsStr);
            double price = stod(priceStr);
            int bought = stoi(boughtStr);

            // Filter data yang valid saja
            if (!title.empty() && stars > 0 && reviews > 0 && price > 0) {
                outFile << title << ","
                        << stars << ","
                        << reviews << ","
                        << price << ","
                        << bought << "\n";
                validCount++;
            }
        } catch (...) {
            continue;
        }
    }

    inFile.close();
    outFile.close();

    cout << "Selesai. Berhasil menyimpan " << validCount << " data ke amazon_clean_sample.csv\n";
    return 0;
}
