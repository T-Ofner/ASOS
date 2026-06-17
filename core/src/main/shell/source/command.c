//
// Created by ich on 17 Jun 2026.
//

//
// ASOS Command Dispatcher
//

#include "../header/command.h"
#include "../../libs/header/io.h"
#include "../../libs/header/dt.h"
#include "../../libs/header/str.h"
#include "../../commands/header/commands.h"

#define COMMAND_COUNT 7
#define COMMAND_NAME_BUFFER_SIZE 16

typedef void (*CommandHandler)(const char* arguments);

typedef struct Command {
    const char* name;
    CommandHandler handler;
} Command;

static Command commands[COMMAND_COUNT] = {
    { "ls", command_ls },
    { "mkdir", command_mkdir },
    { "rm", command_rm },
    { "cd", command_cd },
    {"7-1", command_7_1},
    {"weidel", command_weidel},
    { "linke...", command_linke }
};

static int command_isWhitespace(char chr) {
    return chr == ' ' || chr == '\t';
}

static const char* command_skipWhitespace(const char* str) {
    while (command_isWhitespace(*str)) {
        str++;
    }

    return str;
}

void command_execute(const char* input) {
    char commandName[COMMAND_NAME_BUFFER_SIZE];
    const char* cursor;
    const char* arguments;
    uint16_t index;
    uint16_t commandIndex;
    int commandNameTooLong;

    cursor = command_skipWhitespace(input);

    if (*cursor == 0) {
        return;
    }

    index = 0;
    commandNameTooLong = 0;

    while (*cursor && !command_isWhitespace(*cursor)) {
        if (index < COMMAND_NAME_BUFFER_SIZE - 1) {
            commandName[index] = *cursor;
            index++;
        } else {
            commandNameTooLong = 1;
        }

        cursor++;
    }

    commandName[index] = 0;
    arguments = command_skipWhitespace(cursor);

    if (commandNameTooLong) {
        putstr("\nERROR: COMMAND INVALID\r\n");
        return;
    }

    for (commandIndex = 0; commandIndex < COMMAND_COUNT; commandIndex++) {
        if (strequ(commandName, commands[commandIndex].name)) {
            commands[commandIndex].handler(arguments);
            return;
        }
    }

    putstr("ERROR: COMMAND INVALID\r\n\n");
}
