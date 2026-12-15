
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

// Membaca file website
string bacaFile(const string& namaFile) {

    ifstream file(namaFile, ios::binary);

    if (!file.is_open()) {
        return "";
    }

    stringstream isi;
    isi << file.rdbuf();

    return isi.str();
}

// Mengirim seluruh data ke browser
bool kirimData(SOCKET client, const string& data) {

    size_t terkirim = 0;

    while (terkirim < data.size()) {

        int hasil = send(
            client,
            data.data() + terkirim,
            static_cast<int>(data.size() - terkirim),
            0
        );

        if (hasil == SOCKET_ERROR || hasil == 0) {
            return false;
        }

        terkirim += hasil;
    }

    return true;
}

// Mengirim respons HTTP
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
        "Cache-Control: no-cache\r\n\r\n";

    kirimData(client, header + isi);
}

// Memproses permintaan browser
void prosesPermintaan(SOCKET client) {

    char buffer[8192] = {};

    int jumlah = recv(
        client,
        buffer,
        sizeof(buffer) - 1,
        0
    );

    if (jumlah <= 0) {
        return;
    }

    stringstream request(buffer);

    string metode;
    string alamat;
    string versi;

    request >> metode >> alamat >> versi;

    if (metode != "GET") {

        kirimRespons(
            client,
            "405 Method Not Allowed",
            "text/plain",
            "Metode tidak didukung."
        );

        return;
    }

    string namaFile;
    string tipe;

    // Menentukan file berdasarkan alamat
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
    else {

        kirimRespons(
            client,
            "404 Not Found",
            "text/plain",
            "Halaman tidak ditemukan."
        );

        return;
    }

    string isi = bacaFile(namaFile);

    if (isi.empty()) {

        kirimRespons(
            client,
            "404 Not Found",
            "text/plain",
            "File website tidak ditemukan."
        );

        cout << "File tidak ditemukan: "
             << namaFile << endl;

        return;
    }

    kirimRespons(client, "200 OK", tipe, isi);

    cout << "File berhasil dikirim: "
         << namaFile << endl;
}

int main() {

    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {

        cout << "Winsock gagal dijalankan!" << endl;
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
    alamatServer.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    alamatServer.sin_port = htons(8080);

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

    cout << "==================================" << endl;
    cout << "        LOGITRACK SERVER          " << endl;
    cout << "==================================" << endl;

    cout << "Server berjalan di:" << endl;
    cout << "http://127.0.0.1:8080" << endl;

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
