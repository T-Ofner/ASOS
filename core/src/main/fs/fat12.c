//
// Created by ich on 18 Jun 2026
//

#include "../../../include/fs/fat12.h"
#include "../../../include/asos/types.h"
#include "../../../include/asos/mem.h"
#include "../../../include/arch/x86.h"

enum {
    fat12SectorSize = 512,
    fat12DirectoryEntrySize = 32,
    fat12EntriesPerSector = 16,
    fat12FirstDataCluster = 2,
    fat12ReservedClusterStart = 0xFF0,
    fat12BadCluster = 0xFF7,
    fat12EndOfChain = 0xFF8,

    fat12AttributeVolumeLabel = 0x08,
    fat12AttributeDirectory = 0x10,
    fat12AttributeLongName = 0x0F
};

#pragma pack(1)
typedef struct BootSector {
    uint8_t bootJumpInstruction[3];
    uint8_t oem[8];
    uint16_t bytesPerSector;
    uint8_t sectorsPerCluster;
    uint16_t reservedSectorCount;
    uint8_t fatCount;
    uint16_t directoryEntryCount;
    uint16_t totalSectorCount;
    uint8_t mediaDescriptorType;
    uint16_t sectorsPerFat;
    uint16_t sectorsPerTrack;
    uint16_t magneticHeadCount;
    uint32_t hiddenSectorCount;
    uint32_t largeSectorCount;
    uint8_t biosDriveNumber;
    uint8_t reserved;
    uint8_t extendedBootSignature;
    uint32_t volumeSerialNumber;
    uint8_t diskVolumeLabel[11];
    uint8_t fileSystemType[8];
} BootSector;
#pragma pack()

extern uint16_t g_bootDrive;

static BootSector bootSector;
static bool_t fat12Initialized = FALSE;
static uint16_t fatStartLba = 0;
static uint16_t rootDirLba = 0;
static uint16_t rootDirSectors = 0;
static uint16_t dataStartLba = 0;

static uint8_t sectorBuffer[fat12SectorSize];
static uint8_t fatSectorBuffer[fat12SectorSize];
static uint8_t fatNextSectorBuffer[fat12SectorSize];

static char fat12ToUpper(char chr) {
    if (chr >= 'a' && chr <= 'z') {
        return chr - ('a' - 'A');
    }

    return chr;
}

static bool_t fat12IsValidNameChar(char chr) {
    if (chr >= 'A' && chr <= 'Z') {
        return TRUE;
    }

    if (chr >= 'a' && chr <= 'z') {
        return TRUE;
    }

    if (chr >= '0' && chr <= '9') {
        return TRUE;
    }

    switch (chr) {
    case '$':
    case '%':
    case '\'':
    case '-':
    case '_':
    case '@':
    case '~':
    case '`':
    case '!':
    case '(':
    case ')':
    case '{':
    case '}':
    case '^':
    case '#':
    case '&':
        return TRUE;
    }

    return FALSE;
}

static bool_t fat12Make83Name(const char* filename, uint8_t* outName) {
    uint8_t i;
    uint8_t nameIndex;
    uint8_t extensionIndex;
    bool_t inExtension;
    char chr;

    if (filename == 0 || outName == 0) {
        return FALSE;
    }

    if (*filename == 0) {
        return FALSE;
    }

    for (i = 0; i < 11; i++) {
        outName[i] = ' ';
    }

    nameIndex = 0;
    extensionIndex = 0;
    inExtension = FALSE;

    while (*filename != 0) {
        chr = *filename;
        filename++;

        if (chr == '/' || chr == '\\' || chr == ':') {
            return FALSE;
        }

        if (chr == '.') {
            if (inExtension || nameIndex == 0 || *filename == 0) {
                return FALSE;
            }

            inExtension = TRUE;
            continue;
        }

        if (!fat12IsValidNameChar(chr)) {
            return FALSE;
        }

        chr = fat12ToUpper(chr);

        if (inExtension) {
            if (extensionIndex >= 3) {
                return FALSE;
            }

            outName[8 + extensionIndex] = (uint8_t)chr;
            extensionIndex++;
        } else {
            if (nameIndex >= 8) {
                return FALSE;
            }

            outName[nameIndex] = (uint8_t)chr;
            nameIndex++;
        }
    }

    if (nameIndex == 0) {
        return FALSE;
    }

    return TRUE;
}

static bool_t fat12NameEquals(const uint8_t* left, const uint8_t* right) {
    uint8_t i;

    for (i = 0; i < 11; i++) {
        if (left[i] != right[i]) {
            return FALSE;
        }
    }

    return TRUE;
}

static bool_t fat12IsDataCluster(uint16_t cluster) {
    return cluster >= fat12FirstDataCluster && cluster < fat12ReservedClusterStart;
}

static bool_t fat12IsEndOfChain(uint16_t cluster) {
    return cluster >= fat12EndOfChain;
}

static uint16_t fat12ClusterToLba(uint16_t cluster) {
    return dataStartLba + ((cluster - fat12FirstDataCluster) * bootSector.sectorsPerCluster);
}

static bool_t fat12ReadNextCluster(uint16_t cluster, uint16_t* nextCluster) {
    uint16_t fatOffset;
    uint16_t fatSector;
    uint16_t sectorOffset;
    uint16_t value;

    if (nextCluster == 0 || cluster < fat12FirstDataCluster) {
        return FALSE;
    }

    fatOffset = cluster + (cluster / 2);
    fatSector = fatStartLba + (fatOffset / fat12SectorSize);
    sectorOffset = fatOffset % fat12SectorSize;

    if (!x86_Disk_ReadSectors((uint8_t)g_bootDrive, fatSector, 1, fatSectorBuffer)) {
        return FALSE;
    }

    value = fatSectorBuffer[sectorOffset];

    if (sectorOffset == fat12SectorSize - 1) {
        if (!x86_Disk_ReadSectors((uint8_t)g_bootDrive, fatSector + 1, 1, fatNextSectorBuffer)) {
            return FALSE;
        }

        value |= ((uint16_t)fatNextSectorBuffer[0]) << 8;
    } else {
        value |= ((uint16_t)fatSectorBuffer[sectorOffset + 1]) << 8;
    }

    if ((cluster & 1) != 0) {
        value >>= 4;
    } else {
        value &= 0x0FFF;
    }

    *nextCluster = value;
    return TRUE;
}

bool_t fat12Init(void) {
    uint16_t rootDirBytes;

    fat12Initialized = FALSE;

    if (!x86_Disk_ReadSectors((uint8_t)g_bootDrive, 0, 1, sectorBuffer)) {
        return FALSE;
    }

    memcpy(&bootSector, sectorBuffer, sizeof(BootSector));

    if (bootSector.bytesPerSector != fat12SectorSize) {
        return FALSE;
    }

    if (bootSector.fatCount == 0 || bootSector.sectorsPerFat == 0) {
        return FALSE;
    }

    if (bootSector.sectorsPerCluster == 0 || bootSector.directoryEntryCount == 0) {
        return FALSE;
    }

    fatStartLba = bootSector.reservedSectorCount;
    rootDirLba = bootSector.reservedSectorCount + ((uint16_t)bootSector.fatCount * bootSector.sectorsPerFat);

    rootDirBytes = bootSector.directoryEntryCount * fat12DirectoryEntrySize;
    rootDirSectors = (rootDirBytes + bootSector.bytesPerSector - 1) / bootSector.bytesPerSector;
    dataStartLba = rootDirLba + rootDirSectors;

    fat12Initialized = TRUE;
    return TRUE;
}

bool_t fat12FindFile(const char* filename, Fat12DirectoryEntry* outEntry) {
    uint8_t targetName[11];
    uint16_t sectorIndex;
    uint8_t entryIndex;
    Fat12DirectoryEntry* entry;

    if (outEntry == 0) {
        return FALSE;
    }

    if (!fat12Initialized && !fat12Init()) {
        return FALSE;
    }

    if (!fat12Make83Name(filename, targetName)) {
        return FALSE;
    }

    for (sectorIndex = 0; sectorIndex < rootDirSectors; sectorIndex++) {
        if (!x86_Disk_ReadSectors((uint8_t)g_bootDrive, rootDirLba + sectorIndex, 1, sectorBuffer)) {
            return FALSE;
        }

        for (entryIndex = 0; entryIndex < fat12EntriesPerSector; entryIndex++) {
            entry = (Fat12DirectoryEntry*)(sectorBuffer + (entryIndex * sizeof(Fat12DirectoryEntry)));

            if (entry->name[0] == 0x00) {
                return FALSE;
            }

            if (entry->name[0] == 0xE5) {
                continue;
            }

            if (entry->attributes == fat12AttributeLongName) {
                continue;
            }

            if (fat12NameEquals(entry->name, targetName)) {
                memcpy(outEntry, entry, sizeof(Fat12DirectoryEntry));
                return TRUE;
            }
        }
    }

    return FALSE;
}

bool_t fat12ReadFile(const char* filename, void* buffer, uint16_t bufferSize, uint16_t* bytesRead) {
    Fat12DirectoryEntry entry;
    uint8_t* output;
    uint16_t bytesRemaining;
    uint16_t copiedBytes;
    uint16_t bytesThisSector;
    uint16_t currentCluster;
    uint16_t nextCluster;
    uint16_t lba;
    uint8_t sectorIndex;

    if (bytesRead != 0) {
        *bytesRead = 0;
    }

    if (filename == 0 || buffer == 0) {
        return FALSE;
    }

    if (!fat12Initialized && !fat12Init()) {
        return FALSE;
    }

    if (!fat12FindFile(filename, &entry)) {
        return FALSE;
    }

    if ((entry.attributes & fat12AttributeVolumeLabel) != 0) {
        return FALSE;
    }

    if ((entry.attributes & fat12AttributeDirectory) != 0) {
        return FALSE;
    }

    if (entry.fileSize < (uint32_t)bufferSize) {
        bytesRemaining = (uint16_t)entry.fileSize;
    } else {
        bytesRemaining = bufferSize;
    }

    if (bytesRemaining == 0) {
        return TRUE;
    }

    currentCluster = entry.firstClusterLow;

    if (!fat12IsDataCluster(currentCluster)) {
        return FALSE;
    }

    output = (uint8_t*)buffer;
    copiedBytes = 0;

    while (bytesRemaining > 0) {
        if (!fat12IsDataCluster(currentCluster)) {
            return FALSE;
        }

        lba = fat12ClusterToLba(currentCluster);

        for (sectorIndex = 0; sectorIndex < bootSector.sectorsPerCluster && bytesRemaining > 0; sectorIndex++) {
            if (!x86_Disk_ReadSectors((uint8_t)g_bootDrive, lba + sectorIndex, 1, sectorBuffer)) {
                return FALSE;
            }

            bytesThisSector = fat12SectorSize;
            if (bytesRemaining < bytesThisSector) {
                bytesThisSector = bytesRemaining;
            }

            memcpy(output + copiedBytes, sectorBuffer, bytesThisSector);
            copiedBytes += bytesThisSector;
            bytesRemaining -= bytesThisSector;
        }

        if (bytesRemaining == 0) {
            break;
        }

        if (!fat12ReadNextCluster(currentCluster, &nextCluster)) {
            return FALSE;
        }

        if (fat12IsEndOfChain(nextCluster)) {
            return FALSE;
        }

        if (!fat12IsDataCluster(nextCluster) || nextCluster == fat12BadCluster) {
            return FALSE;
        }

        currentCluster = nextCluster;
    }

    if (bytesRead != 0) {
        *bytesRead = copiedBytes;
    }

    return TRUE;
}

bool_t fat12ReadRootEntry(uint16_t visibleIndex, Fat12DirectoryEntry* outEntry) {
    uint16_t sectorIndex;
    uint8_t entryIndex;
    uint16_t currentVisibleIndex;
    Fat12DirectoryEntry* entry;

    if (outEntry == 0) {
        return FALSE;
    }

    if (!fat12Initialized && !fat12Init()) {
        return FALSE;
    }

    currentVisibleIndex = 0;

    for (sectorIndex = 0; sectorIndex < rootDirSectors; sectorIndex++) {
        if (!x86_Disk_ReadSectors((uint8_t)g_bootDrive, rootDirLba + sectorIndex, 1, sectorBuffer)) {
            return FALSE;
        }

        for (entryIndex = 0; entryIndex < fat12EntriesPerSector; entryIndex++) {
            entry = (Fat12DirectoryEntry*)(sectorBuffer + (entryIndex * sizeof(Fat12DirectoryEntry)));

            if (entry->name[0] == 0x00) {
                return FALSE;
            }

            if (entry->name[0] == 0xE5) {
                continue;
            }

            if (entry->attributes == fat12AttributeLongName) {
                continue;
            }

            if (currentVisibleIndex == visibleIndex) {
                memcpy(outEntry, entry, sizeof(Fat12DirectoryEntry));
                return TRUE;
            }

            currentVisibleIndex++;
        }
    }

    return FALSE;
}

void fat12FormatName(const Fat12DirectoryEntry* entry, char* outName) {
    uint8_t i;
    uint8_t outIndex;
    bool_t hasExtension;

    if (entry == 0 || outName == 0) {
        return;
    }

    outIndex = 0;

    for (i = 0; i < 8; i++) {
        if (entry->name[i] == ' ') {
            break;
        }

        outName[outIndex] = (char)entry->name[i];
        outIndex++;
    }

    hasExtension = FALSE;

    for (i = 8; i < 11; i++) {
        if (entry->name[i] != ' ') {
            hasExtension = TRUE;
            break;
        }
    }

    if (hasExtension) {
        outName[outIndex] = '.';
        outIndex++;

        for (i = 8; i < 11; i++) {
            if (entry->name[i] == ' ') {
                break;
            }

            outName[outIndex] = (char)entry->name[i];
            outIndex++;
        }
    }

    outName[outIndex] = 0;
}
