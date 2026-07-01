//
// Created by ich on 18 Jun 2026
//

#include "../../../include/fs/fat12.h"
#include "../../../include/misc/types.h"
#include "../../../include/libc/mem.h"
#include "../../../include/libc/string.h"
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
