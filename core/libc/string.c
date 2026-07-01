//
// Created by ich on 17 Jun 2026
//

#include "../include/libc/string.h"
#include "../include/misc/types.h"

// strcmp() compares two strings character by character.
// It returns:
//   0  if the strings are equal,
//  <0  if the first differing character in 'left' is less than
//      the corresponding character in 'right',
//  >0  if the first differing character in 'left' is greater than
//      the corresponding character in 'right'.
int16_t strcmp(const char* left, const char* right) {
    while (*left && *right && *left == *right) {
        left++;
        right++;
    }

    return (unsigned char)*left - (unsigned char)*right;
}

// strequ() checks whether two strings contain the same characters.
// It returns:
//   TRUE   if 'left' and 'right' compare equal,
//   FALSE  if they differ.
uint16_t strequ(const char* left, const char* right) {
    return !strcmp(left, right);
}

// strlen() counts the number of characters before the null terminator.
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

// strIsWhitespace() checks whether a character is treated as whitespace.
// It returns:
//   TRUE   for a space or tab character,
//   FALSE  for any other character.
bool_t strIsWhitespace(char chr) {
    return chr == ' ' || chr == '\t';
}

// strIsPrintable() checks whether a character is printable ASCII.
// It returns:
//   TRUE   for ASCII codes 32 through 126,
//   FALSE  for control characters and non-printable values.
bool_t strIsPrintable(char chr) {
    return chr >= 32 && chr <= 126;
}

// strIsDigit() checks whether a character is a decimal digit.
// It returns:
//   TRUE   for characters '0' through '9',
//   FALSE  for any other character.
bool_t strIsDigit(char chr) {
    return chr >= '0' && chr <= '9';
}

// strIsAlpha() checks whether a character is an ASCII letter.
// It returns:
//   TRUE   for characters 'A' through 'Z' or 'a' through 'z',
//   FALSE  for any other character.
bool_t strIsAlpha(char chr) {
    if (chr >= 'A' && chr <= 'Z') {
        return TRUE;
    }
    return chr >= 'a' && chr <= 'z';
}

// strIsAlnum() checks whether a character is a letter or digit.
// It returns:
//   TRUE   for ASCII letters or decimal digits,
//   FALSE  for any other character.
bool_t strIsAlnum(char chr) {
    return strIsAlpha(chr) || strIsDigit(chr);
}

// strUpperChar() converts one ASCII character to uppercase.
char strUpperChar(char chr) {
    if (chr >= 'a' && chr <= 'z') {
        return chr - ('a' - 'A');
    }

    return chr;
}

// strSkipWhitespace() advances past leading whitespace characters.
const char* strSkipWhitespace(const char* str) {
    if (str == 0) {
        return "";
    }

    while (strIsWhitespace(*str)) {
        str++;
    }

    return str;
}

// strTokensAreEqual() compares a fixed-length token to a null-terminated value.
// It returns:
//   TRUE   if 'token' has exactly 'tokenLength' chars and matches 'value',
//   FALSE  if either pointer is null, chars differ, or lengths differ.
bool_t strTokensAreEqual(const char* token, uint16_t tokenLength, const char* value) {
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

// strContainsToken() searches a whitespace-separated list for one token.
// It returns:
//   TRUE   if 'list' contains 'token' as a complete whitespace-delimited token,
//   FALSE  if 'token' is empty, null, or not found.
bool_t strContainsToken(const char* list, const char* token) {
    const char* cursor;
    const char* tokenStart;
    uint16_t tokenLength;

    if (token == 0 || *token == 0) {
        return FALSE;
    }

    cursor = strSkipWhitespace(list);

    while (*cursor != 0) {
        tokenStart = cursor;
        tokenLength = 0;

        while (cursor[tokenLength] != 0 && !strIsWhitespace(cursor[tokenLength])) {
            tokenLength++;
        }

        if (strTokensAreEqual(tokenStart, tokenLength, token)) {
            return TRUE;
        }

        cursor = strSkipWhitespace(tokenStart + tokenLength);
    }

    return FALSE;
}

// strCopyToken() copies a fixed-length token into a buffer.
// It writes a null terminator after the copied token.
// It returns:
//   TRUE   if the token fits and was copied,
//   FALSE  if a pointer is null, the buffer is empty, or the token will not fit.
bool_t strCopyToken(char* buffer, uint16_t bufferSize, const char* token, uint16_t tokenLength) {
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

// strAppendToken() appends a token to a whitespace-separated list.
// It inserts one space before the token when the list is not empty.
// It returns:
//   TRUE   if the token fits and was appended,
//   FALSE  if a pointer is null, the list is full, or the token will not fit.
bool_t strAppendToken(char* list, uint16_t listSize, const char* token, uint16_t tokenLength) {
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
