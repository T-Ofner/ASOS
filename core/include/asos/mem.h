//
// Created by ich on 22 Jun 2026
//

#pragma once
#include "types.h"

void* memcpy(void* addr, const void* src, uint16_t bytes);
void* memset(void* addr, uint8_t value, uint16_t bytes);
bool_t memcmp(const void* addr_a, const void* addr_b, uint16_t bytes);
void* memmov(void* addr, const void* src, uint16_t bytes);
