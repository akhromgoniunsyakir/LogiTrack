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
#include <chrono>
#include <iomanip>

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

// =====================================
// ALGORITMA DEPTH FIRST SEARCH ITERATIF
// =====================================

struct FrameDFS {
    int vertex;
    size_t indeksTetangga;
};

bool dfsIteratif(
    int awal,
    int tujuan,
    const vector<vector<int>>& graf,
    vector<bool>& visited,
    vector<int>& parent,
    vector<int>& urutan
) {

    // Validasi lokasi
    if (awal < 0 || tujuan < 0 ||
        static_cast<size_t>(awal) >= graf.size() ||
        static_cast<size_t>(tujuan) >= graf.size()) {
        return false;
    }

    // Mengunjungi vertex awal
    visited[awal] = true;
    urutan.push_back(awal);

    if (awal == tujuan) {
        return true;
    }

    // Stack untuk menggantikan pemanggilan rekursif
    vector<FrameDFS> tumpukan;

    tumpukan.push_back({awal, 0});

    while (!tumpukan.empty()) {

        FrameDFS& frame = tumpukan.back();

        // Semua tetangga sudah diperiksa
        if (frame.indeksTetangga >=
            graf[frame.vertex].size()) {

            tumpukan.pop_back();
            continue;
        }

        // Mengambil tetangga berikutnya
        int tetangga =
            graf[frame.vertex][frame.indeksTetangga];

        frame.indeksTetangga++;

        if (tetangga < 0 ||
            static_cast<size_t>(tetangga) >= graf.size()) {
            continue;
        }

        // Jika vertex belum dikunjungi
        if (!visited[tetangga]) {

            parent[tetangga] = frame.vertex;

            visited[tetangga] = true;
            urutan.push_back(tetangga);

            if (tetangga == tujuan) {
                return true;
            }

            // Masuk ke vertex berikutnya
            tumpukan.push_back({tetangga, 0});
        }
    }

    return false;
}


// =============================================
// DFS ITERATIF UNTUK MENELUSURI SELURUH KOMPONEN
// =============================================

vector<int> telusuriSemuaIteratif(
    int awal,
    const vector<vector<int>>& graf
) {
    vector<int> urutan;

    if (awal < 0 ||
        static_cast<size_t>(awal) >= graf.size()) {
        return urutan;
    }

    vector<bool> visited(graf.size(), false);
    vector<FrameDFS> tumpukan;

    visited[awal] = true;
    urutan.push_back(awal);

    tumpukan.push_back({awal, 0});

    while (!tumpukan.empty()) {

        FrameDFS& frame = tumpukan.back();

        if (frame.indeksTetangga >=
            graf[frame.vertex].size()) {

            tumpukan.pop_back();
            continue;
        }

        int tetangga =
            graf[frame.vertex][frame.indeksTetangga];

        frame.indeksTetangga++;

        if (tetangga < 0 ||
            static_cast<size_t>(tetangga) >= graf.size()) {
            continue;
        }

        if (!visited[tetangga]) {

            visited[tetangga] = true;
            urutan.push_back(tetangga);

            tumpukan.push_back({tetangga, 0});
        }
    }

    return urutan;
}


// =============================================
// DFS REKURSIF UNTUK SELURUH GRAPH
// =============================================

void dfsPenuhRekursifBantu(
    int vertex,
    const vector<vector<int>>& graf,
    vector<bool>& visited,
    vector<int>& urutan
) {
    visited[vertex] = true;
    urutan.push_back(vertex);

    for (int tetangga : graf[vertex]) {

        if (tetangga >= 0 &&
            static_cast<size_t>(tetangga) < graf.size() &&
            !visited[tetangga]) {

            dfsPenuhRekursifBantu(
                tetangga,
                graf,
                visited,
                urutan
            );
        }
    }
}

vector<int> telusuriGrafPenuhRekursif(
    const vector<vector<int>>& graf
) {
    vector<bool> visited(graf.size(), false);
    vector<int> urutan;

    urutan.reserve(graf.size());

    // Mengunjungi semua komponen Graph
    for (size_t i = 0; i < graf.size(); i++) {

        if (!visited[i]) {

            dfsPenuhRekursifBantu(
                static_cast<int>(i),
                graf,
                visited,
                urutan
            );
        }
    }

    return urutan;
}


// =============================================
// DFS ITERATIF UNTUK SELURUH GRAPH
// =============================================

vector<int> telusuriGrafPenuhIteratif(
    const vector<vector<int>>& graf
) {
    vector<bool> visited(graf.size(), false);
    vector<int> urutan;

    urutan.reserve(graf.size());

    vector<FrameDFS> tumpukan;

    // Mengunjungi semua komponen Graph
    for (size_t awal = 0; awal < graf.size(); awal++) {

        if (visited[awal]) {
            continue;
        }

        visited[awal] = true;
        urutan.push_back(static_cast<int>(awal));

        tumpukan.push_back({
            static_cast<int>(awal),
            0
        });

        while (!tumpukan.empty()) {

            FrameDFS& frame = tumpukan.back();

            if (frame.indeksTetangga >=
                graf[frame.vertex].size()) {

                tumpukan.pop_back();
                continue;
            }

            int tetangga =
                graf[frame.vertex][frame.indeksTetangga];

            frame.indeksTetangga++;

            if (tetangga < 0 ||
                static_cast<size_t>(tetangga) >= graf.size() ||
                visited[tetangga]) {

                continue;
            }

            visited[tetangga] = true;
            urutan.push_back(tetangga);

            tumpukan.push_back({tetangga, 0});
        }
    }

    return urutan;
}



// =============================================
// BENCHMARK DFS ITERATIF VS REKURSIF
// DFS FOREST - SELURUH GRAPH
// =============================================

void jalankanBenchmarkDFS(
    const vector<vector<int>>& grafAsli
) {
    size_t totalVertex = grafAsli.size();

    if (totalVertex == 0) {
        cout << "Graph kosong!" << endl;
        return;
    }

    // Variasi ukuran input
    vector<size_t> ukuranInput = {
        10, 20, 50, 100, 250,
        500, 1000, 1500, 2000, 2500
    };

    ukuranInput.erase(
        remove_if(
            ukuranInput.begin(),
            ukuranInput.end(),
            [totalVertex](size_t n) {
                return n > totalVertex;
            }
        ),
        ukuranInput.end()
    );

    if (ukuranInput.empty() ||
        ukuranInput.back() != totalVertex) {
        ukuranInput.push_back(totalVertex);
    }

    const int JUMLAH_BATCH = 10;
    const int ULANG_PER_BATCH = 100;

    cout << "\n============================================"
         << endl;
    cout << "       BENCHMARK DFS ITERATIF VS REKURSIF"
         << endl;
    cout << "              DFS FOREST"
         << endl;
    cout << "============================================"
         << endl;

    cout << "Total pengukuran: "
         << JUMLAH_BATCH * ULANG_PER_BATCH
         << " kali per algoritma" << endl;

    cout << "Metode: Penelusuran seluruh Graph" << endl;

    cout << "\n";

    cout << left
         << setw(10) << "Vertex"
         << setw(10) << "Edge"
         << setw(12) << "Dikunjungi"
         << setw(18) << "Iteratif (us)"
         << setw(18) << "Rekursif (us)"
         << "Validasi" << endl;

    cout << string(86, '-') << endl;

    for (size_t n : ukuranInput) {

        // Membentuk subgraph dari n vertex pertama
        // Pembentukan graph tidak diukur waktunya.
        vector<vector<int>> grafUji(n);

        size_t jumlahEdge = 0;

        for (size_t i = 0; i < n; i++) {

            for (int tetangga : grafAsli[i]) {

                if (tetangga >= 0 &&
                    static_cast<size_t>(tetangga) < n) {

                    grafUji[i].push_back(tetangga);
                    jumlahEdge++;
                }
            }
        }

        // Pemanasan dan validasi awal
        vector<int> hasilIteratif =
            telusuriGrafPenuhIteratif(grafUji);

        vector<int> hasilRekursif =
            telusuriGrafPenuhRekursif(grafUji);

        bool konsisten =
            hasilIteratif == hasilRekursif &&
            hasilIteratif.size() == n &&
            hasilRekursif.size() == n;

        double totalWaktuIteratif = 0.0;
        double totalWaktuRekursif = 0.0;

        // Mengukur satu batch pengulangan
        auto ukur = [&](
            bool iteratif,
            vector<int>& hasil
        ) -> double {

            auto mulai = chrono::steady_clock::now();

            for (int r = 0; r < ULANG_PER_BATCH; r++) {

                if (iteratif) {
                    hasil = telusuriGrafPenuhIteratif(grafUji);
                } else {
                    hasil = telusuriGrafPenuhRekursif(grafUji);
                }
            }

            auto selesai = chrono::steady_clock::now();

            return chrono::duration<double, micro>(
                selesai - mulai
            ).count() / ULANG_PER_BATCH;
        };

        // Pengukuran bergantian untuk mengurangi bias urutan
        for (int batch = 0; batch < JUMLAH_BATCH; batch++) {

            if (batch % 2 == 0) {

                totalWaktuIteratif += ukur(
                    true,
                    hasilIteratif
                );

                totalWaktuRekursif += ukur(
                    false,
                    hasilRekursif
                );

            } else {

                totalWaktuRekursif += ukur(
                    false,
                    hasilRekursif
                );

                totalWaktuIteratif += ukur(
                    true,
                    hasilIteratif
                );
            }
        }

        // Memeriksa hasil setelah pengukuran
        konsisten =
            konsisten &&
            hasilIteratif == hasilRekursif &&
            hasilIteratif.size() == n &&
            hasilRekursif.size() == n;

        // Menghitung rata-rata seluruh batch
        double rataIteratif =
            totalWaktuIteratif / JUMLAH_BATCH;

        double rataRekursif =
            totalWaktuRekursif / JUMLAH_BATCH;

        cout << left
             << setw(10) << n
             << setw(10) << jumlahEdge
             << setw(12) << hasilIteratif.size()
             << setw(18) << fixed << setprecision(3)
             << rataIteratif
             << setw(18) << rataRekursif
             << (konsisten ? "SAMA" : "BERBEDA")
             << endl;
    }

    cout << string(86, '-') << endl;

    cout << "Satuan waktu: mikrodetik (us)" << endl;
    cout << "Rata-rata dari "
         << JUMLAH_BATCH * ULANG_PER_BATCH
         << " pengukuran per algoritma." << endl;

    cout << "Semua vertex ditelusuri menggunakan DFS Forest."
         << endl;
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

    // Menjalankan benchmark DFS
    jalankanBenchmarkDFS(graf);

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

int pilihanAlgoritma;

cout << "\n=== PILIH ALGORITMA DFS ===" << endl;
cout << "1. DFS Rekursif" << endl;
cout << "2. DFS Iteratif" << endl;
cout << "Pilihan: ";

if (!(cin >> pilihanAlgoritma) ||
    (pilihanAlgoritma != 1 && pilihanAlgoritma != 2)) {

    cout << "Pilihan algoritma tidak valid!" << endl;
    return 1;
}

bool ditemukan = false;

if (pilihanAlgoritma == 1) {

    ditemukan = dfs(
        awal,
        tujuan,
        graf,
        visited,
        parent,
        urutan
    );

    cout << "\nAlgoritma: DFS Rekursif" << endl;

} else {

    ditemukan = dfsIteratif(
        awal,
        tujuan,
        graf,
        visited,
        parent,
        urutan
    );

    cout << "\nAlgoritma: DFS Iteratif" << endl;
}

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