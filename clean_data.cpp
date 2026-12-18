// Tugas Besar AKA - Topik 21 (Data Preprocessing)
// Kelas: S1IF-13-06 | Dosen: MIH
// Anggota:
// - Dhiva Pratista (109082530021)
// - Sigit Rohmatulloh (109082500185)
// - Dinar Azzahra Putri Setiadi (109082500176)

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>

using namespace std;

// Parsing baris CSV (menangani tanda kutip pada judul produk)
vector<string> parseCSVLine(const string& line) {
    vector<string> result;
    string current;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {
        char c = line[i];
        if (c == '"') {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"') { current += '"'; i++; } // "" = kutip literal
            else inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            result.push_back(current);
            current.clear();
        } else current += c;
    }
    result.push_back(current);
    return result;
}

// Hapus koma dan kutip pada title agar format output CSV tetap rapi
string sanitizeTitle(const string& title) {
    string clean;
    bool lastSpace = true;
    for (char c : title) {
        if (c == ',' || c == '"') continue;
        if (c == ' ') { if (lastSpace) continue; lastSpace = true; }
        else lastSpace = false;
        clean += c;
    }
    while (!clean.empty() && clean.back() == ' ') clean.pop_back();
    return clean;
}


int main() {
    ifstream inFile("amazon_products.csv");
    ofstream outFile("amazon_clean_sample.csv");
    if (!inFile.is_open()) {
        cerr << "Error: File amazon_products.csv tidak ditemukan.\n";
        return 1;
    }

    const size_t TARGET_ROWS = 1000;
    mt19937 rng(42); // seed tetap agar sampel dapat direproduksi
    vector<string> reservoir;
    size_t validSeen = 0;

    string line;
    getline(inFile, line); // lewati header: asin,title,imgUrl,productURL,stars,reviews,price,listPrice,category_id,isBestSeller,boughtInLastMonth

    while (getline(inFile, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        vector<string> cols = parseCSVLine(line);
        if (cols.size() < 11) continue;
        try {
            string title = sanitizeTitle(cols[1]);
            double stars = stod(cols[4]);
            long long reviews = stoll(cols[5]);
            double price = stod(cols[6]);
            long long bought = stoll(cols[10]);
            string category = cols[8];
            if (title.empty() || stars <= 0 || reviews <= 0 || price <= 0 || bought <= 0) continue;

            string row = title + "," + to_string(stars).substr(0, 3) + "," + to_string(reviews) + "," +
                         to_string(price).substr(0, to_string(price).find('.') + 3) + "," +
                         to_string(bought) + "," + category;
            // Reservoir sampling: setiap baris valid punya peluang sama masuk sampel
            if (reservoir.size() < TARGET_ROWS) reservoir.push_back(row);
            else {
                size_t j = uniform_int_distribution<size_t>(0, validSeen)(rng);
                if (j < TARGET_ROWS) reservoir[j] = row;
            }
            validSeen++;
        } catch (...) { continue; }
    }

    outFile << "title,stars,reviews,price,boughtInLastMonth,category_id\n";
    for (const string& r : reservoir) outFile << r << "\n";

    cout << "Baris valid diperiksa: " << validSeen << "\n";
    cout << "Disimpan " << reservoir.size() << " data acak ke amazon_clean_sample.csv\n";
    return 0;
}
    return 0;
}
