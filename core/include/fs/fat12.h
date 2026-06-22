//
// Created by ich on 18 Jun 2026
//

#pragma once

#include "../../include/asos/types.h"

#pragma pack(1)
typedef struct Fat12DirectoryEntry {
    uint8_t name[11];
    uint8_t attributes;
    uint8_t reserved;
    uint8_t createdTimeTenths;
    uint16_t createdTime;
    uint16_t createdDate;
    uint16_t accessedDate;
    uint16_t firstClusterHigh;
    uint16_t modifiedTime;
    uint16_t modifiedDate;
    uint16_t firstClusterLow;
    uint32_t fileSize;
} Fat12DirectoryEntry;
#pragma pack()

bool_t fat12Init(void);
bool_t fat12FindFile(const char* filename, Fat12DirectoryEntry* outEntry);
bool_t fat12ReadFile(const char* filename, void* buffer, uint16_t bufferSize, uint16_t* bytesRead);
bool_t fat12ReadRootEntry(uint16_t visibleIndex, Fat12DirectoryEntry* outEntry);
void fat12FormatName(const Fat12DirectoryEntry* entry, char* outName);
