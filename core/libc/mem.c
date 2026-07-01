//
// Created by ich on 22 Jun 2026
//

#include "../include/libc/mem.h"
#include "../include/misc/types.h"

// memcpy() copies raw bytes from one memory area to another.
// It copies:
//   'bytes' bytes from 'src'
//   into the destination address 'addr'.
// It returns the destination address 'addr'.
void* memcpy(const void* src, void* addr, uint16_t bytes) {
    uint8_t* addr_ptr = (uint8_t*)addr;
    const uint8_t* src_ptr = (const uint8_t*)src;

    uint16_t i;
    for (i = 0; i < bytes; i++) {
        addr_ptr[i] = src_ptr[i];
    } return addr;
}

// memset() fills a memory area with one byte value.
// It writes:
//   'value' into each byte at 'addr'
//   for 'bytes' bytes total.
// It returns the destination address 'addr'.
void* memset(uint8_t value, void* addr, uint16_t bytes) {
    uint8_t* addr_ptr = (uint8_t*)addr;

    uint16_t i;
    for (i = 0; i < bytes; i++) {
        addr_ptr[i] = value;
    } return addr;
}

// memcmp() compares two memory areas byte by byte.
// It returns:
//   0  if all compared bytes are equal,
//  <0  if the first differing byte in 'addr_a' is less than
//      the corresponding byte in 'addr_b',
//  >0  if the first differing byte in 'addr_a' is greater than
//      the corresponding byte in 'addr_b'.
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

// memmov() moves raw bytes from one memory area to another.
// It handles overlapping source and destination ranges.
// After copying, it clears the original source bytes to 0.
// It returns the destination address 'addr'.
void* memmov(void* src, void* addr, uint16_t bytes) {
    uint8_t* src_ptr = (uint8_t*)src;
    uint8_t* addr_ptr = (uint8_t*)addr;

    if (addr_ptr == src_ptr || bytes == 0) {
        return addr;
    }

    if (addr_ptr > src_ptr && addr_ptr < src_ptr + bytes) {
        for (uint16_t i = bytes; i > 0; i--) {
            addr_ptr[i - 1] = src_ptr[i - 1];
        }
    } else {
        for (uint16_t i = 0; i < bytes; i++) {
            addr_ptr[i] = src_ptr[i];
        }
    }

    for (uint16_t i = 0; i < bytes; i++) {
        src_ptr[i] = 0;
    }

    return addr;
}
