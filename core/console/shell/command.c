//
// Created by ich on 17 Jun 2026
//


#include "../../include/asos/command.h"
#include "../../include/asos/console.h"
#include "../../include/asos/types.h"
#include "../../include/asos/string.h"
#include "../../include/asos/commandlist.h"

#define COMMAND_COUNT 7
#define COMMAND_NAME_BUFFER_SIZE 16

typedef void (*CommandHandler)(const char* arguments);

typedef struct Command {
    const char* name;
    CommandHandler handler;
} Command;

static Command commands[COMMAND_COUNT] = {
    {"cd", command_cd},
    {"edit", command_edit},
    {"lock", command_lock},
    {"ls", command_ls},
    {"mkdir", command_mkdir},
    {"reboot", command_reboot},
    {"rm", command_rm}
};

static uint8_t command_isWhitespace(char chr) {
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
    uint8_t commandNameTooLong;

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
        goto error;
    }

    for (commandIndex = 0; commandIndex < COMMAND_COUNT; commandIndex++) {
        if (strequ(commandName, "help")) goto help;
        if (strequ(commandName, commands[commandIndex].name)) {
            commands[commandIndex].handler(arguments);
            return;
        }
    }

    error:
    putstr("ERROR: COMMAND INVALID\r\n");

    help:
    putstr("AVAILABLE COMMANDS:\r\n");
    for (commandIndex = 0; commandIndex < COMMAND_COUNT; commandIndex++) {
        putstr(commands[commandIndex].name);
        putstr("\r\n");
    } putchr('\n');

}
