# Sistem Manajemen Penduduk Kota

## Struktur Program

### Struktur Data
1. **Struktur Kota**:
   - Diimplementasikan sebagai array statis (`cities[MAX_CITIES]`)
   - Setiap kota berisi:
     - Nama (array karakter)
     - Pointer ke kepala linked list penduduk
     - Jumlah penduduk

2. **Struktur Penduduk**:
   - Diimplementasikan sebagai linked list yang dialokasikan secara dinamis
   - Setiap node penduduk berisi:
     - Nama (array karakter)
     - Pointer ke penduduk berikutnya

### Fungsi-fungsi
1. **Fungsi Utama**:
   - `initializeData()`: Menginisialisasi array kota
   - `addCity()`: Menambahkan kota baru ke array statis
   - `addResident()`: Menambahkan penduduk baru ke linked list kota
   - `deleteCity()`: Menghapus kota dan semua penduduknya
   - `displayAll()`: Menampilkan semua kota dan penduduknya
   - `displayCity()`: Menampilkan penduduk dari kota tertentu
   - `findCity()`: Fungsi pembantu untuk mencari kota berdasarkan nama
   - `countStatistics()`: Menampilkan statistik tentang kota dan penduduk

### Alur Program
1. Program menginisialisasi struktur data
2. Menampilkan menu dengan pilihan untuk mengelola kota dan penduduk
3. Berdasarkan input pengguna, melakukan operasi yang sesuai
4. Berlanjut sampai pengguna memilih untuk keluar

## Pelajaran yang Didapat

1. **Alokasi Statis vs Dinamis**:
   - Alokasi statis lebih sederhana tapi memiliki batasan ukuran tetap (array kota)
   - Alokasi dinamis memberikan fleksibilitas tapi memerlukan manajemen memori manual (list penduduk)

2. **Manajemen Memori**:
   - Alokasi memori yang tepat sangat penting untuk stabilitas program
   - Memori harus dibebaskan saat menghapus penduduk untuk mencegah kebocoran memori

3. **Pemilihan Struktur Data**:
   - Array menyediakan akses acak yang cepat tapi memiliki ukuran tetap
   - Linked list memungkinkan perubahan ukuran dinamis tapi memerlukan akses sekuensial

4. **Penanganan Input**:
   - Validasi input yang tepat dan pembersihan buffer sangat penting untuk program yang kuat

## Tantangan Implementasi

1. **Manajemen Memori**:
   - Memastikan semua memori yang dialokasikan secara dinamis dibebaskan dengan benar saat kota dihapus
   - Menangani kegagalan alokasi memori

2. **Penanganan Input**:
   - Menangani input string dengan benar menggunakan `fgets()` dan menghapus newline di akhir

3. **Manipulasi Struktur Data**:
   - Menambah dan menghapus elemen dari linked list secara efisien
   - Menjaga integritas array kota saat menghapus kota

## Referensi

Program ini dikembangkan dari awal tanpa menggunakan referensi kode eksternal. Implementasi mengikuti praktik pemrograman C standar dan konsep struktur data yang diajarkan dalam mata kuliah Struktur Data dan Algoritma.

## Kompilasi dan Eksekusi

Program ini dapat dikompilasi dengan compiler C standar, seperti:
- GCC: `gcc -o city_residents city_residents.c`
- Dev-C++: Buka file dan gunakan opsi compile and run
- TCWin++ 4.5: Buka file dan gunakan opsi compile and run

Setelah kompilasi, jalankan executable untuk menggunakan program.