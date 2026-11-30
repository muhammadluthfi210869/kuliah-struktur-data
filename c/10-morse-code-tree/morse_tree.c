#include "morse_tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static TreeNode tree[MAX_NODES] = {
    {'0', 1, -1, -1, "-----"},      // Index 0
    {'1', 3, 2, 0, ".----"},        // Index 1
    {'2', 5, -1, 0, "..---"},       // Index 2
    {'3', 7, 4, 1, "...--"},        // Index 3
    {'4', 9, -1, 1, "....-"},       // Index 4
    {'5', 11, 6, 2, "....."},       // Index 5
    {'6', 13, -1, 2, "-...."},      // Index 6
    {'7', 15, 8, 3, "--..."},       // Index 7
    {'8', 17, -1, 3, "---.."},      // Index 8
    {'9', 19, 10, 4, "----."},      // Index 9
    {'0', 21, -1, 4, "-----"},      // Index 10
    {'a', 23, 12, 5, ".-"},         // Index 11
    {'b', 25, -1, 5, "-..."},       // Index 12
    {'c', 27, 14, 6, "-.-."},       // Index 13
    {'d', 29, -1, 6, "-.."},        // Index 14
    {'e', 31, 16, 7, "."},          // Index 15
    {'f', 33, -1, 7, "..-."},       // Index 16
    {'g', 35, 18, 8, "--."},        // Index 17
    {'h', 37, -1, 8, "...."},       // Index 18
    {'i', -1, 20, 9, ".."},         // Index 19
    {'j', -1, -1, 9, ".---"},       // Index 20
    {'k', -1, 22, 10, "-.-"},       // Index 21
    {'l', -1, -1, 10, ".-.."},      // Index 22
    {'m', 35, 24, 11, "--"},        // Index 23
    {'n', 36, -1, 11, "-."},        // Index 24
    {'o', 37, 26, 12, "---"},       // Index 25
    {'p', -1, -1, 12, ".--."},      // Index 26
    {'q', -1, 28, 13, "--.-"},      // Index 27
    {'r', -1, -1, 13, ".-."},       // Index 28
    {'s', -1, 30, 14, "..."},       // Index 29
    {'t', -1, -1, 14, "-"},         // Index 30
    {'u', -1, 32, 15, "..-"},       // Index 31
    {'v', -1, -1, 15, "...-"},      // Index 32
    {'w', -1, 34, 16, ".--"},       // Index 33
    {'x', -1, -1, 16, "-..-"},      // Index 34
    {'y', -1, 36, 17, "-.--"},      // Index 35
    {'z', -1, -1, 17, "--.."},      // Index 36
    {' ', -1, -1, 18, "/"}          // Index 37
};

void inorder(int index) {
    if(index == -1) return;
    inorder(tree[index].fs);
    printf("%c ", tree[index].info);
    inorder(tree[index].nb);
}

const char* char_to_morse(char c) {
    c = tolower(c);
    for(int i = 0; i < MAX_NODES; i++) {
        if(tree[i].info == c) return tree[i].morse;
    }
    return "";
}

void text_to_morse(const char* text) {
    for(int i = 0; text[i]; i++) {
        if(text[i] == ' ') printf("/ ");
        else printf("%s ", char_to_morse(text[i]));
    }
    printf("\n");
}

void morse_to_text(const char* morse) {
    char* token = strtok((char*)morse, " ");
    while(token) {
        for(int i = 0; i < MAX_NODES; i++) {
            if(strcmp(tree[i].morse, token) == 0) {
                printf("%c", tree[i].info);
                break;
            }
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

void file_conversion(const char* input, const char* output) {
    FILE* fin = fopen(input, "r");
    if (!fin) {
        printf("Error: Tidak dapat membuka file input '%s'\n", input);
        return;
    }

    FILE* fout = fopen(output, "w");
    if (!fout) {
        printf("Error: Tidak dapat membuka file output '%s'\n", output);
        fclose(fin);
        return;
    }

    char line[256];
    while(fgets(line, sizeof(line), fin)) {
        for(int i = 0; line[i]; i++) {
            if(line[i] == '\n') continue;
            if(line[i] == ' ') fprintf(fout, "/ ");
            else fprintf(fout, "%s ", char_to_morse(line[i]));
        }
        fprintf(fout, "\n");
    }
    
    fclose(fin);
    fclose(fout);
}