#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

vector<string> parseCSVLine(const string& line) {
    vector<string> result;
    string field;
    bool inQuotes = false;

    for (size_t i = 0; i < line.length(); ++i) {
        char c = line[i];
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            result.push_back(field);
            field.clear();
        } else {
            field += c;
        }
    }
    result.push_back(field);
    return result;
}

int main() {
    string inputFile = "../data/archive/amazon_products.csv";
    string outputFile = "../data/amazon_clean_sample.csv";
    int targetSample = 1000; // Ambil 1.000 sampel produk bersih

    ifstream fileIn(inputFile);
    if (!fileIn.is_open()) {
        cerr << "Gagal membuka " << inputFile << "! Pastikan jalankan dari folder algoritma." << endl;
        return 1;
    }

    ofstream fileOut(outputFile);
    string line;

    if (!getline(fileIn, line)) {
        cerr << "File CSV kosong!" << endl;
        return 1;
    }

    vector<string> headers = parseCSVLine(line);
    int idxTitle = -1, idxStars = -1, idxReviews = -1, idxPrice = -1, idxBought = -1;

    for (int i = 0; i < (int)headers.size(); ++i) {
        if (headers[i] == "title") idxTitle = i;
        else if (headers[i] == "stars") idxStars = i;
        else if (headers[i] == "reviews") idxReviews = i;
        else if (headers[i] == "price") idxPrice = i;
        else if (headers[i] == "boughtInLastMonth") idxBought = i;
    }

    if (idxTitle == -1 || idxStars == -1 || idxReviews == -1) {
        cerr << "Kolom wajib (title, stars, reviews) tidak ditemukan!" << endl;
        return 1;
    }

    fileOut << "title,stars,reviews,price,boughtInLastMonth\n";

    int validCount = 0;
    long long totalRead = 0;

    while (getline(fileIn, line) && validCount < targetSample) {
        totalRead++;
        vector<string> cols = parseCSVLine(line);

        int maxIdx = max({idxTitle, idxStars, idxReviews, idxPrice, idxBought});
        if ((int)cols.size() <= maxIdx) continue;

        string title = cols[idxTitle];
        string starsStr = cols[idxStars];
        string reviewsStr = cols[idxReviews];
        string priceStr = (idxPrice != -1) ? cols[idxPrice] : "0";
        string boughtStr = (idxBought != -1) ? cols[idxBought] : "0";

        if (title.empty() || starsStr.empty() || reviewsStr.empty()) continue;

        try {
            double stars = stod(starsStr);
            long long reviews = stoll(reviewsStr);
            double price = priceStr.empty() ? 0.0 : stod(priceStr);
            long long bought = boughtStr.empty() ? 0 : stoll(boughtStr);

            if (stars <= 0.0 || reviews <= 0) continue;

            for (char& c : title) {
                if (c == ',' || c == '"' || c == '\n' || c == '\r') c = ' ';
            }

            fileOut << title << "," << stars << "," << reviews << "," << price << "," << bought << "\n";
            validCount++;
        } catch (...) {
            continue;
        }
    }

    fileIn.close();
    fileOut.close();

    cout << "Selesai! Membaca " << totalRead << " baris." << endl;
    cout << "Berhasil menyimpan " << validCount << " data bersih ke: " << outputFile << endl;
    return 0;
}
