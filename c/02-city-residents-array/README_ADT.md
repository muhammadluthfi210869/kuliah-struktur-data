# Sistem Manajemen Kota dan Penduduk dengan ADT (Kasus 5)

Program ini mengimplementasikan manajemen data kota dan penduduk menggunakan pendekatan Abstract Data Type (ADT) dengan kombinasi alokasi statis (array) untuk kota dan alokasi dinamis (linked list) untuk penduduk.

## Struktur Program

Program ini terdiri dari beberapa file:

1. **CityArray.h**: Header file untuk ADT kota dan penduduk
2. **CityArray.c**: Implementasi dari operasi-operasi ADT kota dan penduduk
3. **main_adt.c**: Program utama yang menggunakan ADT untuk manajemen kota dan penduduk

## Struktur Data yang Digunakan

1. **Array Statis untuk Kota**:
   - Array dengan jumlah maksimum tetap (MAX_CITIES)
   - Setiap elemen menyimpan:
     - Nama kota (string)
     - Pointer ke linked list penduduk
     - Jumlah penduduk

2. **Linked List untuk Penduduk**:
   - Setiap node penduduk menyimpan:
     - Nama penduduk (string)
     - Pointer ke penduduk berikutnya

3. **Struktur Data yang Digunakan**:
   ```c
   // Structure for resident node (used in linked list)
   struct ResidentNode {
       char name[MAX_NAME_LENGTH];
       ResidentNode *next;
   };

   // Structure for city (used in static array)
   typedef struct {
       char name[MAX_CITY_NAME_LENGTH];
       ResidentNode *residents;  // Head of linked list for residents
       int count;                // Number of residents
   } City;
   
   // Global array of cities
   City cities[MAX_CITIES];
   int cityCount = 0;
   ```

## Fungsi-fungsi yang Diimplementasikan

1. **Fungsi Manajemen Kota**:
   - `initializeData()`: Menginisialisasi array kota
   - `findCity()`: Mencari kota dalam array
   - `addCity()`: Menambahkan kota ke array
   - `deleteCity()`: Menghapus kota beserta semua penduduknya
   - `displayAll()`: Menampilkan semua kota dan penduduknya
   - `displayCity()`: Menampilkan penduduk kota tertentu

2. **Fungsi Manajemen Penduduk**:
   - `addResident()`: Menambahkan penduduk ke kota tertentu

3. **Fungsi Tambahan**:
   - `countStatistics()`: Menghitung total kota dan penduduk
   - `clearInputBuffer()`: Membersihkan buffer input
   - `cleanupMemory()`: Membersihkan seluruh memori yang dialokasikan

## Cara Kompilasi dan Menjalankan

Program ini dapat dikompilasi dengan compiler C standar:

```
gcc -o adt_city_array CityArray.c main_adt.c -I.
```

Atau menggunakan IDE seperti Dev-C++ atau CodeBlocks untuk mengkompilasi dan menjalankan program.

Setelah kompilasi, jalankan program dengan perintah:

```
./adt_city_array
```

## Lesson Learned dari Implementasi ADT

1. **Prinsip Abstraksi Data**:
   - Pemisahan antara interface (header file) dan implementasi (source file)
   - Penyembunyian detail implementasi dari pengguna (information hiding)
   - Encapsulation dari data dan operasi yang relevan

2. **Kombinasi Alokasi Statis dan Dinamis**:
   - Array statis untuk kota: Memberikan batasan jumlah kota yang bisa disimpan
   - Linked list dinamis untuk penduduk: Memberikan fleksibilitas jumlah penduduk per kota
   - Pengelolaan memori hybrid yang efisien

3. **Keuntungan Pendekatan ADT**:
   - Modularitas: Kode menjadi lebih terstruktur dan mudah dikelola
   - Pemeliharaan: Perubahan implementasi dapat dilakukan tanpa mempengaruhi kode pengguna
   - Implementasi yang jelas dan terorganisir

## Perbedaan dengan Implementasi Non-ADT

1. **Organisasi Kode**:
   - Implementasi ADT: Kode diorganisir dalam modul-modul terpisah
   - Implementasi Non-ADT: Semua kode berada dalam satu file, kurang terstruktur

2. **Pemeliharaan**:
   - Implementasi ADT: Perubahan implementasi lebih mudah tanpa mempengaruhi bagian lain
   - Implementasi Non-ADT: Perubahan pada satu bagian dapat mempengaruhi bagian lain

3. **Penggunaan Ulang**:
   - Implementasi ADT: Modul dapat digunakan ulang dalam aplikasi lain
   - Implementasi Non-ADT: Sulit untuk digunakan ulang di tempat lain

## Perbandingan dengan Kasus 6

1. **Struktur Data**:
   - Kasus 5: Menggunakan array statis untuk kota dan linked list untuk penduduk
   - Kasus 6: Menggunakan linked list untuk kota dan linked list untuk penduduk

2. **Fleksibilitas**:
   - Kasus 5: Terbatas pada jumlah kota maksimum yang ditentukan
   - Kasus 6: Tidak terbatas pada jumlah kota, lebih fleksibel

3. **Efisiensi Akses**:
   - Kasus 5: Akses kota lebih cepat (O(1) dengan array)
   - Kasus 6: Akses kota memerlukan traversal linked list (O(n))

4. **Penggunaan Memori**:
   - Kasus 5: Alokasi memori tetap untuk kota, lebih efisien jika jumlah kota diketahui
   - Kasus 6: Alokasi memori dinamis untuk semua data, lebih efisien untuk jumlah data yang tidak diketahui 