
# LogiTrack

### Logistics Network System Using Depth First Search (DFS)

LogiTrack merupakan aplikasi berbasis website untuk memeriksa keterhubungan antara dua lokasi pengiriman menggunakan algoritma Depth First Search (DFS).

## Fitur Aplikasi
- Dashboard statistik pengiriman.
- Menampilkan jumlah vertex dan edge.
- Memilih lokasi awal dan tujuan.
- Memeriksa keterhubungan lokasi menggunakan DFS.
- Menampilkan urutan dan jalur pencarian DFS.
- Visualisasi jaringan distribusi.
- Analisis kompleksitas algoritma.

## Teknologi
- C++17
- HTML
- CSS
- JavaScript
- Graph dan Adjacency List
- Windows Winsock
- nlohmann/json

## Dataset
Amazon Delivery Dataset (Kaggle):

https://www.kaggle.com/datasets/sujalsuthar/amazon-delivery-dataset

Dataset perlu diunduh secara terpisah dan disimpan pada folder:

Data/amazon_delivery.csv

## Struktur Proyek
- Data/: dataset pengiriman.
- include/: library JSON.
- public/: file frontend website.
- main.cpp: program pengujian Graph dan DFS.
- server.cpp: backend dan HTTP server aplikasi.
- server_test.cpp: program pengujian HTTP server.
- dfs_test_backup.cpp: cadangan program DFS.
- uji_json.cpp: program pengujian JSON.

## Cara Menjalankan

Pastikan compiler MinGW-w64 dan C++17 sudah tersedia.

Buka terminal pada folder utama proyek.

Kompilasi backend:

```powershell
g++ -std=c++17 -Wall -Wextra server.cpp -o LogiTrackServer.exe -lws2_32
```

Jalankan server:

```powershell
.\LogiTrackServer.exe
```

Buka browser:

http://127.0.0.1:8080

## Hasil Pengolahan Dataset
- Total data: 43.739
- Data valid: 40.234
- Data tidak valid: 3.505
- Jumlah vertex: 2.562
- Jumlah edge unik: 3.066

## Analisis Kompleksitas
Algoritma: Depth First Search (DFS)

Struktur data: Graph menggunakan Adjacency List.

Kompleksitas waktu: O(V + E)

Kompleksitas ruang tambahan: O(V)

## Pengembang
LogiTrack Project
