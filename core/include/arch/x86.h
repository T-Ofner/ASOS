//
// Created by ich on 17 Jun 2026
//

#pragma once
#include "../../include/asos/types.h"

void __cdecl x86_Video_CharTTY(char chr, uint8_t page);
char __cdecl x86_Keyboard_ReadKey(void);
bool_t __cdecl x86_Disk_ReadSectors(uint8_t drive, uint16_t lba, uint8_t sectorCount, void* buffer);
void __cdecl x86_Reboot(void);
void __cdecl x86_Lock(void);
