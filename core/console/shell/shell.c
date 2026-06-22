//
// Created by ich on 17 Jun 2026
//

#include "../../include/asos/shell.h"
#include "../../include/asos/command.h"
#include "../../include/asos/console.h"
#include "../../include/asos/types.h"

#define SHELL_INPUT_BUFFER_SIZE 64

static void shell_readLine(char* buffer, uint16_t maxLength) {
    uint16_t index;
    char chr;

    index = 0;

    for (;;) {
        chr = getchr();

        if (chr == '\r' || chr == '\n') {
            putstr("\r\n");
            break;
        }

        if (chr == '\b') {
            if (index > 0) {
                index--;
                buffer[index] = 0;
                putstr("\b \b");
            }

            continue;
        }

        if (chr == 0) {
            continue;
        }

        // 32-126 = printable ASCII chars
        if (chr >= 32 && chr <= 126) {
            if (index < maxLength - 1) {
                buffer[index] = chr;
                index++;
                putchr(chr);
            }
        }
    }

    buffer[index] = 0;
}

void shellInit(void) {
    char input[SHELL_INPUT_BUFFER_SIZE];

    for (;;) {
        putstr(">>> ");
        shell_readLine(input, SHELL_INPUT_BUFFER_SIZE);
        command_execute(input);
    }
}
