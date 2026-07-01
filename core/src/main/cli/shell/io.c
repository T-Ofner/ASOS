//
// Created by ich on 17 Jun 2026
//

#include "../../../../include/cli/shell/io.h"
#include "../../../../include/arch/x86.h"
#include "../../../../include/misc/types.h"
#include "../../../../include/libc/string.h"

// putchr() writes one character to the current text video page.
// It sends:
//   'chr' to the BIOS/video TTY output routine,
//   page 0 as the target page.
void putchr(char chr) {
    x86_Video_CharTTY(chr, 0);
}

// putstr() writes a null-terminated string to the screen.
// It prints each character with putchr().
// It stops when it reaches the final '\0'.
void putstr(const char* str) {
    while (*str) {
        putchr(*str);
        str++;
    }
}

// getchr() reads one key from the keyboard.
// It returns:
//   the character produced by x86_Keyboard_ReadKey().
char getchr(void) {
    return x86_Keyboard_ReadKey();
}

// getstr() reads keyboard input into a caller-provided buffer.
// It handles Enter, Backspace, printable-character filtering, and password echo.
// It returns:
//   'buffer' unchanged if it is null or 'maxLen' is 0,
//   'buffer' after writing a null-terminated string otherwise.
char* getstr(char* buffer, uint16_t maxLen, bool_t isPassword) {
    uint16_t i = 0;

    if (!buffer || maxLen == 0) {
        return buffer;
    }

    while (TRUE) {
        char chr = getchr();

        if (chr == '\r' || chr == '\n') {
            putstr("\r\n");
            break;
        }

        if (chr == '\b' || chr == 127) {
            if (i > 0) {
                i--;
                buffer[i] = '\0';
                putstr("\b \b");
            }
            continue;
        }

        if (!strIsPrintable(chr)) {
            continue;
        }

        if (i < maxLen - 1) {
            buffer[i] = chr;
            i++;

            if (isPassword) {
                putchr('*');
            } else {
                putchr(chr);
            }
        }
    }

    buffer[i] = '\0';
    return buffer;
}
