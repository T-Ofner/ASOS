//
// Created by ich on 22 Jun 2026.
//

#include "../include/asos/mem.h"
#include "../include/asos/types.h"

// Copy data from x to y in RAM
// void* addr = destination address of data in RAM
// const void* src = source address of data in RAM
// uint16_t bytes = number of bytes to copy in RAM
void* memcpy(void* addr, const void* src, uint16_t bytes) {
    uint8_t* addr_ptr = (uint8_t*)addr;
    const uint8_t* src_ptr = (const uint8_t*)src;

    uint16_t i;
    for (i = 0; i < bytes; i++) {
        addr_ptr[i] = src_ptr[i];
    } return addr;
}

// Set data in x to y for n bytes
// void* addr = location in RAM to set
// uint8_t value = value to set in RAM (e.g., 0xFF)
// uint16_t bytes = number of bytes to set in RAM
void* memset(void* addr, uint8_t value, uint16_t bytes) {
    uint8_t* addr_ptr = (uint8_t*)addr;

    uint16_t i;
    for (i = 0; i < bytes; i++) {
        addr_ptr[i] = value;
    } return addr;
}

// Compare 2 addresses in RAM for n bytes
// const void* addr_a & addr_b = addresses in RAM to compare
// uint16_t bytes = number of bytes to compare in RAM
// return = 0 if equal, otherwise return difference between first non-matching bytes
bool_t memcmp(const void* addr_a, const void* addr_b, uint16_t bytes) {
    const uint8_t* addr_a_ptr = (const uint8_t*)addr_a;
    const uint8_t* addr_b_ptr = (const uint8_t*)addr_b;

    uint16_t i;
    for (i = 0; i < bytes; i++) {
        if (addr_a_ptr[i] != addr_b_ptr[i]) {
            return (int)addr_a_ptr[i] - (int)addr_b_ptr[i];
        }
    } return 0;
}

// TODO: memmov()
void* memmov(void* addr, const void* src, uint16_t bytes) {
    return "WIP, please finish.";
}
