# Sistem Manajemen Kota dan Penduduk

Program ini mengimplementasikan manajemen data kota dan penduduk menggunakan linked list murni (tanpa array) dalam bahasa C.

## Struktur Data yang Digunakan

1. **Linked List untuk Kota**:
   - Setiap node kota menyimpan:
     - Nama kota (string)
     - Pointer ke linked list penduduk
     - Pointer ke kota berikutnya
     - Jumlah penduduk

2. **Linked List untuk Penduduk**:
   - Setiap node penduduk menyimpan:
     - Nama penduduk (string)
     - Pointer ke penduduk berikutnya

3. **Struktur Data Utama**:
   ```c
   typedef struct PendudukNode {
       char nama[50];
       struct PendudukNode* next;
   } Penduduk;

   typedef struct KotaNode {
       char nama[50];
       Penduduk* daftarPenduduk;
       struct KotaNode* next;
       int jumlahPenduduk;
   } Kota;

   // Head pointer untuk linked list kota
   Kota* headKota = NULL;
   ```

## Fungsi-fungsi yang Diimplementasikan

1. **Fungsi Wajib**:
   - `tambahKota()`: Menambahkan node kota baru ke linked list
   - `tambahPenduduk()`: Menambahkan penduduk ke linked list kota tertentu
   - `hapusKota()`: Menghapus kota beserta semua penduduknya
   - `tampilkanSemua()`: Menampilkan semua kota dan penduduknya
   - `tampilkanKota()`: Menampilkan penduduk kota tertentu
   - `cariKota()`: Mencari kota dalam linked list

2. **Fungsi Tambahan**:
   - `hapusPenduduk()`: Menghapus penduduk tertentu dari kota
   - `cariPenduduk()`: Mencari penduduk di semua kota
   - `hitungStatistik()`: Menghitung total kota dan penduduk
   - `simpanKeFile()`: Menyimpan data ke file eksternal
   - `muatDariFile()`: Memuat data dari file eksternal
   - `bersihkanMemori()`: Membersihkan seluruh memori yang dialokasikan

## Cara Kompilasi dan Menjalankan

Program ini dapat dikompilasi dengan compiler C standar:

```
gcc -o city_residents_linked city_residents_linked.c
```

Atau menggunakan IDE seperti Dev-C++ atau CodeBlocks untuk mengkompilasi dan menjalankan program.

Setelah kompilasi, jalankan program dengan perintah:

```
./city_residents_linked
```

## Lesson Learned

1. **Operasi Linked List**:
   - Penyisipan node: Menambahkan kota atau penduduk ke akhir linked list memerlukan traversal hingga node terakhir
   - Penghapusan node: Harus memperhatikan kasus khusus untuk node pertama (head)
   - Traversal list: Menggunakan pointer untuk mengakses setiap node secara berurutan

2. **Nested Linked List**:
   - Setiap kota memiliki linked list penduduk sendiri-sendiri (nested linked list)
   - Manajemen memori lebih kompleks karena harus mengelola dua level linked list

3. **Manajemen Memori**:
   - Alokasi memori menggunakan `malloc()` untuk setiap node baru
   - Pembebasan memori dengan `free()` untuk mencegah memory leak
   - Penanganan kasus alokasi gagal untuk meningkatkan kehandalan program

4. **Penanganan Input/Output**:
   - Validasi input pengguna untuk mencegah error
   - Penggunaan `fgets()` dan `strcspn()` untuk membaca input string dengan aman
   - Pesan error yang informatif untuk memudahkan pengguna

5. **Perbedaan dengan Implementasi Array**:
   - Linked list lebih fleksibel karena tidak memiliki batasan ukuran tetap
   - Alokasi memori lebih efisien untuk data yang berubah-ubah ukurannya
   - Traversal linked list lebih lambat dibandingkan akses langsung array
   - Kompleksitas kode lebih tinggi untuk operasi tertentu

## Kendala dan Solusi

1. **Kendala**:
   - Menjaga integritas pointer saat menghapus node (terutama head)
   - Mengelola memori dengan benar untuk mencegah memory leak
   - Menangani nested linked list memerlukan perhatian ekstra

2. **Solusi**:
   - Menggunakan pointer `prev` dan `current` untuk menghapus node dengan benar
   - Membuat fungsi `bersihkanMemori()` untuk memastikan semua memori dibebaskan
   - Penggunaan variabel penghitung `jumlahPenduduk` untuk melacak jumlah penduduk per kota
   - Pemisahan fungsi untuk operasi yang berbeda untuk kode yang lebih terstruktur

## Penyimpanan Data

Program mendukung penyimpanan data ke file eksternal dengan format:
- Baris dengan awalan "K:" untuk data kota
- Baris dengan awalan "P:" untuk data penduduk

Contoh:
```
K:Jakarta
P:Budi
P:Ani
K:Bandung
P:Dedi
```

Data dapat disimpan dan dimuat kembali menggunakan menu yang disediakan. 