#include <iostream>
#include <string>
#include <iomanip> // Untuk merapikan output (setw)
#include <limits>  // Untuk numeric_limits (membersihkan cin buffer)
#include <cctype>  // Untuk tolower (validasi kategori tidak case-sensitive)

using namespace std;

// ==========================================
// 1. DEFINISI STRUKTUR DATA (STRUCT)
// ==========================================
struct Pelanggan {
    string nama;
    string kategori; // "low", "mid", "high"
    double pemakaianHarian[7];
    double totalPemakaian;
    double estimasiBulanan;
    double tagihanAkhir;
};

// Batas maksimal pelanggan
const int MAX_PELANGGAN = 20;

// ==========================================
// 2. DEKLARASI FUNGSI (PROTOTYPE)
// ==========================================
void tambahPelanggan(Pelanggan data[], int &jumlah);
double hitungTotal7Hari(double harian[]);
double hitungTagihanProgresif(double estimasiBulanan);
double hitungDiskon(double tagihanAwal, string kategori);
int cariHariTertinggi(double harian[]);
void tampilkanLaporan(Pelanggan data[], int jumlah);

// ==========================================
// 3. FUNGSI MAIN (PROGRAM UTAMA)
// ==========================================
int main() {
    Pelanggan dataPelanggan[MAX_PELANGGAN];
    int jumlahPelanggan = 0;
    int pilihan;

    do {
        cout << "\n===================================\n";
        cout << "   SISTEM TAGIHAN LISTRIK RUMAH    \n";
        cout << "===================================\n";
        cout << "1. Tambah Data Pelanggan\n";
        cout << "2. Tampilkan Laporan Tagihan\n";
        cout << "3. Keluar\n";
        cout << "Pilih menu (1-3): ";
        
        // Validasi input menu agar tidak infinite loop jika user memasukkan huruf/karakter tidak valid
        if (!(cin >> pilihan)) {
            cout << "Pilihan tidak valid! Masukkan angka antara 1 sampai 3.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        // Bersihkan sisa newline/karakter di baris menu
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1:
                if (jumlahPelanggan < MAX_PELANGGAN) {
                    tambahPelanggan(dataPelanggan, jumlahPelanggan);
                } else {
                    cout << "Maaf, kapasitas maksimal 20 rumah tangga sudah penuh!\n";
                }
                break;
            case 2:
                tampilkanLaporan(dataPelanggan, jumlahPelanggan);
                break;
            case 3:
                cout << "Terima kasih telah menggunakan program ini.\n";
                break;
            default:
                cout << "Pilihan tidak valid! Silakan pilih menu 1, 2, atau 3.\n";
        }
    } while (pilihan != 3);

    return 0;
}

// ==========================================
// 4. IMPLEMENTASI FUNGSI
// ==========================================

// Fungsi untuk menginput data pelanggan baru
void tambahPelanggan(Pelanggan data[], int &jumlah) {
    cout << "\n--- INPUT DATA PELANGGAN BARU ---\n";
    cout << "Nama Pelanggan          : ";
    getline(cin, data[jumlah].nama);
    while (data[jumlah].nama.empty()) {
        cout << "Nama tidak boleh kosong! Masukkan nama: ";
        getline(cin, data[jumlah].nama);
    }

    bool kategoriValid = false;
    while (!kategoriValid) {
        cout << "Kategori (low/mid/high) : ";
        cin >> data[jumlah].kategori;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Ubah input menjadi huruf kecil semua agar tidak sensitif huruf besar/kecil (misal 'Low' atau 'MID')
        for (char &c : data[jumlah].kategori) {
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }

        if (data[jumlah].kategori == "low" || data[jumlah].kategori == "mid" || data[jumlah].kategori == "high") {
            kategoriValid = true;
        } else {
            cout << "Kategori tidak valid! Masukkan 'low', 'mid', atau 'high'.\n";
        }
    }

    cout << "Masukkan pemakaian listrik harian (kWh) selama 7 hari:\n";
    for (int i = 0; i < 7; i++) {
        while (true) {
            cout << "Hari ke-" << (i + 1) << " : ";
            if (cin >> data[jumlah].pemakaianHarian[i]) {
                if (data[jumlah].pemakaianHarian[i] >= 0) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                } else {
                    cout << "Pemakaian tidak boleh bernilai negatif!\n";
                }
            } else {
                cout << "Input tidak valid! Masukkan angka (gunakan titik '.' untuk desimal, bukan koma ',')!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    // Hitung total dan estimasi saat input selesai
    data[jumlah].totalPemakaian = hitungTotal7Hari(data[jumlah].pemakaianHarian);
    
    // Rata-rata harian * 30 hari
    double rataRata = data[jumlah].totalPemakaian / 7.0;
    data[jumlah].estimasiBulanan = rataRata * 30.0;

    // Hitung tagihan
    double tagihanAwal = hitungTagihanProgresif(data[jumlah].estimasiBulanan);
    data[jumlah].tagihanAkhir = hitungDiskon(tagihanAwal, data[jumlah].kategori);

    jumlah++;
    cout << "Data berhasil ditambahkan!\n";
}

// Fungsi menghitung total pemakaian 7 hari
double hitungTotal7Hari(double harian[]) {
    double total = 0;
    for (int i = 0; i < 7; i++) {
        total += harian[i];
    }
    return total;
}

// Fungsi menghitung tarif progresif
double hitungTagihanProgresif(double estimasiBulanan) {
    double tagihan = 0;
    double sisa = estimasiBulanan;

    // Tarif > 200 kWh (Rp 2.000/kWh)
    if (sisa > 200) {
        tagihan += (sisa - 200) * 2000;
        sisa = 200; // Sisa dikurangi 200, lanjut ke blok berikutnya
    }
    
    // Tarif 101 - 200 kWh (Rp 1.500/kWh)
    if (sisa > 100) {
        tagihan += (sisa - 100) * 1500;
        sisa = 100; // Sisa dikurangi 100, lanjut ke blok berikutnya
    }
    
    // Tarif 0 - 100 kWh (Rp 1.000/kWh)
    if (sisa > 0) {
        tagihan += sisa * 1000;
    }

    return tagihan;
}

// Fungsi menghitung diskon berdasarkan kategori
double hitungDiskon(double tagihanAwal, string kategori) {
    double diskonPersen = 0;

    if (kategori == "low") {
        diskonPersen = 0.20; // 20%
    } else if (kategori == "mid") {
        diskonPersen = 0.10; // 10%
    } else if (kategori == "high") {
        diskonPersen = 0.00; // 0%
    }

    double nominalDiskon = tagihanAwal * diskonPersen;
    return tagihanAwal - nominalDiskon;
}

// Fungsi mencari hari dengan pemakaian tertinggi
int cariHariTertinggi(double harian[]) {
    int indeksMaks = 0; // Asumsi awal hari ke-1 (indeks 0) adalah yang tertinggi
    for (int i = 1; i < 7; i++) {
        if (harian[i] > harian[indeksMaks]) {
            indeksMaks = i;
        }
    }
    return indeksMaks + 1; // Kembalikan 1-7 (karena indeks array 0-6)
}

// Fungsi menampilkan laporan
void tampilkanLaporan(Pelanggan data[], int jumlah) {
    if (jumlah == 0) {
        cout << "\nBelum ada data pelanggan yang dimasukkan.\n";
        return;
    }

    cout << "\n================================================================================================\n";
    cout << "                                    LAPORAN TAGIHAN LISTRIK                                      \n";
    cout << "================================================================================================\n";
    cout << left << setw(18) << "Nama" 
         << setw(12) << "Kategori" 
         << setw(16) << "Total 7 Hari" 
         << setw(16) << "Est. Bulanan" 
         << setw(16) << "Hari Tertinggi" 
         << setw(18) << "Tagihan Akhir" << endl;
    cout << "------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < jumlah; i++) {
        string strHari = "Hari ke-" + to_string(cariHariTertinggi(data[i].pemakaianHarian));
        cout << left << setw(18) << data[i].nama 
             << setw(12) << data[i].kategori 
             << setw(16) << fixed << setprecision(1) << data[i].totalPemakaian 
             << setw(16) << fixed << setprecision(1) << data[i].estimasiBulanan 
             << setw(16) << strHari 
             << "Rp " << setw(15) << fixed << setprecision(2) << data[i].tagihanAkhir << endl;
    }
    cout << "================================================================================================\n";
}