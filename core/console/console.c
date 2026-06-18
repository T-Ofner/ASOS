//
// Created by ich on 17 Jun 2026.
//

#include "../include/asos/console.h"
#include "../include/arch/x86.h"
#include "../include/asos/types.h"

void putchr(char chr) {
    x86_Video_CharTTY(chr, 0);
}

void putstr(const char* str) {
    while (*str) {
        putchr(*str);
        str++;
    }
}

char getchr(void) {
    return x86_Keyboard_ReadKey();
}

char* getstr(char* buffer, uint16_t maxLen) {
    uint16_t i = 0;
    char chr;

    if (!buffer || maxLen == 0) {
        return buffer;
    }

    while (1) {
        chr = getchr();

        if (chr == '\r' || chr == '\n') {
            putstr("\r\n");
            break;
        }

        if (chr == '\b' || chr == 127) {
            if (i > 0) {
                i--;
                buffer[i] = '\0';

                putchr('\b');
                putchr(' ');
                putchr('\b');
            }
            continue;
        }

        if (chr < 32 || chr > 126) {
            continue;
        }

        // Leave space for null terminator
        if (i < maxLen - 1) {
            buffer[i] = chr;
            i++;

            // Echo typed character
            putchr(chr);
        }
    }

    buffer[i] = '\0';
    return buffer;
}
