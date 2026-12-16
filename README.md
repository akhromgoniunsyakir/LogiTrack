# LogiTrack – DFS Logistics Network System

**Analisis Perbandingan Algoritma Depth-First Search (DFS) Iteratif dan Rekursif pada Jaringan Distribusi Logistik**

## 1. Deskripsi Proyek

LogiTrack merupakan aplikasi berbasis website yang dikembangkan untuk menganalisis keterhubungan jaringan distribusi pengiriman menggunakan algoritma Depth-First Search (DFS).

Proyek ini menggunakan dataset Amazon Delivery untuk membentuk jaringan distribusi dalam bentuk Graph dengan struktur Adjacency List. Setiap vertex merepresentasikan lokasi, sedangkan edge merepresentasikan hubungan pengiriman antar lokasi.

Proyek ini berfokus pada perbandingan efisiensi dua implementasi algoritma DFS, yaitu DFS Iteratif dan DFS Rekursif, berdasarkan kompleksitas waktu dan hasil pengukuran running time dengan berbagai ukuran input.

## 2. Tujuan Proyek

1. Menerapkan algoritma DFS Iteratif dan DFS Rekursif pada permasalahan jaringan distribusi logistik.
2. Memeriksa keterhubungan antara dua lokasi pengiriman.
3. Membandingkan efisiensi kedua algoritma berdasarkan running time.
4. Menganalisis kompleksitas waktu dan ruang kedua algoritma.
5. Menyajikan hasil eksperimen dalam bentuk tabel dan grafik.

## 3. Fitur Aplikasi

LogiTrack memiliki fitur utama sebagai berikut:

- **Dashboard Logistik:** Menampilkan informasi jumlah data pengiriman valid, vertex, edge, dan algoritma yang digunakan.
- **Pencarian Keterhubungan Lokasi:** Memeriksa apakah terdapat jalur antara dua lokasi menggunakan DFS.
- **Visualisasi Jaringan Distribusi:** Menampilkan representasi hubungan antar lokasi pengiriman.
- **Analisis Kompleksitas Algoritma:** Menampilkan kompleksitas waktu dan ruang DFS.
- **Benchmark Algoritma:** Membandingkan DFS Iteratif dan DFS Rekursif pada berbagai ukuran input.
- **Grafik Running Time:** Menampilkan perbandingan waktu eksekusi kedua algoritma.
- **Ekspor CSV:** Mengunduh hasil benchmark untuk kebutuhan analisis lebih lanjut.

## 4. Algoritma yang Digunakan

### A. DFS Iteratif

DFS Iteratif menggunakan struktur data Stack untuk mengelola proses penelusuran vertex.

Algoritma ini melakukan penelusuran dengan menggunakan perulangan dan stack eksplisit untuk menggantikan pemanggilan fungsi secara rekursif.

### B. DFS Rekursif

DFS Rekursif melakukan penelusuran dengan memanggil fungsi yang sama secara berulang untuk mengunjungi vertex yang belum dikunjungi.

Setiap pemanggilan fungsi disimpan dalam call stack hingga proses penelusuran selesai.

### C. Kompleksitas Algoritma

Kedua implementasi DFS menggunakan struktur Graph Adjacency List.

Kompleksitas waktu:

**O(V + E)**

Kompleksitas ruang tambahan:

**O(V)**

Keterangan:
- V = jumlah vertex.
- E = jumlah edge.

## 5. Teknologi yang Digunakan

| Teknologi | Kegunaan |
|---|---|
| C++17 | Implementasi algoritma dan backend |
| HTML5 | Struktur halaman website |
| CSS3 | Desain dan tampilan website |
| JavaScript | Interaksi website dan komunikasi API |
| Winsock2 | Komunikasi jaringan pada server Windows |
| nlohmann/json | Pengolahan data JSON |
| GCC / MinGW | Kompilasi program C++ |

## 6. Struktur Folder Proyek

```text
LogiTrack/
│
├── Data/
│   └── amazon_delivery.csv
│
├── include/
│   └── nlohmann/
│       └── json.hpp
│
├── public/
│   ├── index.html
│   ├── style.css
│   └── script.js
│
├── main.cpp
├── server.cpp
├── README.md
└── .gitignore
```

## 7. Dataset

Proyek menggunakan dataset Amazon Delivery dengan data pengiriman yang diolah menjadi Graph berarah.

Berdasarkan dataset yang digunakan pada pengujian proyek:

| Informasi | Jumlah |
|---|---:|
| Total data | 43.739 |
| Data valid | 40.234 |
| Jumlah vertex | 2.562 |
| Jumlah edge | 3.066 |

Angka tersebut merupakan hasil pemrosesan dataset pada versi pengembangan proyek.

**Catatan:** File `amazon_delivery.csv` tidak disertakan dalam repository. Pengguna perlu menyediakan dataset tersebut secara terpisah dan menyimpannya di folder `Data/` dengan nama file yang sesuai.

## 8. Persyaratan Sistem

Sebelum menjalankan aplikasi, pastikan komputer memiliki:

1. Sistem operasi Windows.
2. Compiler GCC / MinGW yang mendukung C++17.
3. Visual Studio Code atau terminal PowerShell.
4. Dataset `amazon_delivery.csv`.
5. File header `nlohmann/json.hpp` yang tersedia pada folder `include/`.

## 9. Cara Menjalankan Program

Pastikan terminal berada di direktori utama proyek LogiTrack.

### A. Menjalankan Program Utama

Kompilasi:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o LogiTrack.exe
```

Jalankan:

```powershell
.\LogiTrack.exe
```

Program akan memuat dataset dan menyediakan pengujian pencarian lokasi menggunakan algoritma DFS.

### B. Menjalankan Website LogiTrack

Kompilasi server:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra server.cpp -o LogiTrackServer.exe -lws2_32
```

Jalankan server:

```powershell
.\LogiTrackServer.exe
```

Setelah server berhasil berjalan, buka browser dan akses:

```text
http://127.0.0.1:8080
```

Biarkan terminal server tetap terbuka selama website digunakan.

Untuk menghentikan server, tekan `Ctrl + C` pada terminal yang menjalankannya.

## 10. Pengujian Benchmark

Benchmark digunakan untuk membandingkan running time DFS Iteratif dan DFS Rekursif.

Ukuran input yang digunakan:

```text
10
20
50
100
250
500
1000
1500
2000
2500
2562
```

Pengujian dilakukan dengan menelusuri seluruh komponen Graph menggunakan DFS Forest.

Metode pengukuran:
- Kedua algoritma menggunakan Graph yang sama.
- Jumlah vertex dan edge dicatat untuk setiap subgraph.
- Seluruh vertex dalam subgraph ditelusuri.
- Hasil urutan penelusuran kedua algoritma divalidasi.
- Pengukuran dilakukan dalam 10 batch dengan 100 pengulangan per batch.
- Running time dihitung dalam mikrodetik (µs).
- Hasil pengukuran disajikan dalam tabel dan grafik.

Hasil benchmark juga dapat diekspor ke format CSV melalui website.

## 11. API Backend

Backend menyediakan beberapa endpoint untuk komunikasi dengan website.

| Method | Endpoint | Fungsi |
|---|---|---|
| GET | `/api/stats` | Mengambil statistik dataset |
| GET | `/api/locations` | Mengambil daftar lokasi |
| POST | `/api/dfs` | Memeriksa keterhubungan lokasi |
| POST | `/api/benchmark` | Menjalankan benchmark DFS |

Contoh permintaan benchmark:

```json
{
  "vertex": 500
}
```

Permintaan tersebut menjalankan pengujian khusus 500 vertex.

Untuk menjalankan seluruh variasi input:

```json
{
  "vertex": 0
}
```

## 12. Dokumentasi Hasil Eksperimen

Hasil eksperimen digunakan untuk membandingkan efisiensi DFS Iteratif dan DFS Rekursif berdasarkan variasi ukuran input.

Data yang dianalisis meliputi:
- Jumlah vertex.
- Jumlah edge.
- Jumlah vertex yang dikunjungi.
- Running time DFS Iteratif.
- Running time DFS Rekursif.
- Validasi kesesuaian hasil.

Hasil akhir dapat digunakan untuk membuat tabel perbandingan, grafik running time, dan analisis kompleksitas algoritma.

## 13. Kesimpulan

LogiTrack merupakan implementasi aplikasi analisis jaringan distribusi logistik yang menerapkan algoritma Depth-First Search dalam dua pendekatan, yaitu iteratif dan rekursif.

Melalui aplikasi ini, pengguna dapat melakukan pencarian keterhubungan lokasi dan membandingkan efisiensi kedua implementasi algoritma berdasarkan hasil pengujian pada berbagai ukuran input.

Proyek ini diharapkan dapat membantu memahami hubungan antara implementasi algoritma, kompleksitas waktu, dan performa program dalam menyelesaikan suatu permasalahan.

---

**LogiTrack – Logistics Network System**  
*Algorithm Complexity Analysis Project*  
Semester Ganjil 2026/2027