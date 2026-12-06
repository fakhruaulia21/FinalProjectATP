#include <iostream>
#include <cstring>
#include <iomanip>
#include <limits>

using namespace std;

// Final Project ATP 2026 - Topik 05
// Program ini sengaja tidak memakai STL vector, stack, queue, list, atau sort.
const int KAPASITAS = 100;
const long long HARGA_PER_LEMBAR = 500;

struct Pesanan {
    int id;
    char namaPelanggan[100];
    char namaDokumen[100];
    int jumlahHalaman;
    int jumlahSalinan;
    long long totalHarga;
    char status[10];                 // PENDING, QUEUED, atau COMPLETED
    Pesanan* next;
};

Pesanan* head = NULL;                // Sumber data utama: singly linked list.

// Queue circular berbasis array. Queue dan stack hanya menyimpan ID pesanan.
int antrean[KAPASITAS];
int depan = 0;
int belakang = -1;
int jumlahAntrean = 0;

int riwayat[KAPASITAS];
int top = -1;

void bersihkan() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int bacaAngka(const char* pesan) {
    int nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai && nilai > 0) {
            bersihkan();
            return nilai;
        }
        cout << "Input harus berupa bilangan bulat positif.\n";
        bersihkan();
    }
}

int bacaMenu() {
    int pilihan;
    cout << "Pilih menu: ";
    if (!(cin >> pilihan)) {
        cout << "Pilihan menu tidak valid.\n";
        bersihkan();
        return -1;
    }
    bersihkan();
    return pilihan;
}

void bacaTeks(const char* pesan, char tujuan[], int ukuran) {
    while (true) {
        cout << pesan;
        cin.getline(tujuan, ukuran);
        if (strlen(tujuan) > 0) return;
        cout << "Data tidak boleh kosong.\n";
    }
}

// Search pada linked list: O(n) waktu, O(1) auxiliary space.
Pesanan* cariPesananId(int id) {
    Pesanan* sekarang = head;
    while (sekarang != NULL) {
        if (sekarang->id == id) return sekarang;
        sekarang = sekarang->next;
    }
    return NULL;
}

long long hitungTotal(int halaman, int salinan) {
    return static_cast<long long>(halaman) * salinan * HARGA_PER_LEMBAR;
}

void tampilkanPesanan(const Pesanan* p) {
    cout << "ID             : " << p->id << '\n';
    cout << "Nama pelanggan : " << p->namaPelanggan << '\n';
    cout << "Nama dokumen   : " << p->namaDokumen << '\n';
    cout << "Jumlah halaman : " << p->jumlahHalaman << '\n';
    cout << "Jumlah salinan : " << p->jumlahSalinan << '\n';
    cout << "Total lembar   : " << p->jumlahHalaman * p->jumlahSalinan << '\n';
    cout << "Total harga    : Rp" << p->totalHarga << '\n';
    cout << "Status         : " << p->status << '\n';
}

void tambahPesanan() {
    int id = bacaAngka("Masukkan Print ID: ");
    if (cariPesananId(id) != NULL) {
        cout << "Gagal: ID sudah digunakan dan tidak boleh duplikat.\n";
        return;
    }

    Pesanan* baru = new Pesanan;
    baru->id = id;
    bacaTeks("Nama pelanggan: ", baru->namaPelanggan, 100);
    bacaTeks("Nama dokumen: ", baru->namaDokumen, 100);
    baru->jumlahHalaman = bacaAngka("Jumlah halaman: ");
    baru->jumlahSalinan = bacaAngka("Jumlah salinan: ");
    baru->totalHarga = hitungTotal(baru->jumlahHalaman, baru->jumlahSalinan);
    strcpy(baru->status, "PENDING"); // Data baru selalu PENDING (BR02).
    baru->next = NULL;

    if (head == NULL) head = baru;
    else {
        Pesanan* akhir = head;
        while (akhir->next != NULL) akhir = akhir->next;
        akhir->next = baru;
    }
    cout << "Pesanan berhasil ditambahkan. Total harga: Rp" << baru->totalHarga << '\n';
}

void tampilkanSemuaPesanan() {
    if (head == NULL) {
        cout << "Belum ada pesanan.\n";
        return;
    }
    cout << "\n========== SEMUA PESANAN ==========" << '\n';
    for (Pesanan* p = head; p != NULL; p = p->next) {
        tampilkanPesanan(p);
        cout << "------------------------------------\n";
    }
}

void ubahPesanan() {
    int id = bacaAngka("ID pesanan yang akan diubah: ");
    Pesanan* p = cariPesananId(id);
    if (p == NULL) { cout << "Pesanan tidak ditemukan.\n"; return; }
    if (strcmp(p->status, "PENDING") != 0) {
        cout << "Gagal: hanya pesanan berstatus PENDING yang dapat diubah.\n";
        return;
    }

    // ID tidak ditanyakan ulang karena ID tidak boleh diubah (BR01).
    bacaTeks("Nama pelanggan baru: ", p->namaPelanggan, 100);
    bacaTeks("Nama dokumen baru: ", p->namaDokumen, 100);
    p->jumlahHalaman = bacaAngka("Jumlah halaman baru: ");
    p->jumlahSalinan = bacaAngka("Jumlah salinan baru: ");
    p->totalHarga = hitungTotal(p->jumlahHalaman, p->jumlahSalinan);
    cout << "Pesanan berhasil diubah. Total harga baru: Rp" << p->totalHarga << '\n';
}

void hapusPesanan() {
    int id = bacaAngka("ID pesanan yang akan dihapus: ");
    Pesanan* sekarang = head;
    Pesanan* sebelumnya = NULL;
    while (sekarang != NULL && sekarang->id != id) {
        sebelumnya = sekarang;
        sekarang = sekarang->next;
    }
    if (sekarang == NULL) { cout << "Pesanan tidak ditemukan.\n"; return; }
    if (strcmp(sekarang->status, "PENDING") != 0) {
        cout << "Gagal: hanya pesanan berstatus PENDING yang dapat dihapus.\n";
        return;
    }
    if (sebelumnya == NULL) head = sekarang->next;
    else sebelumnya->next = sekarang->next;
    delete sekarang;
    cout << "Pesanan berhasil dihapus.\n";
}

void cariPesanan() {
    int id = bacaAngka("ID pesanan yang dicari: ");
    Pesanan* p = cariPesananId(id);
    if (p == NULL) cout << "Pesanan tidak ditemukan.\n";
    else { cout << "\nPesanan ditemukan:\n"; tampilkanPesanan(p); }
}

bool tambahAntrean(int id) {
    // Enqueue circular array: O(1) waktu dan O(1) auxiliary space.
    if (jumlahAntrean == KAPASITAS) return false;
    belakang = (belakang + 1) % KAPASITAS;
    antrean[belakang] = id;
    jumlahAntrean++;
    return true;
}

int ambilAntrean() {
    int id = antrean[depan];
    depan = (depan + 1) % KAPASITAS;
    jumlahAntrean--;
    return id;
}

bool tambahRiwayat(int id) {
    // Push stack array: O(1) waktu dan O(1) auxiliary space.
    if (top == KAPASITAS - 1) return false;
    riwayat[++top] = id;
    return true;
}

int ambilRiwayat() { return riwayat[top--]; }

void masukkanAntrean() {
    int id = bacaAngka("ID pesanan yang akan dimasukkan ke antrean: ");
    Pesanan* p = cariPesananId(id);
    if (p == NULL) { cout << "Pesanan tidak ditemukan.\n"; return; }
    if (strcmp(p->status, "PENDING") != 0) {
        cout << "Gagal: hanya pesanan PENDING yang boleh masuk antrean.\n";
        return;
    }
    if (!tambahAntrean(id)) {
        cout << "Gagal: antrean penuh. Status pesanan tidak berubah.\n";
        return;
    }
    strcpy(p->status, "QUEUED");
    cout << "Pesanan masuk ke antrean. Status menjadi QUEUED.\n";
}

void prosesPesanan() {
    if (jumlahAntrean == 0) { cout << "Antrean kosong. Tidak ada pesanan yang diproses.\n"; return; }
    // Cek stack dulu agar dequeue/status tidak berubah jika stack penuh (BR10).
    if (top == KAPASITAS - 1) { cout << "Gagal: riwayat penuh. Data tidak berubah.\n"; return; }
    int id = ambilAntrean();
    Pesanan* p = cariPesananId(id);
    // ID queue berasal dari linked list dan ID tidak bisa diubah/hapus saat QUEUED.
    strcpy(p->status, "COMPLETED");
    tambahRiwayat(id);
    cout << "Pesanan ID " << id << " selesai diproses. Status menjadi COMPLETED.\n";
}

void tampilkanAntrean() {
    if (jumlahAntrean == 0) { cout << "Antrean kosong.\n"; return; }
    cout << "\n========== ANTREAN (DEPAN KE BELAKANG) ==========\n";
    for (int i = 0; i < jumlahAntrean; i++) {
        int id = antrean[(depan + i) % KAPASITAS];
        Pesanan* p = cariPesananId(id);
        cout << (i + 1) << ". ID " << id << " | " << p->namaPelanggan
             << " | " << p->namaDokumen << '\n';
    }
}

void tampilkanRiwayat() {
    if (top == -1) { cout << "Riwayat penyelesaian kosong.\n"; return; }
    cout << "\n========== RIWAYAT (TERBARU KE TERLAMA) ==========\n";
    for (int i = top; i >= 0; i--) {
        Pesanan* p = cariPesananId(riwayat[i]);
        cout << (top - i + 1) << ". ID " << p->id << " | " << p->namaPelanggan
             << " | Rp" << p->totalHarga << '\n';
    }
}

void undoPenyelesaian() {
    if (top == -1) { cout << "Tidak ada penyelesaian yang dapat di-undo.\n"; return; }
    // Cek queue dulu agar pop/status tidak berubah jika queue penuh (BR10).
    if (jumlahAntrean == KAPASITAS) { cout << "Gagal: antrean penuh. Data tidak berubah.\n"; return; }
    int id = ambilRiwayat();
    Pesanan* p = cariPesananId(id);
    tambahAntrean(id);                   // Masuk ke belakang antrean (BR07).
    strcpy(p->status, "QUEUED");
    cout << "Undo berhasil. ID " << id << " kembali ke belakang antrean.\n";
}

void tukarPesanan(Pesanan* a, Pesanan* b) {
    // Menukar isi node, bukan pointer next. ID tetap melekat pada seluruh data pesanan.
    int id = a->id; a->id = b->id; b->id = id;
    char teks[100];
    strcpy(teks, a->namaPelanggan); strcpy(a->namaPelanggan, b->namaPelanggan); strcpy(b->namaPelanggan, teks);
    strcpy(teks, a->namaDokumen); strcpy(a->namaDokumen, b->namaDokumen); strcpy(b->namaDokumen, teks);
    int angka = a->jumlahHalaman; a->jumlahHalaman = b->jumlahHalaman; b->jumlahHalaman = angka;
    angka = a->jumlahSalinan; a->jumlahSalinan = b->jumlahSalinan; b->jumlahSalinan = angka;
    long long harga = a->totalHarga; a->totalHarga = b->totalHarga; b->totalHarga = harga;
    char status[10]; strcpy(status, a->status); strcpy(a->status, b->status); strcpy(b->status, status);
}

void bubbleSortHalaman() {
    // Bubble Sort linked list: O(n^2) waktu, O(1) auxiliary space.
    if (head == NULL || head->next == NULL) { cout << "Data belum cukup untuk diurutkan.\n"; return; }
    bool ditukar;
    Pesanan* batas = NULL;
    do {
        ditukar = false;
        Pesanan* p = head;
        while (p->next != batas) {
            if (p->jumlahHalaman > p->next->jumlahHalaman) {
                tukarPesanan(p, p->next);
                ditukar = true;
            }
            p = p->next;
        }
        batas = p;
    } while (ditukar);
    cout << "Data linked list berhasil diurutkan berdasarkan jumlah halaman (ascending).\n";
}

void selectionSortHarga() {
    if (head == NULL || head->next == NULL) { cout << "Data belum cukup untuk diurutkan.\n"; return; }
    for (Pesanan* awal = head; awal != NULL; awal = awal->next) {
        Pesanan* minimum = awal;
        for (Pesanan* p = awal->next; p != NULL; p = p->next)
            if (p->totalHarga < minimum->totalHarga) minimum = p;
        if (minimum != awal) tukarPesanan(awal, minimum);
    }
    cout << "Data linked list berhasil diurutkan berdasarkan total harga (ascending).\n";
}

// Traversal rekursif 1: O(n) waktu dan O(n) call-stack space.
long long totalLembarSelesai(Pesanan* p) {
    if (p == NULL) return 0;
    long long lembar = (strcmp(p->status, "COMPLETED") == 0)
        ? static_cast<long long>(p->jumlahHalaman) * p->jumlahSalinan : 0;
    return lembar + totalLembarSelesai(p->next);
}

// Traversal rekursif 2: O(n) waktu dan O(n) call-stack space.
long long totalPendapatan(Pesanan* p) {
    if (p == NULL) return 0;
    long long pendapatan = (strcmp(p->status, "COMPLETED") == 0) ? p->totalHarga : 0;
    return pendapatan + totalPendapatan(p->next);
}

void hapusSemuaPesanan() {
    while (head != NULL) {
        Pesanan* sementara = head;
        head = head->next;
        delete sementara;
    }
}

void tampilkanPilihan() {
    cout << "\n============================================\n";
    cout << " PRINTING SERVICE MANAGEMENT SYSTEM\n";
    cout << "============================================\n";
    cout << " 1. Tambah pesanan cetak\n";
    cout << " 2. Tampilkan semua pesanan cetak\n";
    cout << " 3. Ubah pesanan cetak\n";
    cout << " 4. Hapus pesanan cetak\n";
    cout << " 5. Cari pesanan cetak berdasarkan ID\n";
    cout << " 6. Masukkan pesanan cetak ke antrean\n";
    cout << " 7. Proses pesanan cetak berikutnya hingga selesai\n";
    cout << " 8. Tampilkan antrean pesanan cetak\n";
    cout << " 9. Tampilkan riwayat penyelesaian (terbaru dahulu)\n";
    cout << "10. Batalkan penyelesaian terakhir dan antrekan ulang\n";
    cout << "11. Urutkan berdasarkan jumlah halaman (Bubble Sort)\n";
    cout << "12. Urutkan berdasarkan biaya cetak (Selection Sort)\n";
    cout << "13. Hitung total lembar yang telah dicetak\n";
    cout << "14. Hitung total pendapatan percetakan dari pesanan selesai\n";
    cout << " 0. Keluar\n";
}

int main() {
    int pilihan;
    do {
        tampilkanPilihan();
        pilihan = bacaMenu();
        switch (pilihan) {
            case 1: tambahPesanan(); break;
            case 2: tampilkanSemuaPesanan(); break;
            case 3: ubahPesanan(); break;
            case 4: hapusPesanan(); break;
            case 5: cariPesanan(); break;
            case 6: masukkanAntrean(); break;
            case 7: prosesPesanan(); break;
            case 8: tampilkanAntrean(); break;
            case 9: tampilkanRiwayat(); break;
            case 10: undoPenyelesaian(); break;
            case 11: bubbleSortHalaman(); break;
            case 12: selectionSortHarga(); break;
            case 13: cout << "Total lembar selesai dicetak: " << totalLembarSelesai(head) << '\n'; break;
            case 14: cout << "Total pendapatan dari pesanan selesai: Rp" << totalPendapatan(head) << '\n'; break;
            case 0: cout << "Terima kasih. Program selesai.\n"; break;
            default: cout << "Menu tidak tersedia. Silakan pilih 0 sampai 14.\n";
        }
    } while (pilihan != 0);

    hapusSemuaPesanan();
    return 0;
}
