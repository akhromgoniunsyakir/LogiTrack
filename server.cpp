#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <chrono>
#ifdef _WIN32
    // Library jaringan Windows
    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    // Library jaringan Linux
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <cerrno>

    // Kompatibilitas tipe socket Windows
    using SOCKET = int;
    using WSADATA = int;

    #define INVALID_SOCKET (-1)
    #define SOCKET_ERROR (-1)
    #define closesocket close
    #define WSAGetLastError() errno
    #define MAKEWORD(a, b) 0
    #define WSACleanup() ((void)0)

    inline int WSAStartup(unsigned short, WSADATA*) {
        return 0;
    }
#endif

#include "include/nlohmann/json.hpp"
#include <cstdlib>
#include <cerrno>

using namespace std;
using json = nlohmann::json;

// =====================================
// DATA GRAPH LOGITRACK
// =====================================

vector<vector<int>> graf;
vector<string> namaLokasi;

int totalData = 0;
int dataValid = 0;
int dataTidakValid = 0;
int jumlahEdge = 0;


// =====================================
// MEMISAHKAN DATA CSV
// =====================================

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


// =====================================
// MEMBERSIHKAN SPASI
// =====================================

string trim(string text) {

    size_t awal = text.find_first_not_of(" \t\r\n");

    if (awal == string::npos) {
        return "";
    }

    size_t akhir = text.find_last_not_of(" \t\r\n");

    return text.substr(awal, akhir - awal + 1);
}


// =====================================
// MENGUBAH TEKS MENJADI ANGKA
// =====================================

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


// =====================================
// MENCARI POSISI KOLOM CSV
// =====================================

int cariKolom(
    const vector<string>& header,
    const string& nama
) {

    for (size_t i = 0; i < header.size(); i++) {

        if (trim(header[i]) == nama) {
            return static_cast<int>(i);
        }
    }

    return -1;
}


// =====================================
// MEMBUAT VERTEX DARI KOORDINAT
// =====================================

int buatVertex(
    double latitude,
    double longitude,
    unordered_map<string, int>& idLokasi
) {

    long long lat = llround(latitude * 100.0);
    long long lon = llround(longitude * 100.0);

    string key = to_string(lat) + "," + to_string(lon);

    auto ditemukan = idLokasi.find(key);

    if (ditemukan != idLokasi.end()) {
        return ditemukan->second;
    }

    int id = static_cast<int>(namaLokasi.size());

    ostringstream label;

    label << fixed << setprecision(2)
          << static_cast<double>(lat) / 100.0
          << ", "
          << static_cast<double>(lon) / 100.0;

    idLokasi[key] = id;

    namaLokasi.push_back(label.str());

    graf.push_back(vector<int>());

    return id;
}


// =====================================
// MEMBANGUN GRAPH DARI DATASET
// =====================================

bool loadGraph() {

    ifstream file("Data/amazon_delivery.csv");

    if (!file.is_open()) {

        cout << "Dataset tidak ditemukan!" << endl;
        return false;
    }

    string baris;

    if (!getline(file, baris)) {

        cout << "Dataset kosong!" << endl;
        return false;
    }

    vector<string> header = splitCSV(baris);

    int idIndex = cariKolom(header, "Order_ID");
    int slat = cariKolom(header, "Store_Latitude");
    int slon = cariKolom(header, "Store_Longitude");
    int dlat = cariKolom(header, "Drop_Latitude");
    int dlon = cariKolom(header, "Drop_Longitude");

    if (idIndex < 0 || slat < 0 || slon < 0 ||
        dlat < 0 || dlon < 0) {

        cout << "Kolom dataset tidak lengkap!" << endl;
        return false;
    }

    unordered_map<string, int> idLokasi;
    unordered_set<uint64_t> edgeUnik;

    while (getline(file, baris)) {

        if (trim(baris).empty()) {
            continue;
        }

        totalData++;

        vector<string> kolom = splitCSV(baris);

        int terbesar = max({
            idIndex, slat, slon, dlat, dlon
        });

        if (kolom.size() <= static_cast<size_t>(terbesar)) {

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

        int asal = buatVertex(
            storeLat, storeLon, idLokasi
        );

        int tujuan = buatVertex(
            dropLat, dropLon, idLokasi
        );

        if (asal == tujuan) {
            continue;
        }

        uint64_t kodeEdge =
            (static_cast<uint64_t>(asal) << 32)
            | static_cast<uint32_t>(tujuan);

        if (edgeUnik.insert(kodeEdge).second) {

            graf[asal].push_back(tujuan);
        }
    }

    jumlahEdge = static_cast<int>(edgeUnik.size());

    file.close();

    return true;
}


// =====================================
// ALGORITMA DEPTH FIRST SEARCH
// =====================================

bool dfs(
    int sekarang,
    int tujuan,
    vector<bool>& visited,
    vector<int>& parent,
    vector<int>& urutan
) {

    visited[sekarang] = true;

    urutan.push_back(sekarang);

    if (sekarang == tujuan) {
        return true;
    }

    for (int tetangga : graf[sekarang]) {

        if (!visited[tetangga]) {

            parent[tetangga] = sekarang;

            if (dfs(
                tetangga,
                tujuan,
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
// MEMPROSES PENCARIAN DFS
// =====================================

json cariRute(int awal, int tujuan) {

    int jumlahVertex = static_cast<int>(graf.size());

    json hasil;

    if (awal < 0 || tujuan < 0 ||
        awal >= jumlahVertex ||
        tujuan >= jumlahVertex) {

        hasil["success"] = false;
        hasil["pesan"] = "ID lokasi tidak valid.";

        return hasil;
    }

    vector<bool> visited(jumlahVertex, false);
    vector<int> parent(jumlahVertex, -1);
    vector<int> urutan;

    bool ditemukan = dfs(
        awal,
        tujuan,
        visited,
        parent,
        urutan
    );

    hasil["success"] = true;
    hasil["terhubung"] = ditemukan;

    hasil["awal_id"] = awal;
    hasil["tujuan_id"] = tujuan;

    hasil["awal"] = namaLokasi[awal];
    hasil["tujuan"] = namaLokasi[tujuan];

    hasil["urutan"] = json::array();
    hasil["jalur"] = json::array();

    for (int id : urutan) {

        hasil["urutan"].push_back({
            {"id", id},
            {"lokasi", namaLokasi[id]}
        });
    }

    if (ditemukan) {

        vector<int> jalur;

        int titik = tujuan;

        while (titik != -1) {

            jalur.push_back(titik);
            titik = parent[titik];
        }

        reverse(jalur.begin(), jalur.end());

        for (int id : jalur) {

            hasil["jalur"].push_back({
                {"id", id},
                {"lokasi", namaLokasi[id]}
            });
        }
    }

    hasil["jumlah_dikunjungi"] = urutan.size();
    hasil["kompleksitas"] = "O(V + E)";

    return hasil;
}


// =====================================
// MEMBACA FILE WEBSITE
// =====================================

string bacaFile(const string& namaFile) {

    ifstream file(namaFile, ios::binary);

    if (!file.is_open()) {
        return "";
    }

    stringstream isi;

    isi << file.rdbuf();

    return isi.str();
}


// =====================================
// MENGIRIM DATA KE BROWSER
// =====================================

bool kirimData(SOCKET client, const string& data) {

    size_t terkirim = 0;

    while (terkirim < data.size()) {

        int hasil = send(
            client,
            data.data() + terkirim,
            static_cast<int>(data.size() - terkirim),
            0
        );

        if (hasil <= 0) {
            return false;
        }

        terkirim += static_cast<size_t>(hasil);
    }

    return true;
}



void kirimRespons(
    SOCKET client,
    const string& status,
    const string& tipe,
    const string& isi
) {
    string header =
        "HTTP/1.1 " + status + "\r\n" +
        "Content-Type: " + tipe + "\r\n" +
        "Content-Length: " + to_string(isi.size()) + "\r\n" +
        "Connection: close\r\n" +
        "Cache-Control: no-cache\r\n" +

        // CORS untuk frontend Vercel LogiTrack
        "Access-Control-Allow-Origin: https://logitrack-rho-ochre.vercel.app\r\n" +
        "Vary: Origin\r\n" +
        "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n" +
        "Access-Control-Allow-Headers: Content-Type\r\n" +
        "Access-Control-Max-Age: 86400\r\n" +

        "\r\n";

    kirimData(client, header + isi);
}

// =====================================
// MENERIMA PERMINTAAN HTTP
// =====================================

bool terimaRequest(
    SOCKET client,
    string& header,
    string& body
) {

    string data;
    char buffer[4096];

    size_t posisiHeader = string::npos;
    size_t panjangBody = 0;

    while (posisiHeader == string::npos) {

        int jumlah = recv(
            client, buffer, sizeof(buffer), 0
        );

        if (jumlah <= 0) {
            return false;
        }

        data.append(buffer, jumlah);

        posisiHeader = data.find("\r\n\r\n");

        if (data.size() > 1000000) {
            return false;
        }
    }

    string isiHeader = data.substr(0, posisiHeader);

    istringstream pembaca(isiHeader);
    string barisHeader;

    while (getline(pembaca, barisHeader)) {

        size_t titikDua = barisHeader.find(':');

        if (titikDua == string::npos) {
            continue;
        }

        string nama = trim(barisHeader.substr(0, titikDua));

        transform(
            nama.begin(), nama.end(),
            nama.begin(),
            [](unsigned char c) {
                return static_cast<char>(tolower(c));
            }
        );

        if (nama == "content-length") {

            try {
                panjangBody = stoull(
                    trim(barisHeader.substr(titikDua + 1))
                );
            }
            catch (...) {
                return false;
            }
        }
    }

    if (panjangBody > 1000000) {
        return false;
    }

    size_t awalBody = posisiHeader + 4;

    while (data.size() < awalBody + panjangBody) {

        int jumlah = recv(
            client, buffer, sizeof(buffer), 0
        );

        if (jumlah <= 0) {
            return false;
        }

        data.append(buffer, jumlah);
    }

    header = isiHeader;
    body = data.substr(awalBody, panjangBody);

    return true;
}

// =============================================
// BENCHMARK DFS FOREST - ITERATIF VS REKURSIF
// =============================================

struct BenchmarkFrame {
    int vertex;
    size_t indeksTetangga;
};

// DFS FOREST REKURSIF
void benchmarkDFSRekursifBantu(
    int vertex,
    const vector<vector<int>>& graph,
    vector<bool>& visited,
    vector<int>& urutan
) {
    visited[vertex] = true;
    urutan.push_back(vertex);

    for (int tetangga : graph[vertex]) {

        if (tetangga >= 0 &&
            static_cast<size_t>(tetangga) < graph.size() &&
            !visited[tetangga]) {

            benchmarkDFSRekursifBantu(
                tetangga,
                graph,
                visited,
                urutan
            );
        }
    }
}

vector<int> benchmarkDFSRekursif(
    const vector<vector<int>>& graph
) {
    vector<bool> visited(graph.size(), false);
    vector<int> urutan;

    urutan.reserve(graph.size());

    for (size_t i = 0; i < graph.size(); i++) {

        if (!visited[i]) {

            benchmarkDFSRekursifBantu(
                static_cast<int>(i),
                graph,
                visited,
                urutan
            );
        }
    }

    return urutan;
}

// DFS FOREST ITERATIF
vector<int> benchmarkDFSIteratif(
    const vector<vector<int>>& graph
) {
    vector<bool> visited(graph.size(), false);
    vector<int> urutan;

    urutan.reserve(graph.size());

    vector<BenchmarkFrame> tumpukan;

    for (size_t awal = 0; awal < graph.size(); awal++) {

        if (visited[awal]) {
            continue;
        }

        visited[awal] = true;
        urutan.push_back(static_cast<int>(awal));

        tumpukan.push_back({
            static_cast<int>(awal), 0
        });

        while (!tumpukan.empty()) {

            BenchmarkFrame& frame = tumpukan.back();

            if (frame.indeksTetangga >=
                graph[frame.vertex].size()) {

                tumpukan.pop_back();
                continue;
            }

            int tetangga =
                graph[frame.vertex][frame.indeksTetangga];

            frame.indeksTetangga++;

            if (tetangga < 0 ||
                static_cast<size_t>(tetangga) >= graph.size() ||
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

// MENGHASILKAN DATA BENCHMARK
json buatBenchmarkDFS(size_t ukuranDipilih = 0) {

    size_t totalVertex = graf.size();

    json dataBenchmark = json::array();

    if (totalVertex == 0) {
        return dataBenchmark;
    }

   
// Menentukan ukuran input benchmark
vector<size_t> ukuranInput;

if (ukuranDipilih > 0) {

    // Hanya menguji ukuran yang dipilih
    if (ukuranDipilih > totalVertex) {
        return dataBenchmark;
    }

    ukuranInput.push_back(ukuranDipilih);

} else {

    // Menguji seluruh variasi ukuran input
    ukuranInput = {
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
}


    const int BATCH = 10;
    const int ULANG = 100;

    for (size_t n : ukuranInput) {

        // Membentuk subgraph
        vector<vector<int>> graphUji(n);

        size_t jumlahEdgeUji = 0;

        for (size_t i = 0; i < n; i++) {

            for (int tetangga : graf[i]) {

                if (tetangga >= 0 &&
                    static_cast<size_t>(tetangga) < n) {

                    graphUji[i].push_back(tetangga);
                    jumlahEdgeUji++;
                }
            }
        }

        // Validasi awal
        vector<int> hasilIteratif =
            benchmarkDFSIteratif(graphUji);

        vector<int> hasilRekursif =
            benchmarkDFSRekursif(graphUji);

        bool konsisten =
            hasilIteratif == hasilRekursif &&
            hasilIteratif.size() == n;

        double totalIteratif = 0.0;
        double totalRekursif = 0.0;

        // Pengukuran satu batch
        auto ukur = [&](
            bool iteratif,
            vector<int>& hasil
        ) -> double {

            auto mulai = chrono::steady_clock::now();

            for (int r = 0; r < ULANG; r++) {

                if (iteratif) {
                    hasil = benchmarkDFSIteratif(graphUji);
                } else {
                    hasil = benchmarkDFSRekursif(graphUji);
                }
            }

            auto selesai = chrono::steady_clock::now();

            return chrono::duration<double, micro>(
                selesai - mulai
            ).count() / ULANG;
        };

        // Pengukuran bergantian
        for (int batch = 0; batch < BATCH; batch++) {

            if (batch % 2 == 0) {

                totalIteratif += ukur(true, hasilIteratif);
                totalRekursif += ukur(false, hasilRekursif);

            } else {

                totalRekursif += ukur(false, hasilRekursif);
                totalIteratif += ukur(true, hasilIteratif);
            }
        }

        konsisten =
            konsisten &&
            hasilIteratif == hasilRekursif &&
            hasilIteratif.size() == n;

        double rataIteratif = totalIteratif / BATCH;
        double rataRekursif = totalRekursif / BATCH;

        dataBenchmark.push_back({
            {"vertex", n},
            {"edge", jumlahEdgeUji},
            {"dikunjungi", hasilIteratif.size()},
            {"iteratif", rataIteratif},
            {"rekursif", rataRekursif},
            {"validasi", konsisten ? "SAMA" : "BERBEDA"}
        });
    }

    return dataBenchmark;
}



// =====================================
// MEMPROSES PERMINTAAN BROWSER
// =====================================

void prosesPermintaan(SOCKET client) {

    string header, body;

    if (!terimaRequest(client, header, body)) {
        return;
    }

    istringstream pembaca(header);

    string metode, alamat, versi;

    pembaca >> metode >> alamat >> versi;


    // Menangani CORS Preflight Request
    if (metode == "OPTIONS") {
        kirimRespons(
            client,
           "200 OK",
            "text/plain; charset=utf-8",
            ""
        );

        return;
    }

    // HALAMAN WEBSITE

    if (metode == "GET") {

        string namaFile;
        string tipe;

        if (alamat == "/" || alamat == "/index.html") {

            namaFile = "public/index.html";
            tipe = "text/html; charset=utf-8";
        }
        else if (alamat == "/style.css") {

            namaFile = "public/style.css";
            tipe = "text/css; charset=utf-8";
        }
        else if (alamat == "/script.js") {

            namaFile = "public/script.js";
            tipe = "application/javascript; charset=utf-8";
        }

        if (!namaFile.empty()) {

            string isi = bacaFile(namaFile);

            if (isi.empty()) {

                kirimRespons(
                    client,
                    "404 Not Found",
                    "text/plain",
                    "File tidak ditemukan."
                );
            }
            else {

                kirimRespons(client, "200 OK", tipe, isi);

                cout << "File berhasil dikirim: "
                     << namaFile << endl;
            }

            return;
        }
    }

    // API PENCARIAN DFS

    if (metode == "POST" && alamat == "/api/dfs") {

        try {

            json input = json::parse(body);

            if (!input.contains("awal") ||
                !input.contains("tujuan") ||
                !input["awal"].is_number_integer() ||
                !input["tujuan"].is_number_integer()) {

                kirimRespons(
                    client,
                    "400 Bad Request",
                    "application/json",
                    R"({"success":false,"pesan":"Input lokasi tidak valid."})"
                );

                return;
            }

            int awal = input["awal"].get<int>();
            int tujuan = input["tujuan"].get<int>();

            json hasil = cariRute(awal, tujuan);

            string status =
                hasil["success"].get<bool>()
                ? "200 OK"
                : "400 Bad Request";

            kirimRespons(
                client,
                status,
                "application/json; charset=utf-8",
                hasil.dump()
            );

            cout << "DFS diproses: "
                 << awal << " -> " << tujuan << endl;
        }
        catch (...) {

            kirimRespons(
                client,
                "400 Bad Request",
                "application/json",
                R"({"success":false,"pesan":"Format JSON tidak valid."})"
            );
        }

        return;
    }

    // API STATISTIK DATASET

    if (metode == "GET" && alamat == "/api/stats") {

        json statistik;

        statistik["total_data"] = totalData;
        statistik["data_valid"] = dataValid;
        statistik["data_tidak_valid"] = dataTidakValid;
        statistik["vertex"] = namaLokasi.size();
        statistik["edge"] = jumlahEdge;

        kirimRespons(
            client,
            "200 OK",
            "application/json; charset=utf-8",
            statistik.dump()
        );

        return;
    }

    // API DAFTAR LOKASI
if (metode == "GET" && alamat == "/api/locations") {

    json daftar = json::array();

    for (size_t i = 0; i < namaLokasi.size(); i++) {

        daftar.push_back({
            {"id", i},
            {"lokasi", namaLokasi[i]}
        });
    }

    json response;
    response["locations"] = daftar;

    kirimRespons(
        client,
        "200 OK",
        "application/json; charset=utf-8",
        response.dump()
    );

    return;
}

// =============================================
// API BENCHMARK DFS
// =============================================

if (metode == "POST" && alamat == "/api/benchmark") {

    try {

        json input = json::parse(body);

        // Memeriksa format input
        if (!input.is_object()) {

            kirimRespons(
                client,
                "400 Bad Request",
                "application/json; charset=utf-8",
                R"({"success":false,"pesan":"Format input tidak valid."})"
            );

            return;
        }

        // 0 berarti semua ukuran input
        size_t ukuranDipilih = 0;

        if (input.contains("vertex")) {

            if (!input["vertex"].is_number_integer()) {

                kirimRespons(
                    client,
                    "400 Bad Request",
                    "application/json; charset=utf-8",
                    R"({"success":false,"pesan":"Ukuran vertex harus berupa bilangan bulat."})"
                );

                return;
            }

            long long nilaiVertex =
                input["vertex"].get<long long>();

            if (nilaiVertex < 0 ||
                static_cast<unsigned long long>(nilaiVertex) >
                graf.size()) {

                kirimRespons(
                    client,
                    "400 Bad Request",
                    "application/json; charset=utf-8",
                    R"({"success":false,"pesan":"Ukuran input tidak valid."})"
                );

                return;
            }

            ukuranDipilih =
                static_cast<size_t>(nilaiVertex);
        }

        // Menjalankan benchmark sesuai pilihan
        json response;

        response["success"] = true;
        response["selected_vertex"] = ukuranDipilih;
        response["data"] = buatBenchmarkDFS(ukuranDipilih);

        kirimRespons(
            client,
            "200 OK",
            "application/json; charset=utf-8",
            response.dump()
        );

        cout << "Benchmark DFS berhasil diproses: "
             << (ukuranDipilih == 0
                 ? "Semua ukuran"
                 : to_string(ukuranDipilih) + " vertex")
             << endl;

        return;

    } catch (const exception& error) {

        json response;

        response["success"] = false;
        response["pesan"] = error.what();

        kirimRespons(
            client,
            "500 Internal Server Error",
            "application/json; charset=utf-8",
            response.dump()
        );

        return;
    }
}


    kirimRespons(
        client,
        "404 Not Found",
        "text/plain",
        "Halaman atau API tidak ditemukan."
    );
}


// =====================================
// PROGRAM UTAMA SERVER
// =====================================

int main() {

    cout << "Memuat dataset Amazon..." << endl;

    if (!loadGraph()) {

        cout << "Gagal membentuk Graph!" << endl;
        return 1;
    }

    cout << "Dataset berhasil dimuat!" << endl;

    cout << "Total data: " << totalData << endl;
    cout << "Data valid: " << dataValid << endl;
    cout << "Jumlah Vertex: " << graf.size() << endl;
    cout << "Jumlah Edge: " << jumlahEdge << endl;

    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {

        cout << "Winsock gagal dijalankan!" << endl;
        return 1;
    }


// Mengambil port dari environment variable
int port = 8080;

const char* portEnv = std::getenv("PORT");

if (portEnv != nullptr) {
    try {
        port = std::stoi(portEnv);
    }
    catch (...) {
        cerr << "PORT tidak valid!" << endl;
        return 1;
    }
}

if (port < 1 || port > 65535) {
    cerr << "Nomor PORT di luar jangkauan!" << endl;
    return 1;
}


    SOCKET serverSocket = socket(
        AF_INET,
        SOCK_STREAM,
        IPPROTO_TCP
    );

    if (serverSocket == INVALID_SOCKET) {

        cout << "Socket gagal dibuat!" << endl;
        WSACleanup();

        return 1;
    }

    sockaddr_in alamatServer{};

    alamatServer.sin_family = AF_INET;
    alamatServer.sin_addr.s_addr = htonl(INADDR_ANY);
    alamatServer.sin_port = htons(static_cast<unsigned short>(port));

    if (bind(
        serverSocket,
        reinterpret_cast<sockaddr*>(&alamatServer),
        sizeof(alamatServer)
    ) == SOCKET_ERROR) {

        cout << "Bind gagal: "
             << WSAGetLastError() << endl;

        closesocket(serverSocket);
        WSACleanup();

        return 1;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {

        cout << "Server gagal dijalankan!" << endl;

        closesocket(serverSocket);
        WSACleanup();

        return 1;
    }

    cout << "\n==================================" << endl;
    cout << "        LOGITRACK SERVER          " << endl;
    cout << "==================================" << endl;

    cout << "LogiTrack Server aktif!" << endl;

    cout << "Host: 0.0.0.0" << endl;
    cout << "Port: " << port << endl;

    if (portEnv == nullptr) {
        cout << "URL Lokal: http://127.0.0.1:"
            << port << endl;
    }

    cout << "Menunggu permintaan browser..." << endl;

    while (true) {

        SOCKET clientSocket = accept(
            serverSocket,
            nullptr,
            nullptr
        );

        if (clientSocket == INVALID_SOCKET) {
            continue;
        }

        prosesPermintaan(clientSocket);

        closesocket(clientSocket);
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
