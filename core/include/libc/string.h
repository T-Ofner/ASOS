//
// Created by ich on 29 Jun 2026
//

#pragma once

#include "../misc/types.h"

int16_t strcmp(const char* left, const char* right);
uint16_t strequ(const char* left, const char* right);
uint16_t strlen(const char* str);
bool_t strIsWhitespace(char chr);
bool_t strIsPrintable(char chr);
bool_t strIsDigit(char chr);
bool_t strIsAlpha(char chr);
bool_t strIsAlnum(char chr);
char strUpperChar(char chr);
const char* strSkipWhitespace(const char* str);
bool_t strTokensAreEqual(const char* token, uint16_t tokenLength, const char* value);
bool_t strContainsToken(const char* list, const char* token);
bool_t strCopyToken(char* buffer, uint16_t bufferSize, const char* token, uint16_t tokenLength);
bool_t strAppendToken(char* list, uint16_t listSize, const char* token, uint16_t tokenLength);
