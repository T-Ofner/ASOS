//
// Created by ich on 17 Jun 2026
//

#include "../include/asos/string.h"
#include "../include/asos/types.h"

uint16_t strcmp(const char* left, const char* right) {
    while (*left && *right && *left == *right) {
        left++;
        right++;
    }

    return (unsigned char)*left - (unsigned char)*right;
}

uint16_t strequ(const char* left, const char* right) {
    return strcmp(left, right) == 0;
}

uint16_t strlen(const char* str) {
    uint16_t len = 0;

    if (str == 0) {
        return 0;
    }

    while (*str) {
        len++;
        str++;
    }

    return len;
}

bool_t striswhitespace(char chr) {
    return chr == ' ' || chr == '\t';
}

bool_t strisprintable(char chr) {
    return chr >= 32 && chr <= 126;
}

bool_t strisdigit(char chr) {
    return chr >= '0' && chr <= '9';
}

bool_t strisalpha(char chr) {
    if (chr >= 'A' && chr <= 'Z') {
        return TRUE;
    }

    return chr >= 'a' && chr <= 'z';
}

bool_t strisalnum(char chr) {
    return strisalpha(chr) || strisdigit(chr);
}

char strupperchar(char chr) {
    if (chr >= 'a' && chr <= 'z') {
        return chr - ('a' - 'A');
    }

    return chr;
}

const char* strskipwhitespace(const char* str) {
    if (str == 0) {
        return "";
    }

    while (striswhitespace(*str)) {
        str++;
    }

    return str;
}

bool_t strtokenstrequ(const char* token, uint16_t tokenLength, const char* value) {
    uint16_t index;

    if (token == 0 || value == 0) {
        return FALSE;
    }

    for (index = 0; index < tokenLength; index++) {
        if (value[index] == 0 || token[index] != value[index]) {
            return FALSE;
        }
    }

    return value[tokenLength] == 0;
}

bool_t strcontainstoken(const char* list, const char* token) {
    const char* cursor;
    const char* tokenStart;
    uint16_t tokenLength;

    if (token == 0 || *token == 0) {
        return FALSE;
    }

    cursor = strskipwhitespace(list);

    while (*cursor != 0) {
        tokenStart = cursor;
        tokenLength = 0;

        while (cursor[tokenLength] != 0 && !striswhitespace(cursor[tokenLength])) {
            tokenLength++;
        }

        if (strtokenstrequ(tokenStart, tokenLength, token)) {
            return TRUE;
        }

        cursor = strskipwhitespace(tokenStart + tokenLength);
    }

    return FALSE;
}

bool_t strcopytoken(char* buffer, uint16_t bufferSize, const char* token, uint16_t tokenLength) {
    uint16_t index;

    if (buffer == 0 || token == 0 || bufferSize == 0) {
        return FALSE;
    }

    if (tokenLength >= bufferSize) {
        return FALSE;
    }

    for (index = 0; index < tokenLength; index++) {
        buffer[index] = token[index];
    }

    buffer[tokenLength] = 0;
    return TRUE;
}

bool_t strappendtoken(char* list, uint16_t listSize, const char* token, uint16_t tokenLength) {
    uint16_t index;
    uint16_t listLength;

    if (list == 0 || token == 0 || listSize == 0) {
        return FALSE;
    }

    listLength = strlen(list);

    if (listLength != 0) {
        if (listLength + 1 >= listSize) {
            return FALSE;
        }

        list[listLength] = ' ';
        listLength++;
        list[listLength] = 0;
    }

    if (listLength + tokenLength >= listSize) {
        return FALSE;
    }

    for (index = 0; index < tokenLength; index++) {
        list[listLength + index] = token[index];
    }

    list[listLength + tokenLength] = 0;
    return TRUE;
}
