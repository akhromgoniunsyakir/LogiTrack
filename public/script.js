// URL Backend LogiTrack di SnapDeploy
const API_BASE_URL =
    "https://logitrack-0957d.containers.snapdeploy.app";
const tombol = document.getElementById("btnCari");
const hasil = document.getElementById("hasil");
const areaGraf = document.getElementById("graphCanvas");

// Membuat elemen SVG
function buatSVG(tag, atribut = {}) {
    const elemen = document.createElementNS(
        "http://www.w3.org/2000/svg",
        tag
    );

    Object.entries(atribut).forEach(([nama, nilai]) => {
        elemen.setAttribute(nama, nilai);
    });

    return elemen;
}

// Membuat visualisasi Graph dari hasil DFS
function tampilkanGraph(data) {

    areaGraf.innerHTML = "";

    const nodes = data.terhubung
        ? data.jalur
        : data.urutan;

    if (!nodes || nodes.length === 0) {
        areaGraf.textContent = "Tidak ada simpul yang ditampilkan.";
        return;
    }

    // Membatasi tampilan agar graf tetap ringan
    const batas = 12;
    const nodesTampil = nodes.slice(0, batas);

    const keterangan = document.createElement("p");

    keterangan.textContent = data.terhubung
        ? "Jalur ditemukan menggunakan algoritma DFS."
        : "Simpul yang telah diperiksa. Tidak ditemukan jalur.";

    areaGraf.appendChild(keterangan);

    const jarak = 155;
    const lebar = Math.max(420, nodesTampil.length * jarak);
    const tinggi = 170;

    const svg = buatSVG("svg", {
        viewBox: `0 0 ${lebar} ${tinggi}`,
        width: lebar,
        height: tinggi
    });

    // Membuat tanda panah
    const defs = buatSVG("defs");

    const marker = buatSVG("marker", {
        id: "arahPanah",
        markerWidth: 9,
        markerHeight: 9,
        refX: 8,
        refY: 3,
        orient: "auto"
    });

    const kepalaPanah = buatSVG("path", {
        d: "M0,0 L0,6 L9,3 Z",
        fill: "#3479ad"
    });

    marker.appendChild(kepalaPanah);
    defs.appendChild(marker);
    svg.appendChild(defs);

    const posisiY = 65;

    // Menggambar hubungan hanya jika jalur benar-benar ditemukan
    if (data.terhubung) {

        for (let i = 0; i < nodesTampil.length - 1; i++) {

            const x1 = 55 + i * jarak + 27;
            const x2 = 55 + (i + 1) * jarak - 30;

            const garis = buatSVG("line", {
                x1: x1,
                y1: posisiY,
                x2: x2,
                y2: posisiY,
                stroke: "#3479ad",
                "stroke-width": 2.5,
                "marker-end": "url(#arahPanah)"
            });

            svg.appendChild(garis);
        }
    }

    // Menggambar setiap vertex
    nodesTampil.forEach((node, i) => {

        const x = 55 + i * jarak;

        let warna = "#64748b";

        if (data.terhubung && i === 0) {
            warna = "#214f7d";
        }

        if (
            data.terhubung &&
            i === nodesTampil.length - 1 &&
            nodes.length <= batas
        ) {
            warna = "#25845d";
        }

        const lingkaran = buatSVG("circle", {
            cx: x,
            cy: posisiY,
            r: 26,
            fill: warna
        });

        svg.appendChild(lingkaran);

        const nomor = buatSVG("text", {
            x: x,
            y: posisiY + 5,
            "text-anchor": "middle",
            fill: "#ffffff",
            "font-size": 14,
            "font-weight": "bold"
        });

        nomor.textContent = node.id;
        svg.appendChild(nomor);

        const label = buatSVG("text", {
            x: x,
            y: 112,
            "text-anchor": "middle",
            fill: "#475569",
            "font-size": 10
        });

        label.textContent = node.lokasi;
        svg.appendChild(label);
    });

    areaGraf.appendChild(svg);

    if (nodes.length > batas) {

        const catatan = document.createElement("p");

        catatan.textContent =
            `Visualisasi menampilkan ${batas} dari ${nodes.length} simpul. ` +
            "Urutan lengkap tetap tersedia pada hasil DFS.";

        areaGraf.appendChild(catatan);
    }
}

// Mengirim permintaan pencarian ke backend C++
tombol.addEventListener("click", async function () {

    const awalText = document.getElementById("awal").value;
    const tujuanText = document.getElementById("tujuan").value;

    if (awalText === "" || tujuanText === "") {
        hasil.textContent = "Silakan isi lokasi awal dan tujuan.";
        return;
    }

    const awal = Number(awalText);
    const tujuan = Number(tujuanText);

    if (!Number.isInteger(awal) || !Number.isInteger(tujuan)) {
        hasil.textContent = "ID lokasi harus berupa bilangan bulat.";
        return;
    }

    tombol.disabled = true;
    tombol.textContent = "Sedang mencari...";

    try {

    
const response = await fetch(`${API_BASE_URL}/api/dfs`, {
    method: "POST",
    headers: {
        "Content-Type": "application/json"
    },
    body: JSON.stringify({
        awal: awal,
        tujuan: tujuan
    })
});


        const data = await response.json();

        if (!response.ok || !data.success) {
            hasil.textContent =
                data.pesan || "Terjadi kesalahan pencarian.";
            areaGraf.innerHTML = "";
            return;
        }

        const urutan = data.urutan
            .map(item => item.id)
            .join(" -> ");

        const jalur = data.jalur.length > 0
            ? data.jalur.map(item =>
                `${item.id} (${item.lokasi})`
              ).join(" -> ")
            : "Tidak ditemukan";

        hasil.textContent =
            `Status: ${data.terhubung ? "TERHUBUNG" : "TIDAK TERHUBUNG"}\n` +
            `Urutan DFS: ${urutan || "Tidak ada"}\n` +
            `Jalur: ${jalur}\n` +
            `Vertex dikunjungi: ${data.jumlah_dikunjungi}\n` +
            `Kompleksitas: ${data.kompleksitas}`;

        // Menampilkan visualisasi graf
        tampilkanGraph(data);

    }
    catch (error) {

        hasil.textContent =
            "Gagal menghubungi server C++. Pastikan server berjalan.";

    }
    finally {

        tombol.disabled = false;
        tombol.textContent = "Cari Keterhubungan DFS";
    }
});
// Mengambil statistik dari backend C++
async function muatStatistik() {

    try {
     const response = await fetch(
        `${API_BASE_URL}/api/stats`
    );
        const data = await response.json();

        document.getElementById("statValid").textContent =
            data.data_valid.toLocaleString("id-ID");

        document.getElementById("statVertex").textContent =
            data.vertex.toLocaleString("id-ID");

        document.getElementById("statEdge").textContent =
            data.edge.toLocaleString("id-ID");

        document.getElementById("analysisVertex").textContent =
             data.vertex.toLocaleString("id-ID");

        document.getElementById("analysisEdge").textContent =
            data.edge.toLocaleString("id-ID");    

    }
    catch (error) {
        console.error("Kesalahan statistik:", error);
    }
}

muatStatistik();

// Mengambil daftar lokasi dari backend C++
async function muatDaftarLokasi() {

    const selectAwal = document.getElementById("awal");
    const selectTujuan = document.getElementById("tujuan");

    try {

     const response = await fetch(
    `       ${API_BASE_URL}/api/locations`
    );


        if (!response.ok) {
            throw new Error("Gagal mengambil daftar lokasi");
        }

        const data = await response.json();

        // Mengisi dropdown lokasi awal dan tujuan
        [selectAwal, selectTujuan].forEach(select => {

            select.innerHTML = "";

            const pilihanAwal = document.createElement("option");

            pilihanAwal.value = "";
            pilihanAwal.textContent = "Pilih lokasi";

            select.appendChild(pilihanAwal);

            data.locations.forEach(item => {

                const option = document.createElement("option");

                option.value = item.id;
                option.textContent =
                    item.id + " - " + item.lokasi;

                select.appendChild(option);
            });

        });

        console.log("Berhasil memuat", data.locations.length, "lokasi");

    }
    catch (error) {

        console.error("Gagal memuat lokasi:", error);

        selectAwal.innerHTML =
            '<option value="">Gagal memuat lokasi</option>';

        selectTujuan.innerHTML =
            '<option value="">Gagal memuat lokasi</option>';
    }
}

// Menjalankan fungsi saat website dibuka
muatDaftarLokasi();

/* ==========================================
   LOGITRACK - BENCHMARK INTEGRATION
========================================== */

(() => {
    const btn = document.getElementById("btnBenchmark");
    const exportBtn =
    document.getElementById("btnExportBenchmark");
    const algorithmSelect =
        document.getElementById("benchmarkAlgorithm");
    const inputSelect =
        document.getElementById("benchmarkInputSize");

    const statusBox =
        document.getElementById("benchmarkStatus");

    const tableBody =
        document.getElementById("benchmarkTableBody");

    const chartBox =
        document.getElementById("benchmarkChart");

    if (
        !btn ||
        !algorithmSelect ||
        !inputSelect ||
        !statusBox ||
        !tableBody ||
        !chartBox
    ) {
        console.error("Elemen benchmark tidak ditemukan.");
        return;
    }

    let benchmarkData = [];

    const formatNumber = value =>
        Number(value).toLocaleString("id-ID");

    const formatTime = value =>
        Number(value).toFixed(3);

    // Menampilkan status benchmark
    function setStatus(message, type = "info") {
        statusBox.textContent = message;
        statusBox.dataset.state = type;
    }

    // Mengambil data berdasarkan ukuran input
    function getFilteredData() {
        const selectedSize = inputSelect.value;

        if (selectedSize === "all") {
            return benchmarkData;
        }

        return benchmarkData.filter(
            item => String(item.vertex) === selectedSize
        );
    }

    // Membuat pilihan ukuran input dari data API
   
function populateInputOptions() {
    const previousValue = inputSelect.value;

    // Simpan pilihan ukuran yang sudah tersedia
    const existingValues = new Set(
        Array.from(inputSelect.options).map(
            option => option.value
        )
    );

    if (!existingValues.has("all")) {
        inputSelect.add(
            new Option("Semua Ukuran Input", "all"),
            0
        );
    }

    // Tambahkan ukuran baru tanpa menghapus pilihan lama
    benchmarkData.forEach(item => {
        const value = String(item.vertex);

        if (!existingValues.has(value)) {
            inputSelect.add(
                new Option(
                    `${formatNumber(item.vertex)} Vertex`,
                    value
                )
            );
        }
    });

    // Urutkan ukuran input
    const options = Array.from(inputSelect.options)
        .filter(option => option.value !== "all")
        .sort((a, b) => Number(a.value) - Number(b.value));

    inputSelect.replaceChildren(
        new Option("Semua Ukuran Input", "all"),
        ...options
    );

    // Pertahankan pilihan pengguna
    const optionExists = Array.from(
        inputSelect.options
    ).some(option => option.value === previousValue);

    inputSelect.value = optionExists
        ? previousValue
        : "all";
}


    // Memperbarui kartu statistik
    function renderSummary() {
        const rows = getFilteredData();

        const iterativeElement =
            document.getElementById("benchmarkIterativeTime");

        const recursiveElement =
            document.getElementById("benchmarkRecursiveTime");

        const visitedElement =
            document.getElementById("benchmarkVisited");

        const validationElement =
            document.getElementById("benchmarkValidation");

        if (!rows.length) {
            iterativeElement.textContent = "-";
            recursiveElement.textContent = "-";
            visitedElement.textContent = "-";
            validationElement.textContent = "-";
            return;
        }

        const item = rows[rows.length - 1];

        iterativeElement.textContent =
            formatTime(item.iteratif);

        recursiveElement.textContent =
            formatTime(item.rekursif);

        visitedElement.textContent =
            formatNumber(item.dikunjungi);

        validationElement.textContent =
            item.validasi;
    }

    // Membuat tabel perbandingan
    function renderTable() {
        const rows = getFilteredData();

        tableBody.replaceChildren();

        if (!rows.length) {
            const tr = document.createElement("tr");
            const td = document.createElement("td");

            td.colSpan = 6;
            td.textContent = "Belum ada hasil benchmark.";

            tr.appendChild(td);
            tableBody.appendChild(tr);
            return;
        }

        rows.forEach(item => {
            const tr = document.createElement("tr");

            const values = [
                formatNumber(item.vertex),
                formatNumber(item.edge),
                formatNumber(item.dikunjungi),
                formatTime(item.iteratif),
                formatTime(item.rekursif),
                item.validasi
            ];

            values.forEach(value => {
                const td = document.createElement("td");
                td.textContent = value;
                tr.appendChild(td);
            });

            tableBody.appendChild(tr);
        });
    }

    // Membuat elemen SVG
    function svgElement(tag, attributes = {}, text = "") {
        const element = document.createElementNS(
            "http://www.w3.org/2000/svg",
            tag
        );

        Object.entries(attributes).forEach(
            ([key, value]) => {
                element.setAttribute(key, value);
            }
        );

        if (text !== "") {
            element.textContent = text;
        }

        return element;
    }

    // Membuat grafik running time
    function renderChart() {
        const rows = getFilteredData();

        chartBox.replaceChildren();

        if (!rows.length) {
            chartBox.textContent =
                "Grafik akan ditampilkan setelah benchmark dijalankan.";
            return;
        }

        const width = 820;
        const height = 330;

        const margin = {
            top: 25,
            right: 25,
            bottom: 55,
            left: 75
        };

        const plotWidth =
            width - margin.left - margin.right;

        const plotHeight =
            height - margin.top - margin.bottom;

        const maxX = Math.max(
            ...rows.map(item => Number(item.vertex)),
            1
        );

        const algorithm = algorithmSelect.value;

        const series = [];

        if (
            algorithm === "both" ||
            algorithm === "iteratif"
        ) {
            series.push({
                key: "iteratif",
                name: "DFS Iteratif",
                color: "#3478f6"
            });
        }

        if (
            algorithm === "both" ||
            algorithm === "rekursif"
        ) {
            series.push({
                key: "rekursif",
                name: "DFS Rekursif",
                color: "#16a394"
            });
        }

        const maxY = Math.max(
            ...rows.flatMap(item =>
                series.map(s => Number(item[s.key]))
            ),
            0.001
        ) * 1.15;

        const svg = svgElement("svg", {
            viewBox: `0 0 ${width} ${height}`,
            role: "img",
            "aria-label": "Grafik perbandingan running time DFS"
        });

        // Garis grid dan label sumbu Y
        for (let i = 0; i <= 4; i++) {
            const value = maxY * i / 4;

            const y =
                margin.top + plotHeight -
                (value / maxY) * plotHeight;

            svg.appendChild(
                svgElement("line", {
                    x1: margin.left,
                    y1: y,
                    x2: width - margin.right,
                    y2: y,
                    stroke: "#dce5ef",
                    "stroke-width": 1
                })
            );

            svg.appendChild(
                svgElement("text", {
                    x: margin.left - 10,
                    y: y + 4,
                    "text-anchor": "end",
                    fill: "#8290a4",
                    "font-size": 11
                }, value.toFixed(2))
            );
        }

        // Garis sumbu X dan Y
        svg.appendChild(
            svgElement("line", {
                x1: margin.left,
                y1: margin.top,
                x2: margin.left,
                y2: margin.top + plotHeight,
                stroke: "#9aaabd"
            })
        );

        svg.appendChild(
            svgElement("line", {
                x1: margin.left,
                y1: margin.top + plotHeight,
                x2: width - margin.right,
                y2: margin.top + plotHeight,
                stroke: "#9aaabd"
            })
        );

        // Titik dan garis setiap algoritma
        series.forEach(s => {
            const points = rows.map(item => {
                const x =
                    margin.left +
                    (Number(item.vertex) / maxX) * plotWidth;

                const y =
                    margin.top + plotHeight -
                    (Number(item[s.key]) / maxY) * plotHeight;

                return { x, y };
            });

            const coordinates = points
                .map(point => `${point.x},${point.y}`)
                .join(" ");

            svg.appendChild(
                svgElement("polyline", {
                    points: coordinates,
                    fill: "none",
                    stroke: s.color,
                    "stroke-width": 3,
                    "stroke-linejoin": "round",
                    "stroke-linecap": "round"
                })
            );

            points.forEach((point, index) => {
                svg.appendChild(
                    svgElement("circle", {
                        cx: point.x,
                        cy: point.y,
                        r: 4.5,
                        fill: s.color,
                        stroke: "#ffffff",
                        "stroke-width": 1.5
                    })
                );

                // Label ukuran input agar tidak bertumpuk
    const labelIndexes = new Set([
        0,
        4,
        6,
        8,
        rows.length - 1
    ]);

    if (labelIndexes.has(index)) {
        svg.appendChild(
            svgElement("text", {
                x: point.x,
                y: margin.top + plotHeight + 20,
                "text-anchor": "middle",
                fill: "#718096",
                "font-size": 11
            }, formatNumber(rows[index].vertex))
        );
    }
            });
        });

        // Label sumbu
        svg.appendChild(
            svgElement("text", {
                x: margin.left + plotWidth / 2,
                y: height - 8,
                "text-anchor": "middle",
                fill: "#52657c",
                "font-size": 12
            }, "Jumlah Vertex")
        );

        svg.appendChild(
            svgElement("text", {
                x: 16,
                y: margin.top + plotHeight / 2,
                transform:
                    `rotate(-90 16 ${margin.top + plotHeight / 2})`,
                "text-anchor": "middle",
                fill: "#52657c",
                "font-size": 12
            }, "Running Time (µs)")
        );

        chartBox.appendChild(svg);
    }
   
// ==========================================
// EXPORT HASIL BENCHMARK KE CSV
// ==========================================

function exportBenchmarkCSV() {

    if (!benchmarkData.length) {
        setStatus(
            "Belum ada hasil benchmark untuk diunduh.",
            "error"
        );
        return;
    }

    // Mengamankan nilai agar sesuai format CSV
    function csvEscape(value) {
        return `"${String(value ?? "").replace(/"/g, '""')}"`;
    }

    const headers = [
        "Input Size (Vertex)",
        "Jumlah Edge",
        "Vertex Dikunjungi",
        "DFS Iteratif (us)",
        "DFS Rekursif (us)",
        "Validasi"
    ];

    
function formatCsvNumber(value) {
    const number = Number(value);

    return Number.isFinite(number)
        ? number.toLocaleString("id-ID", {
            useGrouping: false,
            maximumFractionDigits: 10
        })
        : value;
}

const rows = benchmarkData.map(item => [
    item.vertex,
    item.edge,
    item.dikunjungi,
    formatCsvNumber(item.iteratif),
    formatCsvNumber(item.rekursif),
    item.validasi
]);

    
    const delimiter = ";";

    const csvContent = [
        csvEscape("LogiTrack - Benchmark DFS"),

    [
            csvEscape("Waktu Ekspor"),
            csvEscape(new Date().toLocaleString("id-ID"))
    ].join(delimiter),

    "",

    headers.map(csvEscape).join(delimiter),

    ...rows.map(row =>
        row.map(csvEscape).join(delimiter)
    )
].join("\r\n");


    // BOM agar karakter CSV terbaca dengan baik di Excel
    const blob = new Blob(
        ["\uFEFF" + csvContent],
        { type: "text/csv;charset=utf-8;" }
    );

    const url = URL.createObjectURL(blob);

    const link = document.createElement("a");

    const timestamp = new Date()
        .toISOString()
        .replace(/[:.]/g, "-");

    link.href = url;
    link.download =
        `LogiTrack_Benchmark_DFS_${timestamp}.csv`;

    document.body.appendChild(link);
    link.click();
    link.remove();

    setTimeout(() => URL.revokeObjectURL(url), 1000);

    setStatus(
        "Hasil benchmark berhasil diekspor ke CSV.",
        "success"
    );
}
// Memperbarui seluruh tampilan benchmark
function renderBenchmark() {
    renderSummary();
    renderTable();
    renderChart();
}

    // Mengambil hasil benchmark dari server
    async function runBenchmark() {
        btn.disabled = true;
        btn.textContent = "Memproses...";

        setStatus(
            "Server sedang menjalankan pengukuran benchmark...",
            "loading"
        );

        try {
            
const selectedVertex =
    inputSelect.value === "all"
        ? 0
        : Number(inputSelect.value);

const response = await fetch(`${API_BASE_URL}/api/benchmark`, {
    method: "POST",
    headers: {
        "Content-Type": "application/json"
    },
    body: JSON.stringify({
        vertex: selectedVertex
    })
});


            if (!response.ok) {
                throw new Error(
                    `Server merespons HTTP ${response.status}`
                );
            }

            const result = await response.json();

            if (
                !result.success ||
                !Array.isArray(result.data) ||
                result.data.length === 0
            ) {
                throw new Error(
                    result.pesan || "Data benchmark tidak tersedia."
                );
            }

            benchmarkData = result.data;

            if (exportBtn) {
                exportBtn.disabled = false;
}

            populateInputOptions();
            renderBenchmark();

            setStatus(
                `Benchmark berhasil! ${benchmarkData.length} ukuran input berhasil dianalisis.`,
                "success"
            );

        } catch (error) {
            console.error("Benchmark gagal:", error);

            setStatus(
                `Benchmark gagal: ${error.message}`,
                "error"
            );

        } finally {
            btn.disabled = false;
            btn.textContent = "Jalankan Benchmark";
        }
    }

    // Event tombol dan filter
    btn.addEventListener("click", runBenchmark);

    if (exportBtn) {
    exportBtn.disabled = benchmarkData.length === 0;

    exportBtn.addEventListener(
        "click",
        exportBenchmarkCSV
    );
}
    algorithmSelect.addEventListener(
        "change",
        renderBenchmark
    );

    
inputSelect.addEventListener("change", () => {
    const selected = inputSelect.value;

    if (selected === "all") {
        setStatus(
            "Semua ukuran input dipilih. Klik Jalankan Benchmark untuk menjalankan eksperimen.",
            "info"
        );
    } else {
        setStatus(
            `Ukuran ${formatNumber(selected)} vertex dipilih. Klik Jalankan Benchmark untuk mengukur di server.`,
            "info"
        );
    }
});


})();
