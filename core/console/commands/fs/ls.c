//
// Created by ich on 17 Jun 2026.
//

#include "../../../include/asos/console.h"
#include "../../../include/asos/string.h"
#include "../../../include/asos/types.h"
#include "../../../include/fs/fat12.h"

#define LS_PATH_BUFFER_SIZE 64
#define LS_ARGUMENTS_BUFFER_SIZE 96

#define LS_ATTRIBUTE_HIDDEN 0x02
#define LS_ATTRIBUTE_SYSTEM 0x04
#define LS_ATTRIBUTE_VOLUME_LABEL 0x08
#define LS_ATTRIBUTE_DIRECTORY 0x10

typedef struct LsInput {
    char path[LS_PATH_BUFFER_SIZE];
    char arguments[LS_ARGUMENTS_BUFFER_SIZE];
} LsInput;

static bool_t lsIsRootPath(const char* path) {
    return strequ(path, "~/");
}

static bool_t lsParseInput(const char* args, LsInput* input) {
    const char* cursor;
    const char* tokenStart;
    uint16_t tokenLength;
    bool_t hasPath;

    if (input == 0) {
        return FALSE;
    }

    input->path[0] = '~';
    input->path[1] = '/';
    input->path[2] = 0;
    input->arguments[0] = 0;
    hasPath = FALSE;

    cursor = strskipwhitespace(args);

    while (*cursor != 0) {
        tokenStart = cursor;
        tokenLength = 0;

        while (cursor[tokenLength] != 0 && !striswhitespace(cursor[tokenLength])) {
            tokenLength++;
        }

        if (tokenStart[0] == '-') {
            if (tokenLength == 1 || !strappendtoken(input->arguments, LS_ARGUMENTS_BUFFER_SIZE, tokenStart, tokenLength)) {
                return FALSE;
            }
        } else {
            if (hasPath || !strcopytoken(input->path, LS_PATH_BUFFER_SIZE, tokenStart, tokenLength)) {
                return FALSE;
            }

            hasPath = TRUE;
        }

        cursor = strskipwhitespace(tokenStart + tokenLength);
    }

    return TRUE;
}

void command_ls(const char* args) {
    LsInput input;
    Fat12DirectoryEntry entry;
    uint16_t index;
    char name[13];
    bool_t showAll;

    if (!lsParseInput(args, &input) || !lsIsRootPath(input.path)) {
        putstr("ERROR: ARGS INVALID [EXPECTED: ls [~/] [-a ...]]\r\n\n");
        return;
    }

    showAll = strcontainstoken(input.arguments, "-a");

    if (!fat12Init()) {
        putstr("ERROR: COULD NOT INIT FAT12\r\n\n");
        return;
    }

    index = 0;


    putchr(10);
    while (fat12ReadRootEntry(index, &entry)) {
        if (!showAll && (entry.attributes & (LS_ATTRIBUTE_HIDDEN | LS_ATTRIBUTE_SYSTEM)) != 0) {
            index++;
            continue;
        }

        fat12FormatName(&entry, name);

        if ((entry.attributes & LS_ATTRIBUTE_DIRECTORY) != 0) {
            putstr("[DIR]  ");
            putstr(name);
            putstr("\r\n");
        } else if ((entry.attributes & LS_ATTRIBUTE_VOLUME_LABEL) != 0) {
            putstr("[VOL]  ");
            putstr(name);
            putstr("\r\n");
        } else {
            putstr("[FILE] ");
            putstr(name);
            putstr("\r\n");
        }

        index++;
    }

    putstr("\n");
}
