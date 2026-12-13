// =====================================================================
<<<<<<< HEAD
//  FINAL PROJECT ATP 2026  -  FR01 sampai FR14 LENGKAP
=======
//  FINAL PROJECT ATP 2026
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
//  Topik 05 : Printing Service Management System
//
//  PEMBAGIAN TUGAS
//  Lutfan : Linked List (FR01-05) + fungsi tampil data
<<<<<<< HEAD
//  Afkar : Queue / antrean circular array (FR06-07, FR08 bonus)
//  Fakhru : Stack (FR09-10) + rekursi (FR13-14)
//  Niam : main/menu, validasi input, sorting (FR11-12), Big O
//
=======
//  Afkar  : Queue / antrean circular array (FR06-07, FR08 bonus)
//  Fakhru : Stack (FR09-10) dan Rekursi (FR13-14)
//  Niam   : main/menu dan validasi input (sorting menyusul)
//
//  Belum dikerjakan: FR11-FR12 (sorting) dan laporan Big O
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
//  Jangan Pakai std::stack, std::queue, std::vector, std::list, std::sort
// =====================================================================

#include <iostream>
#include <string>
#include <cstdlib>
#include <limits>
#include <stdexcept>
using namespace std;

// ---------------------------------------------------------------------
<<<<<<< HEAD
// KONSTANTA, STRUCT, DAN VARIABEL GLOBAL
=======
// KONSTANTA, STRUCT, DAN VARIABEL GLOBAL 
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
// ---------------------------------------------------------------------
const int KAPASITAS = 100;
const int HARGA_PER_LEMBAR = 500;

struct PesananCetak {
    int id;
    string namaPelanggan;
    string namaDokumen;
    int jumlahHalaman;
    int jumlahCopy;
    long long totalHarga;
    string status;          // PENDING, QUEUED, COMPLETED
    PesananCetak* next;
};

PesananCetak* kepala = nullptr;

int antrean[KAPASITAS];
int depan = 0;
int belakang = 0;
int jumlahAntrean = 0;

int tumpukan[KAPASITAS];
int atas = -1;

// ---------------------------------------------------------------------
// PROTOTYPE FUNGSI
// ---------------------------------------------------------------------
// Lutfan
PesananCetak* buatNode(int id, string nama, string dokumen, int halaman, int copy);
void tambahDiAkhir(PesananCetak* nodeBaru);
bool idSudahAda(int id);
PesananCetak* cariNodeById(int id);
void tampilkanHeaderTabel();
void tampilkanPesanan(PesananCetak* node);
void tambahPesanan();
void tampilSemuaPesanan();
void ubahPesanan();
void hapusPesanan();
void cariPesanan();

// Afkar
void inisialisasiAntrean();
bool antreanKosong();
bool antreanPenuh();
void enqueue(int id);
int dequeue();
void masukkanKeAntrean();
void prosesPesananBerikutnya();
void tampilAntrean();

// Fakhru
void inisialisasiTumpukan();
bool tumpukanKosong();
bool tumpukanPenuh();
void push(int id);
int pop();
void tampilRiwayat();
void batalkanPenyelesaian();
long long hitungTotalLembarRekursif(PesananCetak* node);
long long hitungTotalPendapatanRekursif(PesananCetak* node);
<<<<<<< HEAD
void tampilTotalLembar();
void tampilTotalPendapatan();
=======
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19

// Niam
void tampilkanMenu();
int bacaAngka(const string& prompt, bool bolehNol = false);
string bacaTeks(const string& prompt);
void bersihkanBuffer();
void tukarData(PesananCetak* a, PesananCetak* b);
void bubbleSortJumlahHalaman();
void selectionSortTotalHarga();


// =====================================================================
// Lutfan : LINKED LIST (FR01 - FR05)
// =====================================================================

PesananCetak* buatNode(int id, string nama, string dokumen, int halaman, int copy) {
    PesananCetak* node = new PesananCetak;
    node->id = id;
    node->namaPelanggan = nama;
    node->namaDokumen = dokumen;
    node->jumlahHalaman = halaman;
    node->jumlahCopy = copy;
    node->totalHarga = (long long)halaman * copy * HARGA_PER_LEMBAR;
    node->status = "PENDING";
    node->next = nullptr;
    return node;
}

void tambahDiAkhir(PesananCetak* nodeBaru) {
    if (kepala == nullptr) {
        kepala = nodeBaru;
        return;
    }
    PesananCetak* p = kepala;
    while (p->next != nullptr) {
        p = p->next;
    }
    p->next = nodeBaru;
}

bool idSudahAda(int id) {
    return cariNodeById(id) != nullptr;
}

// Fungsi SEARCH (untuk analisis kompleksitas)
// Time complexity            : O(n)
// Auxiliary space complexity : O(1)
PesananCetak* cariNodeById(int id) {
    PesananCetak* p = kepala;
    while (p != nullptr) {
        if (p->id == id) return p;
        p = p->next;
    }
    return nullptr;
}

void tampilkanHeaderTabel() {
    cout << "========================================" << endl;
}

void tampilkanPesanan(PesananCetak* node) {
    cout << "ID Pesanan     : " << node->id << endl;
    cout << "Pelanggan      : " << node->namaPelanggan << endl;
    cout << "Dokumen        : " << node->namaDokumen << endl;
    cout << "Jumlah Halaman : " << node->jumlahHalaman << " hal" << endl;
    cout << "Jumlah Copy    : " << node->jumlahCopy << " copy" << endl;
    cout << "Total Harga    : Rp" << node->totalHarga << endl;
    cout << "Status         : " << node->status << endl;
    cout << "----------------------------------------" << endl;
}

// FR01 / menu 1
void tambahPesanan() {
    cout << "\n=== Tambah Pesanan Cetak ===" << endl;
    int id = bacaAngka("ID pesanan (angka positif): ");
    if (idSudahAda(id)) {
        cout << "Gagal: ID " << id << " sudah digunakan." << endl;
        return;
    }
    string nama    = bacaTeks("Nama pelanggan : ");
    string dokumen = bacaTeks("Nama dokumen   : ");
    int halaman    = bacaAngka("Jumlah halaman : ");
    int copy       = bacaAngka("Jumlah copy    : ");

    PesananCetak* baru = buatNode(id, nama, dokumen, halaman, copy);
    tambahDiAkhir(baru);
    cout << "Pesanan berhasil ditambahkan. Total harga: Rp" << baru->totalHarga << " (status PENDING)" << endl;
}

// FR02 / menu 2
void tampilSemuaPesanan() {
    cout << "\n=== Daftar Seluruh Pesanan ===" << endl;
    if (kepala == nullptr) {
        cout << "Data pesanan masih kosong." << endl;
        return;
    }
    tampilkanHeaderTabel();
    PesananCetak* p = kepala;
    while (p != nullptr) {
        tampilkanPesanan(p);
        p = p->next;
    }
}

// FR03 / menu 3
void ubahPesanan() {
    cout << "\n=== Ubah Pesanan ===" << endl;
    if (kepala == nullptr) {
        cout << "Data pesanan masih kosong." << endl;
        return;
    }
    int id = bacaAngka("ID pesanan yang diubah: ");
    PesananCetak* node = cariNodeById(id);
    if (node == nullptr) {
        cout << "Pesanan dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
<<<<<<< HEAD
    if (node->status != "PENDING") {
        cout << "Gagal: hanya pesanan berstatus PENDING yang dapat diubah "
             << "(status saat ini: " << node->status << ")." << endl;
        return;
    }
    node->namaPelanggan = bacaTeks("Nama pelanggan baru : ");
    node->namaDokumen   = bacaTeks("Nama dokumen baru   : ");
    node->jumlahHalaman = bacaAngka("Jumlah halaman baru : ");
    node->jumlahCopy    = bacaAngka("Jumlah copy baru    : ");
=======
    if (node->status != "PENDING") {      
        cout << "Gagal: hanya pesanan berstatus PENDING yang dapat diubah " << "(status saat ini: " << node->status << ")." << endl;
        return;
    }
   
    cout << "\nData pesanan saat ini:" << endl;
    tampilkanHeaderTabel();
    tampilkanPesanan(node);

    cout << "Pilih bagian yang ingin diubah:" << endl;
    cout << " 1. Nama dokumen" << endl;
    cout << " 2. Jumlah halaman" << endl;
    cout << " 3. Jumlah copy" << endl;
    cout << " 4. Semua data" << endl;
    cout << " 0. Batal" << endl;

    int pilihan;
    while (true) {
        pilihan = bacaAngka("Pilihan ubah: ", true);
        if (pilihan >= 0 && pilihan <= 4) break;
        cout << "Pilihan tidak tersedia. Masukkan angka 0 sampai 4." << endl;
    }

    switch (pilihan) {
        case 1:
            node->namaDokumen = bacaTeks("Nama dokumen baru   : ");
            break;
        case 2:
            node->jumlahHalaman = bacaAngka("Jumlah halaman baru : ");
            break;
        case 3:
            node->jumlahCopy = bacaAngka("Jumlah copy baru    : ");
            break;
        case 4:
            node->namaPelanggan = bacaTeks("Nama pelanggan baru : ");
            node->namaDokumen   = bacaTeks("Nama dokumen baru   : ");
            node->jumlahHalaman = bacaAngka("Jumlah halaman baru : ");
            node->jumlahCopy    = bacaAngka("Jumlah copy baru    : ");
            break;
        case 0:
            cout << "Perubahan pesanan dibatalkan." << endl;
            return;
    }

>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
    node->totalHarga = (long long)node->jumlahHalaman * node->jumlahCopy * HARGA_PER_LEMBAR;
    cout << "Pesanan berhasil diubah. Total harga: Rp" << node->totalHarga << endl;
}

// FR04 / menu 4
void hapusPesanan() {
    cout << "\n=== Hapus Pesanan ===" << endl;
    if (kepala == nullptr) {
        cout << "Data pesanan masih kosong." << endl;
        return;
    }
    int id = bacaAngka("ID pesanan yang dihapus: ");
    PesananCetak* node = cariNodeById(id);
    if (node == nullptr) {
        cout << "Pesanan dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    if (node->status != "PENDING") {
        cout << "Gagal: hanya pesanan berstatus PENDING yang dapat dihapus "
             << "(status saat ini: " << node->status << ")." << endl;
        return;
    }
    if (kepala == node) {
        kepala = node->next;
    } else {
        PesananCetak* prev = kepala;
        while (prev->next != node) {
            prev = prev->next;
        }
        prev->next = node->next;
    }
    delete node;
    cout << "Pesanan berhasil dihapus." << endl;
}

// FR05 / menu 5
void cariPesanan() {
    cout << "\n=== Cari Pesanan ===" << endl;
    if (kepala == nullptr) {
        cout << "Data pesanan masih kosong." << endl;
        return;
    }
    int id = bacaAngka("ID pesanan yang dicari: ");
    PesananCetak* node = cariNodeById(id);
    if (node == nullptr) {
        cout << "Pesanan dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    tampilkanHeaderTabel();
    tampilkanPesanan(node);
}

// =====================================================================
// Afkar : QUEUE - CIRCULAR ARRAY (FR06, FR07, FR08 bonus)
// =====================================================================

void inisialisasiAntrean() {
    depan = 0;
    belakang = 0;
    jumlahAntrean = 0;
}

bool antreanKosong() {
    return jumlahAntrean == 0;
}

bool antreanPenuh() {
    return jumlahAntrean == KAPASITAS;
}

// Fungsi ENQUEUE (untuk analisis kompleksitas)
// Time complexity            : O(1)
// Auxiliary space complexity : O(1)
void enqueue(int id) {
    antrean[belakang] = id;
    belakang = (belakang + 1) % KAPASITAS;
    jumlahAntrean++;
}

int dequeue() {
    int id = antrean[depan];
    depan = (depan + 1) % KAPASITAS;
    jumlahAntrean--;
    return id;
}

// FR06 / menu 6
void masukkanKeAntrean() {
    cout << "\n=== Masukkan Pesanan ke Antrean ===" << endl;
    if (kepala == nullptr) {
        cout << "Data pesanan masih kosong." << endl;
        return;
    }
    int id = bacaAngka("ID pesanan: ");
    PesananCetak* node = cariNodeById(id);
    if (node == nullptr) {
        cout << "Pesanan dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    if (node->status != "PENDING") {
        cout << "Gagal: hanya pesanan berstatus PENDING yang dapat masuk antrean "
             << "(status saat ini: " << node->status << ")." << endl;
        return;
    }
    if (antreanPenuh()) {
        cout << "Gagal: antrean penuh (kapasitas " << KAPASITAS << ")." << endl;
        return;
    }
    enqueue(id);
    node->status = "QUEUED";
    cout << "Pesanan " << id << " masuk antrean (status QUEUED)." << endl;
}

// FR07 / menu 7
void prosesPesananBerikutnya() {
    cout << "\n=== Proses Pesanan Berikutnya ===" << endl;
    if (antreanKosong()) {
        cout << "Antrean kosong, tidak ada pesanan untuk diproses." << endl;
        return;
    }
    if (tumpukanPenuh()) {
        cout << "Gagal: riwayat penyelesaian penuh (kapasitas " << KAPASITAS
             << "). Pesanan tidak diproses." << endl;
        return;
    }
    int id = dequeue();
    PesananCetak* node = cariNodeById(id);
    if (node != nullptr) {
        node->status = "COMPLETED";
    }
    push(id);
    cout << "Pesanan " << id << " selesai diproses (status COMPLETED)." << endl;
}

// FR08 / menu 8 (bonus)
void tampilAntrean() {
    cout << "\n=== Antrean Pesanan (depan ke belakang) ===" << endl;
    if (antreanKosong()) {
        cout << "Antrean kosong." << endl;
        return;
    }
    tampilkanHeaderTabel();
    for (int i = 0; i < jumlahAntrean; i++) {
        int indeks = (depan + i) % KAPASITAS;
        PesananCetak* node = cariNodeById(antrean[indeks]);
        if (node != nullptr) {
            tampilkanPesanan(node);
        }
    }
}


// =====================================================================
<<<<<<< HEAD
// Fakhru : STACK (FR09, FR10) + REKURSI (FR13, FR14)
=======
// Fakhru : STACK (FR09, FR10) DAN REKURSI (FR13, FR14)
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
// =====================================================================

void inisialisasiTumpukan() {
    atas = -1;
}

bool tumpukanKosong() {
    return atas == -1;
}

bool tumpukanPenuh() {
    return atas == KAPASITAS - 1;
}

// Fungsi PUSH (untuk analisis kompleksitas)
<<<<<<< HEAD
// Time complexity            : O(1)
// Auxiliary space complexity : O(1)
=======
// Time complexity            : O(1)  -> langsung isi indeks atas
// Auxiliary space complexity : O(1)  -> tidak ada memori tambahan
// Prasyarat: pemanggil sudah memastikan stack tidak penuh
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
void push(int id) {
    atas++;
    tumpukan[atas] = id;
}

<<<<<<< HEAD
// Fungsi POP
// Time complexity            : O(1)
// Auxiliary space complexity : O(1)
=======
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
// Prasyarat: pemanggil sudah memastikan stack tidak kosong
int pop() {
    int id = tumpukan[atas];
    atas--;
    return id;
}

// FR09 / menu 9
<<<<<<< HEAD
// Menampilkan riwayat dari terbaru ke terlama (LIFO) sesuai BR06
void tampilRiwayat() {
    cout << "\n=== Riwayat Penyelesaian (terbaru dahulu) ===" << endl;
    if (tumpukanKosong()) {
        cout << "Riwayat masih kosong." << endl;
        return;
    }
    tampilkanHeaderTabel();
    for (int i = atas; i >= 0; i--) {
=======
void tampilRiwayat() {
    cout << "\n=== Riwayat Penyelesaian (terbaru ke terlama) ===" << endl;
    if (tumpukanKosong()) {                 // BR09
        cout << "Belum ada riwayat penyelesaian." << endl;
        return;
    }
    tampilkanHeaderTabel();
    for (int i = atas; i >= 0; i--) {       // BR06: LIFO, dari atas turun ke 0
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
        PesananCetak* node = cariNodeById(tumpukan[i]);
        if (node != nullptr) {
            tampilkanPesanan(node);
        }
    }
}

// FR10 / menu 10
<<<<<<< HEAD
// Undo: pop ID terakhir dari stack, ubah status ke QUEUED, enqueue ulang (BR07)
void batalkanPenyelesaian() {
    cout << "\n=== Batalkan Penyelesaian Terakhir ===" << endl;
    if (tumpukanKosong()) {
        cout << "Riwayat kosong, tidak ada yang bisa dibatalkan." << endl;
        return;
    }
    if (antreanPenuh()) {
        cout << "Gagal: antrean penuh (kapasitas " << KAPASITAS
             << "). Undo tidak dapat dilakukan." << endl;
        return;
    }
    int id = pop();
    PesananCetak* node = cariNodeById(id);
    if (node == nullptr) {
        cout << "Gagal: data pesanan ID " << id << " sudah tidak ada di sistem." << endl;
        return;
    }
    node->status = "QUEUED";
    enqueue(id);
    cout << "Penyelesaian pesanan " << id << " dibatalkan. "
         << "Status dikembalikan ke QUEUED dan masuk antrean kembali." << endl;
}

// FR13 / menu 13 - rekursif
// Time complexity            : O(n)
// Auxiliary space complexity : O(n) -> stack rekursi
// BR12: list kosong -> 0
long long hitungTotalLembarRekursif(PesananCetak* node) {
    if (node == nullptr) return 0;
=======
void batalkanPenyelesaian() {
    cout << "\n=== Batalkan Penyelesaian Terakhir (Undo) ===" << endl;
    if (tumpukanKosong()) {                 // BR09
        cout << "Tidak ada riwayat yang dapat dibatalkan." << endl;
        return;
    }
    if (antreanPenuh()) {                   // BR10: cek SEBELUM pop
        cout << "Gagal: antrean penuh (kapasitas " << KAPASITAS
             << "). Undo dibatalkan." << endl;
        return;
    }
    int id = pop();                         // BR07: ambil ID terakhir dari stack
    PesananCetak* node = cariNodeById(id);
    if (node != nullptr) {
        node->status = "QUEUED";
    }
    enqueue(id);                            // masuk ke belakang antrean
    cout << "Pesanan " << id << " dikembalikan ke antrean (status QUEUED)." << endl;
}

// FR13 / menu 13 : total lembar dari pesanan COMPLETED
// Fungsi REKURSIF (untuk analisis kompleksitas)
// Time complexity            : O(n)  -> setiap node dikunjungi satu kali
// Auxiliary space complexity : O(n)  -> kedalaman rekursi (call stack) sebanyak n
long long hitungTotalLembarRekursif(PesananCetak* node) {
    if (node == nullptr) {                  // base case, BR12: list kosong = 0
        return 0;
    }
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
    long long lembar = 0;
    if (node->status == "COMPLETED") {
        lembar = (long long)node->jumlahHalaman * node->jumlahCopy;
    }
    return lembar + hitungTotalLembarRekursif(node->next);
}

<<<<<<< HEAD
// FR14 / menu 14 - rekursif
// Time complexity            : O(n)
// Auxiliary space complexity : O(n) -> stack rekursi
// BR12: list kosong -> 0
long long hitungTotalPendapatanRekursif(PesananCetak* node) {
    if (node == nullptr) return 0;
=======
// FR14 / menu 14 : total pendapatan dari pesanan COMPLETED
long long hitungTotalPendapatanRekursif(PesananCetak* node) {
    if (node == nullptr) {                  // base case, BR12
        return 0;
    }
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
    long long pendapatan = 0;
    if (node->status == "COMPLETED") {
        pendapatan = node->totalHarga;
    }
    return pendapatan + hitungTotalPendapatanRekursif(node->next);
}

<<<<<<< HEAD
// Wrapper FR13
void tampilTotalLembar() {
    cout << "\n=== Total Lembar yang Telah Dicetak ===" << endl;
    long long total = hitungTotalLembarRekursif(kepala);
    if (total == 0) {
        cout << "Belum ada pesanan yang selesai dicetak." << endl;
        return;
    }
    cout << "Total lembar tercetak: " << total << " lembar" << endl;
}

// Wrapper FR14
void tampilTotalPendapatan() {
    cout << "\n=== Total Pendapatan Percetakan ===" << endl;
    long long total = hitungTotalPendapatanRekursif(kepala);
    if (total == 0) {
        cout << "Belum ada pendapatan dari pesanan selesai." << endl;
        return;
    }
    cout << "Total pendapatan dari pesanan selesai: Rp" << total << endl;
}

=======
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19

// =====================================================================
// Niam : MAIN/MENU, VALIDASI INPUT, SORTING, BIG O
// =====================================================================

void tampilkanMenu() {
    cout << "\n=========================================" << endl;
    cout << "   PRINTING SERVICE MANAGEMENT SYSTEM" << endl;
    cout << "=========================================" << endl;
    cout << " 1.  Tambah pesanan cetak" << endl;
    cout << " 2.  Tampilkan seluruh pesanan" << endl;
    cout << " 3.  Ubah pesanan (PENDING)" << endl;
    cout << " 4.  Hapus pesanan (PENDING)" << endl;
    cout << " 5.  Cari pesanan berdasarkan ID" << endl;
    cout << " 6.  Masukkan pesanan ke antrean" << endl;
    cout << " 7.  Proses pesanan berikutnya" << endl;
    cout << " 8.  Tampilkan antrean" << endl;
<<<<<<< HEAD
    cout << " 9.  Tampilkan riwayat penyelesaian (terbaru dahulu)" << endl;
    cout << " 10. Batalkan penyelesaian terakhir (undo)" << endl;
    cout << " 11. Urutkan berdasarkan jumlah halaman (Bubble Sort)" << endl;
    cout << " 12. Urutkan berdasarkan biaya cetak (Selection Sort)" << endl;
    cout << " 13. Hitung total lembar yang telah dicetak" << endl;
    cout << " 14. Hitung total pendapatan percetakan" << endl;
=======
    cout << " 9.  Tampilkan riwayat penyelesaian" << endl;
    cout << " 10. Batalkan penyelesaian terakhir (undo)" << endl;
    cout << " 13. Total lembar yang telah dicetak" << endl;
    cout << " 14. Total pendapatan percetakan" << endl;
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
    cout << " 0.  Keluar" << endl;
    cout << "=========================================" << endl;
}

// Membersihkan sisa karakter pada buffer cin.
// Dipakai setelah ekstraksi terformat (cin >> ...), bukan setelah getline.
// Time complexity            : O(L), L = banyak karakter yang dibuang
// Auxiliary space complexity : O(1)
void bersihkanBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Membaca bilangan bulat positif (BR11), maksimal 6 digit (999999).
// Batas 6 digit menjaga agar perhitungan total harga
// (halaman x copy x Rp500) tidak overflow.
// bolehNol = true dipakai untuk pilihan menu agar 0 (keluar) diterima.
// Input spasi di awal/akhir, huruf, desimal, negatif, atau kosong akan ditolak
// dan ditanyakan ulang sampai valid.
// Time complexity            : O(L) per percobaan, L = panjang input
// Auxiliary space complexity : O(L) untuk string input sementara
int bacaAngka(const string& prompt, bool bolehNol) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) {
            cout << "\nInput berakhir. Program ditutup." << endl;
            exit(0);
        }

        // Buang spasi/tab/CR di awal dan akhir input.
        size_t kiri = s.find_first_not_of(" \t\r");
        size_t kanan = s.find_last_not_of(" \t\r");
        if (kiri == string::npos) {
            s.clear();
        } else {
            s = s.substr(kiri, kanan - kiri + 1);
        }

        bool valid = !s.empty();
        for (size_t i = 0; i < s.length() && valid; i++) {
            if (s[i] < '0' || s[i] > '9') valid = false;
        }

        if (valid) {
            try {
                long long nilai = stoll(s);
                if (nilai <= 999999 && (nilai > 0 || (bolehNol && nilai == 0))) {
                    return static_cast<int>(nilai);
                }
            } catch (const out_of_range&) {
                // Nilai terlalu besar -> dianggap tidak valid.
            }
        }

        cout << "Input tidak valid. Masukkan bilangan bulat "
             << (bolehNol ? "0 atau lebih" : "positif")
             << ", maksimal 6 digit (999999)." << endl;
    }
}

// Membaca teks yang tidak kosong. Spasi di awal/akhir dibuang agar nama
// pelanggan/dokumen rapi; teks yang hanya berisi spasi ditolak.
// Time complexity            : O(L) per percobaan, L = panjang input
// Auxiliary space complexity : O(L) untuk string input sementara
string bacaTeks(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) {
            cout << "\nInput berakhir. Program ditutup." << endl;
            exit(0);
        }

        size_t kiri = s.find_first_not_of(" \t\r");
        size_t kanan = s.find_last_not_of(" \t\r");
        if (kiri != string::npos) {
            return s.substr(kiri, kanan - kiri + 1);
        }
        cout << "Input tidak boleh kosong." << endl;
    }
}

// =====================================================================
// Niam : SORTING FR11 & FR12 + HELPER
// =====================================================================

// Menukar seluruh data dua node. ID ikut berpindah bersama datanya supaya
// pasangan ID-data tetap konsisten; pointer next TIDAK ditukar.
// Queue dan stack hanya menyimpan ID dan tidak disentuh, sehingga urutan ID
// di dalamnya tidak berubah (BR08).
// Time complexity            : O(1) (menukar field; panjang string dianggap konstan)
// Auxiliary space complexity : O(1) (variabel temporary)
void tukarData(PesananCetak* a, PesananCetak* b) {
    int tmpId = a->id;                  a->id = b->id;                  b->id = tmpId;
    string tmpNama = a->namaPelanggan;  a->namaPelanggan = b->namaPelanggan; b->namaPelanggan = tmpNama;
    string tmpDok = a->namaDokumen;     a->namaDokumen = b->namaDokumen; b->namaDokumen = tmpDok;
    int tmpHal = a->jumlahHalaman;      a->jumlahHalaman = b->jumlahHalaman; b->jumlahHalaman = tmpHal;
    int tmpCopy = a->jumlahCopy;        a->jumlahCopy = b->jumlahCopy;  b->jumlahCopy = tmpCopy;
    long long tmpHarga = a->totalHarga; a->totalHarga = b->totalHarga;  b->totalHarga = tmpHarga;
    string tmpStatus = a->status;       a->status = b->status;          b->status = tmpStatus;
}

// FR11 / menu 11
// Bubble Sort pada linked list, ascending berdasarkan jumlah halaman.
// Time complexity            : O(n^2) worst/average, O(n) best (sudah terurut)
// Auxiliary space complexity : O(1)
void bubbleSortJumlahHalaman() {
    cout << "\n=== Urutkan Berdasarkan Jumlah Halaman (Bubble Sort) ===" << endl;
    if (kepala == nullptr || kepala->next == nullptr) {
        cout << "Data pesanan kosong atau hanya 1, tidak perlu diurutkan." << endl;
        return;
    }
    bool ditukar;
    PesananCetak* batas = nullptr;   // elemen di belakang batas sudah terurut
    do {
        ditukar = false;
        PesananCetak* p = kepala;
        while (p->next != batas) {
            if (p->jumlahHalaman > p->next->jumlahHalaman) {
                tukarData(p, p->next);
                ditukar = true;
            }
            p = p->next;
        }
        batas = p;                   // persempit area yang belum terurut
    } while (ditukar);
    cout << "Data berhasil diurutkan berdasarkan jumlah halaman (ascending)." << endl;
    tampilSemuaPesanan();
}

// FR12 / menu 12
// Selection Sort pada linked list, ascending berdasarkan total harga.
// Time complexity            : O(n^2) pada semua kasus (loop pencarian minimum)
// Auxiliary space complexity : O(1)
void selectionSortTotalHarga() {
    cout << "\n=== Urutkan Berdasarkan Total Harga (Selection Sort) ===" << endl;
    if (kepala == nullptr || kepala->next == nullptr) {
        cout << "Data pesanan kosong atau hanya 1, tidak perlu diurutkan." << endl;
        return;
    }
    for (PesananCetak* i = kepala; i != nullptr; i = i->next) {
        PesananCetak* minNode = i;
        for (PesananCetak* j = i->next; j != nullptr; j = j->next) {
            if (j->totalHarga < minNode->totalHarga) {
                minNode = j;
            }
        }
        if (minNode != i) {
            tukarData(i, minNode);
        }
    }
    cout << "Data berhasil diurutkan berdasarkan total harga (ascending)." << endl;
    tampilSemuaPesanan();
}


// =====================================================================
// RINGKASAN BIG O (LAPORAN LENGKAP ADA DI LAPORAN_BIG_O.md)
// =====================================================================
// Lima fungsi wajib pada spesifikasi:
// 1. cariNodeById (search)      -> Time O(n) worst, O(1) best; Aux O(1)
// 2. push                       -> Time O(1); Aux O(1)
// 3. enqueue                    -> Time O(1); Aux O(1)
// 4. bubbleSortJumlahHalaman    -> Time O(n^2) worst/avg, O(n) best; Aux O(1)
// 5. hitungTotalLembarRekursif  -> Time O(n); Aux O(n) [stack rekursi]
//
// Tambahan analisis bagian Orang 4:
// - tukarData                   -> Time O(1); Aux O(1)
// - selectionSortTotalHarga     -> Time O(n^2) semua kasus; Aux O(1)
// - tampilkanMenu               -> Time O(1); Aux O(1)
// - bacaAngka / bacaTeks        -> Time O(L) per input; Aux O(L)
// - bersihkanBuffer             -> Time O(L); Aux O(1)
// - main                        -> Time O(m) untuk m iterasi menu
//                                  (belum termasuk operasi yang dipilih)
// =====================================================================


// =====================================================================
// MAIN
// =====================================================================

int main() {
    // Tidak memanggil bersihkanBuffer() di awal: semua input memakai
    // getline(), buffer sudah bersih. cin.ignore() pada buffer kosong
    // justru akan menunggu input dan membuat menu tidak langsung tampil.
    inisialisasiAntrean();
    inisialisasiTumpukan();

    int pilihan;
    do {
        tampilkanMenu();
        pilihan = bacaAngka("Pilihan menu: ", true);

        switch (pilihan) {
            case 1:  tambahPesanan();               break;
            case 2:  tampilSemuaPesanan();          break;
            case 3:  ubahPesanan();                 break;
            case 4:  hapusPesanan();                break;
            case 5:  cariPesanan();                 break;
            case 6:  masukkanKeAntrean();           break;
            case 7:  prosesPesananBerikutnya();     break;
            case 8:  tampilAntrean();               break;
            case 9:  tampilRiwayat();               break;
            case 10: batalkanPenyelesaian();        break;
<<<<<<< HEAD
            case 11: bubbleSortJumlahHalaman();     break;
            case 12: selectionSortTotalHarga();     break;
            case 13: tampilTotalLembar();           break;
            case 14: tampilTotalPendapatan();       break;
=======
            case 11: case 12:
                cout << "Fitur ini belum tersedia (masih dalam pengerjaan)." << endl;
                break;
            case 13:
                cout << "\nTotal lembar yang telah dicetak: "
                     << hitungTotalLembarRekursif(kepala) << " lembar" << endl;
                break;
            case 14:
                cout << "\nTotal pendapatan percetakan: Rp"
                     << hitungTotalPendapatanRekursif(kepala) << endl;
                break;
>>>>>>> b6039a823c12c9c54b175efb4fc42ab146403e19
            case 0:
                cout << "Terima kasih. Program selesai." << endl;
                break;
            default:
                cout << "Pilihan menu tidak tersedia (0-14)." << endl;
        }
    } while (pilihan != 0);

    // Bebaskan memori linked list
    while (kepala != nullptr) {
        PesananCetak* hapus = kepala;
        kepala = kepala->next;
        delete hapus;
    }
    return 0;
}