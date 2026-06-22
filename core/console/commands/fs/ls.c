//
// Created by ich on 17 Jun 2026.
//

#include "../../../include/asos/console.h"
#include "../../../include/asos/types.h"
#include "../../../include/fs/fat12.h"

#define LS_ATTRIBUTE_VOLUME_LABEL 0x08
#define LS_ATTRIBUTE_DIRECTORY 0x10

static bool_t lsIsWhitespace(char chr) {
    return chr == ' ' || chr == '\t';
}

static const char* lsSkipWhitespace(const char* str) {
    if (str == 0) {
        return "";
    }

    while (lsIsWhitespace(*str)) {
        str++;
    }

    return str;
}

static bool_t lsIsRootPath(const char* args) {
    args = lsSkipWhitespace(args);

    if (args[0] == '~' && args[1] == '/' && args[2] == 0) {
        return TRUE;
    }

    return FALSE;
}

void command_ls(const char* args) {
    Fat12DirectoryEntry entry;
    uint16_t index;
    char name[13];

    if (!lsIsRootPath(args)) {
        putstr("ERROR: ARGS INVALID [PLACEHOLDER, WIP]\r\n\n");
        return;
    }

    if (!fat12Init()) {
        putstr("ERROR: COULD NOT INIT FAT12\r\n\n");
        return;
    }

    index = 0;


    putchr(10);
    while (fat12ReadRootEntry(index, &entry)) {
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
