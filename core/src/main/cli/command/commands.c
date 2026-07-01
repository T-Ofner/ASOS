//
// Created by ich on 30 Jun 2026
//

#include "../../../../include/cli/command/commands.h"
#include "../../../../include/libc/string.h"

#include "../../../../include/arch/x86.h"

typedef struct x86_Command {
    char* x86_commandName;
    void (__cdecl *x86_runCommand)(void);
} x86_Command;

int x86_runCommand(const char* x86_command) {
    const x86_Command x86_commandRepo[] = {
        {"Reboot", x86_Reboot},
        {"Lock", x86_Lock}
    };

    for (int i = 0; i < sizeof(x86_commandRepo) / sizeof(x86_Command); i++) {
        if (!strcmp(x86_command, x86_commandRepo[i].x86_commandName)) {
            x86_commandRepo[i].x86_runCommand();
            return 1;
        }
    }
    return 0;
}

typedef struct Command {
    char* commandName;
    void (*runCommand)(const char*);
} Command;

int runCommand(const char* command, const char* args) {
    const Command commandRepo[1] = {
        {"SayHi", test}
    };

    for (int i = 0; i < sizeof(commandRepo) / sizeof(Command); i++) {
        if (!strcmp(command, commandRepo[i].commandName)) {
            commandRepo[i].runCommand(args);
            return 1;
        }
    }
    return 0;
}
