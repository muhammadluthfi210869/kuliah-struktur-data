#ifndef MORSE_TREE_H
#define MORSE_TREE_H

#define MAX_NODES 38

typedef struct TreeNode {
    char info;
    int fs;
    int nb;
    int pr;
    char morse[10];
} TreeNode;

// Fungsi untuk traversal inorder
void inorder(int index);

// Konversi karakter ke kode morse
const char* char_to_morse(char c);

// Konversi string ke morse
void text_to_morse(const char* text);

// Konversi kode morse ke teks
void morse_to_text(const char* morse);

// Konversi file teks ke morse
void file_conversion(const char* input, const char* output);

#endif