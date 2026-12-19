# LogiTrack — DFS Logistics Network System

**Aplikasi web untuk memeriksa keterhubungan jaringan distribusi logistik dan membandingkan DFS Iteratif dengan DFS Rekursif.**

<p align="center">
  <a href="https://logitrack-rho-ochre.vercel.app/"><strong>🌐 Buka Website LogiTrack</strong></a>
  &nbsp; • &nbsp;
  <a href="https://logitrack-0957d.containers.snapdeploy.app/"><strong>Backend API</strong></a>
</p>

---

## 1. Tentang Proyek

LogiTrack adalah aplikasi web untuk memodelkan data pengiriman sebagai **graph berarah** dan memeriksa apakah suatu lokasi dapat mencapai lokasi lain melalui hubungan pengiriman yang tercatat.

Proyek ini dibuat sebagai penerapan materi **Analisis Kompleksitas Algoritma**, khususnya perbandingan dua implementasi *Depth-First Search* (DFS):

- **DFS Rekursif**, yang menggunakan pemanggilan fungsi berulang dan *call stack*.
- **DFS Iteratif**, yang menggunakan perulangan dan struktur data *stack* eksplisit.

Data pengiriman berasal dari **Amazon Delivery Dataset**. Koordinat lokasi toko dan lokasi tujuan diproses menjadi simpul (vertex), sedangkan hubungan dari toko menuju tujuan menjadi sisi berarah (edge). Graph disimpan menggunakan struktur **Adjacency List**.

> **Ruang lingkup:** LogiTrack merupakan media simulasi, pembelajaran, dan pengujian algoritma pada jaringan yang dibentuk dari dataset. Aplikasi ini bukan layanan pelacakan paket atau GPS secara real-time, bukan peta jalan, dan bukan algoritma pencari rute terpendek/tercepat.

## 2. Tujuan

1. Mengubah catatan koordinat pengiriman menjadi graph berarah.
2. Memeriksa keterhubungan antara dua vertex dengan DFS.
3. Mengimplementasikan DFS secara rekursif dan iteratif.
4. Membandingkan waktu eksekusi kedua implementasi pada beberapa ukuran graph.
5. Menampilkan hasil pengujian melalui dashboard, tabel, grafik, dan ekspor CSV.
6. Menghubungkan teori kompleksitas algoritma dengan hasil pengukuran program.

## 3. Fitur Aplikasi

| Fitur | Keterangan |
|---|---|
| Dashboard Logistik | Menampilkan ringkasan jumlah data valid, vertex, edge, dan informasi algoritma. |
| Pencarian Keterhubungan | Pengguna memilih ID lokasi awal dan tujuan untuk memeriksa apakah tujuan dapat dicapai dari lokasi awal. |
| Hasil Penelusuran | Menampilkan status keterhubungan, urutan DFS, jalur yang ditemukan, serta jumlah vertex yang dikunjungi. |
| Analisis Kompleksitas | Menjelaskan kompleksitas waktu dan ruang DFS. |
| Benchmark Algoritma | Menjalankan pengujian DFS Iteratif dan DFS Rekursif pada ukuran input yang tersedia. |
| Tabel dan Grafik | Memperlihatkan jumlah vertex/edge, jumlah kunjungan, waktu eksekusi, dan validasi hasil. |
| Ekspor CSV | Mengunduh hasil benchmark untuk analisis lebih lanjut. |

**Catatan implementasi:** endpoint pencarian dua lokasi (`/api/dfs`) menggunakan proses pencarian DFS yang berhenti ketika tujuan ditemukan. Fitur benchmark (`/api/benchmark`) membandingkan DFS Iteratif dan DFS Rekursif menggunakan traversal DFS Forest agar seluruh komponen pada graph uji ikut diperiksa.

## 4. Dataset dan Pembentukan Graph

### Sumber data

Dataset: [Amazon Delivery Dataset — Kaggle](https://www.kaggle.com/datasets/sujalsuthar/amazon-delivery-dataset)

File yang digunakan oleh proyek: `Data/amazon_delivery.csv`.

### Kolom yang digunakan

- `Store_Latitude`
- `Store_Longitude`
- `Drop_Latitude`
- `Drop_Longitude`

`Order_ID` merupakan identitas catatan pengiriman pada dataset, tetapi pembentukan vertex dan edge menggunakan empat kolom koordinat di atas. Kolom lain tidak digunakan sebagai bobot jarak, waktu, atau biaya pada proses DFS.

### Aturan pemrosesan

1. Program membaca file CSV dan mengidentifikasi kolom koordinat yang diperlukan.
2. Koordinat dipastikan dapat dikonversi menjadi angka.
3. Latitude dan longitude diperiksa terhadap rentang koordinat yang valid.
4. Pasangan koordinat `(0, 0)` ditolak sebagai data yang tidak dipakai dalam pembentukan graph.
5. Koordinat dibulatkan hingga dua angka desimal. Koordinat hasil pembulatan yang sama dikelompokkan menjadi satu vertex.
6. Program membuat edge berarah dari vertex lokasi toko menuju vertex lokasi tujuan.
7. Hubungan/edge duplikat tidak ditambahkan berulang.
8. Pengiriman yang asal dan tujuannya berada pada vertex yang sama tidak membentuk edge.

Pembulatan dua angka desimal merupakan penyederhanaan untuk pengelompokan lokasi. Akibatnya, dua titik yang berbeda pada presisi koordinat lebih tinggi dapat digabung menjadi satu vertex. ID vertex adalah ID internal aplikasi, bukan kode wilayah resmi.

### Statistik hasil pemrosesan

Angka berikut merupakan hasil pemrosesan dataset pada versi proyek yang diuji:

| Indikator | Jumlah |
|---|---:|
| Total baris dataset | 43.739 |
| Data valid | 40.234 |
| Data tidak valid | 3.505 |
| Vertex (V) | 2.562 |
| Edge unik (E) | 3.066 |

Jumlah edge lebih kecil daripada jumlah record valid karena beberapa record dapat menghasilkan pasangan asal–tujuan yang sama dan edge duplikat hanya disimpan satu kali.

## 5. Representasi Graph dan Algoritma

Graph dinyatakan sebagai `G = (V, E)`:

- `V` adalah himpunan vertex atau simpul lokasi.
- `E` adalah himpunan edge atau hubungan berarah.

Arah edge mengikuti catatan pengiriman, yaitu **lokasi toko → lokasi tujuan**. Adanya edge `A → B` tidak otomatis berarti tersedia edge `B → A`.

### Adjacency List

Graph disimpan dalam bentuk Adjacency List. Untuk setiap vertex `u`, daftar `graf[u]` menyimpan vertex tujuan yang dapat dicapai langsung dari `u`. Struktur ini sesuai untuk graph yang relatif jarang (*sparse*) karena hanya menyimpan edge yang memang tersedia.

### DFS Rekursif

DFS Rekursif menelusuri tetangga yang belum dikunjungi dengan memanggil fungsi DFS kembali. Informasi posisi untuk kembali dikelola otomatis oleh *call stack*.

### DFS Iteratif

DFS Iteratif menggunakan stack eksplisit. Pada implementasi traversal penuh LogiTrack, frame stack menyimpan vertex yang sedang diproses dan indeks tetangga berikutnya. Dengan demikian, proses *backtracking* dapat dilakukan tanpa pemanggilan fungsi rekursif.

### Kompleksitas teoretis

Untuk representasi Adjacency List, DFS memeriksa setiap vertex paling banyak satu kali dan seluruh daftar edge yang relevan paling banyak satu kali pada traversal penuh.

| Aspek | DFS Rekursif | DFS Iteratif |
|---|---|---|
| Kompleksitas waktu traversal penuh | `O(V + E)` | `O(V + E)` |
| Kompleksitas ruang tambahan | `O(V)` | `O(V)` |
| Pengelolaan konteks | *Call stack* | Stack eksplisit |
| Perhatian utama | Kedalaman rekursi dibatasi kapasitas call stack | Pengelolaan frame/indeks dilakukan oleh program |

Kedua implementasi mempunyai kelas kompleksitas asimtotik yang sama. Perbedaan waktu yang terukur dapat dipengaruhi oleh detail implementasi, compiler, optimasi, perangkat, cache, dan kondisi saat pengujian.

## 6. Teknologi yang Digunakan

| Teknologi | Peran |
|---|---|
| C++17 | Backend, parsing dataset, graph, DFS, dan benchmark. |
| HTML5 | Struktur halaman web. |
| CSS3 | Tampilan dan tata letak antarmuka. |
| JavaScript | Interaksi pengguna, pemanggilan API, dan tampilan hasil. |
| nlohmann/json | Membaca dan membentuk data JSON pada backend. |
| HTTP Socket | Komunikasi HTTP pada server C++. |
| CORS | Mengizinkan frontend Vercel berkomunikasi dengan backend pada domain SnapDeploy. |
| GCC / MinGW | Kompilasi program C++17. |
| Docker | Mengemas backend dan berkas yang diperlukan ke dalam container. |
| Vercel | Hosting frontend. |
| SnapDeploy | Hosting backend C++. |
| GitHub | Penyimpanan source code dan dokumentasi proyek. |

Server C++ mendukung build Windows dan Linux melalui bagian kode yang disesuaikan untuk masing-masing sistem operasi. Perintah kompilasi Windows menggunakan Winsock (`-lws2_32`), sedangkan build Linux menggunakan socket POSIX.

## 7. Arsitektur dan Deployment

LogiTrack menggunakan pemisahan frontend dan backend (*separated frontend–backend deployment*), tetapi keduanya terhubung sebagai satu aplikasi melalui HTTP API.

```text
Pengguna / Browser
        |
        v
Frontend LogiTrack (Vercel)
HTML + CSS + JavaScript
        |
        | HTTP API / JSON
        v
Backend LogiTrack (SnapDeploy)
Server C++17
        |
        +--> Membaca dataset CSV
        +--> Membentuk Graph Adjacency List
        +--> Menjalankan DFS
        +--> Menjalankan benchmark
        |
        v
Respons JSON dikirim ke frontend
```

- **Website frontend:** https://logitrack-rho-ochre.vercel.app/
- **Backend server:** https://logitrack-0957d.containers.snapdeploy.app/
- **API statistik:** https://logitrack-0957d.containers.snapdeploy.app/api/stats

Pengguna cukup membuka alamat frontend. JavaScript pada frontend mengirim permintaan ke backend saat membutuhkan statistik, daftar lokasi, pencarian DFS, atau benchmark. Karena layanan berjalan di hosting cloud, komputer pengembang tidak perlu menyala untuk mengakses website. Ketersediaan dan waktu respons backend tetap mengikuti kebijakan serta kondisi layanan hosting.

## 8. Struktur Repository

```text
LogiTrack/
├── Data/
│   ├── amazon_delivery.csv
│   └── README.md
├── include/
│   └── nlohmann/
│       └── json.hpp
├── public/
│   ├── index.html
│   ├── style.css
│   └── script.js
├── Dockerfile
├── LogiTrack.cbp
├── main.cpp
├── server.cpp
├── server_test.cpp
├── dfs_test_backup.cpp
├── uji_json.cpp
├── .gitignore
└── README.md
```

Keterangan file utama:

- `main.cpp`: program konsol untuk pengujian/eksperimen DFS.
- `server.cpp`: server backend C++ yang melayani website dan endpoint API.
- `public/`: berkas frontend yang ditampilkan di browser.
- `Data/amazon_delivery.csv`: dataset yang dipakai saat membangun graph.
- `include/nlohmann/json.hpp`: pustaka header JSON.
- `Dockerfile`: instruksi build image backend untuk deployment container.
- `server_test.cpp`, `dfs_test_backup.cpp`, `uji_json.cpp`: berkas pengujian/eksperimen tambahan, bukan entry point utama website.

## 9. Persyaratan Sistem

Untuk menjalankan proyek secara lokal, siapkan:

1. Windows atau Linux.
2. Compiler GCC/MinGW yang mendukung C++17.
3. Dataset `Data/amazon_delivery.csv`.
4. Berkas header `include/nlohmann/json.hpp`.
5. Terminal atau IDE seperti Visual Studio Code/Code::Blocks.

Untuk menjalankan backend melalui Docker, diperlukan Docker Engine atau Docker Desktop.

## 10. Cara Menjalankan Secara Lokal

### A. Menjalankan program konsol

Dari direktori utama repository:

**Windows (PowerShell):**

```powershell
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o LogiTrack.exe
.\LogiTrack.exe
```

**Linux:**

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o LogiTrack
./LogiTrack
```

### B. Menjalankan website/backend di Windows

```powershell
g++ -std=c++17 -O2 -Wall -Wextra server.cpp -o LogiTrackServer.exe -lws2_32
.\LogiTrackServer.exe
```

Setelah server berjalan, buka:

```text
http://127.0.0.1:8080
```

Biarkan terminal server tetap terbuka selama pengujian lokal. Untuk menghentikan server, tekan `Ctrl + C`.

### C. Menjalankan website/backend di Linux

```bash
g++ -std=c++17 -O2 -Wall -Wextra server.cpp -o LogiTrackServer
./LogiTrackServer
```

Jika variabel lingkungan `PORT` tidak ditentukan, server menggunakan port default yang ditetapkan pada program (8080). Pastikan port tersebut tersedia.

### D. Menjalankan backend dengan Docker

Dari direktori utama yang berisi `Dockerfile`:

```bash
docker build -t logitrack-backend .
docker run --rm --name logitrack-test -p 8080:10000 logitrack-backend
```

Setelah container berjalan, pengujian lokal dapat dilakukan melalui port host yang dipetakan, misalnya:

```text
http://127.0.0.1:8080
```

Port internal container ditentukan oleh Dockerfile dan konfigurasi `PORT` yang digunakan server. Jika konfigurasi Dockerfile berubah, sesuaikan pemetaan port saat menjalankan container.

## 11. API Backend

Frontend menggunakan endpoint berikut:

| Method | Endpoint | Fungsi |
|---|---|---|
| `GET` | `/api/stats` | Mengambil statistik dataset dan graph. |
| `GET` | `/api/locations` | Mengambil daftar ID dan label lokasi untuk pilihan pengguna. |
| `POST` | `/api/dfs` | Memeriksa keterhubungan lokasi awal dan tujuan. |
| `POST` | `/api/benchmark` | Menjalankan pengujian benchmark DFS. |

### Contoh request pencarian DFS

```json
{
  "awal": 0,
  "tujuan": 1
}
```

### Contoh request benchmark

```json
{
  "vertex": 500
}
```

Contoh tersebut meminta benchmark untuk ukuran 500 vertex. Nilai `vertex: 0` digunakan oleh aplikasi untuk meminta seluruh variasi ukuran input yang disediakan.

Respons API dikirim dalam format JSON. Struktur detail respons mengikuti implementasi backend pada `server.cpp`.

## 12. Metodologi Benchmark

Benchmark membandingkan traversal DFS Iteratif dan DFS Rekursif pada subgraph yang dibentuk dari sejumlah vertex pertama sesuai ukuran input yang dipilih.

Ukuran input yang disediakan aplikasi:

`10, 20, 50, 100, 250, 500, 1.000, 1.500, 2.000, 2.500, dan 2.562 vertex`.

Pengujian menggunakan DFS Forest, sehingga penelusuran dimulai kembali dari vertex yang belum dikunjungi agar seluruh komponen graph tercakup. Informasi yang dicatat meliputi:

- jumlah vertex dan edge pada graph uji;
- jumlah vertex yang dikunjungi;
- waktu DFS Iteratif dalam mikrodetik (`µs`);
- waktu DFS Rekursif dalam mikrodetik (`µs`);
- status validasi hasil kedua implementasi.

Benchmark pada backend melakukan pengulangan pengukuran agar hasil tidak hanya berasal dari satu eksekusi. Prosedur rinci, jumlah pengulangan, dan metode agregasi yang digunakan untuk laporan harus mengikuti versi kode benchmark yang benar-benar diuji. Pembentukan graph tidak boleh dicampurkan dengan waktu traversal apabila yang dianalisis adalah kompleksitas DFS.

**Penting:** hasil waktu aktual dapat berbeda antara komputer lokal, container hosting, dan sesi pengujian yang berbeda. Bandingkan kedua algoritma pada lingkungan serta kondisi yang sama. Jangan menyimpulkan satu implementasi selalu lebih cepat hanya dari satu hasil pengukuran.

## 13. Cara Menggunakan Website

1. Buka [website LogiTrack](https://logitrack-rho-ochre.vercel.app/).
2. Tunggu dashboard memuat statistik dari backend.
3. Pada bagian **Pencarian Keterhubungan Lokasi**, pilih ID lokasi awal dan ID lokasi tujuan.
4. Klik **Cari Keterhubungan DFS**.
5. Periksa status, urutan DFS, dan jalur yang ditampilkan.
6. Pada bagian **Analisis Performa Algoritma**, pilih DFS Iteratif, DFS Rekursif, atau Bandingkan Keduanya.
7. Pilih satu ukuran input atau Semua Ukuran Input.
8. Klik **Jalankan Benchmark**.
9. Periksa tabel, grafik, dan hasil validasi.
10. Klik **Unduh Hasil Benchmark (CSV)** untuk menyimpan hasil pengujian.

## 14. Keterbatasan Proyek

- Data berasal dari dataset statis, bukan data kurir atau GPS real-time.
- Pembulatan koordinat dua desimal merupakan pendekatan pengelompokan lokasi dan dapat menggabungkan titik yang berdekatan.
- Graph merepresentasikan hubungan pengiriman pada dataset, bukan jaringan jalan yang dapat dilalui kendaraan.
- DFS memeriksa keterhubungan dan tidak menjamin jalur terpendek, tercepat, atau termurah.
- Atribut seperti jarak, cuaca, lalu lintas, dan waktu pengiriman belum digunakan sebagai bobot pencarian.
- Hasil benchmark bergantung pada perangkat, compiler, opsi optimasi, kondisi server, dan metode pengukuran.

## 15. Pengembangan Selanjutnya

Beberapa pengembangan yang dapat dipertimbangkan:

1. Menambahkan visualisasi graph yang lebih interaktif.
2. Menambahkan BFS sebagai pembanding untuk pencarian keterhubungan dan jalur dengan jumlah edge minimum pada graph tak berbobot.
3. Menambahkan Dijkstra hanya jika tersedia bobot edge yang relevan, misalnya jarak atau waktu.
4. Menyediakan pilihan presisi koordinat untuk menguji dampaknya terhadap jumlah vertex dan edge.
5. Menyimpan metadata benchmark seperti waktu, perangkat, compiler, dan konfigurasi pengujian.

## 16. Referensi

- Suthar, Sujal. [Amazon Delivery Dataset](https://www.kaggle.com/datasets/sujalsuthar/amazon-delivery-dataset). Kaggle.
- Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. *Introduction to Algorithms*. MIT Press.
- Sedgewick, R., & Wayne, K. *Algorithms*. Addison-Wesley.
- [nlohmann/json — JSON for Modern C++](https://github.com/nlohmann/json).

---

**LogiTrack — Logistics Network System**  
Proyek Tugas Besar Analisis Kompleksitas Algoritma · Program Studi Informatika · 2026/2027
