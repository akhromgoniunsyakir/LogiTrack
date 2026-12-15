#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Fungsi Depth First Search
bool dfs(int sekarang, int tujuan,
         const vector<vector<int>>& graf,
         vector<bool>& visited,
         vector<int>& parent,
         vector<int>& urutan) {

    // Tandai lokasi sudah dikunjungi
    visited[sekarang] = true;

    // Catat urutan kunjungan
    urutan.push_back(sekarang);

    // Periksa apakah tujuan ditemukan
    if (sekarang == tujuan) {
        return true;
    }

    // Periksa semua tetangga
    for (int tetangga : graf[sekarang]) {

        if (!visited[tetangga]) {

            parent[tetangga] = sekarang;

            if (dfs(tetangga, tujuan, graf,
                    visited, parent, urutan)) {
                return true;
            }
        }
    }

    return false;
}

int main() {

    vector<string> lokasi = {
        "A", "B", "C", "D"
    };

    vector<vector<int>> graf(4);

    // Membentuk hubungan pengiriman
    graf[0].push_back(1);
    graf[0].push_back(2);
    graf[1].push_back(3);
    graf[2].push_back(3);

    // Menentukan lokasi awal dan tujuan
    int awal = 0;
    int tujuan = 3;

    vector<bool> visited(4, false);
    vector<int> parent(4, -1);
    vector<int> urutan;

    // Menjalankan DFS
    bool ditemukan = dfs(
        awal, tujuan, graf,
        visited, parent, urutan
    );

    cout << "=== HASIL PENCARIAN DFS ===" << endl;

    cout << "Lokasi awal: " << lokasi[awal] << endl;
    cout << "Lokasi tujuan: " << lokasi[tujuan] << endl;

    cout << "Urutan DFS: ";

    for (int titik : urutan) {
        cout << lokasi[titik] << " ";
    }

    cout << endl;

    if (ditemukan) {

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
            cout << lokasi[jalur[i]];

            if (i + 1 < jalur.size()) {
                cout << " -> ";
            }
        }

        cout << endl;
    }
    else {
        cout << "Status: TIDAK TERHUBUNG" << endl;
    }

    return 0;
}
