//
// Created by ich on 14 Jun 2026
//

#include "../../include/asos/console.h"
#include "../../include/asos/shell.h"
#include "../../include/asos/kernel.h"
#include "../../include/asos/kernelpw.h"

char* kernelInit = "\n[KERNEL.BIN]  -> INITIALIZING KERNEL.BIN\r\n\n";

uint16_t g_bootDrive;

void __cdecl cstart_(const uint16_t bootDrive) {
    kernelPasswordPrompt();

    g_bootDrive = bootDrive;

    putstr(kernelInit);

    shellInit();

    for (;;) {
    }
}
