// =====================================================================
//  FINAL PROJECT ATP 2026
//  Topik 05 : Printing Service Management System
//  Bahasa   : C++ (console)
//
//  PEMBAGIAN TUGAS
//  Orang 1 : Linked List (FR01-05) + fungsi tampil data
//  Orang 2 : Queue / antrean circular array (FR06-08)
//  Orang 3 : Stack, Undo, dan 2 fungsi Rekursif (FR09, 10, 13, 14)
//  Orang 4 : Sorting (FR11-12), main/menu, validasi input, laporan Big O
//
//  Tidak memakai std::stack, std::queue, std::vector, std::list, std::sort
// =====================================================================

#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
using namespace std;

// ---------------------------------------------------------------------
// KONSTANTA, STRUCT, DAN VARIABEL GLOBAL (disepakati bersama)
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

PesananCetak* kepala = nullptr;      // head linked list

int antrean[KAPASITAS];              // queue (circular array), menyimpan ID
int depan = 0;                       // indeks elemen paling depan
int belakang = 0;                    // indeks tempat enqueue berikutnya
int jumlahAntrean = 0;

int tumpukan[KAPASITAS];             // stack (array), menyimpan ID
int atas = -1;                       // indeks elemen paling atas

// ---------------------------------------------------------------------
// PROTOTYPE FUNGSI
// ---------------------------------------------------------------------
// Orang 1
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

// Orang 2
void inisialisasiAntrean();
bool antreanKosong();
bool antreanPenuh();
void enqueue(int id);
int dequeue();
void masukkanKeAntrean();
void prosesPesananBerikutnya();
void tampilAntrean();

// Orang 3
void inisialisasiTumpukan();
bool tumpukanKosong();
bool tumpukanPenuh();
void push(int id);
int pop();
void tampilRiwayat();
void batalkanPenyelesaian();
long long hitungTotalLembarRekursif(PesananCetak* node);
long long hitungTotalPendapatanRekursif(PesananCetak* node);

// Orang 4
void tukarData(PesananCetak* a, PesananCetak* b);
void bubbleSortJumlahHalaman();
void selectionSortTotalHarga();
void tampilkanMenu();
int bacaAngka(const string& prompt, bool bolehNol = false);
string bacaTeks(const string& prompt);


// =====================================================================
// ORANG 1 : LINKED LIST (FR01 - FR05)
// =====================================================================

PesananCetak* buatNode(int id, string nama, string dokumen, int halaman, int copy) {
    PesananCetak* node = new PesananCetak;
    node->id = id;
    node->namaPelanggan = nama;
    node->namaDokumen = dokumen;
    node->jumlahHalaman = halaman;
    node->jumlahCopy = copy;
    node->totalHarga = (long long)halaman * copy * HARGA_PER_LEMBAR;
    node->status = "PENDING";               // BR02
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
// Time complexity            : O(n)  -> worst case menelusuri seluruh node
// Auxiliary space complexity : O(1)  -> hanya satu pointer bantu
PesananCetak* cariNodeById(int id) {
    PesananCetak* p = kepala;
    while (p != nullptr) {
        if (p->id == id) return p;
        p = p->next;
    }
    return nullptr;
}

void tampilkanHeaderTabel() {
    cout << left
         << setw(8)  << "ID"
         << setw(18) << "Pelanggan"
         << setw(20) << "Dokumen"
         << setw(8)  << "Hal"
         << setw(8)  << "Copy"
         << setw(14) << "Total (Rp)"
         << "Status" << endl;
    cout << string(84, '-') << endl;
}

void tampilkanPesanan(PesananCetak* node) {
    cout << left
         << setw(8)  << node->id
         << setw(18) << node->namaPelanggan
         << setw(20) << node->namaDokumen
         << setw(8)  << node->jumlahHalaman
         << setw(8)  << node->jumlahCopy
         << setw(14) << node->totalHarga
         << node->status << endl;
}

// FR01 / menu 1
void tambahPesanan() {
    cout << "\n=== Tambah Pesanan Cetak ===" << endl;
    int id = bacaAngka("ID pesanan (angka positif): ");
    if (idSudahAda(id)) {                   // BR01: ID harus unik
        cout << "Gagal: ID " << id << " sudah digunakan." << endl;
        return;
    }
    string nama    = bacaTeks("Nama pelanggan : ");
    string dokumen = bacaTeks("Nama dokumen   : ");
    int halaman    = bacaAngka("Jumlah halaman : ");
    int copy       = bacaAngka("Jumlah copy    : ");

    PesananCetak* baru = buatNode(id, nama, dokumen, halaman, copy);
    tambahDiAkhir(baru);
    cout << "Pesanan berhasil ditambahkan. Total harga: Rp"
         << baru->totalHarga << " (status PENDING)" << endl;
}

// FR02 / menu 2
void tampilSemuaPesanan() {
    cout << "\n=== Daftar Seluruh Pesanan ===" << endl;
    if (kepala == nullptr) {                // BR09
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
    if (node->status != "PENDING") {        // BR03
        cout << "Gagal: hanya pesanan berstatus PENDING yang dapat diubah "
             << "(status saat ini: " << node->status << ")." << endl;
        return;
    }
    // ID tidak boleh diubah (BR01)
    node->namaPelanggan = bacaTeks("Nama pelanggan baru : ");
    node->namaDokumen   = bacaTeks("Nama dokumen baru   : ");
    node->jumlahHalaman = bacaAngka("Jumlah halaman baru : ");
    node->jumlahCopy    = bacaAngka("Jumlah copy baru    : ");
    node->totalHarga = (long long)node->jumlahHalaman * node->jumlahCopy * HARGA_PER_LEMBAR;
    cout << "Pesanan berhasil diubah. Total harga baru: Rp" << node->totalHarga << endl;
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
    if (node->status != "PENDING") {        // BR03
        cout << "Gagal: hanya pesanan berstatus PENDING yang dapat dihapus "
             << "(status saat ini: " << node->status << ")." << endl;
        return;
    }
    if (kepala == node) {                   // hapus node pertama
        kepala = node->next;
    } else {                                // hapus node tengah / terakhir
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
// ORANG 2 : QUEUE - CIRCULAR ARRAY (FR06 - FR08)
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
// Time complexity            : O(1)  -> langsung isi indeks belakang
// Auxiliary space complexity : O(1)  -> tidak ada memori tambahan
// Prasyarat: pemanggil sudah memastikan antrean tidak penuh
void enqueue(int id) {
    antrean[belakang] = id;
    belakang = (belakang + 1) % KAPASITAS;
    jumlahAntrean++;
}

// Prasyarat: pemanggil sudah memastikan antrean tidak kosong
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
    if (node->status != "PENDING") {        // BR04
        cout << "Gagal: hanya pesanan berstatus PENDING yang dapat masuk antrean "
             << "(status saat ini: " << node->status << ")." << endl;
        return;
    }
    if (antreanPenuh()) {                   // BR10: tolak tanpa ubah apa pun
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
    if (antreanKosong()) {                  // BR09
        cout << "Antrean kosong, tidak ada pesanan untuk diproses." << endl;
        return;
    }
    if (tumpukanPenuh()) {                  // BR10: cek SEBELUM dequeue
        cout << "Gagal: riwayat penyelesaian penuh (kapasitas " << KAPASITAS
             << "). Pesanan tidak diproses." << endl;
        return;
    }
    int id = dequeue();                     // BR05: FIFO
    PesananCetak* node = cariNodeById(id);
    if (node != nullptr) {
        node->status = "COMPLETED";
    }
    push(id);                               // masuk riwayat (stack)
    cout << "Pesanan " << id << " selesai diproses (status COMPLETED)." << endl;
}

// FR08 / menu 8
void tampilAntrean() {
    cout << "\n=== Antrean Pesanan (depan ke belakang) ===" << endl;
    if (antreanKosong()) {                  // BR09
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
// ORANG 3 : STACK, UNDO, DAN REKURSI (FR09, FR10, FR13, FR14)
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
// Time complexity            : O(1)  -> langsung isi indeks atas
// Auxiliary space complexity : O(1)  -> tidak ada memori tambahan
// Prasyarat: pemanggil sudah memastikan stack tidak penuh
void push(int id) {
    atas++;
    tumpukan[atas] = id;
}

// Prasyarat: pemanggil sudah memastikan stack tidak kosong
int pop() {
    int id = tumpukan[atas];
    atas--;
    return id;
}

// FR09 / menu 9
void tampilRiwayat() {
    cout << "\n=== Riwayat Penyelesaian (terbaru ke terlama) ===" << endl;
    if (tumpukanKosong()) {                 // BR09
        cout << "Belum ada riwayat penyelesaian." << endl;
        return;
    }
    tampilkanHeaderTabel();
    for (int i = atas; i >= 0; i--) {       // BR06: LIFO
        PesananCetak* node = cariNodeById(tumpukan[i]);
        if (node != nullptr) {
            tampilkanPesanan(node);
        }
    }
}

// FR10 / menu 10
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
    int id = pop();
    PesananCetak* node = cariNodeById(id);
    if (node != nullptr) {
        node->status = "QUEUED";            // BR07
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
    long long lembar = 0;
    if (node->status == "COMPLETED") {
        lembar = (long long)node->jumlahHalaman * node->jumlahCopy;
    }
    return lembar + hitungTotalLembarRekursif(node->next);
}

// FR14 / menu 14 : total pendapatan dari pesanan COMPLETED
long long hitungTotalPendapatanRekursif(PesananCetak* node) {
    if (node == nullptr) {                  // base case, BR12
        return 0;
    }
    long long pendapatan = 0;
    if (node->status == "COMPLETED") {
        pendapatan = node->totalHarga;
    }
    return pendapatan + hitungTotalPendapatanRekursif(node->next);
}


// =====================================================================
// ORANG 4 : SORTING, MAIN/MENU, VALIDASI, DAN LAPORAN BIG O
// =====================================================================

// Menukar isi data dua node (pointer next TIDAK ditukar).
// Karena queue dan stack hanya menyimpan ID, urutannya tidak terpengaruh (BR08).
void tukarData(PesananCetak* a, PesananCetak* b) {
    int tmpId = a->id;                       a->id = b->id;                           b->id = tmpId;
    string tmpNama = a->namaPelanggan;       a->namaPelanggan = b->namaPelanggan;     b->namaPelanggan = tmpNama;
    string tmpDok = a->namaDokumen;          a->namaDokumen = b->namaDokumen;         b->namaDokumen = tmpDok;
    int tmpHal = a->jumlahHalaman;           a->jumlahHalaman = b->jumlahHalaman;     b->jumlahHalaman = tmpHal;
    int tmpCopy = a->jumlahCopy;             a->jumlahCopy = b->jumlahCopy;           b->jumlahCopy = tmpCopy;
    long long tmpTotal = a->totalHarga;      a->totalHarga = b->totalHarga;           b->totalHarga = tmpTotal;
    string tmpStatus = a->status;            a->status = b->status;                   b->status = tmpStatus;
}

// FR11 / menu 11 : Bubble Sort berdasarkan jumlah halaman (ascending)
// Time complexity            : O(n^2) worst/average, O(n) best case (sudah terurut, ada flag tukar)
// Auxiliary space complexity : O(1)   -> hanya variabel bantu
void bubbleSortJumlahHalaman() {
    cout << "\n=== Urutkan Berdasarkan Jumlah Halaman (Bubble Sort) ===" << endl;
    if (kepala == nullptr) {                // BR09
        cout << "Data pesanan masih kosong." << endl;
        return;
    }
    bool adaTukar;
    PesananCetak* batas = nullptr;
    do {
        adaTukar = false;
        PesananCetak* p = kepala;
        while (p->next != batas) {
            if (p->jumlahHalaman > p->next->jumlahHalaman) {
                tukarData(p, p->next);
                adaTukar = true;
            }
            p = p->next;
        }
        batas = p;
    } while (adaTukar);

    cout << "Data berhasil diurutkan." << endl;
    tampilkanHeaderTabel();
    PesananCetak* q = kepala;
    while (q != nullptr) {
        tampilkanPesanan(q);
        q = q->next;
    }
}

// FR12 / menu 12 : Selection Sort berdasarkan total harga (ascending)
// Time complexity            : O(n^2)
// Auxiliary space complexity : O(1)
void selectionSortTotalHarga() {
    cout << "\n=== Urutkan Berdasarkan Biaya Cetak (Selection Sort) ===" << endl;
    if (kepala == nullptr) {                // BR09
        cout << "Data pesanan masih kosong." << endl;
        return;
    }
    for (PesananCetak* i = kepala; i != nullptr; i = i->next) {
        PesananCetak* min = i;
        for (PesananCetak* j = i->next; j != nullptr; j = j->next) {
            if (j->totalHarga < min->totalHarga) {
                min = j;
            }
        }
        if (min != i) {
            tukarData(i, min);
        }
    }

    cout << "Data berhasil diurutkan." << endl;
    tampilkanHeaderTabel();
    PesananCetak* q = kepala;
    while (q != nullptr) {
        tampilkanPesanan(q);
        q = q->next;
    }
}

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
    cout << " 9.  Tampilkan riwayat penyelesaian" << endl;
    cout << " 10. Batalkan penyelesaian terakhir (undo)" << endl;
    cout << " 11. Urutkan berdasarkan jumlah halaman (Bubble Sort)" << endl;
    cout << " 12. Urutkan berdasarkan biaya cetak (Selection Sort)" << endl;
    cout << " 13. Total lembar yang telah dicetak" << endl;
    cout << " 14. Total pendapatan percetakan" << endl;
    cout << " 0.  Keluar" << endl;
    cout << "=========================================" << endl;
}

// Mengembalikan bilangan bulat positif (BR11), maksimal 6 digit.
// Jika bolehNol = true maka 0 juga diterima (untuk pilihan menu).
// Input huruf, kosong, negatif, atau desimal akan diulang.
int bacaAngka(const string& prompt, bool bolehNol) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) {             // input berakhir (EOF)
            cout << "\nInput berakhir. Program ditutup." << endl;
            exit(0);
        }
        bool valid = !s.empty() && s.length() <= 6;
        for (size_t i = 0; i < s.length() && valid; i++) {
            if (s[i] < '0' || s[i] > '9') valid = false;
        }
        if (valid) {
            int nilai = atoi(s.c_str());
            if (nilai > 0 || (bolehNol && nilai == 0)) {
                return nilai;
            }
        }
        cout << "Input tidak valid. Masukkan angka "
             << (bolehNol ? "bulat (0 atau lebih)" : "positif")
             << ", maksimal 6 digit." << endl;
    }
}

// Mengembalikan teks yang tidak kosong.
string bacaTeks(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) {
            cout << "\nInput berakhir. Program ditutup." << endl;
            exit(0);
        }
        bool adaIsi = false;
        for (size_t i = 0; i < s.length(); i++) {
            if (s[i] != ' ' && s[i] != '\t') adaIsi = true;
        }
        if (adaIsi) return s;
        cout << "Input tidak boleh kosong." << endl;
    }
}

int main() {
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
            case 11: bubbleSortJumlahHalaman();     break;
            case 12: selectionSortTotalHarga();     break;
            case 13:
                cout << "\nTotal lembar yang telah dicetak: "
                     << hitungTotalLembarRekursif(kepala) << " lembar" << endl;
                break;
            case 14:
                cout << "\nTotal pendapatan percetakan: Rp"
                     << hitungTotalPendapatanRekursif(kepala) << endl;
                break;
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