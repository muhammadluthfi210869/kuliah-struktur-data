#include "perpustakaan.h"
#include "sll_impl.h"
#include "dll_impl.h"
#include "array_impl.h" 
#include <stdio.h>

int main() {
    // Inisialisasi perpustakaan
    Perpustakaan perpus;
    
    // Tampilkan menu utama
    mainMenu(&perpus);
    
    return 0;
}