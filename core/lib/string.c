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
    while (*str) {
        len++;
        str++;
    }

    return len;
}
