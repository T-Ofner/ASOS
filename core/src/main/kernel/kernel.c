//
// Created by ich on 14 Jun 2026.
//

#include "../libs/header/io.h"
#include "../libs/header/dt.h"

#define INPUT_BUFFER_SIZE 64
#define COMMAND_COUNT 2

char* kernelInit = "[KERNEL.BIN]  -> INITIALIZING KERNEL.BIN\r\n";

uint16_t g_bootDrive;

typedef struct Command {
    const char* name;
    const char* response;
} Command;

static Command commands[COMMAND_COUNT] = {
    { "ls", "W.I.P.\r\n" },
    { "list", "W.I.P.\r\n" }
};

static int stringEquals(const char* left, const char* right) {
    while (*left && *right) {
        if (*left != *right) {
            return 0;
        }

        left++;
        right++;
    }

    return *left == *right;
}

static void readLine(char* buffer, uint16_t maxLength) {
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

        if (index < maxLength - 1) {
            buffer[index] = chr;
            index++;
            putchr(chr);
        }
    }

    buffer[index] = 0;
}

static void handleCommand(const char* input) {
    uint16_t i;

    for (i = 0; i < COMMAND_COUNT; i++) {
        if (stringEquals(input, commands[i].name)) {
            putstr(commands[i].response);
            return;
        }
    }

    putstr("\nERROR: COMMAND INVALID\r\n");
}

void __cdecl cstart_(uint16_t bootDrive) {
    char input[INPUT_BUFFER_SIZE];

    g_bootDrive = bootDrive;

    putstr(kernelInit);

    for (;;) {
        putstr("ASOS> ");
        readLine(input, INPUT_BUFFER_SIZE);
        handleCommand(input);
    }
}
