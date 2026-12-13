# Laporan Analisis Kompleksitas (Big O)

**Final Project ATP 2026 — Topik 05: Printing Service Management System**

| Keterangan | Isi |
|---|---|
| Bahasa | C++ (console) |
| Struktur data | Singly linked list, queue circular array, stack array |
| Algoritma | Bubble Sort, Selection Sort, rekursi |
| Penanggung jawab laporan | Orang 4 (sorting, main/menu, validasi input, laporan Big O) |

Laporan ini menganalisis **time complexity** dan **auxiliary space complexity** untuk lima fungsi yang diminta pada spesifikasi:

1. `cariNodeById` — search pada linked list
2. `push` — stack
3. `enqueue` — queue
4. `bubbleSortJumlahHalaman` — Bubble Sort
5. `hitungTotalLembarRekursif` — fungsi rekursif

Bagian akhir laporan juga memuat analisis fungsi-fungsi yang menjadi tanggung jawab Orang 4, yaitu `tukarData`, `selectionSortTotalHarga`, `tampilkanMenu`, `bacaAngka`, `bacaTeks`, `bersihkanBuffer`, dan `main`.

---

## 1. Notasi dan Asumsi

- `n` = jumlah node pada linked list, jumlah elemen queue, atau jumlah elemen stack (sesuai konteks fungsi).
- `L` = panjang teks input pada fungsi validasi.
- **Time complexity** dihitung dari jumlah operasi dominan sebagai fungsi dari ukuran input.
- **Auxiliary space complexity** hanya menghitung memori tambahan yang dipakai algoritma, **tidak termasuk** memori untuk struktur data utama (linked list, array queue, dan array stack).
- Untuk `tukarData`, penyalinan `string` dianggap berukuran konstan (nama pelanggan dan nama dokumen memiliki panjang terbatas). Jika panjang string ikut dihitung sebagai variabel, kompleksitasnya menjadi `O(L)`.

---

## 2. Ringkasan Lima Fungsi Wajib

| No | Fungsi | Time complexity (worst) | Time complexity (best) | Auxiliary space | Keterangan |
|---|---|---|---|---|---|
| 1 | `cariNodeById` | `O(n)` | `O(1)` | `O(1)` | Menelusuri linked list sampai ID ditemukan |
| 2 | `push` | `O(1)` | `O(1)` | `O(1)` | Langsung menulis ke indeks `atas` |
| 3 | `enqueue` | `O(1)` | `O(1)` | `O(1)` | Langsung menulis ke indeks `belakang` (circular array) |
| 4 | `bubbleSortJumlahHalaman` | `O(n²)` | `O(n)` | `O(1)` | Best case jika data sudah terurut |
| 5 | `hitungTotalLembarRekursif` | `O(n)` | `O(n)` | `O(n)` | Auxiliary space berasal dari call stack rekursi |

---

## 3. Analisis Rinci Lima Fungsi Wajib

### 3.1 `cariNodeById` — Search pada Linked List

```cpp
PesananCetak* cariNodeById(int id) {
    PesananCetak* p = kepala;
    while (p != nullptr) {
        if (p->id == id) return p;
        p = p->next;
    }
    return nullptr;
}
```

**Time complexity**

- Best case: `O(1)` jika ID yang dicari berada di node pertama.
- Worst case: `O(n)` jika ID berada di node terakhir atau tidak ditemukan, karena seluruh node harus dikunjungi satu per satu.
- Average case: `O(n)`, karena rata-rata menelusuri sekitar `n/2` node.

**Auxiliary space complexity**

- `O(1)`, hanya memakai satu pointer bantu `p`.

---

### 3.2 `push` — Stack Berbasis Array

```cpp
void push(int id) {
    atas++;
    tumpukan[atas] = id;
}
```

**Time complexity**

- `O(1)` pada semua kasus, karena penambahan elemen langsung dilakukan pada indeks `atas + 1` tanpa perulangan.

**Auxiliary space complexity**

- `O(1)`, tidak ada struktur data tambahan. Array `tumpukan` adalah struktur data utama, bukan auxiliary space.

**Catatan:** pemanggil harus memastikan stack belum penuh (`tumpukanPenuh()`), sesuai BR10.

---

### 3.3 `enqueue` — Queue Circular Array

```cpp
void enqueue(int id) {
    antrean[belakang] = id;
    belakang = (belakang + 1) % KAPASITAS;
    jumlahAntrean++;
}
```

**Time complexity**

- `O(1)` pada semua kasus, karena operasi hanya menulis satu elemen dan menghitung indeks berikutnya dengan modulo.

**Auxiliary space complexity**

- `O(1)`, tidak ada memori tambahan.

**Catatan:** operasi modulo `% KAPASITAS` membuat queue berputar (circular) sehingga ruang kosong di depan dapat dipakai kembali.

---

### 3.4 `bubbleSortJumlahHalaman` — Bubble Sort pada Linked List

```cpp
void bubbleSortJumlahHalaman() {
    // ...
    bool ditukar;
    PesananCetak* batas = nullptr;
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
        batas = p;
    } while (ditukar);
}
```

**Time complexity**

- **Worst case: `O(n²)`** — data terurut terbalik. Setiap pass melakukan sekitar `n` perbandingan, dan terjadi sekitar `n` pass. Jumlah perbandingan maksimum:

  \[
  (n-1) + (n-2) + \dots + 1 = \frac{n(n-1)}{2} = O(n^2)
  \]

- **Average case: `O(n²)`** — jumlah perbandingan dan pertukaran tetap berorde kuadratik.
- **Best case: `O(n)`** — data sudah terurut. Pass pertama tidak menemukan pertukaran, sehingga flag `ditukar` bernilai `false` dan perulangan langsung berhenti setelah satu pass.

**Auxiliary space complexity**

- `O(1)`, hanya memakai pointer bantu `p`, `batas`, dan variabel `ditukar`. Pertukaran dilakukan langsung pada node (in-place).

**Catatan:**

- Pointer `next` tidak ditukar; yang ditukar adalah isi data node. ID ikut berpindah bersama datanya agar pasangan ID–data tetap konsisten.
- Queue dan stack hanya menyimpan ID dan tidak disentuh oleh sorting, sehingga urutan ID di dalamnya tidak berubah (BR08).
- Pemanggilan `tampilSemuaPesanan()` di akhir fungsi berbiaya `O(n)`, tetapi tidak mengubah kelas kompleksitas karena pada worst case sudah didominasi `O(n²)`.

---

### 3.5 `hitungTotalLembarRekursif` — Rekursi pada Linked List

```cpp
long long hitungTotalLembarRekursif(PesananCetak* node) {
    if (node == nullptr) return 0;               // base case, BR12
    long long lembar = 0;
    if (node->status == "COMPLETED") {
        lembar = (long long)node->jumlahHalaman * node->jumlahCopy;
    }
    return lembar + hitungTotalLembarRekursif(node->next);
}
```

**Time complexity**

Relasi rekurens:

\[
T(n) = T(n-1) + O(1), \qquad T(0) = O(1)
\]

Setiap pemanggilan memproses satu node dan memanggil rekursi untuk node berikutnya. Dengan demikian:

\[
T(n) = O(n)
\]

- Best case = worst case = `O(n)`, karena seluruh node tetap harus dikunjungi untuk menjumlahkan total lembar.
- Jika linked list kosong, fungsi langsung mengembalikan `0` (BR12).

**Auxiliary space complexity**

- `O(n)`, karena setiap pemanggilan rekursif menambah satu frame pada call stack. Kedalaman rekursi maksimum sama dengan jumlah node `n`.

**Catatan:** `hitungTotalPendapatanRekursif` memiliki pola yang sama, sehingga time complexity `O(n)` dan auxiliary space `O(n)`.

---

## 4. Analisis Fungsi Bagian Orang 4

### 4.1 `tukarData`

```cpp
void tukarData(PesananCetak* a, PesananCetak* b) {
    int tmpId = a->id; a->id = b->id; b->id = tmpId;
    string tmpNama = a->namaPelanggan;
    // ... menukar seluruh field data ...
}
```

| Aspek | Kompleksitas |
|---|---|
| Time | `O(1)` — jumlah field yang ditukar tetap |
| Auxiliary space | `O(1)` — hanya variabel temporary |

Jika panjang string diperlakukan sebagai variabel `L`, penyalinan string membuat time dan auxiliary space menjadi `O(L)`. Dalam analisis sorting, panjang field dianggap konstan sehingga `tukarData` dihitung `O(1)`.

**Alasan ID ikut ditukar:** linked list menyimpan pasangan ID–data. Jika hanya data yang ditukar tanpa ID, maka ID tertentu bisa menunjuk ke data pesanan lain. Dengan menukar ID bersama datanya, setiap ID tetap terhubung ke data yang benar. Queue dan stack hanya menyimpan ID, sehingga urutannya tidak berubah (BR08).

Hal ini tidak melanggar BR01: pengguna tetap tidak dapat mengubah nilai ID, dan sorting tidak membuat ID baru atau ID duplikat. Sorting hanya memindahkan pasangan ID–data ke posisi lain pada linked list.

---

### 4.2 `selectionSortTotalHarga`

| Kasus | Time complexity |
|---|---|
| Best | `O(n²)` |
| Average | `O(n²)` |
| Worst | `O(n²)` |
| Auxiliary space | `O(1)` |

Selection Sort selalu mencari nilai minimum pada bagian yang belum terurut. Jumlah perbandingan:

\[
(n-1) + (n-2) + \dots + 1 = \frac{n(n-1)}{2} = \Theta(n^2)
\]

Berbeda dari Bubble Sort, Selection Sort **tidak memiliki best case `O(n)`**, karena proses pencarian minimum tetap berjalan walaupun data sudah terurut. Jumlah pertukaran paling banyak `n-1`, tetapi perbandingan tetap kuadratik. Algoritma berjalan in-place sehingga auxiliary space `O(1)`.

---

### 4.3 `tampilkanMenu`

Menu memiliki jumlah baris tetap (tidak bergantung pada `n`), sehingga:

- Time complexity: `O(1)`
- Auxiliary space: `O(1)`

---

### 4.4 `bacaAngka`

```cpp
int bacaAngka(const string& prompt, bool bolehNol) {
    // getline -> trim spasi -> validasi digit -> stoll -> cek rentang int
}
```

Untuk satu percobaan input dengan panjang `L`:

- `getline` membaca input: `O(L)`
- `find_first_not_of`, `find_last_not_of`, dan `substr`: `O(L)`
- Validasi setiap karakter: `O(L)`
- `stoll`: `O(L)`

Total time complexity per percobaan: `O(L)`. Auxiliary space: `O(L)` untuk string input sementara.

Jika input tidak valid, fungsi mengulang. Dalam kasus terburuk dengan `k` percobaan salah, total waktu menjadi `O(k · L)`. Program tidak dapat menentukan batas atas `k` karena bergantung pada perilaku pengguna, tetapi setiap iterasi tetap `O(L)`.

**Validasi yang ditangani:**

- Input kosong atau hanya spasi → ditolak.
- Huruf, simbol, dan bilangan desimal → ditolak.
- Bilangan negatif → ditolak (BR11).
- Bilangan nol → hanya diterima jika `bolehNol = true` (untuk pilihan menu).
- Bilangan lebih dari 6 digit (`> 999999`) → ditolak. Batas ini menjaga agar
  `jumlahHalaman × jumlahCopy × Rp500` tidak mengalami overflow saat dihitung
  sebagai `long long`.

---

### 4.5 `bacaTeks`

- Time complexity: `O(L)` per percobaan.
- Auxiliary space: `O(L)` untuk string input sementara.
- Teks kosong atau hanya berisi spasi ditolak; spasi di awal/akhir dibuang agar data rapi.

---

### 4.6 `bersihkanBuffer`

```cpp
void bersihkanBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
```

- Time complexity: `O(L)`, dengan `L` = banyak karakter yang dibuang sampai newline.
- Auxiliary space: `O(1)`.

Fungsi ini hanya diperlukan setelah ekstraksi terformat (`cin >> ...`). Program ini seluruhnya memakai `getline`, sehingga `bersihkanBuffer()` **tidak dipanggil di awal `main`**. Pemanggilan `cin.ignore()` pada buffer kosong akan memblokir program sampai pengguna menekan Enter, sehingga menu tidak langsung tampil.

---

### 4.7 `main`

`main` menjalankan perulangan menu sebanyak `m` iterasi sampai pengguna memilih `0`.

- Time complexity: `O(m)` untuk seluruh perulangan menu, **belum termasuk** biaya operasi yang dipilih. Jika operasi ke-`i` berbiaya `T_i`, totalnya:

  \[
  O\left(m + \sum_{i=1}^{m} T_i\right)
  \]

- Auxiliary space: `O(1)` untuk variabel menu dan `pilihan`.
- Pembersihan linked list di akhir program berjalan `O(n)` dan membebaskan seluruh node.

---

## 5. Koreksi yang Dilakukan pada Bagian Orang 4

1. **`bersihkanBuffer()` di awal `main` dihapus.** Sebelumnya fungsi ini dipanggil saat buffer kosong sehingga program seolah menunggu input sebelum menampilkan menu. Sekarang menu langsung tampil.
2. **`bersihkanBuffer()` diperbaiki** menggunakan `numeric_limits<streamsize>::max()` agar tidak ada sisa karakter yang tertinggal, bukan angka tetap `10000`.
3. **`bacaAngka()` diperbaiki:**
   - Spasi/tab di awal dan akhir input dibuang.
   - Validasi digit dilakukan sebelum konversi.
   - Batas maksimal 6 digit (`999999`) dipertahankan agar perhitungan total
     harga tidak overflow.
   - Konversi memakai `stoll` dengan `try/catch` untuk menangani input yang
     terlalu besar.
4. **`bacaTeks()` diperbaiki:** spasi di awal/akhir dibuang dan input yang hanya berisi spasi tetap ditolak.
5. **`bubbleSortJumlahHalaman()` dioptimalkan:** ditambahkan pointer `batas` agar area yang sudah terurut tidak diperiksa ulang. Best case menjadi `O(n)`, worst/average tetap `O(n²)`.
6. **Komentar Big O dikoreksi:** sebelumnya Bubble Sort hanya ditulis `O(n²)`; sekarang dibedakan best, average, dan worst case.
7. **Laporan Big O lengkap dibuat** di file `LAPORAN_BIG_O.md`, mencakup lima fungsi wajib dan fungsi tambahan bagian Orang 4.

---

## 6. Kesimpulan

| Fungsi | Time (worst) | Time (best) | Auxiliary space |
|---|---|---|---|
| `cariNodeById` | `O(n)` | `O(1)` | `O(1)` |
| `push` | `O(1)` | `O(1)` | `O(1)` |
| `enqueue` | `O(1)` | `O(1)` | `O(1)` |
| `bubbleSortJumlahHalaman` | `O(n²)` | `O(n)` | `O(1)` |
| `hitungTotalLembarRekursif` | `O(n)` | `O(n)` | `O(n)` |
| `tukarData` | `O(1)` | `O(1)` | `O(1)` |
| `selectionSortTotalHarga` | `O(n²)` | `O(n²)` | `O(1)` |
| `bacaAngka` / `bacaTeks` | `O(L)` per input | `O(L)` | `O(L)` |
| `main` | `O(m)` iterasi menu | `O(m)` | `O(1)` |

Semua struktur data utama diimplementasikan mandiri tanpa `std::stack`, `std::queue`, `std::vector`, `std::list`, atau `std::sort`. Sorting dilakukan secara in-place pada linked list dan tidak mengubah urutan ID pada queue maupun stack (BR08).
