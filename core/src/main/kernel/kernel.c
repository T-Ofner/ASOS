//
// Created by ich on 14 Jun 2026.
//

#include "../libs/header/io.h"
#include "../libs/header/dt.h"
#include "../shell/header/shell.h"

char* kernelInit = "[KERNEL.BIN]  -> INITIALIZING KERNEL.BIN\r\n\n";

uint16_t g_bootDrive;

void __cdecl cstart_(uint16_t bootDrive) {

    g_bootDrive = bootDrive;

    putstr(kernelInit);

    shellInit();

    for (;;) {
    }
}
