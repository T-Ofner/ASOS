//
// Created by ich on 17 Jun 2026.
//

#include "../include/asos/string.h"

int strcmp(const char* left, const char* right) {
    while (*left && *right && *left == *right) {
        left++;
        right++;
    }

    return (unsigned char)*left - (unsigned char)*right;
}

int strequ(const char* left, const char* right) {
    return strcmp(left, right) == 0;
}
