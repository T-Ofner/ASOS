//
// Created by ich on 17 Jun 2026
//

#pragma once

#include "types.h"
#include "../asos/types.h"

void putchr(char chr);
void putstr(const char* str);
char getchr(void);
char* getstr(char* buffer, uint16_t maxLen, bool_t isProtected);
