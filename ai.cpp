#ifndef PROGRAM_H
#define PROGRAM_H

#include <iostream>
#include <cstring>
#include <limits>

using namespace std;

const int KAPASITAS = 100;
const long long HARGA_PER_LEMBAR = 500;

struct Pesanan {
    int id;
    char namaPelanggan[100];
    char namaDokumen[100];
    int jumlahHalaman;
    int jumlahSalinan;
    long long totalHarga;
    char status[10];
    Pesanan* next;
};

extern Pesanan* head;
extern int antrean[KAPASITAS];
extern int depan;
extern int belakang;
extern int jumlahAntrean;
extern int riwayat[KAPASITAS];
extern int top;

// Anggota 1: fungsi dasar dan linked list.
void bersihkan();
int bacaAngka(const char* pesan);
int bacaMenu();
void bacaTeks(const char* pesan, char tujuan[], int ukuran);
Pesanan* cariPesananId(int id);
long long hitungTotal(int halaman, int salinan);
void tampilkanPesanan(const Pesanan* p);
void tambahPesanan();
void tampilkanSemuaPesanan();

// Anggota 2: CRUD pesanan.
void ubahPesanan();
void hapusPesanan();
void cariPesanan();

// Anggota 3: queue dan stack.
bool tambahAntrean(int id);
int ambilAntrean();
bool tambahRiwayat(int id);
int ambilRiwayat();
void masukkanAntrean();
void prosesPesanan();
void tampilkanAntrean();
void tampilkanRiwayat();
void undoPenyelesaian();

// Anggota 4: sorting, rekursi, dan program utama.
void tukarPesanan(Pesanan* a, Pesanan* b);
void bubbleSortHalaman();
void selectionSortHarga();
long long totalLembarSelesai(Pesanan* p);
long long totalPendapatan(Pesanan* p);
