//
// Created by ich on 17 Jun 2026
//

#pragma once

#include "types.h"

uint16_t strcmp(const char* left, const char* right);
uint16_t strequ(const char* left, const char* right);
uint16_t strlen(const char* str);
bool_t striswhitespace(char chr);
bool_t strisprintable(char chr);
bool_t strisdigit(char chr);
bool_t strisalpha(char chr);
bool_t strisalnum(char chr);
char strupperchar(char chr);
const char* strskipwhitespace(const char* str);
bool_t strtokenstrequ(const char* token, uint16_t tokenLength, const char* value);
bool_t strcontainstoken(const char* list, const char* token);
bool_t strcopytoken(char* buffer, uint16_t bufferSize, const char* token, uint16_t tokenLength);
bool_t strappendtoken(char* list, uint16_t listSize, const char* token, uint16_t tokenLength);
