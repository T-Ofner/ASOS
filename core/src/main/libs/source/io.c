//
// Created by ich on 17 Jun 2026.
//

#include "../header/io.h"
#include "../header/x86.h"

void putchr(char chr) {
    x86_Video_CharTTY(chr, 0);
}

void putstr(const char* str) {
    while(*str) {
        putchr(*str);
        str++;
    }
}

char getchr(void) {
    char chr;
    chr = x86_Keyboard_ReadKey();
    return chr;
}

// TODO: implement printf()
