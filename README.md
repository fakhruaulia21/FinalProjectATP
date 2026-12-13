# 🖨️ Printing Service Management System

Aplikasi berbasis console yang dikembangkan menggunakan **C++** untuk mengelola pesanan jasa percetakan, antrean pencetakan, riwayat penyelesaian pesanan, dan laporan pendapatan.

Proyek ini dikembangkan sebagai bagian dari **Final Project Algoritma dan Pemrograman (ATP) 2026**.

## 📌 Gambaran Umum Proyek

Printing Service Management System merupakan aplikasi yang dirancang untuk membantu usaha percetakan dalam mengelola pesanan pelanggan secara efisien.

Sistem ini menyediakan berbagai fitur, mulai dari pengelolaan data pesanan, pemrosesan antrean pencetakan, pencatatan riwayat pesanan yang telah diselesaikan, hingga pembuatan laporan.

Setiap pesanan percetakan memiliki informasi berupa data pelanggan, nama dokumen, jumlah halaman, jumlah salinan, total harga, dan status pesanan.

## ✨ Fitur Utama

### 1. Manajemen Pesanan (Linked List)

- Menambahkan pesanan percetakan baru.
- Menampilkan seluruh data pesanan.
- Mengubah pesanan dengan status `PENDING`.
- Menghapus pesanan dengan status `PENDING`.
- Mencari pesanan berdasarkan Print ID.

### 2. Manajemen Antrean (Queue)

- Memasukkan pesanan berstatus `PENDING` ke dalam antrean.
- Memproses pesanan berikutnya menggunakan prinsip FIFO (First In, First Out).
- Menampilkan seluruh pesanan dalam antrean.

### 3. Riwayat Penyelesaian (Stack)

- Menampilkan riwayat pesanan yang telah selesai.
- Menampilkan pesanan terbaru terlebih dahulu menggunakan prinsip LIFO (Last In, First Out).
- Membatalkan penyelesaian pesanan terakhir dan memasukkannya kembali ke antrean.

### 4. Algoritma Pengurutan (Sorting)

- **Bubble Sort:** Mengurutkan pesanan berdasarkan jumlah halaman secara ascending (menaik).
- **Selection Sort:** Mengurutkan pesanan berdasarkan total harga secara ascending (menaik).

### 5. Laporan Rekursif (Recursion)

- Menghitung total lembar yang telah dicetak.
- Menghitung total pendapatan percetakan dari seluruh pesanan yang telah selesai.

## 📊 Struktur Data

Setiap pesanan percetakan memiliki atribut sebagai berikut:

| Atribut | Deskripsi |
|---|---|
| Print ID | Identitas unik setiap pesanan |
| Customer Name | Nama pelanggan |
| Document Name | Nama dokumen yang dicetak |
| Number of Pages | Jumlah halaman setiap salinan |
| Number of Copies | Jumlah salinan yang dipesan |
| Total Price | Total biaya pencetakan |
| Status | Status pesanan |

### Perhitungan Harga

Sistem menggunakan rumus berikut untuk menghitung biaya pencetakan:

- **Total Lembar** = Jumlah Halaman × Jumlah Salinan
- **Total Harga** = Total Lembar × Rp500

## 🔄 Alur Status Pesanan

Setiap pesanan mengikuti alur status berikut:

```text
PENDING
   |
   v
 ENQUEUE
   |
   v
 QUEUED
   |
   v
 PROCESS
   |
   v
COMPLETED
   |
   v
  UNDO
   |
   v
 QUEUED
```

**Keterangan Status:**

- `PENDING`: Pesanan baru dibuat dan belum dimasukkan ke dalam antrean.
- `QUEUED`: Pesanan sedang menunggu untuk diproses.
- `COMPLETED`: Pesanan telah berhasil diproses.

Fitur Undo berfungsi untuk memasukkan kembali pesanan terakhir yang telah selesai ke dalam antrean, bukan mengembalikan seluruh kondisi program sebelumnya.

## 🚀 Cara Menjalankan Program

Berkas sumber utama proyek adalah `finalProject.cpp`.

```bash
g++ -std=c++17 -Wall -Wextra -o printingSystem finalProject.cpp
./printingSystem
```

Pada Windows (MinGW/MSYS2), jalankan `printingSystem.exe`.

## 🛠️ Teknologi dan Konsep yang Digunakan

- **Bahasa Pemrograman:** C++
- **Antarmuka:** Console-based application
- **Struktur Data:**
  - Singly Linked List
  - Queue (berbasis array)
  - Stack (berbasis array)
- **Algoritma:**
  - Bubble Sort
  - Selection Sort
  - Recursion

Seluruh struktur data diimplementasikan secara mandiri tanpa menggunakan container STL seperti `std::stack`, `std::queue`, `std::vector`, `std::list`, maupun fungsi `std::sort`.

## ⚙️ Aturan Sistem (Business Rules)

- Setiap Print ID harus unik dan tidak dapat diubah.
- Setiap pesanan baru secara otomatis memiliki status `PENDING`.
- Hanya pesanan berstatus `PENDING` yang dapat diubah atau dihapus.
- Hanya pesanan berstatus `PENDING` yang dapat dimasukkan ke dalam antrean.
- Pemrosesan pesanan mengikuti prinsip FIFO.
- Pesanan yang telah selesai diproses akan disimpan ke dalam stack.
- Riwayat penyelesaian ditampilkan menggunakan prinsip LIFO.
- Fitur Undo akan memasukkan kembali pesanan terakhir yang selesai ke dalam antrean.
- Proses sorting tidak boleh mengubah urutan ID pada queue maupun stack.
  - Sorting dilakukan secara in-place dengan menukar seluruh isi data (termasuk ID) antar node. Dengan demikian pasangan ID–data tetap konsisten, pengguna tetap tidak dapat mengubah ID secara manual, dan urutan ID di queue maupun stack tidak berubah.
- Sistem harus menangani input tidak valid, struktur data kosong, dan kapasitas penuh dengan baik.
- Seluruh input numerik harus bernilai positif.

## 📚 Dokumentasi Tambahan

- `LAPORAN_BIG_O.md` — analisis time complexity dan auxiliary space complexity untuk lima fungsi wajib (`cariNodeById`, `push`, `enqueue`, `bubbleSortJumlahHalaman`, `hitungTotalLembarRekursif`) beserta fungsi pendukung lainnya.

---

*Final Project Algoritma dan Pemrograman — Printing Service Management System | ATP 2026*
