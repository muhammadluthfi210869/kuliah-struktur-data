# Sistem Manajemen Kota dan Penduduk dengan ADT

Program ini mengimplementasikan manajemen data kota dan penduduk menggunakan pendekatan Abstract Data Type (ADT) dengan linked list murni (tanpa array) dalam bahasa C.

## Struktur Program

Program ini terdiri dari beberapa file:

1. **ElmtList.h dan ElmtList.c**: Modul dasar dari ADT linked list generik
2. **CityList.h**: Header file untuk ADT kota dan penduduk
3. **CityList.c**: Implementasi dari operasi-operasi ADT kota dan penduduk
4. **main_adt.c**: Program utama yang menggunakan ADT untuk manajemen kota dan penduduk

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

3. **Struktur Data yang Digunakan**:
   ```c
   // Forward declaration
   typedef struct TCityNode *CityAddress;
   typedef struct TResidentNode *ResidentAddress;

   // Resident Node Structure
   typedef struct TResidentNode {
       char name[MAX_NAME_LENGTH];
       ResidentAddress next;
   } ResidentNode;

   // City Node Structure
   typedef struct TCityNode {
       char name[MAX_NAME_LENGTH];
       ResidentAddress residents;
       CityAddress next;
       int residentCount;
   } CityNode;
   ```

## Fungsi-fungsi yang Diimplementasikan

1. **Fungsi Manajemen Kota**:
   - `initializeCityList()`: Menginisialisasi linked list kota
   - `createCity()`: Membuat node kota baru
   - `addCity()`: Menambahkan kota ke linked list
   - `removeCity()`: Menghapus kota beserta semua penduduknya
   - `findCity()`: Mencari kota dalam linked list
   - `displayAllCities()`: Menampilkan semua kota dan penduduknya
   - `displayCity()`: Menampilkan penduduk kota tertentu

2. **Fungsi Manajemen Penduduk**:
   - `createResident()`: Membuat node penduduk baru
   - `addResident()`: Menambahkan penduduk ke kota tertentu
   - `removeResident()`: Menghapus penduduk dari kota
   - `findResident()`: Mencari penduduk di semua kota

3. **Fungsi Tambahan**:
   - `calculateStatistics()`: Menghitung total kota dan penduduk
   - `saveToFile()`: Menyimpan data ke file eksternal
   - `loadFromFile()`: Memuat data dari file eksternal
   - `cleanupMemory()`: Membersihkan seluruh memori yang dialokasikan

## Cara Kompilasi dan Menjalankan

Program ini dapat dikompilasi dengan compiler C standar:

```
gcc -o adt_city_residents CityList.c main_adt.c -I.
```

Atau menggunakan IDE seperti Dev-C++ atau CodeBlocks untuk mengkompilasi dan menjalankan program.

Setelah kompilasi, jalankan program dengan perintah:

```
./adt_city_residents
```

## Lesson Learned dari Implementasi ADT

1. **Prinsip Abstraksi Data**:
   - Pemisahan antara interface (header file) dan implementasi (source file)
   - Penyembunyian detail implementasi dari pengguna (information hiding)
   - Encapsulation dari data dan operasi yang relevan

2. **Keuntungan Pendekatan ADT**:
   - Modularitas: Kode menjadi lebih terstruktur dan mudah dikelola
   - Reusabilitas: Modul ADT dapat digunakan kembali dalam aplikasi lain
   - Pemeliharaan: Perubahan implementasi dapat dilakukan tanpa mempengaruhi kode pengguna

3. **Linked List sebagai Implementasi ADT**:
   - Fleksibilitas ukuran dinamis
   - Operasi penyisipan dan penghapusan yang efisien
   - Penggunaan alokasi memori dinamis

4. **Hirarki Abstraksi**:
   - ADT dasar (ElmtList) digunakan untuk membangun ADT yang lebih kompleks (CityList)
   - Konsep reuse dan komposisi dalam desain perangkat lunak

## Kendala dan Solusi

1. **Kendala**:
   - Koordinasi antar modul ADT yang berbeda
   - Perancangan interface ADT yang tepat sesuai kebutuhan
   - Pengelolaan memori untuk nested linked list

2. **Solusi**:
   - Perancangan interface yang jelas dengan pendefinisian fungsi yang terpisah
   - Penggunaan fungsi helper untuk operasi-operasi kompleks
   - Implementasi error handling untuk menangani kasus-kasus khusus
   - Pemantauan alokasi dan pembebasan memori untuk mencegah memory leak

## Perbedaan dengan Implementasi Tanpa ADT

1. **Organisasi Kode**:
   - Implementasi ADT: Kode diorganisir dalam modul-modul terpisah
   - Implementasi Non-ADT: Semua kode berada dalam satu file, kurang terstruktur

2. **Pemeliharaan**:
   - Implementasi ADT: Perubahan implementasi lebih mudah tanpa mempengaruhi bagian lain
   - Implementasi Non-ADT: Perubahan pada satu bagian dapat mempengaruhi bagian lain

3. **Penggunaan Ulang**:
   - Implementasi ADT: Modul dapat digunakan ulang dalam aplikasi lain
   - Implementasi Non-ADT: Sulit untuk digunakan ulang di tempat lain 