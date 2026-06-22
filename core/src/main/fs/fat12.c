//
// Created by ich on 18 Jun 2026
//

#include "../../../include/fs/fat12.h"
#include "../../../include/asos/types.h"
#include "../../../include/asos/console.h"

typedef struct {

    uint8_t  BootJumpInstruction[3];

    uint8_t  OEM[8];                   // ASOS A02
    uint16_t BytesPerSector;           // 512
    uint8_t  SectorsPerCluster;        // 1
    uint16_t ReservedSectorCount;      // 2
    uint8_t  FATCount;                 // 2
    uint16_t DirectoryEntryCount;      // 224 (0xE0)
    uint16_t TotalSectorCount;         // 2880
    uint8_t  MediaDescriptorType;      // 0xF0
    uint16_t SectorsPerFAT;            // 9
    uint16_t SectorsPerTrack;          // 18
    uint16_t MagneticHeadCount;        // 2
    uint32_t HiddenSectorCount;        // 0
    uint32_t LargeSectorCount;         // 0

    uint8_t  BIOSDriveNumber;          // 0x00 = floppy, 0x80 = HDD
    uint8_t  Reserved;
    uint8_t  ExtendedBootSignature;    // 0x29
    uint32_t VolumeSerialNumber;       // 0x1161
    uint8_t  DiskVolumeLabel[11];      // "ASOS       "
    uint8_t  FileSystemType[8];        // "FAT12   "

} BootSector;
