#include <iostream>
#include "include/nlohmann/json.hpp"

using namespace std;
using json = nlohmann::json;

int main() {

    json data;

    data["aplikasi"] = "LogiTrack";
    data["algoritma"] = "Depth First Search";
    data["jumlah_vertex"] = 2562;
    data["jumlah_edge"] = 3066;

    cout << "=== PENGUJIAN JSON ===" << endl;
    cout << data.dump(4) << endl;

    return 0;
}