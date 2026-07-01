//
// Created by ich on 29 Jun 2026
//

#pragma once

#include "../misc/types.h"

void* memcpy(const void* src, void* addr, uint16_t bytes);
void* memset(uint8_t value, void* addr, uint16_t bytes);
bool_t memcmp(const void* addr_a, const void* addr_b, uint16_t bytes);
void* memmov(void* src, void* addr, uint16_t bytes);
