#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>
#include <cctype>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <cstdint>
#include <algorithm>

using namespace std;

// Memisahkan kolom CSV
vector<string> splitCSV(const string& line) {

    vector<string> data;
    string field;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {

        char c = line[i];

        if (c == '"') {

            if (inQuotes && i + 1 < line.size()
                && line[i + 1] == '"') {

                field += '"';
                i++;
            }
            else {
                inQuotes = !inQuotes;
            }
        }
        else if (c == ',' && !inQuotes) {

            data.push_back(field);
            field.clear();
        }
        else {
            field += c;
        }
    }

    data.push_back(field);

    return data;
}

// Menghapus spasi
string trim(string text) {

    size_t awal = text.find_first_not_of(" \t\r\n");

    if (awal == string::npos) {
        return "";
    }

    size_t akhir = text.find_last_not_of(" \t\r\n");

    return text.substr(awal, akhir - awal + 1);
}

// Mengubah teks menjadi angka
bool parseDouble(string text, double& nilai) {

    try {

        text = trim(text);

        size_t posisi;

        nilai = stod(text, &posisi);

        return posisi == text.size() && isfinite(nilai);
    }
    catch (...) {
        return false;
    }
}

// Mencari kolom berdasarkan nama
int cariKolom(const vector<string>& header,
              const string& nama) {

    for (size_t i = 0; i < header.size(); i++) {

        if (trim(header[i]) == nama) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

// Membuat vertex berdasarkan zona koordinat
int buatVertex(
    double latitude,
    double longitude,
    unordered_map<string, int>& idLokasi,
    vector<string>& namaLokasi,
    vector<vector<int>>& graf
) {

    long long lat = llround(latitude * 100.0);
    long long lon = llround(longitude * 100.0);

    string key = to_string(lat) + "," + to_string(lon);

    // Memeriksa apakah vertex sudah ada
    if (idLokasi.find(key) != idLokasi.end()) {
        return idLokasi[key];
    }

    // Membuat vertex baru
    int id = static_cast<int>(namaLokasi.size());

    ostringstream label;

    label << fixed << setprecision(2)
          << lat / 100.0 << ", "
          << lon / 100.0;

    idLokasi[key] = id;
    namaLokasi.push_back(label.str());
    graf.push_back(vector<int>());

    return id;
}

// Algoritma Depth First Search
bool dfs(
    int sekarang,
    int tujuan,
    const vector<vector<int>>& graf,
    vector<bool>& visited,
    vector<int>& parent,
    vector<int>& urutan
) {

    // Tandai vertex sudah dikunjungi
    visited[sekarang] = true;

    // Simpan urutan kunjungan
    urutan.push_back(sekarang);

    // Periksa apakah tujuan ditemukan
    if (sekarang == tujuan) {
        return true;
    }

    // Periksa seluruh tetangga
    for (int tetangga : graf[sekarang]) {

        if (!visited[tetangga]) {

            parent[tetangga] = sekarang;

            if (dfs(
                tetangga,
                tujuan,
                graf,
                visited,
                parent,
                urutan
            )) {
                return true;
            }
        }
    }

    return false;
}

int main() {

    ifstream file("Data/amazon_delivery.csv");

    if (!file.is_open()) {

        cout << "Dataset tidak ditemukan!" << endl;
        return 1;
    }

    string baris;

    getline(file, baris);

    vector<string> header = splitCSV(baris);

    int idIndex = cariKolom(header, "Order_ID");
    int slat = cariKolom(header, "Store_Latitude");
    int slon = cariKolom(header, "Store_Longitude");
    int dlat = cariKolom(header, "Drop_Latitude");
    int dlon = cariKolom(header, "Drop_Longitude");

    if (idIndex < 0 || slat < 0 || slon < 0 ||
        dlat < 0 || dlon < 0) {

        cout << "Kolom dataset tidak lengkap!" << endl;
        return 1;
    }

    // Struktur data Graph
    unordered_map<string, int> idLokasi;
    vector<string> namaLokasi;
    vector<vector<int>> graf;

    // Menyimpan edge unik
    unordered_set<uint64_t> edgeUnik;

    int totalData = 0;
    int dataValid = 0;
    int dataTidakValid = 0;
    int duplikat = 0;
    int zonaSama = 0;

    while (getline(file, baris)) {

        if (trim(baris).empty()) {
            continue;
        }

        totalData++;

        vector<string> kolom = splitCSV(baris);

        int kolomTerbesar = max({
            idIndex, slat, slon, dlat, dlon
        });

        if (kolom.size() <= static_cast<size_t>(kolomTerbesar)) {

            dataTidakValid++;
            continue;
        }

        double storeLat, storeLon;
        double dropLat, dropLon;

        bool berhasil =
            parseDouble(kolom[slat], storeLat) &&
            parseDouble(kolom[slon], storeLon) &&
            parseDouble(kolom[dlat], dropLat) &&
            parseDouble(kolom[dlon], dropLon);

        if (!berhasil ||
            storeLat < -90 || storeLat > 90 ||
            dropLat < -90 || dropLat > 90 ||
            storeLon < -180 || storeLon > 180 ||
            dropLon < -180 || dropLon > 180 ||
            (storeLat == 0 && storeLon == 0) ||
            (dropLat == 0 && dropLon == 0)) {

            dataTidakValid++;
            continue;
        }

        dataValid++;

        // Membuat vertex asal dan tujuan
        int asal = buatVertex(
            storeLat, storeLon,
            idLokasi, namaLokasi, graf
        );

        int tujuan = buatVertex(
            dropLat, dropLon,
            idLokasi, namaLokasi, graf
        );

        // Tidak perlu membuat edge untuk zona yang sama
        if (asal == tujuan) {
            zonaSama++;
            continue;
        }

        // Membuat identitas edge berarah
        uint64_t kodeEdge =
            (static_cast<uint64_t>(asal) << 32)
            | static_cast<uint32_t>(tujuan);

        // Memasukkan edge jika belum ada
        if (edgeUnik.insert(kodeEdge).second) {

            graf[asal].push_back(tujuan);
        }
        else {
            duplikat++;
        }
    }

    file.close();

    // Menampilkan hasil pembentukan Graph
    cout << "=== HASIL PEMBENTUKAN GRAPH ===" << endl;

    cout << "Total data: " << totalData << endl;
    cout << "Data valid: " << dataValid << endl;
    cout << "Data tidak valid: " << dataTidakValid << endl;

    cout << "\n=== INFORMASI GRAPH ===" << endl;

    cout << "Jumlah Vertex (V): "
         << namaLokasi.size() << endl;

    cout << "Jumlah Edge unik (E): "
         << edgeUnik.size() << endl;

    cout << "Edge duplikat: " << duplikat << endl;
    cout << "Pengiriman dalam zona sama: "
         << zonaSama << endl;

    // Menampilkan 10 vertex pertama
    cout << "\n=== CONTOH ADJACENCY LIST ===" << endl;

    int batas = min(10, static_cast<int>(namaLokasi.size()));

    for (int i = 0; i < batas; i++) {

        cout << i << ". " << namaLokasi[i] << " -> ";

        if (graf[i].empty()) {

            cout << "Tidak ada hubungan";
        }
        else {

            for (int tetangga : graf[i]) {

                cout << namaLokasi[tetangga] << " | ";
            }
        }

        cout << endl;
    }

        // Menampilkan daftar vertex
    cout << "\n=== DAFTAR LOKASI ===" << endl;

    int batasLokasi = min(20, static_cast<int>(namaLokasi.size()));

   for (int i = 0; i < batasLokasi; i++) {

        cout << i << " : "
             << namaLokasi[i] << endl;
    }

    // Input lokasi awal dan tujuan
    int awal, tujuan;

    cout << "\nMasukkan ID lokasi awal: ";
    cin >> awal;

    cout << "Masukkan ID lokasi tujuan: ";
    cin >> tujuan;

    int jumlahVertex = static_cast<int>(namaLokasi.size());

    // Validasi input
    if (awal < 0 || tujuan < 0 ||
        awal >= jumlahVertex ||
        tujuan >= jumlahVertex) {

        cout << "ID lokasi tidak valid!" << endl;
        return 1;
    }

    // Membuat data DFS
    vector<bool> visited(jumlahVertex, false);
    vector<int> parent(jumlahVertex, -1);
    vector<int> urutan;

    // Menjalankan DFS
    bool ditemukan = dfs(
        awal,
        tujuan,
        graf,
        visited,
        parent,
        urutan
    );

    cout << "\n=== HASIL PENCARIAN DFS ===" << endl;

    // Menampilkan urutan kunjungan
    cout << "Urutan DFS: ";

    for (size_t i = 0; i < urutan.size(); i++) {

        cout << urutan[i];

        if (i + 1 < urutan.size()) {
            cout << " -> ";
        }
    }

    cout << endl;

    if (ditemukan) {

        // Membentuk jalur dari parent
        vector<int> jalur;

        int titik = tujuan;

        while (titik != -1) {

            jalur.push_back(titik);
            titik = parent[titik];
        }

        reverse(jalur.begin(), jalur.end());

        cout << "Status: TERHUBUNG" << endl;

        cout << "Jalur ditemukan: ";

        for (size_t i = 0; i < jalur.size(); i++) {

            cout << namaLokasi[jalur[i]];

            if (i + 1 < jalur.size()) {
                cout << " -> ";
            }
        }

        cout << endl;
    }
    else {

        cout << "Status: TIDAK TERHUBUNG" << endl;
        cout << "Tidak ditemukan jalur pengiriman." << endl;
    }

    return 0;
}