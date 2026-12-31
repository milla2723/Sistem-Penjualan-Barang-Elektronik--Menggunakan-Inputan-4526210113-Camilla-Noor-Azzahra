
# SI Penjualan Barang Elektronik (Dengan Inputan)

Tugas Besar Praktikum Algoritma dan Pemrograman, membuat aplikasi konsol berbasis C++ **SI Penjualan Barang Elektronik** (Nomor Soal: 31) sebagai hasil akhir penerapan seluruh materi praktikum sebelumnya dengan menggunakan proses inputan pada programnya.

## Materi
* Selection/Seleksi
* Repetition/Pengulangan
* Array
* Function
* String/File
* Selection Sort - Descending

## Fitur
* **Input Pembelian**: Mencatat nama pembeli dan daftar barang elektronik (maksimal `CL_MAKS = 50` jenis barang), mengubah nama barang menjadi huruf kapital otomatis, menghitung subtotal per barang, serta mereset data pembayaran sebelumnya.
* **Tampil Data Pembelian**: Menampilkan rekap data barang yang telah diinput dalam bentuk tabel (No, Nama, Harga, Quantity, Jumlah).
* **Urutkan Harga (Besar ke Kecil)**: Mengurutkan daftar barang secara menurun (*descending*) berdasarkan harga satuan tertinggi menggunakan metode Selection Sort.
* **Pembayaran & Kode Promo**: Menghitung total belanja, memvalidasi kode promo `ELEKTRONIK` (potongan penuh atau sebagian), mencegah total bayar bernilai negatif, menghitung kembalian, serta otomatis mencetak struk jika pembayaran mencukupi.
* **Cetak Struk (TXT)**: Menyimpan rekap transaksi lengkap ke dalam file teks `struk.txt`.

## Penjelasan Kode

### 1. Deklarasi Header & Variabel Global
* **Library**: Program menggunakan `<iostream>` untuk input/output standar, `<fstream>` untuk penyimpanan file teks, `<string.h>` untuk manipulasi string (`strlen`, `strcpy`, `strcmp`, `strstr`), serta `<ctype.h>` untuk konversi karakter (`toupper`).
* **Konstanta & Array Paralel**: Menggunakan `CL_MAKS = 50` sebagai batas maksimal jenis barang dengan array paralel `CL_namaBarang`, `CL_hargaBarang`, `CL_jumlahBeli`, dan `CL_subtotal` agar setiap atribut barang terhubung pada indeks yang sama.
* **Variabel Transaksi**: `CL_N` digunakan sebagai pencacah jumlah jenis barang, diikuti variabel global `CL_namaPembeli`, `CL_totalBelanja`, `CL_potongan`, `CL_totalBayar`, `CL_uangBayar`, dan `CL_kembalian` agar seluruh fungsi dapat saling berbagi data.

### 2. Fungsi Utama (`main()`)
* Menjalankan menu utama secara berulang menggunakan perulangan `do-while` hingga pengguna memilih angka `0` (Keluar).
* Menggunakan percabangan `switch (CL_pilihMenu)` untuk mengarahkan pilihan menu 1–5 ke fungsi terkait serta menangani pilihan menu yang tidak valid pada blok `default`.

### 3. Fungsi `CL_inputPembelian()`
* Menerima input nama pembeli (`CL_namaPembeli`) dan jumlah jenis barang (`CL_N`).
* Memvalidasi agar `CL_N > 0 && CL_N <= CL_MAKS`. Jika valid, program melakukan perulangan `for` untuk menginput nama barang, harga satuan, dan jumlah beli (`quantity`).
* Setiap karakter pada nama barang diubah menjadi huruf kapital menggunakan `strlen()` dan `toupper()`.
* Menghitung `CL_subtotal[CL_i] = CL_hargaBarang[CL_i] * CL_jumlahBeli[CL_i]`, lalu mereset `CL_potongan`, `CL_totalBayar`, `CL_uangBayar`, dan `CL_kembalian` menjadi `0` agar transaksi baru tetap bersih.

### 4. Fungsi `CL_tampilData()`
* Mengecek apakah data sudah tersedia (`CL_N == 0`). Jika sudah, program menampilkan nama pembeli diikuti tabel rapi berisi nomor, nama barang, harga satuan, *quantity*, dan subtotal dengan perulangan `for`.

### 5. Fungsi `CL_urutkanDescending()`
* Mengecek apakah jumlah barang lebih dari 1 (`CL_N > 1`).
* Mengurutkan data secara menurun (*descending*) berdasarkan harga satuan tertinggi menggunakan algoritma **Selection Sort**.
* Saat elemen dengan harga lebih besar ditemukan, program menukar elemen pada seluruh array paralel (`CL_hargaBarang`, `CL_jumlahBeli`, `CL_subtotal`, dan `CL_namaBarang` memakai `strcpy()`) agar data tiap barang tetap sinkron.

### 6. Fungsi `CL_hitungTotal()`
* Mereset `CL_totalBelanja = 0`, lalu menjumlahkan seluruh elemen `CL_subtotal[CL_i]` menggunakan perulangan `for`.

### 7. Fungsi `CL_prosesPembayaran()`
* Memanggil `CL_hitungTotal()` untuk memperbarui total belanja.
* Menanyakan penggunaan kode promo (`Y/T`). Jika pengguna memilih `Y` atau `y`, kode promo disalin dengan `strcpy()` dan diubah menjadi huruf kapital dengan `toupper()`.
* Memvalidasi kode terhadap kata kunci `ELEKTRONIK` menggunakan `strstr()` (potongan **Rp100.000** jika cocok sebagian dan tidak kosong) dan `strcmp()` (potongan **Rp250.000** jika cocok penuh).
* Menghitung `CL_totalBayar = CL_totalBelanja - CL_potongan` dengan validasi agar nilainya tidak negatif (`< 0` diubah menjadi `0`).
* Menerima input `CL_uangBayar`. Jika uang mencukupi (`>= CL_totalBayar`), program menghitung `CL_kembalian`, menampilkan ucapan terima kasih, dan otomatis memanggil `CL_cetakStruk()`.

### 8. Fungsi `CL_cetakStruk()`
* Mengecek ketersediaan transaksi (`CL_N == 0`).
* Membuka file teks `struk.txt` menggunakan `ofstream`, menulis *header* struk, nama pembeli, tabel rincian barang dengan perulangan `for`, rincian pembayaran (total belanja, potongan, total bayar, uang bayar, kembalian), serta penutup struk, lalu menutup aliran file dengan `.close()`.

## Run Project

**Membuat File Compile**
```bash
g++ PenjualanBrgElek.cpp -o PenjualanBrgElek.exe

```

**Run Hasil Compile**

```bash
PenjualanBrgElek

```

**Lihat Hasil Struk Pembayaran**

```bash
type struk.txt

```

```

*(Catatan: Sesuaikan nama file `SistemPenjualanElektronik.cpp` di bagian **Run Project** dengan nama file `.cpp` yang ada di repositori GitHub kamu).*

```
