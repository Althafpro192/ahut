#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <algorithm>

using namespace std;

// Fungsi helper: hapus spasi/tab di awal & akhir string
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

// Fungsi helper: konversi ke lowercase untuk pencocokan fleksibel
string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

int main() {
    string inputFile = "data_export.txt"; // Ganti sesuai nama file txt Anda
    ifstream inFile(inputFile);
    
    if (!inFile.is_open()) {
        cerr << "❌ Error: File '" << inputFile << "' tidak ditemukan!" << endl;
        return 1;
    }

    // 🗺️ PETA JUDUL -> NAMA FILE CSV
    // Kunci: frasa yang muncul di file .txt
    // Nilai: nama file .csv tujuan
    map<string, string> sectionMap = {
        {"judul data inventory",  "inventory_data.csv"},
        {"judul data supplier",   "suppliers_data.csv"},
        {"judul data transaction","transactions_data.csv"}
    };

    ofstream outFile;
    string currentFileName = "";
    int linesWritten = 0;
    string line;

    cout << "🚀 Memulai konversi " << inputFile << " -> CSV...\n" << endl;

    while (getline(inFile, line)) {
        string trimmed = trim(line);
        if (trimmed.empty()) continue; // Skip baris kosong

        string lowerLine = toLower(trimmed);
        bool isSectionHeader = false;

        //  Cek apakah baris ini adalah judul section
        for (auto& pair : sectionMap) {
            if (lowerLine.find(pair.first) != string::npos) {
                // Tutup file sebelumnya jika ada
                if (outFile.is_open()) {
                    outFile.close();
                    cout << "✅ Selesai menulis: " << currentFileName << endl;
                }

                currentFileName = pair.second;
                outFile.open(currentFileName, ios::out | ios::trunc); // Mode tulis ulang
                
                if (!outFile.is_open()) {
                    cerr << "❌ Gagal membuat file: " << currentFileName << endl;
                    continue;
                }

                cout << "📂 Membuka section baru: " << pair.first << " -> " << currentFileName << endl;
                isSectionHeader = true;
                break;
            }
        }

        if (isSectionHeader) continue; // Jangan tulis judul ke CSV

        // ️ Jika file tujuan sudah terbuka, tulis baris data/header CSV
        if (outFile.is_open()) {
            outFile << trimmed << "\n";
            linesWritten++;
        } else {
            // Baris data muncul sebelum judul section pertama
            cout << "⚠️  Skip baris tanpa section: " << trimmed.substr(0, 40) << "...\n";
        }
    }

    // 🧹 Cleanup akhir
    if (outFile.is_open()) {
        outFile.close();
        cout << "✅ Selesai menulis: " << currentFileName << endl;
    }
    inFile.close();

    cout << "\n✨ Konversi selesai! Total " << linesWritten << " baris data berhasil dipisah ke CSV." << endl;
    return 0;
}
